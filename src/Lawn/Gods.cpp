// PvZ 1.5 (v4.01, Bubba): The Gods and the first god, Solar Pea. See Gods.h.
// Beams, sun balls, the Plant Food charge and the fire patches live in lists here (not in the mid-level save).
#include "Gods.h"
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "SeedPacket.h"
#include "ModArt.h"
#include "PlantFood.h"
#include "Primal.h"
#include "ZombieLab.h"
#include "Purgatory.h"   // v4.18
#include "SandboxTiles.h"   // v4.25: the tide
#include "Challenge.h"
#include "Projectile.h"
#include "ZenGarden.h"
#include <format>
#include <string>
#include "../LawnApp.h"
#include "System/PlayerInfo.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "graphics/Graphics.h"
#include "misc/SexyMatrix.h"
#include "graphics/Font.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/Attachment.h"   // v4.11
#include "System/ReanimationLawn.h"
#include <unordered_map>
#include <algorithm>
#include <cmath>
#include <random>
#include <vector>

using namespace Sexy;

bool MegaGatling_DrawPlantPicture(Plant* thePlant, Graphics* g, float theX, float theY, const char* theArt, bool theSleepArt = false);   // MegaGatling.cpp

namespace
{
    bool gGods = false;

    // ---- the gods ---------------------------------------------------------------------------------------------------
    struct God
    {
        SeedType    mSeed;
        const char* mName;
        const char* mJoins;   // said when he joins
        uint32_t    mBit;     // kept forever (Bubba: "Keep them forever") in mChallengeRecords[UNLOCK_SLOT]
        int         mBuySlot = 0;   // v4.77: that slot is full, so these bits are in mPurchases[79] (v5.21: also full, 76 is next)
    };
    // mChallengeRecords[76] holds the v3.67 badges in its low bits; these use the top ones
    constexpr int UNLOCK_SLOT = 76;
    // To add a god: a row here with a new bit (and see Gods.h)
    const God kGods[] = {
        { SeedType::SEED_SOLAR_PEA, "Solar Pea", "A god joins you: SOLAR PEA! Pick him on the GODS page in The Gods.", 1u << 29 },
        { SeedType::SEED_HOLY_VINE, "Holy Vine", "A god joins you: HOLY VINE! Plant it alone or on a plant to boost gods near it.", 1u << 27 },   // v4.06
        { SeedType::SEED_LUNAR_SHROOM, "Lunar-shroom", "A god joins you: LUNAR-SHROOM! She can't stand the Solar Pea.", 1u << 28 },   // v4.06
    };
    constexpr int NUM_GODS = sizeof(kGods) / sizeof(kGods[0]);
    // v4.01 (Bubba): Zombie Lab Endless (not The Gods) unlocks a random plant every 3 huge waves. To add one: a row here.
    const God kLabPlants[] = {
        { SeedType::SEED_FIRE_PEA, "Fire Pea", "New plant: FIRE PEA! She shoots fire peas.", 1u << 30 },
        { SeedType::SEED_PEA_VINE, "Pea Vine", "New plant: PEA VINE! Plant it alone or on a plant. It speeds up peashooters.", 1u << 26 },   // v4.06
        { SeedType::SEED_ROOTED_PUMPKIN, "Rooted Pumpkin", "New plant: ROOTED PUMPKIN! As tough as a Tall-nut, and the tide can't take the plant inside.", 1u << 25 },   // v4.25 (Bubba)
        { SeedType::SEED_BLOOM_O_RANG, "Bloom-o-rang", "New plant: BLOOM-O-RANG! Her boomerangs hit zombies going out and coming back.", 1u << 24 },   // v4.55 (Bubba: "zombie lab endless reward")
        { SeedType::SEED_BIRD_FEEDER, "Bird Feeder", "New plant: BIRD FEEDER! Crows near it peck it and leave your other plants alone.", 1u << 23 },   // v4.62 (Bubba)
        { SeedType::SEED_SPORE_SHOOTER, "Spore Shooter", "New plant: SPORE SHOOTER! He never sleeps.", 1u << 22, 79 },   // v4.77 (Bubba)
        { SeedType::SEED_COCOON_SHROOM, "Cocoon-shroom", "New plant: COCOON-SHROOM! He turns into the mushroom that fits his tile.", 1u << 23, 79 },   // v4.77 (Bubba)
        { SeedType::SEED_COPPER_REED, "Copper Reed", "New plant: COPPER REED! He grabs lightning, and his rust makes zombies sick.", 1u << 26, 79 },   // v5.19 (Bubba; won in Thunderstrike before, the same bit)
        { SeedType::SEED_ACID_SHROOM, "Acid-shroom", "New plant: ACID-SHROOM! Zombies in his acid take more damage.", 1u << 31, 79 },   // v5.20 (Bubba; won in Pot Fight before)
        { SeedType::SEED_JICAMAGICKER, "Jicamagicker", "New plant: JICAMAGICKER! He has a trick for a Threepeater between two Repeaters, and one for 3 Chompers.", 1u << 13, 76 },   // v5.21
        { SeedType::SEED_MARIGOLD_SPROUT, "Marigold Sprout", "New plant: MARIGOLD SPROUT! He gives you silver coins.", 1u << 18, 76 },   // v5.31 (Bubba)
        { SeedType::SEED_GOO_SHROOM, "Goo-shroom", "New plant: GOO-SHROOM! His goo hurts zombies right through their armor.", 1u << 19, 76 },   // v5.32 (Bubba)
        { SeedType::SEED_GOO_PEASHOOTER, "Goo Peashooter", "New plant: GOO PEASHOOTER! He shoots goo too, and he never hides.", 1u << 20, 76 },   // v5.33 (Bubba)
        { SeedType::SEED_POPCORN_PULT, "Popcorn-pult", "New plant: POPCORN-PULT! His popcorn pops a kernel onto the next tile.", 1u << 22, 76 },   // v5.35 (Bubba; 21 is the Brood-shroom)
        { SeedType::SEED_PUMPKIN_PULT, "Pumpkin-pult", "New plant: PUMPKIN-PULT! One pumpkin does a lot of damage.", 1u << 23, 76 },   // v5.35 (Bubba)
        { SeedType::SEED_CANTALOUPE_PULT, "Cantaloupe-pult", "New plant: CANTALOUPE-PULT! His cantaloupes burst over a whole group of zombies.", 1u << 24, 76 },   // v5.35 (Bubba)
        { SeedType::SEED_ICEBERG, "Iceberg Lettuce", "New plant: ICEBERG LETTUCE! He freezes the first zombie that touches him.", 1u << 25, 76 },   // v5.37 (Bubba)
        { SeedType::SEED_ELECTRIC_CURRANT, "Electric Currant", "New plant: ELECTRIC CURRANT! Two in a row or column make an electric fence.", 1u << 5, 49 },   // v5.56 (Bubba; 0 to 4 are the Melon Cannon and his merges)
        { SeedType::SEED_ELECTRIC_PEA, "Electric Pea", "New plant: ELECTRIC PEA! His orbs go through every zombie, and up roofs.", 1u << 7, 49 },   // v5.64 (Bubba; 6 is the Fila-mint)
    };
    constexpr int NUM_LAB_PLANTS = sizeof(kLabPlants) / sizeof(kLabPlants[0]);
    // the list this run unlocks from
    const God* List() { return gGods ? kGods : kLabPlants; }
    int ListSize() { return gGods ? NUM_GODS : NUM_LAB_PLANTS; }
    constexpr int HUGE_WAVES_PER_GOD = 3;   // Bubba: "every 3 waves you unlock a random god" (huge waves, like the lab's events)

    // ---- Solar Pea's numbers (Bubba's, and guesses where he didn't say) -----------------------------------------------
    constexpr int   BEAM_PULSE = 10;            // ticks between beam hits
    constexpr int   BEAM_PER_SECOND = 1400;     // "enough damage to remove a football helmet" (1400) a second, with no spread
    constexpr float SPREAD_X = 70.0f;           // how close (across) a zombie in the next lane must be for the beam to jump
    constexpr int   PLANTERN_TIMES = 2;         // past a Plantern in his lane (Bubba: "even more", a guess)
    constexpr int   SUN_BALL_MIN = 1200;        // "rarely": a sun ball every 12-20 s (a guess)
    constexpr int   SUN_BALL_MORE = 800;
    constexpr int   SUN_BALL_FLY = 50;
    constexpr int   SUN_BALL_DAMAGE = 800;      // Bubba
    constexpr int   CHARGE_TICKS = 100;         // "he sits for a second, pulling in the sun"
    constexpr int   BLAST_DAMAGE = 8000;        // Bubba
    constexpr int   PLANTS_DELETED = 5;         // Bubba
    constexpr int   FIRE_PATCHES = 3;           // Bubba
    constexpr int   FIRE_LENGTH = 3;            // tiles, Bubba
    constexpr int   GOD_GLOVE_TIMES = 3;        // the Glove takes 3x as long after moving a god (a guess)
    // Bubba: "solar pea and fire pea shoot faster and do more damage planted side by side" (touching left, right, above
    // or below; numbers are guesses)
    constexpr int   PAIR_BEAM_PULSE = 7;        // Solar Pea's beam hits every 7 ticks instead of 10
    constexpr int   PAIR_BEAM_TIMES_10 = 15;    // and 1.5x as hard
    constexpr int   PAIR_FIRE_DAMAGE = 2;       // Fire Pea: 2x damage, and shoots 1.5x as often

    // ---- v4.06 (Bubba): Pea Vine, Holy Vine, Lunar-shroom (numbers are guesses unless Bubba gave them) --------------------
    constexpr int   VINE_BOOST_EVERY = 2;       // a boosted plant's clock gets an extra tick every 2nd tick: 1.5x as fast
    constexpr int   PEA_STORM_TICKS = 100;      // Pea Vine Plant Food: a pea every 4 ticks for 1 s
    constexpr int   HOLY_EVERY = 25;            // Holy Vine hurts zombies in its 3x3 every 25 ticks
    constexpr int   HOLY_DAMAGE = 30;
    constexpr int   HOLY_PF_DAMAGE = 1500;
    constexpr int   HOLY_BEAM_TIMES_10 = 15;    // Solar Pea next to a Holy Vine: the beam 1.5x
    constexpr int   LUNAR_SPORE_EVERY = 12;     // "shoots ton of spores"
    constexpr int   LUNAR_BIG_EVERY = 300;      // a big Puff-shroom / Sea-shroom spore every 3 s
    constexpr int   LUNAR_BIG_TIMES = 15;       // 20 x 15 = 300
    constexpr int   MOON_FLY = 70;
    constexpr int   MOON_DAMAGE = 2500;         // Bubba
    constexpr int   ARGUE_EVERY = 1500;         // Solar Pea and Lunar-shroom argue every 15 s...
    constexpr int   ARGUE_TICKS = 300;          // ...for 3 s, and neither shoots

    struct Segment { float mX1, mY1, mX2, mY2; };
    struct Beam
    {
        PlantID              mPlant;
        float                mFromX, mY;
        std::vector<Segment> mJumps;
        int                  mHits = 0;
    };
    struct SunBall
    {
        float mFromX, mFromY, mToX, mToY;
        int   mRow;
        int   mTimer;
    };
    struct Charge { PlantID mPlant; int mTimer; };
    enum FireAction { FIRE_DELETE, FIRE_DEFROST, FIRE_BOOST };
    struct FireJob { PlantID mPlant; FireAction mAction; };

    struct Moon { float mFromX, mFromY, mToX, mToY; int mCol, mRow, mTimer; };
    std::vector<Moon>    gMoons;
    struct Storm { PlantID mPlant; int mLeft; };
    std::vector<Storm>   gStorms;
    std::unordered_map<int, int> gLunarBig;   // plant id -> ticks to the next big spore
    bool                 gRivals = false;     // a Solar Pea and a Lunar-shroom are both on the lawn
    int                  gArgueTimer = 0;
    int                  gArgueLeft = 0;

    Board*               gBoard = nullptr;
    std::vector<Beam>    gBeams;
    std::vector<Beam>    gDrawBeams;   // v4.08: last tick's beams, the ones drawn
    std::vector<SunBall> gSunBalls;
    std::vector<Charge>  gCharges;
    std::vector<FireJob> gFireJobs;
    int                  gFire[MAX_LAWN_COLS][MAX_LAWN_ROWS] = {};   // fire patch number on each tile (0 none)
    int                  gNextPatch = 1;

    PlantID IdOf(Plant* thePlant) { return static_cast<PlantID>(thePlant->mBoard->mPlants.DataArrayGetID(thePlant)); }

    bool Enemy(Zombie* z)
    {
        return z && !z->mDead && !z->IsDeadOrDying() && !z->mMindControlled && z->EffectedByDamage(19U) && z->mPosX < LawnRight() - 10;
    }
    float ZX(Zombie* z) { return z->mPosX + 40.0f; }
    float ZY(Zombie* z) { return z->mPosY + 55.0f - z->mAltitude; }

    PlayerInfo* Player() { LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase); return aApp ? aApp->mPlayerInfo : nullptr; }
    bool Owns(const God& theGod)
    {
        PlayerInfo* aPlayer = Player();
        return aPlayer && ((theGod.mBuySlot ? aPlayer->mPurchases[theGod.mBuySlot] : aPlayer->mChallengeRecords[UNLOCK_SLOT]) & theGod.mBit) != 0;
    }
    void Give(PlayerInfo* thePlayer, const God& theGod)
    {
        (theGod.mBuySlot ? thePlayer->mPurchases[theGod.mBuySlot] : thePlayer->mChallengeRecords[UNLOCK_SLOT]) |= theGod.mBit;
    }
    const God* Find(SeedType theSeed)
    {
        for (const God& g : kGods)
            if (g.mSeed == theSeed)
                return &g;
        for (const God& g : kLabPlants)
            if (g.mSeed == theSeed)
                return &g;
        return nullptr;
    }

    // v4.06: the newer plants have their own seed type (not a Primal-style plant)
    bool IsPlant(const Plant* thePlant, SeedType theSeed)
    {
        return thePlant && (thePlant->mSeedType == theSeed || Primal_Is(thePlant, theSeed));
    }

    bool GodOnLawn(Board* theBoard, SeedType theSeed)
    {
        for (Plant* aP : theBoard->mPlants)
            if (!aP->mDead && IsPlant(aP, theSeed))
                return true;
        return false;
    }

    // the new one goes straight into the seed bank for the rest of this round too
    void GivePacket(Board* theBoard, SeedType theSeed)
    {
        SeedBank* aBank = theBoard->mSeedBank.get();
        if (aBank == nullptr)
            return;
        for (int i = 0; i < aBank->mNumPackets; i++)
            if (aBank->mSeedPackets[i].mPacketType == theSeed)
                return;
        int aSlot = aBank->mNumPackets < SEEDBANK_MAX ? aBank->mNumPackets++ : SEEDBANK_MAX - 1;   // a full bank: the last slot
        aBank->mSeedPackets[aSlot].SetPacketType(theSeed);
        aBank->mSeedPackets[aSlot].mRefreshing = false;
        aBank->mSeedPackets[aSlot].mActive = true;
        aBank->UpdateWidth();
    }

    // ---- the beam -------------------------------------------------------------------------------------------------
    // Every zombie in his lane ahead of him, then from each one it hits, zombies close by in the lanes above and below,
    // and on from those, with no end. Each zombie it reaches through a spread makes the beam stronger.
    bool NextTo(Plant* thePlant, SeedType theSeed)
    {
        static const int kD[4][2] = { { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } };
        for (Plant* aP : thePlant->mBoard->mPlants)
        {
            if (aP->mDead || !IsPlant(aP, theSeed))
                continue;
            for (const auto& d : kD)
                if (aP->mPlantCol == thePlant->mPlantCol + d[0] && aP->mRow == thePlant->mRow + d[1])
                    return true;
        }
        return false;
    }

    // a plant of this kind in the 3x3 around it (v4.06: the vines)
    bool Near(Plant* thePlant, SeedType theSeed)
    {
        for (Plant* aP : thePlant->mBoard->mPlants)
            if (!aP->mDead && aP != thePlant && IsPlant(aP, theSeed) && std::abs(aP->mPlantCol - thePlant->mPlantCol) <= 1 && std::abs(aP->mRow - thePlant->mRow) <= 1)
                return true;
        return false;
    }

    void BeamHit(Plant* thePlant, bool theDamage, bool thePaired, bool theHoly = false)
    {
        Board* aBoard = thePlant->mBoard;
        Beam aBeam;
        aBeam.mPlant = IdOf(thePlant);
        aBeam.mFromX = thePlant->mX + 64.0f;   // v4.07: the mouth of Bubba's new picture, 82 tall (a guess)
        aBeam.mY = thePlant->mY + 22.0f;

        // a Plantern in his lane ahead of him: the beam is stronger past it
        float aPlanternX = 99999.0f;
        for (Plant* aP : aBoard->mPlants)
            if (!aP->mDead && aP->mSeedType == SeedType::SEED_PLANTERN && aP->mRow == thePlant->mRow && aP->mX > thePlant->mX && aP->mX < aPlanternX)
                aPlanternX = static_cast<float>(aP->mX);

        struct Hit { Zombie* mZombie; bool mLit; };
        std::vector<Hit> aHits;
        auto aAlready = [&](Zombie* z) { for (const Hit& h : aHits) if (h.mZombie == z) return true; return false; };
        for (Zombie* z : aBoard->mZombies)
            if (Enemy(z) && z->mRow == thePlant->mRow && ZX(z) > thePlant->mX + 20.0f)
                aHits.push_back({ z, ZX(z) > aPlanternX });
        int aSpreads = 0;
        for (size_t i = 0; i < aHits.size(); i++)
        {
            Zombie* a = aHits[i].mZombie;
            for (Zombie* b : aBoard->mZombies)
            {
                if (!Enemy(b) || std::abs(b->mRow - a->mRow) != 1 || std::fabs(ZX(b) - ZX(a)) > SPREAD_X || aAlready(b))
                    continue;
                aHits.push_back({ b, aHits[i].mLit });
                aBeam.mJumps.push_back({ ZX(a), ZY(a), ZX(b), ZY(b) });
                aSpreads++;
            }
        }
        aBeam.mHits = static_cast<int>(aHits.size());
        if (theDamage)
        {
            // Bubba: "he does more damage the more peirce ... with 1 spread he kills the whole thing"
            int aPulse = BEAM_PER_SECOND * (thePaired ? PAIR_BEAM_PULSE : BEAM_PULSE) / 100 * (1 + aSpreads);
            if (thePaired)
                aPulse = aPulse * PAIR_BEAM_TIMES_10 / 10;
            if (theHoly)
                aPulse = aPulse * HOLY_BEAM_TIMES_10 / 10;   // v4.06: a Holy Vine next to him
            for (const Hit& h : aHits)
                if (!h.mZombie->mDead && !h.mZombie->IsDeadOrDying())
                    h.mZombie->TakeDamage(aPulse * (h.mLit ? PLANTERN_TIMES : 1), 0U);
        }
        gBeams.push_back(std::move(aBeam));
    }

    // ---- sun balls --------------------------------------------------------------------------------------------------
    void LobSunBall(Plant* thePlant)
    {
        Board* aBoard = thePlant->mBoard;
        std::vector<Zombie*> aTargets;
        for (Zombie* z : aBoard->mZombies)
            if (Enemy(z) && z->mPosX < LawnRight() - 60)
                aTargets.push_back(z);
        if (aTargets.empty())
        {
            thePlant->mLaunchCounter = 100;   // look again soon
            return;
        }
        Zombie* z = aTargets[Sexy::Rand(static_cast<int>(aTargets.size()))];
        gSunBalls.push_back({ thePlant->mX + 60.0f, thePlant->mY + 20.0f, ZX(z), ZY(z), z->mRow, 0 });
        thePlant->mApp->PlaySample(SOUND_FIREPEA);
        thePlant->mLaunchCounter = SUN_BALL_MIN + Sexy::Rand(SUN_BALL_MORE);
    }

    void UpdateSunBalls(Board* theBoard)
    {
        for (auto it = gSunBalls.begin(); it != gSunBalls.end();)
        {
            if (++it->mTimer < SUN_BALL_FLY)
            {
                ++it;
                continue;
            }
            // 800 to every zombie in the 3x3 around where it lands
            for (Zombie* z : theBoard->mZombies)
                if (Enemy(z) && std::abs(z->mRow - it->mRow) <= 1 && std::fabs(ZX(z) - it->mToX) <= 120.0f)
                    z->TakeDamage(SUN_BALL_DAMAGE, 0U);
            theBoard->mApp->PlaySample(SOUND_EXPLOSION);
            theBoard->mApp->AddPvzpParticle(static_cast<int>(it->mToX), static_cast<int>(it->mToY), static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_POWIE);
            it = gSunBalls.erase(it);
        }
    }

    // ---- Plant Food -------------------------------------------------------------------------------------------------
    bool FreeForFire(Board* theBoard, int theCol, int theRow)
    {
        if (theCol < 0 || theCol >= LawnCols() || theRow < 0 || gFire[theCol][theRow] != 0)
            return false;
        if (theBoard->mPlantRow[theRow] == PlantRowType::PLANTROW_DIRT || theBoard->mGridSquareType[theCol][theRow] == GridSquareType::GRIDSQUARE_DIRT)
            return false;
        if (theBoard->GetTopPlantAt(theCol, theRow, PlantPriority::TOPPLANT_ANY) || theBoard->GetGraveStoneAt(theCol, theRow) || theBoard->GetCraterAt(theCol, theRow))
            return false;
        return true;
    }

    void MakeFirePatches(Board* theBoard)
    {
        int aRows = LawnLanes(theBoard->StageHas6Rows());
        for (int n = 0; n < FIRE_PATCHES; n++)
        {
            for (int aTry = 0; aTry < 80; aTry++)
            {
                int aRow = Sexy::Rand(aRows);
                int aCol = Sexy::Rand(LawnCols() - FIRE_LENGTH + 1);
                bool aOk = true;
                for (int c = aCol; c < aCol + FIRE_LENGTH; c++)
                    aOk = aOk && FreeForFire(theBoard, c, aRow);
                if (!aOk)
                    continue;
                int aId = gNextPatch++;
                for (int c = aCol; c < aCol + FIRE_LENGTH; c++)
                    gFire[c][aRow] = aId;
                break;
            }
        }
    }

    void SolarBlast(Plant* thePlant)
    {
        Board* aBoard = thePlant->mBoard;
        for (Zombie* z : aBoard->mZombies)
            if (Enemy(z))
                z->TakeDamage(BLAST_DAMAGE, 0U);
        // 5 random plants are deleted (never a god)
        std::vector<Plant*> aPlants;
        for (Plant* aP : aBoard->mPlants)
            if (!aP->mDead && !Gods_IsGodPlant(aP))
                aPlants.push_back(aP);
        for (int n = 0; n < PLANTS_DELETED && !aPlants.empty(); n++)
        {
            int i = Sexy::Rand(static_cast<int>(aPlants.size()));
            aPlants[i]->Die();
            aPlants.erase(aPlants.begin() + i);
        }
        MakeFirePatches(aBoard);
        aBoard->mApp->PlaySample(SOUND_DOOMSHROOM);
        aBoard->ShakeBoard(3, -4);
        aBoard->mApp->AddPvzpParticle(thePlant->mX + 40, thePlant->mY + 40, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_DOOM);
    }

    void UpdateCharges(Board* theBoard)
    {
        for (auto it = gCharges.begin(); it != gCharges.end();)
        {
            Plant* aPlant = theBoard->mPlants.DataArrayTryToGet(it->mPlant);
            if (aPlant == nullptr || aPlant->mDead)
            {
                it = gCharges.erase(it);
                continue;
            }
            if (++it->mTimer < CHARGE_TICKS)
            {
                ++it;
                continue;
            }
            SolarBlast(aPlant);
            it = gCharges.erase(it);
        }
    }

    bool Charging(PlantID theId)
    {
        for (const Charge& c : gCharges)
            if (c.mPlant == theId)
                return true;
        return false;
    }

    // ---- fire patches -----------------------------------------------------------------------------------------------
    bool IcePlant(SeedType s) { return s == SeedType::SEED_SNOWPEA || s == SeedType::SEED_WINTERMELON || s == SeedType::SEED_ICESHROOM || s == SeedType::SEED_COLDSLAW_PULT || s == SeedType::SEED_ICEBERG; }
    bool FirePlant(SeedType s) { return s == SeedType::SEED_FIRE_PEA || s == SeedType::SEED_TORCHWOOD || s == SeedType::SEED_JALAPENO || s == SeedType::SEED_MEGA_JALAPENO || s == SeedType::SEED_GHOST_PEPPER; }
    SeedType Defrosted(SeedType s)
    {
        if (s == SeedType::SEED_SNOWPEA)    return SeedType::SEED_PEASHOOTER;
        if (s == SeedType::SEED_WINTERMELON) return SeedType::SEED_MELONPULT;
        return SeedType::SEED_NONE;   // an Ice-shroom, Coldslaw-pult or Iceberg Lettuce is all ice: it melts away
    }
    SeedType PlantedAs(Plant* thePlant)
    {
        return thePlant->mMegaFusion != SeedType::SEED_NONE && Primal_BaseSeed(thePlant->mMegaFusion) == thePlant->mSeedType ? thePlant->mMegaFusion : thePlant->mSeedType;
    }

    void DoFireJobs(Board* theBoard)
    {
        std::vector<FireJob> aJobs;
        aJobs.swap(gFireJobs);
        for (const FireJob& j : aJobs)
        {
            Plant* aPlant = theBoard->mPlants.DataArrayTryToGet(j.mPlant);
            if (aPlant == nullptr || aPlant->mDead)
                continue;
            int aCol = aPlant->mPlantCol, aRow = aPlant->mRow;
            theBoard->mApp->AddPvzpParticle(aPlant->mX + 40, aPlant->mY + 40, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_FIREBALL_DEATH);
            if (j.mAction == FIRE_BOOST)
            {
                PlantFood_Apply(aPlant, true);
                continue;
            }
            SeedType aNew = j.mAction == FIRE_DEFROST ? Defrosted(aPlant->mSeedType) : SeedType::SEED_NONE;
            aPlant->Die();
            theBoard->mApp->PlayFoley(FoleyType::FOLEY_FIREPEA);
            if (aNew != SeedType::SEED_NONE && theBoard->CanPlantAt(aCol, aRow, aNew) == PlantingReason::PLANTING_OK)
                theBoard->AddPlant(aCol, aRow, aNew);
        }
    }

    // ---- v4.06: the new plants ------------------------------------------------------------------------------------
    bool ZombieAhead(Plant* thePlant)
    {
        for (Zombie* z : thePlant->mBoard->mZombies)
            if (Enemy(z) && z->mRow == thePlant->mRow && ZX(z) > thePlant->mX + 20.0f && z->mPosX < LawnRight() - 30)
                return true;
        return false;
    }

    void ShootPea(Plant* thePlant)
    {
        Projectile* aPea = thePlant->mBoard->AddProjectile(thePlant->mX + 50, thePlant->mY + 6, thePlant->mRenderOrder + 1, thePlant->mRow, ProjectileType::PROJECTILE_PEA);
        aPea->mDamageRangeFlags = thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_THROW);
    }

    void ShootSpore(Plant* thePlant, int theBig)
    {
        Projectile* aSpore = thePlant->mBoard->AddProjectile(thePlant->mX + 46, thePlant->mY + 36, thePlant->mRenderOrder - 1, thePlant->mRow, ProjectileType::PROJECTILE_PUFF);   // v4.07: from the tube in her hand
        aSpore->mDamageRangeFlags = thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);
        aSpore->mMotionType = ProjectileMotion::MOTION_STRAIGHT;   // all the way down the lane, not a Puff-shroom's short puff
        if (theBig)
        {
            aSpore->mLunar = theBig;
            aSpore->mDamageMult = LUNAR_BIG_TIMES;
            AttachmentDie(aSpore->mAttachmentID);   // v4.11 (Bubba: "puff shrooms and sea shrooms sprite, not their spores"): no spore trail
        }
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_PUFF);
    }

    bool IsPeaShooter(Plant* thePlant)
    {
        SeedType s = thePlant->mSeedType;
        return s == SeedType::SEED_PEASHOOTER || s == SeedType::SEED_SNOWPEA || s == SeedType::SEED_REPEATER || s == SeedType::SEED_THREEPEATER ||
            s == SeedType::SEED_SPLITPEA || s == SeedType::SEED_GATLINGPEA || s == SeedType::SEED_SKYSHOOTER;   // Fire Pea, Seashooter... have a Peashooter underneath
    }

    void LobMoon(Plant* thePlant)
    {
        // at the zombie with the most zombies in the plus shape around it
        Board* aBoard = thePlant->mBoard;
        Zombie* aBest = nullptr;
        int aBestCount = 0;
        for (Zombie* a : aBoard->mZombies)
        {
            if (!Enemy(a) || a->mPosX > LawnRight() - 60)
                continue;
            int ac = aBoard->PixelToGridX(static_cast<int>(ZX(a)), static_cast<int>(ZY(a)));
            int aCount = 0;
            for (Zombie* b : aBoard->mZombies)
            {
                if (!Enemy(b))
                    continue;
                int bc = aBoard->PixelToGridX(static_cast<int>(ZX(b)), static_cast<int>(ZY(b)));
                if ((bc == ac && std::abs(b->mRow - a->mRow) <= 1) || (b->mRow == a->mRow && std::abs(bc - ac) <= 1))
                    aCount++;
            }
            if (aCount > aBestCount)
                aBest = a, aBestCount = aCount;
        }
        int aCol, aRow;
        if (aBest)
            aCol = std::clamp(aBoard->PixelToGridX(static_cast<int>(ZX(aBest)), static_cast<int>(ZY(aBest))), 0, LawnCols() - 1), aRow = aBest->mRow;
        else
            aCol = std::min(LawnCols() - 1, thePlant->mPlantCol + 4), aRow = thePlant->mRow;
        float aToX = static_cast<float>(aBoard->GridToPixelX(aCol, aRow) + 40), aToY = static_cast<float>(aBoard->GridToPixelY(aCol, aRow) + 50);
        gMoons.push_back({ thePlant->mX + 40.0f, thePlant->mY + 10.0f, aToX, aToY, aCol, aRow, 0 });
        thePlant->mApp->PlaySample(SOUND_PLANTGROW);
    }

    void UpdateMoons(Board* theBoard)
    {
        for (auto it = gMoons.begin(); it != gMoons.end();)
        {
            if (++it->mTimer < MOON_FLY)
            {
                ++it;
                continue;
            }
            int aRows = LawnLanes(theBoard->StageHas6Rows());
            static const int kPlus[5][2] = { { 0, 0 }, { -1, 0 }, { 1, 0 }, { 0, -1 }, { 0, 1 } };
            for (Zombie* z : theBoard->mZombies)
            {
                if (!Enemy(z))
                    continue;
                int zc = theBoard->PixelToGridX(static_cast<int>(ZX(z)), static_cast<int>(ZY(z)));
                if ((zc == it->mCol && std::abs(z->mRow - it->mRow) <= 1) || (z->mRow == it->mRow && std::abs(zc - it->mCol) <= 1))
                    z->TakeDamage(MOON_DAMAGE, 0U);
            }
            // a plus shape of craters, on the tiles with nothing on them (plants are left alone, a guess)
            for (const auto& d : kPlus)
            {
                int c = it->mCol + d[0], r = it->mRow + d[1];
                if (c < 0 || c >= LawnCols() || r < 0 || r >= aRows || theBoard->mPlantRow[r] == PlantRowType::PLANTROW_DIRT)
                    continue;
                if (theBoard->GetTopPlantAt(c, r, PlantPriority::TOPPLANT_ANY) || theBoard->GetGraveStoneAt(c, r) || theBoard->GetCraterAt(c, r) ||
                    theBoard->mGridSquareType[c][r] == GridSquareType::GRIDSQUARE_POOL)
                    continue;
                theBoard->AddACrater(c, r);
            }
            theBoard->mApp->PlaySample(SOUND_DOOMSHROOM);
            theBoard->ShakeBoard(3, -4);
            theBoard->mApp->AddPvzpParticle(static_cast<int>(it->mToX), static_cast<int>(it->mToY), static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_POWIE);
            it = gMoons.erase(it);
        }
    }

    void UpdateStorms(Board* theBoard)
    {
        for (auto it = gStorms.begin(); it != gStorms.end();)
        {
            Plant* aPlant = theBoard->mPlants.DataArrayTryToGet(it->mPlant);
            if (aPlant == nullptr || aPlant->mDead || --it->mLeft <= 0)
            {
                it = gStorms.erase(it);
                continue;
            }
            if (it->mLeft % 4 == 0)
                ShootPea(aPlant);
            ++it;
        }
    }

    void UpdateRivals(Board* theBoard)
    {
        // Bubba: "solar pea and lunar shroom hate eachother, if solar pea and lunar shroom are on the same board they will both
        // slow eachother down and argue stopping them from shooting"
        bool aLunarAwake = false;   // v4.07: a sleeping Lunar-shroom doesn't argue
        for (Plant* aP : theBoard->mPlants)
            if (!aP->mDead && aP->mSeedType == SeedType::SEED_LUNAR_SHROOM && !aP->mIsAsleep)
                aLunarAwake = true;
        gRivals = aLunarAwake && GodOnLawn(theBoard, SeedType::SEED_SOLAR_PEA);
        if (!gRivals)
        {
            gArgueTimer = 0;
            gArgueLeft = 0;
            return;
        }
        if (gArgueLeft > 0)
        {
            gArgueLeft--;
            return;
        }
        if (++gArgueTimer >= ARGUE_EVERY)
        {
            gArgueTimer = 0;
            gArgueLeft = ARGUE_TICKS;
            theBoard->mApp->PlaySample(SOUND_NEWSPAPER_RARRGH);
        }
    }

    void DrawGlowCircle(Graphics* g, float theX, float theY, float theR, const Color& theColor)
    {
        for (int dy = -static_cast<int>(theR); dy <= static_cast<int>(theR); dy++)
        {
            float aHalf = sqrtf(theR * theR - static_cast<float>(dy * dy));
            g->SetColor(theColor);
            g->FillRect(static_cast<int>(theX - aHalf), static_cast<int>(theY) + dy, static_cast<int>(aHalf * 2.0f) + 1, 1);
        }
    }
}

void Gods_SetMode(bool theOn)
{
    gGods = theOn;
}

bool Gods_Active()
{
    return gGods && ZombieLab_Endless();
}

bool Gods_IsGod(SeedType theSeedType)
{
    for (const God& aGod : kGods)
        if (aGod.mSeed == theSeedType)
            return true;
    return false;
}

bool Gods_IsGodPlant(const Plant* thePlant)
{
    for (const God& aGod : kGods)
        if (IsPlant(thePlant, aGod.mSeed))
            return true;
    return false;
}

void Gods_Reset()
{
    gBoard = nullptr;
    gBeams.clear();
    gDrawBeams.clear();
    gSunBalls.clear();
    gCharges.clear();
    gFireJobs.clear();
    gMoons.clear();
    gStorms.clear();
    gLunarBig.clear();
    gRivals = false;
    gArgueTimer = gArgueLeft = 0;
    for (auto& aCol : gFire)
        for (int& aTile : aCol)
            aTile = 0;
}

void Gods_HugeWave(Board* theBoard, int theTotalHugeWaves)
{
    if (!ZombieLab_Endless())
        return;
    if (theTotalHugeWaves <= 0 || theTotalHugeWaves % HUGE_WAVES_PER_GOD != 0)
        return;
    // a random one you don't have yet (The Gods: a god; Zombie Lab Endless: a Lab plant), yours forever
    std::vector<const God*> aLeft;
    for (int i = 0; i < ListSize(); i++)
        if (!Owns(List()[i]))
            aLeft.push_back(&List()[i]);
    PlayerInfo* aPlayer = Player();
    if (aLeft.empty() || aPlayer == nullptr)
    {
        if (gGods)
            theBoard->DisplayAdvice("You have every god already!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        return;
    }
    const God* aNew = aLeft[Sexy::Rand(static_cast<int>(aLeft.size()))];
    Give(aPlayer, *aNew);   // written with the profile
    theBoard->DisplayAdvice(aNew->mJoins, MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    theBoard->mApp->PlaySample(SOUND_PLANTGROW);
    GivePacket(theBoard, aNew->mSeed);
}

bool Gods_Owns(SeedType theSeed)
{
    const God* aGod = Find(theSeed);
    if (aGod && Gods_IsGod(theSeed) && Purgatory_HolyPower())
        return true;   // v4.18: Zombie Purgatory's Holy Power lends every god for the run
    return aGod && Owns(*aGod);
}

bool Gods_OwnsAnyGod()
{
    for (const God& g : kGods)
        if (Owns(g))
            return true;
    return false;
}

bool Gods_OwnsAll(bool theGods)
{
    if (theGods)
        return std::all_of(std::begin(kGods), std::end(kGods), Owns);
    return std::all_of(std::begin(kLabPlants), std::end(kLabPlants), Owns);
}

void Gods_FullUnlock(PlayerInfo* thePlayer)
{
    for (const God& g : kGods)
        Give(thePlayer, g);
    for (const God& g : kLabPlants)
        Give(thePlayer, g);
}

void Gods_KeepBloomORang(PlayerInfo* thePlayer)
{
    for (const God& g : kLabPlants)
        if (g.mSeed == SeedType::SEED_BLOOM_O_RANG)
            Give(thePlayer, g);
}

void Gods_KeepAcidShroom(PlayerInfo* thePlayer)
{
    for (const God& g : kLabPlants)
        if (g.mSeed == SeedType::SEED_ACID_SHROOM)
            Give(thePlayer, g);
}

int Gods_NumGods() { return NUM_GODS; }
SeedType Gods_GodAt(int theIndex) { return theIndex >= 0 && theIndex < NUM_GODS ? kGods[theIndex].mSeed : SeedType::SEED_NONE; }

int Gods_HarderWaves(Board* theBoard, int theAllWaves)
{
    (void)theBoard;
    // Bubba: "make it get harder faster but only after first 3 huge waves": after the first round (30 waves) the waves
    // count 1.75x toward how hard the zombies are (a guess). Bubba: "if you have a god it gets harder and faster from the
    // start, not after the first 3 huge waves"
    constexpr int FIRST = 30;
    if (!Gods_Active())
        return theAllWaves;
    if (Gods_OwnsAnyGod())
        return theAllWaves * 7 / 4;
    if (theAllWaves <= FIRST)
        return theAllWaves;
    return FIRST + (theAllWaves - FIRST) * 7 / 4;
}

void Gods_UpdateBoard(Board* theBoard)
{
    if (gBoard != theBoard)
    {
        Gods_Reset();
        gBoard = theBoard;
    }
    // v4.08 (Bubba: "i cant see his beam"): the plants make their beams in UpdateGameObjects, which runs before
    // this, so clearing here threw every beam away before it was drawn. Keep this tick's beams for drawing.
    gDrawBeams.swap(gBeams);
    gBeams.clear();   // remade by each Solar Pea's update next tick
    if (theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    UpdateSunBalls(theBoard);
    UpdateCharges(theBoard);
    DoFireJobs(theBoard);
    UpdateMoons(theBoard);     // v4.06
    UpdateStorms(theBoard);
    UpdateRivals(theBoard);
}

bool Gods_UpdatePlant(Plant* thePlant)
{
    bool aOnBoard = thePlant->mBoard && thePlant->IsOnBoard();
    bool aOwn = IsPlant(thePlant, SeedType::SEED_PEA_VINE) || IsPlant(thePlant, SeedType::SEED_HOLY_VINE) || IsPlant(thePlant, SeedType::SEED_LUNAR_SHROOM);
    if (!aOnBoard)
        return aOwn || Primal_Is(thePlant, SeedType::SEED_SOLAR_PEA);   // the Almanac or a packet: nothing
    Board* aBoard = thePlant->mBoard;
    if (Primal_Is(thePlant, SeedType::SEED_FIRE_PEA) || (IsPeaShooter(thePlant) && !Gods_IsGodPlant(thePlant)))
    {
        // next to a Solar Pea the Fire Pea shoots 1.5x as often (her clock runs an extra tick every other tick); v4.06: so does
        // any peashooter with a Pea Vine in the 3x3 around it (Bubba: "boosts peashooters (not gods though)")
        bool aFaster = (Primal_Is(thePlant, SeedType::SEED_FIRE_PEA) && gArgueLeft <= 0 && NextTo(thePlant, SeedType::SEED_SOLAR_PEA));   // v4.09: not while he argues
        if (!aFaster)
        {
            for (Plant* aP : aBoard->mPlants)
                if (!aP->mDead && aP->mSeedType == SeedType::SEED_PEA_VINE && std::abs(aP->mPlantCol - thePlant->mPlantCol) <= 1 && std::abs(aP->mRow - thePlant->mRow) <= 1)
                {
                    aFaster = true;
                    break;
                }
        }
        if (aFaster && aBoard->mMainCounter % VINE_BOOST_EVERY == 0 && thePlant->mLaunchCounter > 1)
            thePlant->mLaunchCounter--;
        return false;   // then shoots as usual
    }
    if (IsPlant(thePlant, SeedType::SEED_PEA_VINE) || IsPlant(thePlant, SeedType::SEED_HOLY_VINE))
    {
        // v4.14 (Bubba: "make pea vine able to be on his own"): a vine stays when its plant is gone (or was planted alone)
        if (thePlant->mSeedType == SeedType::SEED_PEA_VINE)
        {
            // "shoots like a peashooter"
            if (--thePlant->mLaunchCounter <= 0)
            {
                thePlant->mLaunchCounter = thePlant->mLaunchRate - Sexy::Rand(15);
                if (ZombieAhead(thePlant))
                    ShootPea(thePlant);
            }
            return true;
        }
        // Holy Vine: "damages zombies in a 3x3"
        if (aBoard->mMainCounter % HOLY_EVERY == 0)
            for (Zombie* z : aBoard->mZombies)
                if (Enemy(z) && std::abs(z->mRow - thePlant->mRow) <= 1 && std::fabs(ZX(z) - (thePlant->mX + 40.0f)) <= 120.0f)
                    z->TakeDamage(HOLY_DAMAGE, 0U);
        return true;
    }
    if (IsPlant(thePlant, SeedType::SEED_LUNAR_SHROOM))
    {
        if (thePlant->mIsAsleep)
            return true;   // v4.07 (Bubba): asleep in the day until a Coffee Bean or Holy Vine wakes her
        if (gArgueLeft > 0)
            return true;   // arguing with the Solar Pea
        // her clocks run at half speed with a Solar Pea on the lawn, 1.5x next to a Holy Vine
        int aSpeed = 2;   // ticks of clock per tick, in halves
        if (gRivals)
            aSpeed = 1;
        else if (Near(thePlant, SeedType::SEED_HOLY_VINE))
            aSpeed = 3;
        int aId = IdOf(thePlant);
        auto aBig = gLunarBig.find(aId);
        if (aBig == gLunarBig.end())
            aBig = gLunarBig.emplace(aId, LUNAR_BIG_EVERY * 2).first;
        int aStep = (aSpeed == 1 ? (aBoard->mMainCounter % 2 == 0 ? 1 : 0) : aSpeed == 3 ? (aBoard->mMainCounter % 2 == 0 ? 2 : 1) : 1);
        thePlant->mLaunchCounter -= aStep;
        aBig->second -= aStep * 2;
        bool aAhead = ZombieAhead(thePlant);
        if (thePlant->mLaunchCounter <= 0)
        {
            thePlant->mLaunchCounter = LUNAR_SPORE_EVERY;
            if (aAhead)
                ShootSpore(thePlant, 0);   // attack 1: "shoots ton of spores"
        }
        if (aBig->second <= 0)
        {
            aBig->second = LUNAR_BIG_EVERY * 2;
            if (aAhead)
                ShootSpore(thePlant, 1 + Sexy::Rand(2));   // attack 2: a Puff-shroom or Sea-shroom spore
        }
        return true;
    }
    if (!Primal_Is(thePlant, SeedType::SEED_SOLAR_PEA))
        return false;
    if (Charging(IdOf(thePlant)))
        return true;   // sitting still, pulling in the sun
    if (gArgueLeft > 0)
        return true;   // v4.06: arguing with the Lunar-shroom, no beam
    // Bubba: "when he spawns he forever shoots a beam down his lane even if theres no zombies"
    bool aPaired = NextTo(thePlant, SeedType::SEED_FIRE_PEA);
    int aInterval = (aPaired ? PAIR_BEAM_PULSE : BEAM_PULSE) * (gRivals ? 2 : 1);   // v4.06: half as much with a Lunar-shroom around
    BeamHit(thePlant, thePlant->mBoard->mMainCounter % aInterval == 0, aPaired, Near(thePlant, SeedType::SEED_HOLY_VINE));
    if (--thePlant->mLaunchCounter <= 0)
        LobSunBall(thePlant);
    return true;
}

void Gods_LumosBeam(Plant* thePlant)
{
    // v4.21 (Bubba): the Lumos Pea, "with the beam down the lane": a thin beam from its front mouth, no jumps
    constexpr int LUMOS_PER_SECOND = 300;   // a guess (the Solar Pea's is 1400)
    Board* aBoard = thePlant->mBoard;
    if (aBoard == nullptr || !thePlant->IsOnBoard())
        return;
    Beam aBeam;
    aBeam.mPlant = IdOf(thePlant);
    aBeam.mFromX = thePlant->mX + 82.0f;   // the front mouth of the picture (a guess)
    aBeam.mY = thePlant->mY + 35.0f;
    bool aDamage = aBoard->mMainCounter % BEAM_PULSE == 0;
    for (Zombie* z : aBoard->mZombies)
        if (Enemy(z) && z->mRow == thePlant->mRow && ZX(z) > thePlant->mX + 20.0f)
        {
            aBeam.mHits++;
            if (aDamage)
                z->TakeDamage(LUMOS_PER_SECOND * BEAM_PULSE / 100, 0U);
        }
    gBeams.push_back(std::move(aBeam));
}

bool Gods_PlantFood(Plant* thePlant)
{
    if (thePlant->mBoard == nullptr)
        return false;
    if (thePlant->mSeedType == SeedType::SEED_PEA_VINE)
    {
        gStorms.push_back({ IdOf(thePlant), PEA_STORM_TICKS });   // v4.06: a pea storm
        return true;
    }
    if (thePlant->mSeedType == SeedType::SEED_HOLY_VINE)
    {
        // v4.06: 1500 to every zombie in the 3x3, and every god is healed
        for (Zombie* z : thePlant->mBoard->mZombies)
            if (Enemy(z) && std::abs(z->mRow - thePlant->mRow) <= 1 && std::fabs(ZX(z) - (thePlant->mX + 40.0f)) <= 120.0f)
                z->TakeDamage(HOLY_PF_DAMAGE, 0U);
        for (Plant* aP : thePlant->mBoard->mPlants)
            if (!aP->mDead && Gods_IsGodPlant(aP))
                aP->mPlantHealth = aP->mPlantMaxHealth;
        thePlant->mApp->PlaySample(SOUND_PLANTGROW);
        thePlant->mApp->AddPvzpParticle(thePlant->mX + 40, thePlant->mY + 40, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_POWIE);
        return true;
    }
    if (thePlant->mSeedType == SeedType::SEED_LUNAR_SHROOM)
    {
        LobMoon(thePlant);   // v4.06 (Bubba): "plant food shoots a mini moon that makes a plus shape crater and 2500 dmg"
        return true;
    }
    if (!Primal_Is(thePlant, SeedType::SEED_SOLAR_PEA))
        return false;
    PlantID aId = IdOf(thePlant);
    if (!Charging(aId))
        gCharges.push_back({ aId, 0 });
    thePlant->mApp->PlaySample(SOUND_PLANTGROW);
    return true;
}

void Gods_Planted(Plant* thePlant)
{
    if (thePlant == nullptr || thePlant->mBoard == nullptr)
        return;
    if (Primal_Is(thePlant, SeedType::SEED_SOLAR_PEA))
        thePlant->mLaunchCounter = SUN_BALL_MIN + Sexy::Rand(SUN_BALL_MORE);
    if (thePlant->mSeedType == SeedType::SEED_HOLY_VINE)
    {
        // v4.07 (Bubba): a Holy Vine on a sleeping Lunar-shroom wakes her, like a Coffee Bean
        Plant* aUnder = thePlant->mBoard->GetTopPlantAt(thePlant->mPlantCol, thePlant->mRow, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
        if (aUnder && aUnder->mIsAsleep && aUnder->mSeedType == SeedType::SEED_LUNAR_SHROOM)
            aUnder->SetSleeping(false);
    }
    int aCol = thePlant->mPlantCol, aRow = thePlant->mRow;
    if (aCol < 0 || aCol >= LawnCols() || aRow < 0 || aRow >= LawnRows() || gFire[aCol][aRow] == 0)
        return;
    // Bubba: the patch "go away if a plant is put on it then: Deletets it if its normal, defrosts it if its ice and
    // boosts it if its fire" (done next tick, so the planting finishes first)
    int aPatch = gFire[aCol][aRow];
    for (auto& aC : gFire)
        for (int& aTile : aC)
            if (aTile == aPatch)
                aTile = 0;
    if (Gods_IsGodPlant(thePlant))
        return;   // a god just puts it out
    SeedType aSeed = PlantedAs(thePlant);
    FireAction aAction = FirePlant(aSeed) ? FIRE_BOOST : IcePlant(aSeed) ? FIRE_DEFROST : FIRE_DELETE;
    gFireJobs.push_back({ IdOf(thePlant), aAction });
}

bool Gods_RefusePlanting(Board* theBoard, SeedType theSeedType)
{
    if (!Gods_IsGod(theSeedType) || !GodOnLawn(theBoard, theSeedType))
        return false;
    theBoard->DisplayAdvice("Only 1 of each god at a time!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    theBoard->mApp->PlaySample(SOUND_BUZZER);
    return true;
}

// v4.10 (Bubba's own Fire Pea, Sprite11): THEM FIGHTING while the Solar Pea next to her argues with the Lunar-shroom,
// BUFFED while he boosts her, else NORMAL; WATERED in the Zen Garden once watered (Bubba).
const char* Gods_FirePeaArt(Plant* thePlant)
{
    // in the Zen Garden: WATERED (fire out, green) while she's been watered, NORMAL while she's thirsty
    if (thePlant->mPottedPlantIndex != -1 && thePlant->mApp->mZenGarden != nullptr)
    {
        PottedPlant* aPot = thePlant->mApp->mZenGarden->PottedPlantFromIndex(thePlant->mPottedPlantIndex);
        if (aPot != nullptr && thePlant->mApp->mZenGarden->GetPlantsNeed(aPot) != PottedPlantNeed::PLANTNEED_WATER)
            return "fire_pea_b_watered";
        return "fire_pea_b";
    }
    if (thePlant->mWet > 0)
        return "fire_pea_b_watered";   // v4.26 (Bubba: "Use fire peas watered sprite"): wet from the tide
    bool aOn = thePlant->mBoard != nullptr && thePlant->IsOnBoard();
    if (!aOn || !NextTo(thePlant, SeedType::SEED_SOLAR_PEA))
        return "fire_pea_b";
    return gArgueLeft > 0 ? "fire_pea_b_fight" : "fire_pea_b_buffed";
}

bool Gods_DrawPlant(Plant* thePlant, Graphics* g, float theX, float theY)
{
    if (thePlant->mSeedType == SeedType::SEED_LUNAR_SHROOM)
    {
        // v4.07: Bubba's pictures (his Scratch sprite): FIGHT-MOON while arguing, SLEEP when asleep
        bool aArguing = gArgueLeft > 0 && thePlant->mBoard != nullptr && thePlant->IsOnBoard() && !thePlant->mIsAsleep;
        return MegaGatling_DrawPlantPicture(thePlant, g, theX, theY,
            aArguing ? "lunar_shroom_b_fight" : thePlant->mIsAsleep ? "lunar_shroom_b_sleep" : "lunar_shroom_b");
    }
    if (thePlant->mSeedType == SeedType::SEED_PEA_VINE || thePlant->mSeedType == SeedType::SEED_HOLY_VINE)
    {
        // v4.06: the vine around the plant it's on (placeholder pictures)
        // v4.15: Bubba's pictures (his Scratch sprite): PEA / HOLY alone on a square, PEAON / HOLYON on a plant
        bool aHoly = thePlant->mSeedType == SeedType::SEED_HOLY_VINE;
        bool aOnPlant = false;
        if (thePlant->mBoard != nullptr && thePlant->IsOnBoard())
            for (Plant* aP : thePlant->mBoard->mPlants)
                if (aP != thePlant && !aP->mDead && aP->mPlantCol == thePlant->mPlantCol && aP->mRow == thePlant->mRow && !Plant::IsFlying(aP->mSeedType))
                {
                    aOnPlant = true;
                    break;
                }
        Image* aVine = ModArt_Get(aHoly ? (aOnPlant ? "holy_vine_b_on" : "holy_vine_b") : (aOnPlant ? "pea_vine_b_on" : "pea_vine_b"));
        if (aVine == nullptr)
            aVine = ModArt_Get(aHoly ? "holy_vine" : "pea_vine");
        if (aVine == nullptr)
            return false;
        Graphics aG(*g);
        // bottom of the picture at the plant's feet (alone) or a little up its stem (on a plant); spots are guesses
        int x = static_cast<int>(theX + 40.0f - aVine->GetWidth() / 2.0f), y = static_cast<int>(theY + (aOnPlant ? 76.0f : 82.0f) - aVine->GetHeight());
        aG.DrawImage(aVine, x, y);
        if (thePlant->mHighlighted || (thePlant->mSeedType == SeedType::SEED_HOLY_VINE && thePlant->mBoard))
        {
            int aCounter = thePlant->mBoard ? thePlant->mBoard->mMainCounter : 0;
            int aAlpha = thePlant->mHighlighted ? 120 : 40 + static_cast<int>(40.0f * sinf(aCounter * 0.08f));
            aG.SetColorizeImages(true);
            aG.SetColor(Color(255, 255, 255, std::max(0, aAlpha)));
            aG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
            aG.DrawImage(aVine, x, y);
        }
        return true;
    }
    if (!Primal_Is(thePlant, SeedType::SEED_SOLAR_PEA))
        return false;
    // he flies: a slow bob over his tile, no shadow
    int aCounter = (thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 31;
    float aBob = -10.0f + sinf(aCounter * 0.05f) * 4.0f;
    // v4.04 (Bubba: "so big i could only see a bit of his stem"): if the picture he gets is a big one (an old or
    // replaced copy in the art folder), squeeze it to 82 tall instead of drawing it full size
    // v4.05 (Bubba: "a bit bigger"): 82 tall, a touch taller than a Peashooter, as solar_pea_82
    // v4.07: Bubba's pictures (his Scratch sprite): FIGHT-SUN while arguing with the Lunar-shroom, BUFFED BY FIRE PEA next to one
    bool aOn = thePlant->mBoard != nullptr && thePlant->IsOnBoard();
    const char* aName = aOn && gArgueLeft > 0 ? "solar_pea_b_fight" : aOn && NextTo(thePlant, SeedType::SEED_FIRE_PEA) ? "solar_pea_b_buffed" : "solar_pea_b";
    Image* aArt = ModArt_Get(aName);
    if (aArt != nullptr && aArt->GetHeight() > 90)
    {
        float aScale = 82.0f / aArt->GetHeight();
        int aW = std::max(1, static_cast<int>(aArt->GetWidth() * aScale)), aH = 82;
        Graphics aG(*g);
        if (thePlant->mHighlighted || thePlant->mEatenFlashCountdown > 0)
        {
            aG.SetColorizeImages(true);
            aG.SetColor(Color(255, 255, 255, 255));
        }
        aG.DrawImage(aArt, static_cast<int>(theX + 44.0f - aW / 2.0f), static_cast<int>(theY + aBob + 84.0f - aH), aW, aH);
        return true;
    }
    return MegaGatling_DrawPlantPicture(thePlant, g, theX, theY + aBob, aName);   // v4.07: Bubba's new picture (v4.05 solar_pea_82, v4.04 solar_pea_small); renamed again (v4.04 solar_pea_small) so an old copy in the art folder is skipped
}

void Gods_DrawGround(Board* theBoard, Graphics* g)
{
    // fire patches: drawn flames, no art
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    for (int c = 0; c < LawnCols(); c++)
    {
        for (int r = 0; r < LawnRows(); r++)
        {
            if (gFire[c][r] == 0)
                continue;
            int x = theBoard->GridToPixelX(c, r), y = theBoard->GridToPixelY(c, r);
            aG.SetColor(Color(120, 30, 10, 150));
            aG.FillRect(x + 4, y + 60, 72, 26);
            for (int f = 0; f < 5; f++)
            {
                float aFlick = sinf((theBoard->mMainCounter + f * 37 + c * 13 + r * 7) * 0.25f);
                int h = 18 + static_cast<int>(10.0f * aFlick);
                int fx = x + 8 + f * 14;
                aG.SetColor(Color(255, 110, 20, 210));
                aG.FillRect(fx, y + 82 - h, 10, h);
                aG.SetColor(Color(255, 220, 80, 230));
                aG.FillRect(fx + 3, y + 82 - h / 2, 4, h / 2);
            }
        }
    }
}

void Gods_Draw(Board* theBoard, Graphics* g)
{
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    float aPulse = 0.5f + 0.5f * sinf(theBoard->mMainCounter * 0.3f);
    for (const Beam& b : gDrawBeams)
    {
        // the beam down his lane, to the edge of the lawn, glowing more the more it spreads
        int aThick = std::min(14, 6 + 2 * static_cast<int>(b.mJumps.size()));
        int x = static_cast<int>(b.mFromX), y = static_cast<int>(b.mY);
        Image* aBeamArt = ModArt_Get("solar_beam");
        if (aBeamArt != nullptr)
        {
            // v4.05 (Bubba: "give him a yellow beam image"): the beam picture tiled down his lane, scrolling
            // forward, with an additive pulse on top; the jumps are the same picture stretched and turned
            float aH = aThick * 3.0f;
            float aW = static_cast<float>(aBeamArt->GetWidth());
            float aSY = aH / aBeamArt->GetHeight();
            float aScroll = std::fmod(theBoard->mMainCounter * 6.0f, aW);
            Rect aFull(0, 0, aBeamArt->GetWidth(), aBeamArt->GetHeight());
            float aEnd = static_cast<float>(LawnRight() + 40);
            for (float tx = x - (aW - aScroll); tx < aEnd; tx += aW)
            {
                // the first piece starts at his mouth: cut off the part behind it
                float aFrom = std::max(tx, static_cast<float>(x));
                int aSrcX = static_cast<int>(aFrom - tx);
                int aSrcW = static_cast<int>(std::min(aW, aEnd - tx)) - aSrcX;
                if (aSrcW <= 0)
                    continue;
                Rect aSrc(aSrcX, 0, aSrcW, aBeamArt->GetHeight());
                Sexy::SexyTransform2D aM;
                PvzpScaleRotateTransformMatrix(aM, aG.mTransX + aFrom + aSrcW / 2.0f, aG.mTransY + y, 0.0f, 1.0f, aSY);
                PvzpBltMatrix(&aG, aBeamArt, aM, aG.mClipRect, Color(255, 255, 255, 255), Graphics::DRAWMODE_NORMAL, aSrc);
                PvzpBltMatrix(&aG, aBeamArt, aM, aG.mClipRect, Color(255, 255, 255, 60 + static_cast<int>(90 * aPulse)), Graphics::DRAWMODE_ADDITIVE, aSrc);
            }
            for (const Segment& s : b.mJumps)
            {
                float dx = s.mX2 - s.mX1, dy = s.mY2 - s.mY1;
                float aLen = sqrtf(dx * dx + dy * dy);
                if (aLen < 1.0f)
                    continue;
                Sexy::SexyTransform2D aM;
                PvzpScaleRotateTransformMatrix(aM, aG.mTransX + (s.mX1 + s.mX2) / 2.0f, aG.mTransY + (s.mY1 + s.mY2) / 2.0f,
                    atan2f(-dy, dx), aLen / aW, aSY * 0.7f);
                PvzpBltMatrix(&aG, aBeamArt, aM, aG.mClipRect, Color(255, 255, 255, 255), Graphics::DRAWMODE_NORMAL, aFull);
                PvzpBltMatrix(&aG, aBeamArt, aM, aG.mClipRect, Color(255, 255, 255, 60 + static_cast<int>(90 * aPulse)), Graphics::DRAWMODE_ADDITIVE, aFull);
            }
            continue;
        }
        aG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
        aG.SetColor(Color(255, 170, 40, 90 + static_cast<int>(60 * aPulse)));
        aG.FillRect(x, y - aThick, LawnRight() + 40 - x, aThick * 2);
        aG.SetColor(Color(255, 240, 150, 220));
        aG.FillRect(x, y - aThick / 3, LawnRight() + 40 - x, std::max(2, aThick * 2 / 3));
        // jumps to the lanes above and below
        for (const Segment& s : b.mJumps)
        {
            for (int o = -2; o <= 2; o++)
            {
                aG.SetColor(o == 0 ? Color(255, 255, 200, 255) : Color(255, 190, 60, 150));
                aG.DrawLine(static_cast<int>(s.mX1) + o, static_cast<int>(s.mY1), static_cast<int>(s.mX2) + o, static_cast<int>(s.mY2));
            }
        }
        aG.SetDrawMode(Graphics::DRAWMODE_NORMAL);
    }
    for (const SunBall& s : gSunBalls)
    {
        float t = static_cast<float>(s.mTimer) / SUN_BALL_FLY;
        float x = s.mFromX + (s.mToX - s.mFromX) * t;
        float y = s.mFromY + (s.mToY - s.mFromY) * t - sinf(t * 3.14159f) * 120.0f;
        DrawGlowCircle(&aG, x, y, 16.0f, Color(255, 160, 30, 120));
        DrawGlowCircle(&aG, x, y, 10.0f, Color(255, 230, 90, 255));
        DrawGlowCircle(&aG, x - 3, y - 3, 4.0f, Color(255, 255, 230, 255));
    }
    for (const Charge& c : gCharges)
    {
        Plant* aPlant = theBoard->mPlants.DataArrayTryToGet(c.mPlant);
        if (aPlant == nullptr || aPlant->mDead)
            continue;
        // pulling in the sun: orbs flying in, and a glow that grows
        float aDone = static_cast<float>(c.mTimer) / CHARGE_TICKS;
        float cx = aPlant->mX + 44.0f, cy = aPlant->mY + 30.0f;
        aG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
        DrawGlowCircle(&aG, cx, cy, 20.0f + 50.0f * aDone, Color(255, 200, 60, 40 + static_cast<int>(100 * aDone)));
        aG.SetDrawMode(Graphics::DRAWMODE_NORMAL);
        for (int i = 0; i < 8; i++)
        {
            float aAng = i * 0.785f + c.mTimer * 0.05f;
            float aDist = 160.0f * (1.0f - std::fmod(aDone * 2.0f + i * 0.125f, 1.0f));
            DrawGlowCircle(&aG, cx + cosf(aAng) * aDist, cy + sinf(aAng) * aDist, 6.0f, Color(255, 230, 90, 230));
        }
    }
    // v4.06: mini moons in the air
    for (const Moon& m : gMoons)
    {
        float t = static_cast<float>(m.mTimer) / MOON_FLY;
        float x = m.mFromX + (m.mToX - m.mFromX) * t;
        float y = m.mFromY + (m.mToY - m.mFromY) * t - sinf(t * 3.14159f) * 160.0f;
        aG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
        DrawGlowCircle(&aG, x, y, 28.0f, Color(120, 140, 255, 70));
        aG.SetDrawMode(Graphics::DRAWMODE_NORMAL);
        if (Image* aMoon = ModArt_Get("mini_moon"))
            aG.DrawImageRotated(aMoon, static_cast<int>(x) - aMoon->GetWidth() / 2, static_cast<int>(y) - aMoon->GetHeight() / 2, m.mTimer * 0.08);
        else
            DrawGlowCircle(&aG, x, y, 18.0f, Color(215, 215, 200, 255));
    }
    // v4.06: Solar Pea and Lunar-shroom arguing
    if (gArgueLeft > 0)
    {
        static const char* kSolar[] = { "The SUN is better!", "Day is the best!", "Hmph!" };
        static const char* kLunar[] = { "The MOON rules!", "Night is the best!", "Hmph!" };
        int aLine = (ARGUE_TICKS - gArgueLeft) / 100 % 3;
        for (Plant* aP : theBoard->mPlants)
        {
            if (aP->mDead)
                continue;
            bool aSolar = Primal_Is(aP, SeedType::SEED_SOLAR_PEA), aLunar = aP->mSeedType == SeedType::SEED_LUNAR_SHROOM && !aP->mIsAsleep;
            if (!aSolar && !aLunar)
                continue;
            const char* aText = aSolar ? kSolar[aLine] : kLunar[aLine];
            int bx = aP->mX + 40, by = aP->mY - 22 + ((theBoard->mMainCounter / 6) % 2);   // shaking a little
            int aW = 8 + Sexy::FONT_BRIANNETOD12->StringWidth(aText);
            aG.SetColor(Color(0, 0, 0, 160));
            aG.FillRect(bx - aW / 2 + 2, by - 12 + 2, aW, 20);
            aG.SetColor(aSolar ? Color(255, 245, 200) : Color(215, 220, 255));
            aG.FillRect(bx - aW / 2, by - 12, aW, 20);
            PvzpDrawString(&aG, aText, bx, by + 3, Sexy::FONT_BRIANNETOD12, aSolar ? Color(200, 60, 0) : Color(60, 40, 160), DS_ALIGN_CENTER);
        }
    }
}

int Gods_GloveRecharge(const Plant* thePlant, int theNormal)
{
    return thePlant && Gods_IsGodPlant(thePlant) ? theNormal * GOD_GLOVE_TIMES : theNormal;
}

// v4.25 (Bubba): the Rooted Pumpkin and wet fire plants
constexpr int GODS_WET_TICKS = 1000;   // 10 s to heat up again after the tide (a guess)

bool Gods_RootedPumpkinAt(Board* theBoard, int theCol, int theRow)
{
    if (theBoard == nullptr)
        return false;
    Plant* aPumpkin = theBoard->GetTopPlantAt(theCol, theRow, PlantPriority::TOPPLANT_ONLY_PUMPKIN);
    return aPumpkin && Primal_Is(aPumpkin, SeedType::SEED_ROOTED_PUMPKIN);
}

bool Gods_IsWet(const Plant* thePlant)
{
    return thePlant && thePlant->mWet > 0;
}

void Gods_WetUpdate(Plant* thePlant)
{
    bool aFire = thePlant->mSeedType == SeedType::SEED_TORCHWOOD || thePlant->mSeedType == SeedType::SEED_JALAPENO ||
        Primal_Is(thePlant, SeedType::SEED_FIRE_PEA);
    if (!aFire)
        return;
    if (SandboxTiles_IsTide(thePlant->mBoard, thePlant->mPlantCol, thePlant->mRow))
        thePlant->mWet = GODS_WET_TICKS;   // soaked while the tide is in (only one in a Rooted Pumpkin is still here)
    else if (thePlant->mWet > 0)
        thePlant->mWet--;
    if (thePlant->mWet > 0 && thePlant->mSeedType == SeedType::SEED_JALAPENO && thePlant->mDoSpecialCountdown > 0 && thePlant->mDoSpecialCountdown < 3)
        thePlant->mDoSpecialCountdown = 3;   // a wet Jalapeno can't go off until it's hot again
}

void Gods_FirePeaShot(Plant* thePlant, Projectile* theProjectile)
{
    // Fire Pea: "shoots... well fire peas" (lit like a Torchwood's); 2x damage next to a Solar Pea
    if (theProjectile->mProjectileType == ProjectileType::PROJECTILE_PEA)
        theProjectile->ConvertToFireball(thePlant->mPlantCol);
    // v4.09 (Bubba: "fire pea isnt buffed if they are fighting"): no boost while the Solar Pea argues
    if (thePlant->mBoard && gArgueLeft <= 0 && NextTo(thePlant, SeedType::SEED_SOLAR_PEA))
        theProjectile->mDamageMult = std::max(theProjectile->mDamageMult, 1) * PAIR_FIRE_DAMAGE;
}

const char* Gods_Status(Board* theBoard)
{
    static std::string aLine;
    bool aAll = true;
    for (int i = 0; i < ListSize(); i++)
        aAll = aAll && Owns(List()[i]);
    if (aAll)
    {
        aLine = gGods ? "THE GODS: you have every god" : "";
        return aLine.c_str();
    }
    int aPerFlag = std::max(1, theBoard->GetNumWavesPerFlag());
    int aTotal = (theBoard->mChallenge ? std::max(0, static_cast<int>(theBoard->mChallenge->mSurvivalStage)) * (theBoard->mNumWaves / aPerFlag) : 0) +
        theBoard->mCurrentWave / aPerFlag;
    int aLeft = HUGE_WAVES_PER_GOD - aTotal % HUGE_WAVES_PER_GOD;
    aLine = std::format("{} IN {} HUGE WAVE{}", gGods ? "A NEW GOD" : "A NEW PLANT", aLeft, aLeft == 1 ? "" : "S");
    return aLine.c_str();
}

bool Gods_DrawLunarSpore(Projectile* theProjectile, Graphics* g)
{
    // v4.06: Lunar-shroom's big shot, drawn as a Puff-shroom or Sea-shroom plant ("it doesnt plant them or anything")
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    if (aApp == nullptr || aApp->mReanimatorCache == nullptr)
        return false;
    // v4.11: the plant itself flies down the lane, bigger, with a little wobble; no spore glow
    Graphics aG(*g);
    constexpr float kScale = 0.8f;
    float aWobble = sinf(theProjectile->mProjectileAge * 0.25f) * 2.0f;
    aG.mScaleX = aG.mScaleY = kScale;
    aApp->mReanimatorCache->DrawCachedPlant(&aG, 14.0f - 40.0f * kScale, 14.0f - 48.0f * kScale + aWobble,
        theProjectile->mLunar == 2 ? SeedType::SEED_SEASHROOM : SeedType::SEED_PUFFSHROOM, DrawVariation::VARIATION_NORMAL);
    return true;
}
