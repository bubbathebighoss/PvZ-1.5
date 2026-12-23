// PvZ 1.5 (v4.13, Bubba): AUTO, levels that play themselves. See AutoBattle.h.
#include "AutoBattle.h"
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "Coin.h"
#include "Widget/GameButton.h"
#include "Cheats.h"
#include "Versus.h"   // v4.29
#include "Football.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include "widget/WidgetManager.h"
#include <algorithm>
#include <format>
#include <map>
#include <vector>

using namespace Sexy;

namespace
{
    enum { RESULT_PLAYING, RESULT_PLANTS, RESULT_ZOMBIES, RESULT_BACKWARD, RESULT_FORWARD };

    // ---- shared state (reset at every InitLevel) ----
    Board*  gBoard = nullptr;
    int     gTick = 0;            // ticks of play
    int     gResult = RESULT_PLAYING;
    bool    gCleared = false;     // the zombies were cleared off after the result
    int     gAction = 0;          // 1 WATCH AGAIN, 2 MENU (done from the app update, not inside the board)
    int     gMouseX = -1, gMouseY = -1;

    // ---- Plants vs Zombies ----
    const int AUTO_PREP = 3000;          // ticks before the first zombie (v4.16, Bubba: "the zombies are too strong"; 1500 before)
    const int AUTO_SEND_END = 18000;     // the zombies send for 3 minutes, then the last huge push
    const int AUTO_PUSHES = 3;           // huge pushes at 1/3, 2/3 and the end
    float   gThinkScale = 1.0f;       // v4.29: Versus difficulties
    bool    gEmergency = true;
    int     gThink = 0;               // plant AI: ticks to the next decision
    std::map<int, int> gReady;        // plant AI: seed -> tick it can be planted again
    int     gPlanted = 0;
    int     gStyle = 0;               // plant AI: 0 lots of sun first, 1 balanced, 2 shooters first (picked each game)
    float   gBrains = 0.0f;           // zombie AI budget
    int     gZThink = 0;
    int     gPushes = 0;
    int     gSent = 0;
    int     gSaveFor = -1;            // zombie AI: index in kZombies it is saving up for, -1 none

    struct AutoZombie { ZombieType mType; int mCost; int mFrom; int mWeight; };
    const AutoZombie kZombies[] = {
        { ZombieType::ZOMBIE_NORMAL,       50,    0, 10 },
        { ZombieType::ZOMBIE_TRAFFIC_CONE, 75,    0,  8 },
        { ZombieType::ZOMBIE_POLEVAULTER,  100, 2000, 5 },
        { ZombieType::ZOMBIE_NEWSPAPER,    100, 2500, 4 },
        { ZombieType::ZOMBIE_PAIL,         125, 3000, 6 },
        { ZombieType::ZOMBIE_DOOR,         125, 4000, 4 },
        { ZombieType::ZOMBIE_JACK_IN_THE_BOX, 150, 5000, 3 },
        { ZombieType::ZOMBIE_FOOTBALL,     200, 6000, 4 },
        { ZombieType::ZOMBIE_DANCER,       250, 7500, 2 },
        { ZombieType::ZOMBIE_GARGANTUAR,   450, 11000, 2 },
    };
    const int kNumZombies = static_cast<int>(sizeof(kZombies) / sizeof(kZombies[0]));

    // ---- Football Attack ----
    int     gScore[2] = {};           // 0 backward (hypnotized, from the house), 1 forward (from the right)
    float   gTeamBrains[2] = {};
    int     gTeamThink[2] = {};
    int     gTeamStyle[2] = {};       // 0 attack the weakest lane, 1 block the strongest, 2 anywhere
    int     gTouchFlash[2] = {};
    const int kFootballKinds[] = { FB_NONE, FB_ALLSTAR_IMP, FB_ALLSTAR, FB_GIGA, FB_BLITZER, FB_BLITZER_IMP, FB_GARG };

    bool IsPvz() { return Cheats_IsAutoPvz(); }
    bool IsFootball() { return Cheats_IsFootballAttack(); }

    int NumRows(Board* theBoard) { return theBoard->StageHas6Rows() ? 6 : 5; }
    bool LandRow(Board* theBoard, int theRow) { return theBoard->mPlantRow[theRow] != PlantRowType::PLANTROW_DIRT; }

    bool Alive(Zombie* z) { return !z->mDead && !z->IsDeadOrDying(); }
    int Health(Zombie* z) { return z->mBodyHealth + z->mHelmHealth + z->mShieldHealth + z->mFlyingHealth; }

    int ZombieCol(Zombie* z) { return std::clamp(static_cast<int>((z->mPosX + 40.0f - 40.0f) / 80.0f), 0, 8); }

    // ---- plant AI ---------------------------------------------------------------------------------------------
    float ShooterValue(SeedType theSeed)
    {
        switch (theSeed)
        {
        case SeedType::SEED_PEASHOOTER:  return 1.0f;
        case SeedType::SEED_SNOWPEA:     return 1.4f;
        case SeedType::SEED_REPEATER:    return 2.0f;
        case SeedType::SEED_THREEPEATER: return 1.2f;
        case SeedType::SEED_CABBAGEPULT: return 1.0f;
        case SeedType::SEED_KERNELPULT:  return 1.1f;
        case SeedType::SEED_MELONPULT:   return 2.6f;
        case SeedType::SEED_GATLINGPEA:  return 4.0f;
        case SeedType::SEED_PUFFSHROOM:  return 0.4f;   // v4.64: at night
        default:                         return 0.0f;
        }
    }
    bool IsWall(SeedType theSeed) { return theSeed == SeedType::SEED_WALLNUT || theSeed == SeedType::SEED_TALLNUT; }

    float RowDefense(Board* theBoard, int theRow)
    {
        float aDef = 0.0f;
        for (Plant* p : theBoard->mPlants)
        {
            if (p->mDead)
                continue;
            if (p->mRow == theRow)
                aDef += ShooterValue(p->mSeedType);
            else if (p->mSeedType == SeedType::SEED_THREEPEATER && std::abs(p->mRow - theRow) == 1)
                aDef += 1.2f;
        }
        return aDef;
    }

    bool RowHasWall(Board* theBoard, int theRow)
    {
        for (Plant* p : theBoard->mPlants)
            if (!p->mDead && p->mRow == theRow && IsWall(p->mSeedType) && p->mPlantCol >= 5)
                return true;
        return false;
    }

    float RowThreat(Board* theBoard, int theRow)
    {
        float aThreat = 0.0f;
        for (Zombie* z : theBoard->mZombies)
            if (Alive(z) && !z->mMindControlled && z->mRow == theRow && z->mPosX < 820.0f)
                aThreat += Health(z) / 270.0f * (1.0f + std::max(0.0f, 800.0f - z->mPosX) / 500.0f);
        return aThreat;
    }

    int CountSeed(Board* theBoard, SeedType theSeed)
    {
        int n = 0;
        for (Plant* p : theBoard->mPlants)
            if (!p->mDead && p->mSeedType == theSeed)
                n++;
        return n;
    }

    bool Ready(SeedType theSeed) { if (Versus_SeedBanned(theSeed)) return false; auto it = gReady.find(theSeed); return it == gReady.end() || gTick >= it->second; }

    bool TryPlant(Board* theBoard, int theCol, int theRow, SeedType theSeed)
    {
        if (theCol < 0 || theCol > 8 || theRow < 0 || theRow >= NumRows(theBoard) || !Ready(theSeed))
            return false;
        int aCost = Plant::GetCost(theSeed);
        PlantingReason aReason = theBoard->CanPlantAt(theCol, theRow, theSeed);
        // v4.64 (Versus on other lawns): a Lily Pad or a Flower Pot goes under it first
        SeedType aBase = SeedType::SEED_NONE;
        if (aReason == PlantingReason::PLANTING_NOT_ON_WATER && theSeed != SeedType::SEED_POTATOMINE)
            aBase = SeedType::SEED_LILYPAD;
        else if (aReason == PlantingReason::PLANTING_NEEDS_POT)
            aBase = SeedType::SEED_FLOWERPOT;
        if (aBase != SeedType::SEED_NONE)
        {
            if (theBoard->mSunMoney < aCost + Plant::GetCost(aBase) || !TryPlant(theBoard, theCol, theRow, aBase))
                return false;
            aReason = theBoard->CanPlantAt(theCol, theRow, theSeed);
        }
        if (theBoard->mSunMoney < aCost || aReason != PlantingReason::PLANTING_OK)
            return false;
        theBoard->mSunMoney -= aCost;
        Plant* aPlant = theBoard->AddPlant(theCol, theRow, theSeed);
        if (aPlant == nullptr)
            return false;
        theBoard->DoPlantingEffects(theCol, theRow, aPlant);
        gReady[theSeed] = gTick + GetPlantDefinition(theSeed).mRefreshTime;
        gPlanted++;
        return true;
    }

    // an emergency: a zombie close to the house in a lane that can't hold it
    bool PlantEmergency(Board* theBoard)
    {
        Zombie* aWorst = nullptr;
        float aWorstScore = 0.0f;
        for (Zombie* z : theBoard->mZombies)
        {
            if (!Alive(z) || z->mMindControlled || z->mPosX > 700.0f || z->mRow < 0 || z->mRow >= NumRows(theBoard))
                continue;
            float aScore = Health(z) / 270.0f + (700.0f - z->mPosX) / 100.0f - RowDefense(theBoard, z->mRow);
            if (z->mPosX < 260.0f)
                aScore += 6.0f;
            if (aScore > aWorstScore)
            {
                aWorstScore = aScore;
                aWorst = z;
            }
        }
        if (aWorst == nullptr || aWorstScore < 6.0f)
            return false;
        int aRow = aWorst->mRow, aCol = ZombieCol(aWorst);
        // a group (or a Gargantuar) gets a Cherry Bomb, one zombie a Squash, and a far one a Potato Mine
        int aNear = 0;
        for (Zombie* z : theBoard->mZombies)
            if (Alive(z) && !z->mMindControlled && std::abs(z->mRow - aRow) <= 1 && std::abs(z->mPosX - aWorst->mPosX) < 120.0f)
                aNear++;
        if ((aNear >= 3 || Health(aWorst) >= 1500) && theBoard->mSunMoney >= 150)
        {
            for (int dc : { 0, -1, 1 })
                for (int dr : { 0, -1, 1 })
                    if (TryPlant(theBoard, aCol + dc, aRow + dr, SeedType::SEED_CHERRYBOMB))
                        return true;
            if (TryPlant(theBoard, std::max(0, aCol - 1), aRow, SeedType::SEED_JALAPENO))
                return true;
        }
        for (int dc : { 0, -1 })
            if (TryPlant(theBoard, aCol + dc, aRow, SeedType::SEED_SQUASH))
                return true;
        if (aWorst->mPosX > 360.0f && TryPlant(theBoard, aCol - 2, aRow, SeedType::SEED_POTATOMINE))
            return true;
        return false;
    }

    int SunflowerGoal()
    {
        int aBase = gStyle == 0 ? 6 : gStyle == 1 ? 5 : 3;
        return std::min(10, aBase + gTick / 2500);
    }

    int CountSunMakers(Board* theBoard) { return CountSeed(theBoard, SeedType::SEED_SUNFLOWER) + CountSeed(theBoard, SeedType::SEED_SUNSHROOM); }

    bool PlantSunflower(Board* theBoard)
    {
        if (CountSunMakers(theBoard) >= SunflowerGoal())
            return false;
        SeedType aSeed = theBoard->StageIsNight() && !Ready(SeedType::SEED_SUNFLOWER) ? SeedType::SEED_SUNSHROOM : SeedType::SEED_SUNFLOWER;   // v4.64
        int aRows = NumRows(theBoard), aStart = Rand(aRows);
        for (int c = 0; c <= 1; c++)
            for (int i = 0; i < aRows; i++)
                if (TryPlant(theBoard, c, (aStart + i) % aRows, aSeed))
                    return true;
        return false;
    }

    // v4.64: peas hit the roof's slope, so only pults there
    SeedType CheapPult() { return Ready(SeedType::SEED_CABBAGEPULT) ? SeedType::SEED_CABBAGEPULT : SeedType::SEED_KERNELPULT; }

    SeedType CheapShooter()
    {
        if (Ready(SeedType::SEED_PEASHOOTER))
            return SeedType::SEED_PEASHOOTER;
        return Versus_SeedBanned(SeedType::SEED_CABBAGEPULT) ? SeedType::SEED_KERNELPULT : SeedType::SEED_CABBAGEPULT;   // v4.29: Versus bans
    }

    SeedType PickShooter(Board* theBoard, int theRow)
    {
        int aSun = theBoard->mSunMoney;
        if (theBoard->StageHasRoof())
        {
            if (gTick > 9000 && aSun >= 325 && Rand(2) == 0 && Ready(SeedType::SEED_MELONPULT))
                return SeedType::SEED_MELONPULT;
            return Rand(3) == 0 && Ready(SeedType::SEED_KERNELPULT) ? SeedType::SEED_KERNELPULT : CheapPult();
        }
        if (gTick > 7000 && aSun >= 325 && Rand(3) == 0 && theRow > 0 && theRow < NumRows(theBoard) - 1 && Ready(SeedType::SEED_THREEPEATER))
            return SeedType::SEED_THREEPEATER;
        if (gTick > 9000 && aSun >= 300 && Rand(3) == 0 && Ready(SeedType::SEED_MELONPULT))
            return SeedType::SEED_MELONPULT;
        if (aSun >= 200 && Rand(3) != 0 && Ready(SeedType::SEED_REPEATER))
            return SeedType::SEED_REPEATER;
        if (aSun >= 175 && Rand(3) == 0 && Ready(SeedType::SEED_SNOWPEA))
            return SeedType::SEED_SNOWPEA;
        if (Rand(5) == 0 && Ready(SeedType::SEED_KERNELPULT))
            return SeedType::SEED_KERNELPULT;
        return CheapShooter();
    }

    bool PlantDefense(Board* theBoard)
    {
        int aRows = NumRows(theBoard);
        int aBest = -1;
        float aBestScore = -1000.0f;
        // v4.15 (Bubba: "saw a conehead, planted 2 peashooters and a wall nut, and then got overrun from other lanes"):
        // every lane wants a little defense that grows with time, and a lane with zombies wants more, but only a bit
        // more per zombie; a lane with no shooter at all comes first once the zombies are on their way
        float aBase = std::min(4.0f, 1.0f + gTick / 5000.0f);
        bool aAllCovered = true;
        for (int r = 0; r < aRows; r++)
            if (LandRow(theBoard, r) && RowDefense(theBoard, r) <= 0.0f)
                aAllCovered = false;
        for (int r = 0; r < aRows; r++)
        {
            if (!LandRow(theBoard, r))
                continue;
            float aDef = RowDefense(theBoard, r);
            float aScore = std::max(aBase, RowThreat(theBoard, r) * 0.6f) - aDef + Rand(100) / 200.0f;
            if (aDef <= 0.0f && gTick > AUTO_PREP - 1500)
                aScore += 3.0f;
            if (aScore > aBestScore)
            {
                aBestScore = aScore;
                aBest = r;
            }
        }
        if (aBest < 0)
            return false;
        // a wall in front once the lane has some shooters and zombies are coming
        if (aAllCovered && !RowHasWall(theBoard, aBest) && RowDefense(theBoard, aBest) >= 2.0f && RowThreat(theBoard, aBest) > 0.5f)
        {
            SeedType aWall = theBoard->mSunMoney >= 250 && gTick > 8000 ? SeedType::SEED_TALLNUT : SeedType::SEED_WALLNUT;
            for (int c : { 6, 7, 5 })
                if (TryPlant(theBoard, c, aBest, aWall))
                    return true;
        }
        SeedType aSeed = PickShooter(theBoard, aBest);
        if (theBoard->mSunMoney < Plant::GetCost(aSeed) && RowThreat(theBoard, aBest) > 0.0f)
            aSeed = theBoard->StageHasRoof() ? CheapPult() : CheapShooter();   // v4.14: zombies are coming, take what's affordable now
        // v4.64: Puff-shrooms are free at night, so they fill in up front while the sun is saved
        if (theBoard->StageIsNight() && !theBoard->StageHasRoof() && (theBoard->mSunMoney < Plant::GetCost(aSeed) || Rand(4) == 0))
            for (int c : { 5, 4 })
                if (TryPlant(theBoard, c, aBest, SeedType::SEED_PUFFSHROOM))
                    return true;
        if (theBoard->mSunMoney < Plant::GetCost(aSeed))
            return false;   // save up for it
        for (int c = 2; c <= 5; c++)
            if (TryPlant(theBoard, c, aBest, aSeed))
                return true;
        // that lane is full: upgrade a Repeater into a Gatling Pea once there's plenty of sun
        if (theBoard->mSunMoney >= 450 && gTick > 10000)
            for (Plant* p : theBoard->mPlants)
                if (!p->mDead && p->mRow == aBest && p->mSeedType == SeedType::SEED_REPEATER &&
                    TryPlant(theBoard, p->mPlantCol, aBest, SeedType::SEED_GATLINGPEA))
                    return true;
        return false;
    }

    void UpdatePlantAI(Board* theBoard)
    {
        // pick up every sun and coin
        for (Coin* aCoin : theBoard->mCoins)
            if (!aCoin->mDead && !aCoin->mIsBeingCollected && (aCoin->IsSun() || aCoin->IsMoney()))
                aCoin->Collect();
        if (--gThink > 0)
            return;
        gThink = static_cast<int>((30 + Rand(30)) * gThinkScale);
        if (gEmergency && PlantEmergency(theBoard))
            return;
        // v4.14 (Bubba: "they just put sunflowers when the zombies were coming"): no Sunflowers while a lane with
        // zombies in it can't hold them, or while a lane has no shooter once the zombies have started; the sun goes
        // to shooters and walls instead
        bool aDanger = false;
        for (int r = 0; r < NumRows(theBoard); r++)
        {
            if (!LandRow(theBoard, r))
                continue;
            float aThreat = RowThreat(theBoard, r), aDef = RowDefense(theBoard, r);
            if ((aThreat > 0.0f && aThreat > aDef * 1.2f) || (aDef <= 0.0f && gTick > AUTO_PREP - 500))
                aDanger = true;
        }
        int aSunflowers = CountSunMakers(theBoard);
        bool aSunFirst = !aDanger && (aSunflowers < 2 || (gStyle == 0 && Rand(2) == 0) || (gStyle == 1 && Rand(3) == 0));
        if (aSunflowers < 2 && gTick < AUTO_PREP)
            aSunFirst = true;   // the first two before anything comes
        if (aSunFirst && PlantSunflower(theBoard))
            return;
        if (PlantDefense(theBoard))
            return;
        if (!aDanger)
            PlantSunflower(theBoard);
    }

    // ---- zombie AI --------------------------------------------------------------------------------------------
    int WeakRow(Board* theBoard, int theRandomPercent = 40)
    {
        int aRows = NumRows(theBoard), aBest = Rand(aRows);
        if (Rand(100) < theRandomPercent)
            return aBest;   // now and then anywhere, to keep the plants guessing
        float aBestScore = 1e9f;
        for (int r = 0; r < aRows; r++)
        {
            if (!LandRow(theBoard, r))
                continue;
            float aScore = RowDefense(theBoard, r) + (RowHasWall(theBoard, r) ? 1.5f : 0.0f) - RowThreat(theBoard, r) * 0.4f + Rand(100) / 120.0f;
            if (aScore < aBestScore)
            {
                aBestScore = aScore;
                aBest = r;
            }
        }
        return aBest;
    }

    bool SendZombie(Board* theBoard, int theIndex)
    {
        const AutoZombie& aPick = kZombies[theIndex];
        if (gBrains < aPick.mCost)
            return false;
        Zombie* aZombie = theBoard->AddZombieInRow(aPick.mType, WeakRow(theBoard), Zombie::ZOMBIE_WAVE_DEBUG);
        if (aZombie == nullptr)
            return false;
        gBrains -= aPick.mCost;
        gSent++;
        return true;
    }

    int PickZombie()
    {
        int aTotal = 0;
        for (int i = 0; i < kNumZombies; i++)
            if (gTick >= kZombies[i].mFrom)
                aTotal += kZombies[i].mWeight;
        int aRoll = Rand(std::max(1, aTotal));
        for (int i = 0; i < kNumZombies; i++)
            if (gTick >= kZombies[i].mFrom && (aRoll -= kZombies[i].mWeight) < 0)
                return i;
        return 0;
    }

    void UpdateZombieAI(Board* theBoard)
    {
        if (gTick < AUTO_PREP || gPushes >= AUTO_PUSHES)
            return;
        gBrains += 0.025f + 0.000008f * gTick;   // v4.16 (Bubba: "the zombies are too strong"): about 2.5 a second at first, 17 by the end (was 7 to 46)
        // the huge pushes: everything saved up, plus a bonus, at once
        int aPushAt = AUTO_SEND_END * (gPushes + 1) / AUTO_PUSHES;
        if (gTick >= aPushAt)
        {
            gPushes++;
            gBrains += 150.0f * gPushes;   // v4.16: 150 / 300 / 450 (was 400 / 800 / 1200)
            theBoard->mApp->PlaySample(gPushes == AUTO_PUSHES ? SOUND_FINALWAVE : SOUND_HUGE_WAVE);
            theBoard->DisplayAdvice(gPushes == AUTO_PUSHES ? "The zombie AI sends everything it has left!" : "The zombie AI sends a huge wave!",
                MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
            for (int aTries = 0; aTries < 60 && gBrains >= 50.0f; aTries++)
            {
                int i = PickZombie();
                if (!SendZombie(theBoard, i))
                    SendZombie(theBoard, Rand(2));
            }
            if (gPushes == AUTO_PUSHES)
                gBrains = 0.0f;
            gSaveFor = -1;
            return;
        }
        if (--gZThink > 0)
            return;
        gZThink = 60 + Rand(90);
        if (gSaveFor < 0)
            gSaveFor = PickZombie();
        if (SendZombie(theBoard, gSaveFor))
            gSaveFor = -1;
    }

    bool AnyEnemyZombie(Board* theBoard)
    {
        for (Zombie* z : theBoard->mZombies)
            if (Alive(z) && !z->mMindControlled)
                return true;
        return false;
    }

    void ClearZombies(Board* theBoard)
    {
        for (Zombie* z : theBoard->mZombies)
            if (!z->mDead)
                z->DieNoLoot();
        gCleared = true;
    }

    // ---- Football Attack ----------------------------------------------------------------------------------------
    // a team's strength in a lane: the health of its zombies there
    float TeamLane(Board* theBoard, int theTeam, int theRow)
    {
        float aSum = 0.0f;
        for (Zombie* z : theBoard->mZombies)
            if (Alive(z) && z->mRow == theRow && z->mMindControlled == (theTeam == 0))
                aSum += Health(z);
        return aSum;
    }

    int TeamRow(Board* theBoard, int theTeam)
    {
        int aRows = NumRows(theBoard), aBest = Rand(aRows);
        // v4.14 (Bubba: "they rarely attack eachother"): most of the time a team sends its zombie into the lane where
        // the other team's zombies are, the ones closest to scoring first, so the two teams run into each other
        if (Rand(100) < 80)
        {
            float aBestScore = 0.0f;
            int aHit = -1;
            for (Zombie* z : theBoard->mZombies)
            {
                if (!Alive(z) || z->mMindControlled == (theTeam == 0) || z->mRow < 0 || z->mRow >= aRows)
                    continue;
                float aAlong = theTeam == 0 ? 820.0f - z->mPosX : z->mPosX + 60.0f;   // how near it is to our end
                float aScore = Health(z) * 0.2f + aAlong + Rand(120);
                if (aScore > aBestScore)
                {
                    aBestScore = aScore;
                    aHit = z->mRow;
                }
            }
            if (aHit >= 0)
                return aHit;
        }
        int aStyle = Rand(2) == 0 ? gTeamStyle[theTeam] : 2;
        if (aStyle == 2)
            return aBest;
        float aBestScore = aStyle == 0 ? 1e9f : -1.0f;
        for (int r = 0; r < aRows; r++)
        {
            float aScore = TeamLane(theBoard, 1 - theTeam, r) - TeamLane(theBoard, theTeam, r) * 0.5f + Rand(200);
            if (aStyle == 0 ? aScore < aBestScore : aScore > aBestScore)
            {
                aBestScore = aScore;
                aBest = r;
            }
        }
        return aBest;
    }

    void SendFootball(Board* theBoard, int theTeam)
    {
        // what the team can pay for, the bigger the more likely; Gargantuars only after a minute
        std::vector<int> aCan;
        for (int aKind : kFootballKinds)
            if (Football_Cost(aKind) <= gTeamBrains[theTeam] && (aKind != FB_GARG || gTick >= 6000))
                for (int n = 0; n < (aKind == FB_GARG ? 1 : 2); n++)
                    aCan.push_back(aKind);
        if (aCan.empty())
            return;
        if (Rand(3) == 0 && gTeamBrains[theTeam] < 500.0f)
            return;   // saves up for something bigger
        int aKind = aCan[Rand(static_cast<int>(aCan.size()))];
        Zombie* aZombie = Football_Spawn(theBoard, aKind, TeamRow(theBoard, theTeam), Zombie::ZOMBIE_WAVE_DEBUG);
        if (aZombie == nullptr)
            return;
        gTeamBrains[theTeam] -= Football_Cost(aKind);
        if (theTeam == 0)
        {
            // the backward team: hypnotized (without the hypno sound every time), coming in from the house side
            aZombie->mMindControlled = true;
            aZombie->mLastPortalX = -1;
            aZombie->mPosX = -30.0f - Rand(30);
            aZombie->mX = static_cast<int>(aZombie->mPosX);
        }
    }

    void UpdateFootball(Board* theBoard)
    {
        if (gTick < 300)
            return;
        for (int t = 0; t < 2; t++)
        {
            // the team that's behind gets a little more, so a game doesn't run away (a guess)
            float aCatchUp = gScore[t] < gScore[1 - t] ? 0.03f * (gScore[1 - t] - gScore[t]) : 0.0f;
            gTeamBrains[t] += 0.12f + 0.00002f * gTick + aCatchUp;
            if (gTouchFlash[t] > 0)
                gTouchFlash[t]--;
            if (--gTeamThink[t] > 0)
                continue;
            gTeamThink[t] = 70 + Rand(70);
            SendFootball(theBoard, t);
        }
    }

    void Touchdown(Board* theBoard, int theTeam)
    {
        if (gResult != RESULT_PLAYING)
            return;
        gScore[theTeam]++;
        gTouchFlash[theTeam] = 120;
        theBoard->mApp->PlaySample(SOUND_POINTS);
        if (gScore[theTeam] >= AUTO_FOOTBALL_GOAL)
        {
            gResult = theTeam == 0 ? RESULT_BACKWARD : RESULT_FORWARD;
            theBoard->mApp->PlaySample(SOUND_FINALFANFARE);
        }
        else
            theBoard->DisplayAdvice(theTeam == 0 ? "TOUCHDOWN for the backward team!" : "TOUCHDOWN for the forward team!",
                MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    }

    // ---- the result panel ---------------------------------------------------------------------------------------
    Rect PanelRect()  { return Rect(190, 170, 420, 240); }
    Rect AgainRect()  { return Rect(215, 344, 175, 46); }
    Rect MenuRect()   { return Rect(410, 344, 175, 46); }

    void DrawBox(Graphics* g, const Rect& r, const char* theText, bool theOver)
    {
        g->SetColor(theOver ? Color(170, 115, 60) : Color(130, 85, 40));
        g->FillRect(r);
        g->SetColor(Color(60, 35, 15));
        g->DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
        g->DrawRect(r.mX + 1, r.mY + 1, r.mWidth - 3, r.mHeight - 3);
        PvzpDrawString(g, theText, r.mX + r.mWidth / 2, r.mY + r.mHeight / 2 + 8, FONT_HOUSEOFTERROR20, Color(255, 240, 200), DS_ALIGN_CENTER);
    }

    void DrawShadowed(Graphics* g, const std::string& theText, int x, int y, decltype(FONT_HOUSEOFTERROR16) theFont, const Color& theColor)
    {
        PvzpDrawString(g, theText, x + 1, y + 1, theFont, Color(0, 0, 0, 190), DS_ALIGN_CENTER);
        PvzpDrawString(g, theText, x, y, theFont, theColor, DS_ALIGN_CENTER);
    }

    std::string Clock(int theTicks)
    {
        int s = theTicks / 100;
        return std::format("{}:{:02}", s / 60, s % 60);
    }
}

bool AutoBattle_Active()
{
    return IsPvz() || IsFootball();
}

bool AutoBattle_IsFootball()
{
    return IsFootball();
}

void AutoBattle_Reset(Board* theBoard)
{
    gBoard = AutoBattle_Active() ? theBoard : nullptr;
    gTick = 0;
    gResult = RESULT_PLAYING;
    gCleared = false;
    gAction = 0;
    gThink = 100;
    gThinkScale = 1.0f;
    gEmergency = true;
    gReady.clear();
    gPlanted = 0;
    gStyle = Rand(3);
    gBrains = 0.0f;
    gZThink = 0;
    gPushes = 0;
    gSent = 0;
    gSaveFor = -1;
    for (int t = 0; t < 2; t++)
    {
        gScore[t] = 0;
        gTeamBrains[t] = 300.0f;
        gTeamThink[t] = 50 + Rand(60);
        gTeamStyle[t] = Rand(3);
        gTouchFlash[t] = 0;
    }
    if (gBoard && IsPvz())
        theBoard->mSunMoney = 150;
}

void AutoBattle_Update(Board* theBoard)
{
    if (!AutoBattle_Active() || theBoard != gBoard || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    if (gResult != RESULT_PLAYING)
    {
        if (!gCleared)
            ClearZombies(theBoard);
        if (IsPvz())
            for (Coin* aCoin : theBoard->mCoins)
                if (!aCoin->mDead && !aCoin->mIsBeingCollected && aCoin->IsSun())
                    aCoin->Collect();
        return;
    }
    gTick++;
    if (IsFootball())
    {
        theBoard->mSunMoney = 0;
        UpdateFootball(theBoard);
        return;
    }
    UpdatePlantAI(theBoard);
    UpdateZombieAI(theBoard);
    if (gPushes >= AUTO_PUSHES && !AnyEnemyZombie(theBoard))
    {
        gResult = RESULT_PLANTS;
        theBoard->mApp->PlaySample(SOUND_WINMUSIC);
    }
}

bool AutoBattle_ZombiesWon(Board* theBoard, Zombie* theZombie)
{
    if (!AutoBattle_Active() || theBoard != gBoard)
        return false;
    if (theZombie == nullptr)
        return true;
    if (theZombie->mMindControlled)
        return true;   // a backward zombie at the house side (they start there)
    theZombie->DieNoLoot();
    if (IsFootball())
        Touchdown(theBoard, 1);
    else if (gResult == RESULT_PLAYING)
    {
        gResult = RESULT_ZOMBIES;
        theBoard->mApp->PlaySample(SOUND_LOSEMUSIC);
    }
    return true;
}

void AutoBattle_ReachedRight(Zombie* theZombie)
{
    if (IsFootball() && gBoard != nullptr && theZombie->mMindControlled)
        Touchdown(gBoard, 0);
}

void AutoBattle_PlantStep(Board* theBoard, int theTick, float theThink, bool theEmergency)
{
    gTick = theTick;
    gThinkScale = theThink;
    gEmergency = theEmergency;
    UpdatePlantAI(theBoard);
}

int AutoBattle_WeakRow(Board* theBoard, int theRandomPercent)
{
    return WeakRow(theBoard, theRandomPercent);
}

int AutoBattle_TakeAction()
{
    int a = gAction;
    gAction = 0;
    return a;
}

bool AutoBattle_MouseDown(Board* theBoard, int x, int y, int theClickCount)
{
    if (!AutoBattle_Active() || theBoard != gBoard)
        return false;
    if (theBoard->mMenuButton->IsMouseOver())
        return false;   // the game's Menu button still works
    if (theClickCount > 0 && Cheats_ClickSpeedButton(theBoard, x, y))
        return true;
    if (gResult != RESULT_PLAYING && theClickCount > 0)
    {
        if (AgainRect().Contains(x, y))
        {
            theBoard->mApp->PlaySample(SOUND_GRAVEBUTTON);
            gAction = 1;
        }
        else if (MenuRect().Contains(x, y))
        {
            theBoard->mApp->PlaySample(SOUND_TAP);
            gAction = 2;
        }
    }
    return true;   // you only watch
}

void AutoBattle_Draw(Board* theBoard, Graphics* g)
{
    if (!AutoBattle_Active() || theBoard != gBoard)
        return;
    gMouseX = theBoard->mApp->mWidgetManager->mLastMouseX;
    gMouseY = theBoard->mApp->mWidgetManager->mLastMouseY;
    if (IsFootball())
    {
        // the scoreboard, and an end zone stripe at each end
        g->SetColor(Color(200, 60, 230, 60 + (gTouchFlash[0] / 8 % 2) * 80));
        g->FillRect(0, 80, 30, 500);
        g->SetColor(Color(60, 200, 90, 60 + (gTouchFlash[1] / 8 % 2) * 80));
        g->FillRect(770, 80, 30, 500);
        Rect aBoard(255, 6, 290, 44);
        g->SetColor(Color(20, 20, 30, 200));
        g->FillRect(aBoard);
        g->SetColor(Color(255, 255, 255));
        g->DrawRect(aBoard.mX, aBoard.mY, aBoard.mWidth - 1, aBoard.mHeight - 1);
        PvzpDrawString(g, std::format("{}", gScore[0]), 330, 40, FONT_HOUSEOFTERROR28, gTouchFlash[0] ? Color(255, 255, 120) : Color(230, 150, 255), DS_ALIGN_CENTER);
        PvzpDrawString(g, std::format("{}", gScore[1]), 470, 40, FONT_HOUSEOFTERROR28, gTouchFlash[1] ? Color(255, 255, 120) : Color(150, 255, 160), DS_ALIGN_CENTER);
        PvzpDrawString(g, "BACKWARD", 330, 18, FONT_BRIANNETOD12, Color(230, 180, 255), DS_ALIGN_CENTER);
        PvzpDrawString(g, "FORWARD", 470, 18, FONT_BRIANNETOD12, Color(180, 255, 190), DS_ALIGN_CENTER);
        PvzpDrawString(g, std::format("to {}", AUTO_FOOTBALL_GOAL), 400, 34, FONT_BRIANNETOD12, Color(255, 240, 200), DS_ALIGN_CENTER);
    }
    else if (gResult == RESULT_PLAYING)
    {
        std::string aText = gTick < AUTO_PREP ? std::format("AUTO: the zombie AI starts in {}", (AUTO_PREP - gTick + 99) / 100) :
            gPushes >= AUTO_PUSHES ? "AUTO: the zombies have sent everything. Can the plants hold?" :
            std::format("AUTO   zombie brains {}   time {} / {}   huge waves {}/{}", static_cast<int>(gBrains), Clock(gTick - AUTO_PREP), Clock(AUTO_SEND_END - AUTO_PREP), gPushes, AUTO_PUSHES);
        DrawShadowed(g, aText, 400, 581, FONT_HOUSEOFTERROR16, Color(255, 225, 120));
    }

    if (gResult == RESULT_PLAYING)
        return;
    Rect aPanel = PanelRect();
    g->SetColor(Color(0, 0, 0, 120));
    g->FillRect(0, 0, 800, 600);
    g->SetColor(Color(90, 60, 30));
    g->FillRect(aPanel);
    g->SetColor(Color(40, 25, 10));
    g->DrawRect(aPanel.mX, aPanel.mY, aPanel.mWidth - 1, aPanel.mHeight - 1);
    g->DrawRect(aPanel.mX + 2, aPanel.mY + 2, aPanel.mWidth - 5, aPanel.mHeight - 5);
    const char* aTitle = gResult == RESULT_PLANTS ? "PLANTS WIN!" : gResult == RESULT_ZOMBIES ? "ZOMBIES WIN!" :
        gResult == RESULT_BACKWARD ? "BACKWARD TEAM WINS!" : "FORWARD TEAM WINS!";
    Color aColor = gResult == RESULT_ZOMBIES || gResult == RESULT_FORWARD ? Color(150, 255, 140) : gResult == RESULT_BACKWARD ? Color(230, 160, 255) : Color(140, 255, 120);
    if (gResult == RESULT_ZOMBIES)
        aColor = Color(255, 120, 90);
    DrawShadowed(g, aTitle, 400, aPanel.mY + 48, FONT_HOUSEOFTERROR28, aColor);
    std::string aLine1, aLine2;
    if (IsFootball())
    {
        aLine1 = std::format("Final score: {} - {}", gScore[0], gScore[1]);
        aLine2 = std::format("Game time {}", Clock(gTick));
    }
    else
    {
        aLine1 = gResult == RESULT_PLANTS ? "The plant AI held the lawn!" : "The zombie AI ate the brains!";
        aLine2 = std::format("Time {}   Plants planted {}   Zombies sent {}", Clock(gTick), gPlanted, gSent);
    }
    PvzpDrawString(g, aLine1, 400, aPanel.mY + 92, FONT_BRIANNETOD16, Color(255, 240, 200), DS_ALIGN_CENTER);
    PvzpDrawString(g, aLine2, 400, aPanel.mY + 122, FONT_BRIANNETOD12, Color(255, 230, 180), DS_ALIGN_CENTER);
    PvzpDrawString(g, "Every game goes a little differently.", 400, aPanel.mY + 150, FONT_BRIANNETOD12, Color(220, 200, 160), DS_ALIGN_CENTER);
    DrawBox(g, AgainRect(), "WATCH AGAIN", AgainRect().Contains(gMouseX, gMouseY));
    DrawBox(g, MenuRect(), "MENU", MenuRect().Contains(gMouseX, gMouseY));
}
