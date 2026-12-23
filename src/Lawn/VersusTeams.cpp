// PvZ 1.5 (v4.57, Bubba): Zombies vs Zombies and Plants vs Plants. See VersusTeams.h.
#include "VersusTeams.h"
#include "Versus.h"
#include "VersusNet.h"
#include "Board.h"
#include "Coin.h"
#include "Plant.h"
#include "Projectile.h"
#include "SeedPacket.h"
#include "Zombie.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include <algorithm>
#include <cstdlib>
#include <format>

using namespace Sexy;

#include "Cheats.h"
#include "Chrono.h"
#include "Football.h"

namespace
{
    // All numbers are first guesses.
    const int   TEAM_GOAL = 5;                 // zombies across to win
    const int   OVERTIME = 6000;
    const int   NUM_PRIZES = 5, PRIZES_TO_WIN = 3;
    const int   PRIZE_HEALTH = 1200, PRIZE_BLAST = 400;
    const float START_BRAINS = 150.0f, TEAM_BRAINS_A_TICK = 0.04f;   // 4 a second, more later
    const float BEHIND_BRAINS = 0.01f;         // and 1 a second more for each point behind
    const float START_SUN = 150.0f;
    const int   ZOMBIE_PICKS = 9, PLANT_PICKS = 8;
    const float LEFT_START = -40.0f, RIGHT_START = 810.0f, LEFT_GOAL = -60.0f, RIGHT_GOAL = 830.0f;   // 870 to walk for both
    const int   LEFT_PRIZE_COL = 0, RIGHT_PRIZE_COL = 8, MIDDLE_COL = 4;
    const int   BAR_Y = 560;
    const int   SHOVEL = -2;                   // the card after the plants
    const int   ENTRY_ZOMBIE = static_cast<int>(ZombieType::ZOMBIE_NORMAL);

    struct TeamCard { int mItem; std::string mName; int mCost, mRecharge, mFrom; };   // mFrom: the tick it opens
    struct Side
    {
        std::vector<TeamCard> mCards;
        std::vector<int> mReadyAt;
        float   mPurse = 0.0f;          // brains or sun
        int     mPicked = 0;            // the card
        int     mCol = 0, mRow = 2;     // the square it points at (only the lane counts for zombies)
        int     mScore = 0;             // zombies that got across
        int     mFlash = 0;
        bool    mOnBar = false;         // Plants vs Plants with the keys: the arrows are on the cards
    };
    struct Popup { int mX, mY, mTime; std::string mText; };

    VersusTeamsSetup gSetup;
    Board*  gBoard = nullptr;
    Side    gSides[2];
    int     gTick = 0;
    int     gThink = 0;
    int     gSaveFor = -1;
    std::vector<Popup> gPopups;
    std::string gResultLine;

    bool Zvz() { return gSetup.mMatch == VERSUS_MATCH_ZVZ; }
    bool Alive(const Zombie* z) { return !z->mDead && z->mHasHead && !const_cast<Zombie*>(z)->IsDeadOrDying(); }
    int  SideOf(const Zombie* z) { return z->mMindControlled ? TEAM_LEFT : TEAM_RIGHT; }
    int  SideOf(const Plant* p)  { return p->mSandboxHypno ? TEAM_RIGHT : TEAM_LEFT; }
    int  Health(const Zombie* z) { return z->mBodyHealth + z->mHelmHealth + z->mShieldHealth; }
    int  NumRows() { return gBoard->StageHas6Rows() ? 6 : 5; }
    bool IsPrize(const Plant* p) { return p->mPlantCol == (SideOf(p) == TEAM_LEFT ? LEFT_PRIZE_COL : RIGHT_PRIZE_COL); }
    int  FirstCol(int theSide) { return theSide == TEAM_LEFT ? LEFT_PRIZE_COL + 1 : MIDDLE_COL; }
    int  LastCol(int theSide)  { return theSide == TEAM_LEFT ? MIDDLE_COL : RIGHT_PRIZE_COL - 1; }
    // counted from a side's own back column: 1 is right in front of the prizes, 4 is the middle
    int  ColFromBack(int theSide, int n) { return theSide == TEAM_LEFT ? n : RIGHT_PRIZE_COL - n; }
    Rect CardRect(int theSide, int i) { return Rect((theSide == TEAM_LEFT ? 0 : 402) + 46 + i * 39, BAR_Y, 38, 40); }

    int NumPrizes(int theSide)
    {
        int n = 0;
        for (Plant* p : gBoard->mPlants)
            if (!p->mDead && SideOf(p) == theSide && IsPrize(p))
                n++;
        return n;
    }
    int PrizeHealth(int theSide)
    {
        int n = 0;
        for (Plant* p : gBoard->mPlants)
            if (!p->mDead && SideOf(p) == theSide && IsPrize(p))
                n += std::max(0, p->mPlantHealth);
        return n;
    }

    // plants that work against plants on a day lawn (their shots, bites and blasts hit the other side's)
    const SeedType kPlants[] = {
        SeedType::SEED_SUNFLOWER, SeedType::SEED_PEASHOOTER, SeedType::SEED_WALLNUT, SeedType::SEED_CABBAGEPULT,
        SeedType::SEED_KERNELPULT, SeedType::SEED_SNOWPEA, SeedType::SEED_CACTUS, SeedType::SEED_REPEATER,
        SeedType::SEED_MELONPULT, SeedType::SEED_TALLNUT, SeedType::SEED_PUMPKINSHELL, SeedType::SEED_CHERRYBOMB,
        SeedType::SEED_JALAPENO, SeedType::SEED_CHOMPER, SeedType::SEED_UMBRELLA, SeedType::SEED_SKYSHOOTER,
        SeedType::SEED_SPINAPPLE, SeedType::SEED_TWINSUNFLOWER, SeedType::SEED_GATLINGPEA, SeedType::SEED_WINTERMELON,
    };

    // v4.64: and these at night, when they're awake
    const SeedType kNightPlants[] = { SeedType::SEED_SUNSHROOM, SeedType::SEED_PUFFSHROOM, SeedType::SEED_SCAREDYSHROOM };

    template <class T> bool Has(const std::vector<T>& theList, T theItem) { return std::find(theList.begin(), theList.end(), theItem) != theList.end(); }

    const char* CardProblem(int theSide, int i)
    {
        const Side& s = gSides[theSide];
        if (gTick < s.mCards[i].mFrom)
            return "That zombie isn't ready to come yet!";
        if (gTick < s.mReadyAt[i])
            return "That one is still recharging!";
        if (s.mPurse < s.mCards[i].mCost)
            return Zvz() ? "Not enough brains!" : "Not enough sun!";
        return nullptr;
    }

    void Pay(int theSide, int i)
    {
        Side& s = gSides[theSide];
        s.mPurse -= s.mCards[i].mCost;
        s.mReadyAt[i] = gTick + s.mCards[i].mRecharge;
    }

    bool SendZombie(int theSide, int i, int theRow)
    {
        Zombie* z = Cheats_SpawnZombieEntry(gBoard, gSides[theSide].mCards[i].mItem, theRow, RIGHT_START);
        if (z == nullptr)
            return false;
        if (theSide == TEAM_LEFT)
        {
            // hypnotized without the sound every time, like Football Attack's backward team
            z->mMindControlled = true;
            z->mLastPortalX = -1;
            z->mPosX = LEFT_START;
            z->mX = static_cast<int>(z->mPosX);
        }
        Pay(theSide, i);
        return true;
    }

    Plant* PutPlant(int theSide, SeedType theSeed, int theCol, int theRow)
    {
        Plant* p = gBoard->NewPlant(theCol, theRow, theSeed, SeedType::SEED_NONE);
        if (p == nullptr)
            return nullptr;
        p->mSandboxHypno = p->mSandboxBackward = theSide == TEAM_RIGHT;   // purple, and facing left
        gBoard->DoPlantingEffects(theCol, theRow, p);
        return p;
    }

    const char* PlantProblem(int theSide, int theItem, int theCol, int theRow)
    {
        if (theCol < FirstCol(theSide) || theCol > LastCol(theSide))
            return theItem == SHOVEL ? "That isn't your plant!" : "You can only plant on your side and in the middle!";
        bool aMine = false;
        for (Plant* p : gBoard->mPlants)
            if (!p->mDead && p->mPlantCol == theCol && p->mRow == theRow)
            {
                if (SideOf(p) != theSide)
                    return "The other side is planted there!";
                aMine = true;
            }
        if (theItem == SHOVEL)
            return aMine ? nullptr : "There's nothing to dig up there!";
        PlantingReason aReason = gBoard->CanPlantAt(theCol, theRow, static_cast<SeedType>(theItem));
        if (aReason == PlantingReason::PLANTING_NEEDS_UPGRADE)
            return theItem == SeedType::SEED_GATLINGPEA ? "That goes on a Repeater!" : theItem == SeedType::SEED_TWINSUNFLOWER ? "That goes on a Sunflower!" : "That goes on a Melon-pult!";
        return aReason == PlantingReason::PLANTING_OK ? nullptr : "You can't plant there!";
    }

    void UsePlantCard(int theSide, int i, int theCol, int theRow)
    {
        int aItem = gSides[theSide].mCards[i].mItem;
        if (aItem == SHOVEL)
        {
            Plant* aTop = gBoard->GetTopPlantAt(theCol, theRow, PlantPriority::TOPPLANT_DIGGING_ORDER);
            if (aTop)
                aTop->Die();
            gBoard->mApp->PlayFoley(FoleyType::FOLEY_USE_SHOVEL);
        }
        else
        {
            if (Plant::IsUpgrade(static_cast<SeedType>(aItem)))
                if (Plant* aOld = gBoard->GetTopPlantAt(theCol, theRow, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION))
                    aOld->Die();
            PutPlant(theSide, static_cast<SeedType>(aItem), theCol, theRow);
        }
        Pay(theSide, i);
    }

    // a person uses their card where they point
    void UseCard(int theSide)
    {
        Side& s = gSides[theSide];
        const char* aProblem = CardProblem(theSide, s.mPicked);
        if (aProblem == nullptr && !Zvz())
            aProblem = PlantProblem(theSide, s.mCards[s.mPicked].mItem, s.mCol, s.mRow);
        if (aProblem)
        {
            gBoard->mApp->PlaySample(SOUND_BUZZER);
            gBoard->DisplayAdvice(aProblem, MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
            return;
        }
        if (!Zvz())
            UsePlantCard(theSide, s.mPicked, s.mCol, s.mRow);
        else if (SendZombie(theSide, s.mPicked, s.mRow))
            gBoard->mApp->PlaySample(SOUND_TAP);
    }

    // ---- the computer: Zombies vs Zombies ----
    int ZombieLane(bool theRandom)
    {
        int aRows = NumRows(), aBest = Rand(aRows);
        if (theRandom)
            return aBest;
        // stop the zombie that's closest to getting across, if nobody stands in its way; otherwise where they're weakest
        float aWorst = 0.0f;
        int aDanger = -1;
        std::vector<int> aLane(aRows, 0);
        for (Zombie* z : gBoard->mZombies)
        {
            if (!Alive(z) || z->mRow < 0 || z->mRow >= aRows)
                continue;
            if (SideOf(z) != TEAM_LEFT)
            {
                aLane[z->mRow] -= Health(z) / 2;
                continue;
            }
            aLane[z->mRow] += Health(z);
            int aHeld = 0;
            for (Zombie* o : gBoard->mZombies)
                if (Alive(o) && SideOf(o) == TEAM_RIGHT && o->mRow == z->mRow && o->mPosX > z->mPosX - 40.0f)
                    aHeld += Health(o);
            float aScore = (z->mPosX + 100.0f) * static_cast<float>(Health(z) - aHeld);
            if (aScore > aWorst)
            {
                aWorst = aScore;
                aDanger = z->mRow;
            }
        }
        if (aDanger >= 0 && Rand(5) != 0)
            return aDanger;
        for (int r = 0; r < aRows; r++)
            if (aLane[r] + Rand(200) < aLane[aBest])
                aBest = r;
        return aBest;
    }

    void ThinkZombies()
    {
        Side& s = gSides[TEAM_RIGHT];
        int n = static_cast<int>(s.mCards.size());
        bool aRandom = Rand(100) < gSetup.mRandomLane;
        int aRow = ZombieLane(aRandom);
        // one about to score with nobody there: whatever can be paid for, right now
        for (Zombie* z : gBoard->mZombies)
            if (!aRandom && Alive(z) && SideOf(z) == TEAM_LEFT && z->mPosX > 520.0f && z->mRow == aRow)
            {
                int aPick = -1;
                for (int i = 0; i < n; i++)
                    if (CardProblem(TEAM_RIGHT, i) == nullptr && (aPick < 0 || s.mCards[i].mCost > s.mCards[aPick].mCost))
                        aPick = i;
                if (aPick >= 0 && SendZombie(TEAM_RIGHT, aPick, aRow))
                    gSaveFor = -1;
                return;
            }
        if (gSaveFor < 0)
        {
            int aTotal = 0;
            auto Weight = [&](int i) { return gTick < s.mCards[i].mFrom || gTick < s.mReadyAt[i] ? 0 : s.mCards[i].mCost <= 100 ? 5 : s.mCards[i].mCost <= 250 ? 4 : s.mCards[i].mCost <= 600 ? 2 : 1; };
            for (int i = 0; i < n; i++)
                aTotal += Weight(i);
            if (aTotal == 0)
                return;
            int aRoll = Rand(aTotal);
            for (int i = 0; i < n && gSaveFor < 0; i++)
                if ((aRoll -= Weight(i)) < 0)
                    gSaveFor = i;
        }
        if (CardProblem(TEAM_RIGHT, gSaveFor) == nullptr && SendZombie(TEAM_RIGHT, gSaveFor, aRow))
            gSaveFor = -1;
    }

    // ---- the computer: Plants vs Plants ----
    float ShooterValue(int theSeed)
    {
        switch (theSeed)
        {
        case SeedType::SEED_PEASHOOTER: case SeedType::SEED_SKYSHOOTER: case SeedType::SEED_CACTUS: case SeedType::SEED_CABBAGEPULT: return 1.0f;
        case SeedType::SEED_PUFFSHROOM:  return 0.4f;
        case SeedType::SEED_KERNELPULT: case SeedType::SEED_SCAREDYSHROOM: return 0.9f;
        case SeedType::SEED_SNOWPEA:     return 1.5f;
        case SeedType::SEED_REPEATER:    return 2.0f;
        case SeedType::SEED_MELONPULT:   return 2.0f;
        case SeedType::SEED_WINTERMELON: return 2.6f;
        case SeedType::SEED_GATLINGPEA:  return 4.0f;
        default:                         return 0.0f;
        }
    }
    bool IsWall(int theSeed) { return theSeed == SeedType::SEED_WALLNUT || theSeed == SeedType::SEED_TALLNUT || theSeed == SeedType::SEED_SPINAPPLE; }

    float LaneAttack(int theSide, int theRow)
    {
        float a = 0.0f;
        for (Plant* p : gBoard->mPlants)
            if (!p->mDead && p->mRow == theRow && SideOf(p) == theSide)
                a += ShooterValue(p->mSeedType);
        return a;
    }
    int CountPlants(int theSide, int theCol, int theRow)   // -1: any
    {
        int n = 0;
        for (Plant* p : gBoard->mPlants)
            if (!p->mDead && SideOf(p) == theSide && !IsPrize(p) && (theCol < 0 || p->mPlantCol == theCol) && (theRow < 0 || p->mRow == theRow))
                n++;
        return n;
    }

    bool ComputerPlants(int i, int theRow, std::initializer_list<int> theColsFromBack)
    {
        if (i < 0 || CardProblem(TEAM_RIGHT, i) != nullptr)
            return false;
        for (int c : theColsFromBack)
        {
            int aCol = ColFromBack(TEAM_RIGHT, c);
            if (PlantProblem(TEAM_RIGHT, gSides[TEAM_RIGHT].mCards[i].mItem, aCol, theRow) == nullptr)
            {
                UsePlantCard(TEAM_RIGHT, i, aCol, theRow);
                return true;
            }
        }
        return false;
    }

    void ThinkPlants()
    {
        Side& s = gSides[TEAM_RIGHT];
        int aRows = NumRows(), n = static_cast<int>(s.mCards.size());
        auto Card = [&](SeedType t) { for (int i = 0; i < n; i++) if (s.mCards[i].mItem == t) return i; return -1; };

        // blasts, when they'd hit enough
        for (int r = 0; r < aRows; r++)
        {
            int aHit = CountPlants(TEAM_LEFT, MIDDLE_COL - 1, r) + CountPlants(TEAM_LEFT, MIDDLE_COL, r - 1 < 0 ? 99 : r - 1) + CountPlants(TEAM_LEFT, MIDDLE_COL, r + 1);
            if (aHit >= 2 && ComputerPlants(Card(SeedType::SEED_CHERRYBOMB), r, { 4 }))
                return;
            if (CountPlants(TEAM_LEFT, -1, r) >= 3 && ComputerPlants(Card(SeedType::SEED_JALAPENO), r, { 1, 2, 3, 4 }))
                return;
            if (CountPlants(TEAM_LEFT, MIDDLE_COL - 1, r) > 0 && Rand(3) == 0 && ComputerPlants(Card(SeedType::SEED_CHOMPER), r, { 4 }))
                return;
        }

        // Sunflowers: one, then more once there's a shooter for it
        int aSunflowers = 0, aShooters = 0;
        for (Plant* p : gBoard->mPlants)
            if (!p->mDead && SideOf(p) == TEAM_RIGHT && !IsPrize(p))
            {
                aSunflowers += p->mSeedType == SeedType::SEED_SUNFLOWER || p->mSeedType == SeedType::SEED_SUNSHROOM || p->mSeedType == SeedType::SEED_TWINSUNFLOWER;
                aShooters += ShooterValue(p->mSeedType) > 0.0f;
            }
        if (aSunflowers < std::min(4, 1 + aShooters / 2) &&
            (ComputerPlants(Card(SeedType::SEED_SUNFLOWER), Rand(aRows), { 1 }) || ComputerPlants(Card(SeedType::SEED_SUNSHROOM), Rand(aRows), { 1 })))
            return;

        // the lane that needs it the most
        int aRow = Rand(aRows);
        if (Rand(100) >= gSetup.mRandomLane)
        {
            float aBest = -1000.0f;
            for (int r = 0; r < aRows; r++)
            {
                float aMine = LaneAttack(TEAM_RIGHT, r), aTheirs = LaneAttack(TEAM_LEFT, r);
                float aScore = aTheirs - aMine + (aMine <= 0.0f ? 2.0f : 0.0f) + Rand(100) / 100.0f;
                if (aScore > aBest)
                {
                    aBest = aScore;
                    aRow = r;
                }
            }
        }
        bool aWall = false;
        for (Plant* p : gBoard->mPlants)
            if (!p->mDead && SideOf(p) == TEAM_RIGHT && p->mRow == aRow && IsWall(p->mSeedType))
                aWall = true;
        if (!aWall && LaneAttack(TEAM_LEFT, aRow) > 0.0f && LaneAttack(TEAM_RIGHT, aRow) > 0.0f)
            for (int i = 0; i < n; i++)
                if (IsWall(s.mCards[i].mItem) && ComputerPlants(i, aRow, { 4, 3 }))
                    return;
        // the best shooter it can pay for, now and then a cheaper one; upgrades go on what's there
        std::vector<int> aCan;
        for (int i = 0; i < n; i++)
            if (ShooterValue(s.mCards[i].mItem) > 0.0f && CardProblem(TEAM_RIGHT, i) == nullptr)
                aCan.push_back(i);
        std::sort(aCan.begin(), aCan.end(), [&](int a, int b) { return ShooterValue(s.mCards[a].mItem) > ShooterValue(s.mCards[b].mItem); });
        if (aCan.size() > 1 && Rand(4) == 0)
            std::swap(aCan[0], aCan[Rand(static_cast<int>(aCan.size()))]);
        for (int i : aCan)
            if (s.mCards[i].mItem == SeedType::SEED_PUFFSHROOM ? ComputerPlants(i, aRow, { 4, 3 }) : ComputerPlants(i, aRow, { 2, 3, 1 }))   // v4.64: they don't shoot far
                return;
        if (ComputerPlants(Card(SeedType::SEED_TWINSUNFLOWER), aRow, { 1 }) || (gTick > 6000 && ComputerPlants(Card(SeedType::SEED_PUMPKINSHELL), aRow, { 3, 2, 4 })))
            return;
        // that lane is full and there's plenty of sun: a Sunflower there makes room for a shooter
        if (s.mPurse >= 400.0f)
            if (Plant* p = gBoard->GetTopPlantAt(ColFromBack(TEAM_RIGHT, 1), aRow, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION))
                if (SideOf(p) == TEAM_RIGHT && p->mSeedType == SeedType::SEED_SUNFLOWER && aSunflowers > 2)
                    p->Die();
    }

    // ---- each tick ----
    void Score(int theSide, Zombie* theZombie)
    {
        theZombie->DieNoLoot();
        gSides[theSide].mScore++;
        gSides[theSide].mFlash = 120;
        gBoard->mApp->PlaySample(SOUND_POINTS);
        gBoard->DisplayAdvice(theSide == TEAM_LEFT ? "One across for the left team!" : "One across for the right team!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    }

    void UpdateZombies()
    {
        for (Zombie* z : gBoard->mZombies)
        {
            if (!Alive(z))
                continue;
            if (SideOf(z) == TEAM_LEFT ? z->mPosX > RIGHT_GOAL : z->mPosX < LEFT_GOAL)
                Score(SideOf(z), z);
        }
        // the right team's peas only know how to hit plants; here they hit the left team
        for (Projectile* p : gBoard->mProjectiles)
        {
            if (p->mDead || p->mProjectileType != ProjectileType::PROJECTILE_ZOMBIE_PEA || p->mMotionType != ProjectileMotion::MOTION_BACKWARDS)
                continue;
            for (Zombie* z : gBoard->mZombies)
                if (Alive(z) && SideOf(z) == TEAM_LEFT && z->mRow == p->mRow && GetRectOverlap(p->GetProjectileRect(), z->GetZombieRect()) > 0)
                {
                    if (p->mZombieSnow == CHRONO_PEA)
                        z->ApplyChill(false);
                    z->TakeDamage(20, 0U);
                    gBoard->mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
                    gBoard->mApp->AddPvzpParticle(p->mPosX - 3.0f, p->mPosY + 17.0f, p->mRenderOrder + 1, ParticleEffect::PARTICLE_PEA_SPLAT);
                    p->Die();
                    break;
                }
        }
    }

    int Leader()
    {
        int a = Zvz() ? gSides[0].mScore : NumPrizes(0), b = Zvz() ? gSides[1].mScore : NumPrizes(1);
        if (a == b && !Zvz())
        {
            a = PrizeHealth(0);
            b = PrizeHealth(1);
        }
        return a > b ? TEAM_LEFT : b > a ? TEAM_RIGHT : TEAM_DRAW;
    }

    int Winner()
    {
        if (Zvz())
        {
            for (int s : { 0, 1 })
                if (gSides[s].mScore >= TEAM_GOAL)
                {
                    gResultLine = std::format("{} zombies got across!", TEAM_GOAL);
                    return s;
                }
            if (gTick >= gSetup.mTicks && Leader() != TEAM_DRAW)
            {
                gResultLine = "More zombies got across!";
                return Leader();
            }
            if (gTick >= gSetup.mTicks + OVERTIME)
            {
                gResultLine = "Nobody could break the tie!";
                return TEAM_DRAW;
            }
            return TEAM_PLAYING;
        }
        int aLost[2] = { NUM_PRIZES - NumPrizes(0), NUM_PRIZES - NumPrizes(1) };
        if (aLost[0] >= PRIZES_TO_WIN || aLost[1] >= PRIZES_TO_WIN)
        {
            gResultLine = std::format("{} Prize Sunflowers knocked out!", PRIZES_TO_WIN);
            return aLost[0] == aLost[1] ? TEAM_DRAW : aLost[0] > aLost[1] ? TEAM_RIGHT : TEAM_LEFT;
        }
        if (gTick < gSetup.mTicks)
            return TEAM_PLAYING;
        gResultLine = aLost[0] != aLost[1] ? "More Prize Sunflowers left!" : Leader() == TEAM_DRAW ? "Not one scratch apart!" : "Their Prize Sunflowers are healthier!";
        return Leader();
    }

    // ---- drawing ----
    Color SideColor(int theSide, int theAlpha = 255)
    {
        // the hypnotized side is the purple one: the left zombies, the right plants
        return (theSide == TEAM_LEFT) == Zvz() ? Color(225, 150, 255, theAlpha) : Color(150, 255, 140, theAlpha);
    }

    void DrawShadowed(Graphics* g, const std::string& theText, int x, int y, decltype(FONT_HOUSEOFTERROR16) theFont, const Color& theColor)
    {
        PvzpDrawString(g, theText, x + 1, y + 1, theFont, Color(0, 0, 0, 190), DS_ALIGN_CENTER);
        PvzpDrawString(g, theText, x, y, theFont, theColor, DS_ALIGN_CENTER);
    }

    void DrawFrame(Graphics* g, const Rect& r)
    {
        g->DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
        g->DrawRect(r.mX + 1, r.mY + 1, r.mWidth - 3, r.mHeight - 3);
    }

    void DrawBar(Graphics* g, int theSide)
    {
        const Side& s = gSides[theSide];
        int x = theSide == TEAM_LEFT ? 0 : 402;
        g->SetColor(Color(25, 18, 32, 225));
        g->FillRect(x, BAR_Y - 2, 398, 42);
        DrawShadowed(g, Zvz() ? "BRAINS" : "SUN", x + 23, BAR_Y + 13, FONT_BRIANNETOD12, SideColor(theSide));
        DrawShadowed(g, std::format("{}", static_cast<int>(s.mPurse)), x + 23, BAR_Y + 33, FONT_HOUSEOFTERROR16, Color(255, 235, 170));
        if (theSide == TEAM_RIGHT && !gSetup.mRightHuman)
        {
            DrawShadowed(g, "THE COMPUTER'S SIDE", x + 222, BAR_Y + 26, FONT_HOUSEOFTERROR16, SideColor(theSide));
            return;
        }
        for (int i = 0; i < static_cast<int>(s.mCards.size()); i++)
        {
            const TeamCard& c = s.mCards[i];
            Rect r = CardRect(theSide, i);
            bool aPicked = i == s.mPicked;
            g->SetColor(aPicked ? Color(120, 70, 140) : Color(70, 60, 80));
            g->FillRect(r);
            if (c.mItem == SHOVEL)
                DrawShadowed(g, "DIG", r.mX + 19, r.mY + 25, FONT_BRIANNETOD12, Color(255, 240, 200));
            else
                VersusTeams_DrawItem(gBoard->mApp, g, gSetup.mMatch, c.mItem, r);
            if (CardProblem(theSide, i))
            {
                g->SetColor(Color(0, 0, 0, 120));
                g->FillRect(r);
            }
            int aWait = s.mReadyAt[i] - gTick, aFull = c.mRecharge;
            if (gTick < c.mFrom)
            {
                aWait = c.mFrom - gTick;
                aFull = c.mFrom;
            }
            if (aWait > 0)
            {
                g->SetColor(Color(0, 0, 0, 130));
                g->FillRect(r.mX, r.mY, r.mWidth, std::min(r.mHeight, r.mHeight * aWait / std::max(1, aFull) + 1));
            }
            if (c.mCost > 0)
                DrawShadowed(g, std::format("{}", c.mCost), r.mX + 19, r.mY + 37, FONT_BRIANNETOD12, s.mPurse >= c.mCost ? Color(255, 255, 255) : Color(255, 130, 120));
            g->SetColor(aPicked ? Color(255, 230, 110) : Color(30, 25, 35));
            if (aPicked)
                DrawFrame(g, r);
            else
                g->DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
        }
        if (s.mOnBar)
        {
            g->SetColor(SideColor(theSide));
            DrawFrame(g, Rect(x, BAR_Y - 2, 398, 42));
        }
        DrawShadowed(g, s.mCards[s.mPicked].mName, x + 200, BAR_Y - 7, FONT_BRIANNETOD12, Color(255, 235, 150));
    }

    void DrawPointer(Graphics* g, int theSide)
    {
        const Side& s = gSides[theSide];
        if (theSide == TEAM_RIGHT && !gSetup.mRightHuman)
            return;
        int y = 80 + s.mRow * 100;
        if (Zvz())
        {
            // an arrow at the end of the lane the next zombie comes in on
            g->SetColor(SideColor(theSide, 36));
            g->FillRect(theSide == TEAM_LEFT ? 40 : 580, y, 180, 98);
            g->SetColor(SideColor(theSide, 220));
            for (int i = 0; i < 22; i++)
                g->FillRect(theSide == TEAM_LEFT ? 40 - i : 758 + i, y + 50 - i, 1, i * 2 + 1);
            return;
        }
        if (s.mOnBar)
            return;
        Rect r(40 + s.mCol * 80, y, 80, 98);
        bool aOk = CardProblem(theSide, s.mPicked) == nullptr && PlantProblem(theSide, s.mCards[s.mPicked].mItem, s.mCol, s.mRow) == nullptr;
        g->SetColor(SideColor(theSide, aOk ? 60 : 20));
        g->FillRect(r);
        g->SetColor(aOk ? SideColor(theSide) : Color(255, 120, 110, 180));
        DrawFrame(g, r);
    }

    void DrawScore(Graphics* g)
    {
        Rect r(230, 4, 340, 56);
        g->SetColor(Color(20, 20, 30, 210));
        g->FillRect(r);
        g->SetColor(Color(255, 255, 255));
        g->DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
        for (int s : { 0, 1 })
        {
            int x = s == TEAM_LEFT ? 290 : 510;
            DrawShadowed(g, s == TEAM_LEFT ? "LEFT" : gSetup.mRightHuman ? "RIGHT" : "COMPUTER", x, 20, FONT_BRIANNETOD12, SideColor(s));
            DrawShadowed(g, std::format("{}", Zvz() ? gSides[s].mScore : NumPrizes(s)), x, 50, FONT_HOUSEOFTERROR28, gSides[s].mFlash / 8 % 2 ? Color(255, 255, 120) : SideColor(s));
        }
        int aLeft = gSetup.mTicks - gTick;
        bool aOver = aLeft <= 0;
        if (aOver)
            aLeft += OVERTIME;
        int aSeconds = std::max(0, aLeft + 99) / 100;
        DrawShadowed(g, aOver ? "OVERTIME" : Zvz() ? std::format("first to {}", TEAM_GOAL) : std::string("prizes left"), 400, 20, FONT_BRIANNETOD12, Color(255, 240, 200));
        DrawShadowed(g, std::format("{}:{:02}", aSeconds / 60, aSeconds % 60), 400, 48, FONT_HOUSEOFTERROR20, aOver || aLeft < 3000 ? Color(255, 140, 120) : Color(255, 230, 130));
    }

    void DrawLawnMarks(Graphics* g)
    {
        int aBottom = NumRows() * 100;
        if (Zvz())
        {
            for (int s : { 0, 1 })
            {
                g->SetColor(SideColor(s, 50 + (gSides[1 - s].mFlash / 8 % 2) * 90));
                g->FillRect(s == TEAM_LEFT ? 0 : 775, 80, 25, aBottom);
            }
            return;
        }
        g->SetColor(Color(255, 255, 255, 70));   // the middle column, anyone's
        g->FillRect(40 + MIDDLE_COL * 80 - 1, 80, 3, aBottom);
        g->FillRect(40 + (MIDDLE_COL + 1) * 80 - 1, 80, 3, aBottom);
        for (Plant* p : gBoard->mPlants)
        {
            if (p->mDead)
                continue;
            int aMax = std::max(1, p->mPlantMaxHealth);
            if (IsPrize(p))
            {
                Rect r(p->mX + 8, p->mY + 66, 64, 8);   // above the card bar in the last lane
                g->SetColor(Color(30, 20, 10, 220));
                g->FillRect(r);
                g->SetColor(Color(255, 205, 50));
                g->FillRect(r.mX + 1, r.mY + 1, std::max(0, 62 * std::min(p->mPlantHealth, aMax) / aMax), 6);
                DrawShadowed(g, "PRIZE", p->mX + 40, p->mY + 64, FONT_BRIANNETOD12, Color(255, 235, 130));
            }
        }
        for (const Popup& v : gPopups)
            DrawShadowed(g, v.mText, v.mX, v.mY - (90 - v.mTime) / 3, FONT_HOUSEOFTERROR16, Color(255, 235, 110));
    }
}

// ---- what can be brought ----------------------------------------------------------------------------------------

std::vector<int> VersusTeams_Pool(LawnApp* theApp, int theMatch)
{
    std::vector<int> aPool;
    if (theMatch == VERSUS_MATCH_PVP)
    {
        for (SeedType s : kPlants)
            if (s == SeedType::SEED_SUNFLOWER || s == SeedType::SEED_PEASHOOTER || s == SeedType::SEED_WALLNUT || theApp->HasSeedType(s))
                aPool.push_back(s);
        if (Versus_LawnIsNight())
            for (SeedType s : kNightPlants)
                if (theApp->HasSeedType(s))
                    aPool.push_back(s);
        return aPool;
    }
    for (int e : Cheats_DeluxeZombieEntries())
        if (Cheats_FightsZombies(e) && Cheats_VersusCost(e) > 0 && !Cheats_ZombieEntryLocked(theApp, e))
            aPool.push_back(e);
    std::stable_sort(aPool.begin(), aPool.end(), [](int a, int b) { return Cheats_VersusCost(a) < Cheats_VersusCost(b); });
    return aPool;
}

int VersusTeams_MaxPicks(int theMatch) { return theMatch == VERSUS_MATCH_PVP ? PLANT_PICKS : ZOMBIE_PICKS; }

// there has to be something cheap to bring, and the plants need sun
bool VersusTeams_CanBan(int theMatch, int theItem)
{
    return theMatch == VERSUS_MATCH_PVP ? theItem != SeedType::SEED_SUNFLOWER && theItem != SeedType::SEED_PEASHOOTER : theItem != ENTRY_ZOMBIE;
}

std::string VersusTeams_Name(int theMatch, int theItem)
{
    return theMatch == VERSUS_MATCH_PVP ? Plant::GetNameString(static_cast<SeedType>(theItem), SeedType::SEED_NONE) : std::string(Cheats_ZombieEntryName(theItem));
}

int VersusTeams_Cost(int theMatch, int theItem)
{
    return theMatch == VERSUS_MATCH_PVP ? Plant::GetCost(static_cast<SeedType>(theItem)) : Cheats_VersusCost(theItem);
}

void VersusTeams_DrawItem(LawnApp* theApp, Graphics* g, int theMatch, int theItem, const Rect& r)
{
    Graphics aG(*g);
    aG.ClipRect(r);
    if (theMatch == VERSUS_MATCH_PVP)
    {
        aG.mScaleX = aG.mScaleY = 0.55f * r.mWidth / 49.0f;
        Plant::DrawSeedType(&aG, static_cast<SeedType>(theItem), SeedType::SEED_NONE, DrawVariation::VARIATION_NORMAL, r.mX + 3.0f, r.mY + 3.0f);
    }
    else if (theApp->mReanimatorCache)
        Cheats_DrawZombieEntryIcon(&aG, theApp, theItem, r.mX + 2.0f, r.mY + 1.0f, r.mWidth - 4.0f);
}

std::vector<int> VersusTeams_RandomPicks(LawnApp* theApp, int theMatch, const std::vector<int>& theBanned)
{
    std::vector<int> aPool = VersusTeams_Pool(theApp, theMatch), aPicks;
    std::erase_if(aPool, [&](int e) { return Has(theBanned, e); });
    auto Take = [&](auto theFits)
    {
        std::vector<int> aFits;
        for (int e : aPool)
            if (!Has(aPicks, e) && theFits(e))
                aFits.push_back(e);
        if (!aFits.empty())
            aPicks.push_back(aFits[Rand(static_cast<int>(aFits.size()))]);
    };
    if (theMatch == VERSUS_MATCH_PVP)
    {
        aPicks = { SeedType::SEED_SUNFLOWER, SeedType::SEED_PEASHOOTER };
        Take([](int e) { return IsWall(e); });
        Take([](int e) { return ShooterValue(e) >= 1.5f && !Plant::IsUpgrade(static_cast<SeedType>(e)); });
    }
    else
    {
        aPicks = { ENTRY_ZOMBIE };
        Take([](int e) { return Cheats_VersusCost(e) <= 125; });
        Take([](int e) { return Cheats_VersusCost(e) <= 125; });
        Take([](int e) { return Cheats_VersusCost(e) > 125 && Cheats_VersusCost(e) <= 300; });
        Take([](int e) { return Cheats_VersusCost(e) >= 400; });
    }
    while (static_cast<int>(aPicks.size()) < std::min<int>(VersusTeams_MaxPicks(theMatch), static_cast<int>(aPool.size())))
        Take([](int) { return true; });
    return aPicks;
}

// ---- the match ---------------------------------------------------------------------------------------------------

void VersusTeams_Reset(Board* theBoard, const VersusTeamsSetup& theSetup)
{
    gSetup = theSetup;
    gBoard = theSetup.mMatch == VERSUS_MATCH_PVZ ? nullptr : theBoard;
    gTick = 0;
    gThink = 150;
    gSaveFor = -1;
    gPopups.clear();
    gResultLine.clear();
    for (int s : { 0, 1 })
    {
        Side& v = gSides[s];
        v = Side();
        if (gBoard == nullptr)
            continue;
        v.mPurse = Zvz() ? START_BRAINS : START_SUN;
        v.mCol = s == TEAM_LEFT ? 2 : 6;
        for (int e : gSetup.mPicks[s])
        {
            int c = VersusTeams_Cost(gSetup.mMatch, e);
            if (Zvz())
                v.mCards.push_back({ e, VersusTeams_Name(gSetup.mMatch, e), c, std::min(150 + std::max(0, c - 50) * 7, 6000), std::min(300 + std::max(0, c - 100) * 16, 9000) });
            else
                v.mCards.push_back({ e, VersusTeams_Name(gSetup.mMatch, e), c, GetPlantDefinition(static_cast<SeedType>(e)).mRefreshTime, 0 });
        }
        if (!Zvz())
            v.mCards.push_back({ SHOVEL, "Dig up", 0, 0, 0 });
        v.mReadyAt.assign(v.mCards.size(), 0);
    }
}

int VersusTeams_Update(Board* theBoard)
{
    if (theBoard != gBoard)
        return TEAM_PLAYING;
    // none of the plant player's things: no seed bank, shovel or Plant Food
    theBoard->mShowShovel = false;
    theBoard->mSeedBank->mVisible = false;
    gTick++;
    if (gTick == 1)
    {
        if (!Zvz())
            for (int s : { 0, 1 })
                for (int r = 0; r < std::min(NUM_PRIZES, NumRows()); r++)
                    if (Plant* p = PutPlant(s, SeedType::SEED_SUNFLOWER, s == TEAM_LEFT ? LEFT_PRIZE_COL : RIGHT_PRIZE_COL, r))
                        p->mPlantHealth = p->mPlantMaxHealth = PRIZE_HEALTH;
        theBoard->DisplayAdvice(Zvz() ? std::format("Get {} zombies across to win!", TEAM_GOAL) : std::format("Knock out {} of their Prize Sunflowers!", PRIZES_TO_WIN),
            MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
    }
    if (gTick == gSetup.mTicks - 3000)
        theBoard->DisplayAdvice("30 seconds left!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    for (Coin* c : theBoard->mCoins)
        if (!c->mDead && !c->mIsBeingCollected && c->IsMoney())
            c->Collect();   // the clicks are for the cards here
    for (int s : { 0, 1 })
    {
        if (gSides[s].mFlash > 0)
            gSides[s].mFlash--;
        if (!Zvz())
            continue;
        float aRate = TEAM_BRAINS_A_TICK + 0.0000012f * gTick + BEHIND_BRAINS * std::max(0, gSides[1 - s].mScore - gSides[s].mScore);
        gSides[s].mPurse += aRate * (s == TEAM_RIGHT && !gSetup.mRightHuman ? gSetup.mIncome : 1.0f);
    }
    for (Popup& v : gPopups)
        v.mTime--;
    std::erase_if(gPopups, [](const Popup& v) { return v.mTime <= 0; });
    if (Zvz())
        UpdateZombies();
    int aWinner = Winner();
    if (aWinner != TEAM_PLAYING)
        return aWinner;
    if (Zvz() && gTick == gSetup.mTicks)
    {
        theBoard->mApp->PlaySample(SOUND_FINALWAVE);
        theBoard->DisplayAdvice("Overtime! The next one across wins!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    }
    if (!gSetup.mRightHuman)
    {
        if (!Zvz() && gTick % 1000 == 0)
            gSides[TEAM_RIGHT].mPurse += gSetup.mBonusSun;
        if (--gThink <= 0)
        {
            gThink = static_cast<int>((50 + Rand(70)) * gSetup.mThink);
            if (Zvz())
                ThinkZombies();
            else
                ThinkPlants();
        }
    }
    return TEAM_PLAYING;
}

void VersusTeams_Draw(Board* theBoard, Graphics* g, int theMouseX, int theMouseY)
{
    if (theBoard != gBoard)
        return;
    static int sOldX = -1, sOldY = -1;
    if (theMouseX != sOldX || theMouseY != sOldY)
        VersusTeams_Hover(theBoard, TEAM_LEFT, theMouseX, theMouseY);
    sOldX = theMouseX;
    sOldY = theMouseY;
    DrawLawnMarks(g);
    for (int s : { 0, 1 })
    {
        DrawPointer(g, s);
        DrawBar(g, s);
    }
    DrawScore(g);
}

void VersusTeams_Hover(Board* theBoard, int theSide, int x, int y)
{
    if (theBoard != gBoard || y < 80 || y >= BAR_Y)
        return;
    gSides[theSide].mRow = std::clamp((y - 80) / 100, 0, NumRows() - 1);
    gSides[theSide].mCol = std::clamp((x - 40) / 80, 0, MAX_GRID_SIZE_X - 1);
    gSides[theSide].mOnBar = false;
}

void VersusTeams_Click(Board* theBoard, int theSide, int x, int y)
{
    if (theBoard != gBoard)
        return;
    Side& s = gSides[theSide];
    for (int i = 0; i < static_cast<int>(s.mCards.size()); i++)
        if (CardRect(theSide, i).Contains(x, y))
        {
            s.mPicked = i;
            theBoard->mApp->PlaySample(SOUND_TAP);
            return;
        }
    if (y < 80 || y >= BAR_Y || y >= 80 + NumRows() * 100)
        return;
    VersusTeams_Hover(theBoard, theSide, x, y);
    UseCard(theSide);
}

void VersusTeams_Key(Board* theBoard, int theKey)
{
    if (theBoard != gBoard || !gSetup.mRightHuman)
        return;
    Side& s = gSides[TEAM_RIGHT];
    int aRows = NumRows(), aCards = static_cast<int>(s.mCards.size());
    int dx = theKey == VersusNet::KEY_LEFT ? -1 : theKey == VersusNet::KEY_RIGHT ? 1 : 0;
    int dy = theKey == VersusNet::KEY_UP ? -1 : theKey == VersusNet::KEY_DOWN ? 1 : 0;
    if (Zvz() || s.mOnBar)
        s.mPicked = (s.mPicked + dx + aCards) % aCards;
    if (Zvz())
    {
        s.mRow = (s.mRow + dy + aRows) % aRows;
        if (theKey == VersusNet::KEY_SEND)
            UseCard(TEAM_RIGHT);
        return;
    }
    if (s.mOnBar)
    {
        // up, down or Enter: back onto the lawn with that card
        if (dy != 0 || theKey == VersusNet::KEY_SEND)
        {
            s.mOnBar = false;
            if (dy != 0)
                s.mRow = dy < 0 ? aRows - 1 : 0;
        }
        return;
    }
    s.mCol = std::clamp(s.mCol + dx, FirstCol(TEAM_RIGHT), LastCol(TEAM_RIGHT));
    if (s.mRow + dy < 0 || s.mRow + dy >= aRows)
        s.mOnBar = true;
    else
        s.mRow += dy;
    if (theKey == VersusNet::KEY_SEND)
        UseCard(TEAM_RIGHT);
}

void VersusTeams_ComputerTakesOver()
{
    gSetup.mRightHuman = false;
}

std::string VersusTeams_ResultLine()
{
    return gResultLine;
}

// ---- hooks -------------------------------------------------------------------------------------------------------

bool VersusTeams_ZombiesFight() { return gBoard != nullptr && Cheats_IsVersus() && Zvz(); }
bool VersusTeams_PlantsFight()  { return gBoard != nullptr && Cheats_IsVersus() && !Zvz(); }

bool VersusTeams_TakesSun(Plant* thePlant, int theAmount)
{
    if (!VersusTeams_PlantsFight() || thePlant->mBoard != gBoard)
        return false;
    int s = SideOf(thePlant);
    int aSun = static_cast<int>(theAmount * (s == TEAM_RIGHT && !gSetup.mRightHuman ? gSetup.mIncome : 1.0f));
    gSides[s].mPurse += static_cast<float>(aSun);
    gPopups.push_back({ thePlant->mX + 40, thePlant->mY + 20, 90, std::format("+{}", aSun) });
    return true;
}

void VersusTeams_FlipPea(Zombie* theZombie, Projectile* thePea)
{
    if (!VersusTeams_ZombiesFight() || !theZombie->mMindControlled)
        return;
    thePea->mProjectileType = ProjectileType::PROJECTILE_PEA;
    thePea->mMotionType = ProjectileMotion::MOTION_STRAIGHT;
    thePea->mDamageRangeFlags = 1;
    thePea->mPosX += 90.0f * theZombie->mScaleZombie;
}

bool VersusTeams_IsPrize(const Plant* thePlant)
{
    return VersusTeams_PlantsFight() && IsPrize(thePlant);
}

bool VersusTeams_PrizeHit(Plant* thePlant)
{
    if (!VersusTeams_IsPrize(thePlant))
        return false;
    thePlant->mPlantHealth -= PRIZE_BLAST;
    thePlant->mEatenFlashCountdown = std::max(thePlant->mEatenFlashCountdown, 25);
    return true;
}
