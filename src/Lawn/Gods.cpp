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
#include "Challenge.h"
#include "Projectile.h"
#include <format>
#include <string>
#include "../LawnApp.h"
#include "System/PlayerInfo.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "graphics/Graphics.h"
#include "misc/SexyMatrix.h"
#include <algorithm>
#include <cmath>
#include <random>
#include <vector>

using namespace Sexy;

bool MegaGatling_DrawPlantPicture(Plant* thePlant, Graphics* g, float theX, float theY, const char* theArt);   // MegaGatling.cpp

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
    };
    // mChallengeRecords[76] holds the v3.67 badges in its low bits; these use the top ones
    constexpr int UNLOCK_SLOT = 76;
    // To add a god: a row here with a new bit (and see Gods.h)
    const God kGods[] = {
        { SeedType::SEED_SOLAR_PEA, "Solar Pea", "A god joins you: SOLAR PEA! Pick him on the GODS page in The Gods.", 1u << 29 },
    };
    constexpr int NUM_GODS = sizeof(kGods) / sizeof(kGods[0]);
    // v4.01 (Bubba): Zombie Lab Endless (not The Gods) unlocks a random plant every 3 huge waves. To add one: a row here.
    const God kLabPlants[] = {
        { SeedType::SEED_FIRE_PEA, "Fire Pea", "New plant: FIRE PEA! She shoots fire peas.", 1u << 30 },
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

    Board*               gBoard = nullptr;
    std::vector<Beam>    gBeams;
    std::vector<SunBall> gSunBalls;
    std::vector<Charge>  gCharges;
    std::vector<FireJob> gFireJobs;
    int                  gFire[MAX_GRID_SIZE_X][MAX_GRID_SIZE_Y] = {};   // fire patch number on each tile (0 none)
    int                  gNextPatch = 1;

    PlantID IdOf(Plant* thePlant) { return static_cast<PlantID>(thePlant->mBoard->mPlants.DataArrayGetID(thePlant)); }

    bool Enemy(Zombie* z)
    {
        return z && !z->mDead && !z->IsDeadOrDying() && !z->mMindControlled && z->EffectedByDamage(19U) && z->mPosX < BOARD_WIDTH - 10;
    }
    float ZX(Zombie* z) { return z->mPosX + 40.0f; }
    float ZY(Zombie* z) { return z->mPosY + 55.0f - z->mAltitude; }

    PlayerInfo* Player() { LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase); return aApp ? aApp->mPlayerInfo : nullptr; }
    bool Owns(const God& theGod)
    {
        PlayerInfo* aPlayer = Player();
        return aPlayer && (aPlayer->mChallengeRecords[UNLOCK_SLOT] & theGod.mBit) != 0;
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

    bool GodOnLawn(Board* theBoard, SeedType theSeed)
    {
        for (Plant* aP : theBoard->mPlants)
            if (!aP->mDead && Primal_Is(aP, theSeed))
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
            if (aP->mDead || !Primal_Is(aP, theSeed))
                continue;
            for (const auto& d : kD)
                if (aP->mPlantCol == thePlant->mPlantCol + d[0] && aP->mRow == thePlant->mRow + d[1])
                    return true;
        }
        return false;
    }

    void BeamHit(Plant* thePlant, bool theDamage, bool thePaired)
    {
        Board* aBoard = thePlant->mBoard;
        Beam aBeam;
        aBeam.mPlant = IdOf(thePlant);
        aBeam.mFromX = thePlant->mX + 71.0f;   // v4.05: his mouth at 82 tall (a guess)
        aBeam.mY = thePlant->mY + 17.0f;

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
            if (Enemy(z) && z->mPosX < BOARD_WIDTH - 60)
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
        if (theCol < 0 || theCol >= MAX_GRID_SIZE_X || theRow < 0 || gFire[theCol][theRow] != 0)
            return false;
        if (theBoard->mPlantRow[theRow] == PlantRowType::PLANTROW_DIRT || theBoard->mGridSquareType[theCol][theRow] == GridSquareType::GRIDSQUARE_DIRT)
            return false;
        if (theBoard->GetTopPlantAt(theCol, theRow, PlantPriority::TOPPLANT_ANY) || theBoard->GetGraveStoneAt(theCol, theRow) || theBoard->GetCraterAt(theCol, theRow))
            return false;
        return true;
    }

    void MakeFirePatches(Board* theBoard)
    {
        int aRows = theBoard->StageHas6Rows() ? 6 : 5;
        for (int n = 0; n < FIRE_PATCHES; n++)
        {
            for (int aTry = 0; aTry < 80; aTry++)
            {
                int aRow = Sexy::Rand(aRows);
                int aCol = Sexy::Rand(MAX_GRID_SIZE_X - FIRE_LENGTH + 1);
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
    bool IcePlant(SeedType s) { return s == SeedType::SEED_SNOWPEA || s == SeedType::SEED_WINTERMELON || s == SeedType::SEED_ICESHROOM || s == SeedType::SEED_ICEBERG_LETTUCE; }
    bool FirePlant(SeedType s) { return s == SeedType::SEED_FIRE_PEA || s == SeedType::SEED_TORCHWOOD || s == SeedType::SEED_JALAPENO || s == SeedType::SEED_GHOST_PEPPER; }
    SeedType Defrosted(SeedType s)
    {
        if (s == SeedType::SEED_SNOWPEA)    return SeedType::SEED_PEASHOOTER;
        if (s == SeedType::SEED_WINTERMELON) return SeedType::SEED_MELONPULT;
        return SeedType::SEED_NONE;   // an Ice-shroom or Iceberg Lettuce is all ice: it melts away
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
        if (Primal_Is(thePlant, aGod.mSeed))
            return true;
    return false;
}

void Gods_Reset()
{
    gBoard = nullptr;
    gBeams.clear();
    gSunBalls.clear();
    gCharges.clear();
    gFireJobs.clear();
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
    aPlayer->mChallengeRecords[UNLOCK_SLOT] |= aNew->mBit;   // written with the profile
    theBoard->DisplayAdvice(aNew->mJoins, MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    theBoard->mApp->PlaySample(SOUND_PLANTGROW);
    GivePacket(theBoard, aNew->mSeed);
}

bool Gods_Owns(SeedType theSeed)
{
    const God* aGod = Find(theSeed);
    return aGod && Owns(*aGod);
}

bool Gods_OwnsAnyGod()
{
    for (const God& g : kGods)
        if (Owns(g))
            return true;
    return false;
}

void Gods_FullUnlock(PlayerInfo* thePlayer)
{
    for (const God& g : kGods)
        thePlayer->mChallengeRecords[UNLOCK_SLOT] |= g.mBit;
    for (const God& g : kLabPlants)
        thePlayer->mChallengeRecords[UNLOCK_SLOT] |= g.mBit;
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
    gBeams.clear();   // remade by each Solar Pea's update this tick
    if (theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    UpdateSunBalls(theBoard);
    UpdateCharges(theBoard);
    DoFireJobs(theBoard);
}

bool Gods_UpdatePlant(Plant* thePlant)
{
    if (Primal_Is(thePlant, SeedType::SEED_FIRE_PEA))
    {
        // next to a Solar Pea he shoots 1.5x as often (his clock runs an extra tick every other tick)
        if (thePlant->mBoard && thePlant->IsOnBoard() && thePlant->mBoard->mMainCounter % 2 == 0 && thePlant->mLaunchCounter > 1 &&
            NextTo(thePlant, SeedType::SEED_SOLAR_PEA))
            thePlant->mLaunchCounter--;
        return false;   // then shoots like a Peashooter
    }
    if (!Primal_Is(thePlant, SeedType::SEED_SOLAR_PEA))
        return false;
    if (thePlant->mBoard == nullptr || !thePlant->IsOnBoard())
        return true;   // the Almanac or a packet: no beam
    if (Charging(IdOf(thePlant)))
        return true;   // sitting still, pulling in the sun
    // Bubba: "when he spawns he forever shoots a beam down his lane even if theres no zombies"
    bool aPaired = NextTo(thePlant, SeedType::SEED_FIRE_PEA);
    BeamHit(thePlant, thePlant->mBoard->mMainCounter % (aPaired ? PAIR_BEAM_PULSE : BEAM_PULSE) == 0, aPaired);
    if (--thePlant->mLaunchCounter <= 0)
        LobSunBall(thePlant);
    return true;
}

bool Gods_PlantFood(Plant* thePlant)
{
    if (!Primal_Is(thePlant, SeedType::SEED_SOLAR_PEA) || thePlant->mBoard == nullptr)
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
    int aCol = thePlant->mPlantCol, aRow = thePlant->mRow;
    if (aCol < 0 || aCol >= MAX_GRID_SIZE_X || aRow < 0 || aRow >= MAX_GRID_SIZE_Y || gFire[aCol][aRow] == 0)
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

bool Gods_DrawPlant(Plant* thePlant, Graphics* g, float theX, float theY)
{
    if (!Primal_Is(thePlant, SeedType::SEED_SOLAR_PEA))
        return false;
    // he flies: a slow bob over his tile, no shadow
    int aCounter = (thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 31;
    float aBob = -10.0f + sinf(aCounter * 0.05f) * 4.0f;
    // v4.04 (Bubba: "so big i could only see a bit of his stem"): if the picture he gets is a big one (an old or
    // replaced copy in the art folder), squeeze it to 82 tall instead of drawing it full size
    // v4.05 (Bubba: "a bit bigger"): 82 tall, a touch taller than a Peashooter, as solar_pea_82
    Image* aArt = ModArt_Get("solar_pea_82");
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
    return MegaGatling_DrawPlantPicture(thePlant, g, theX, theY + aBob, "solar_pea_82");   // v4.05: renamed again (v4.04 solar_pea_small) so an old copy in the art folder is skipped
}

void Gods_DrawGround(Board* theBoard, Graphics* g)
{
    // fire patches: drawn flames, no art
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    for (int c = 0; c < MAX_GRID_SIZE_X; c++)
    {
        for (int r = 0; r < MAX_GRID_SIZE_Y; r++)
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
    for (const Beam& b : gBeams)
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
            float aEnd = static_cast<float>(BOARD_WIDTH + 40);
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
        aG.FillRect(x, y - aThick, BOARD_WIDTH + 40 - x, aThick * 2);
        aG.SetColor(Color(255, 240, 150, 220));
        aG.FillRect(x, y - aThick / 3, BOARD_WIDTH + 40 - x, std::max(2, aThick * 2 / 3));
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
}

int Gods_GloveRecharge(const Plant* thePlant, int theNormal)
{
    return thePlant && Gods_IsGodPlant(thePlant) ? theNormal * GOD_GLOVE_TIMES : theNormal;
}

void Gods_FirePeaShot(Plant* thePlant, Projectile* theProjectile)
{
    // Fire Pea: "shoots... well fire peas" (lit like a Torchwood's); 2x damage next to a Solar Pea
    if (theProjectile->mProjectileType == ProjectileType::PROJECTILE_PEA)
        theProjectile->ConvertToFireball(thePlant->mPlantCol);
    if (thePlant->mBoard && NextTo(thePlant, SeedType::SEED_SOLAR_PEA))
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
