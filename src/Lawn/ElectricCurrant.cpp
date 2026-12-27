// PvZ 1.5 (v5.56): see ElectricCurrant.h. The damage, the half tile and the 1.5 seconds are Bubba's, 150 sun and 10 seconds are
// PvZ 2's, the rest are Claude's picks.
#include "ElectricCurrant.h"
#include "Board.h"
#include "ChardGuard.h"
#include "CopperReed.h"
#include "ElectricPea.h"
#include "Families.h"
#include "LightningReed.h"
#include "MortarZapper.h"
#include "Plant.h"
#include "Primal.h"
#include "VoltShroom.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <unordered_map>
#include <vector>

using namespace Sexy;

namespace
{
    constexpr int   FENCE_TICKS = 50;
    constexpr int   FENCE_DAMAGE = 20;          // twice a second: 40 a second (Bubba)
    constexpr int   FENCE_HALF = 12;            // how wide a fence between two lanes is, to each side
    constexpr int   BURST_TICKS = 150;          // 1.5 seconds (Bubba)
    constexpr int   BURST_DAMAGE = 48;          // Bubba
    constexpr float PUSH_BACK = 40.0f;          // half a tile (Bubba)
    constexpr int   FENCE_PUSH = 10, FENCE_LANE = 5;     // percent, each time
    constexpr int   BURST_PUSH = 33, BURST_LANE = 17;
    constexpr int   FOOD_EVERY = 15;            // Plant Food: 20 rounds in 3 seconds
    constexpr int   FOOD_DAMAGE = 40;
    constexpr int   MINT_STRIKES = 5;
    constexpr int   MINT_DAMAGE = 300;
    constexpr float BALL_X = 44.0f, BALL_Y = 28.0f;      // the middle of the berry in his picture

    // when a fence last hurt each zombie: one in two fences at once, or on a post between two, is hurt once
    std::unordered_map<ZombieID, int> gFenceHit;

    float BallX(const Plant* thePlant) { return thePlant->mX + BALL_X; }
    float BallY(const Plant* thePlant) { return thePlant->mY + BALL_Y; }

    // a frozen or buttered one has no power
    bool HasPower(const Plant* thePlant)
    {
        return !thePlant->mDead && ElectricCurrant_Is(thePlant) && thePlant->mJellyFreeze <= 0 && thePlant->mButtered <= 0 &&
            thePlant->mOnBungeeState != PlantOnBungeeState::GETTING_GRABBED_BY_BUNGEE;
    }

    // The next Electric Currant to the right in his row, or down in his column: each fence belongs to its left or top post
    Plant* NextPost(const Plant* thePlant, bool theDown)
    {
        if (!HasPower(thePlant))
            return nullptr;
        Plant* aNext = nullptr;
        for (Plant* p : thePlant->mBoard->mPlants)
        {
            if (p == thePlant || p->mSandboxHypno != thePlant->mSandboxHypno || !HasPower(p))
                continue;
            if (theDown ? (p->mPlantCol != thePlant->mPlantCol || p->mRow <= thePlant->mRow) : (p->mRow != thePlant->mRow || p->mPlantCol <= thePlant->mPlantCol))
                continue;
            if (aNext == nullptr || (theDown ? p->mRow < aNext->mRow : p->mPlantCol < aNext->mPlantCol))
                aNext = p;
        }
        return aNext;
    }

    // the zombies between theLeft and theRight in these lanes
    std::vector<Zombie*> ZombiesIn(Plant* thePlant, int theLeft, int theRight, int theTop, int theBottom, int theAtLeast)
    {
        std::vector<Zombie*> aHits;
        for (Zombie* z : thePlant->mBoard->mZombies)
        {
            bool aAnyRow = z->mZombieType == ZombieType::ZOMBIE_BOSS || z->mSkyDragon;
            if (z->mDead || z->IsDeadOrDying() || !z->IsOnBoard() || (!aAnyRow && (z->mRow < theTop || z->mRow > theBottom)) ||
                !z->EffectedByDamage(thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY)))
                continue;
            Rect aRect = z->GetZombieRect();
            if (std::min(aRect.mX + aRect.mWidth, theRight) - std::max(aRect.mX, theLeft) >= theAtLeast)
                aHits.push_back(z);
        }
        return aHits;
    }

    bool LaneOpen(const Zombie* theZombie, int theRow)   // the same rule as a Garlic's
    {
        Board* aBoard = theZombie->mBoard;
        return aBoard->RowCanHaveZombies(theRow) &&
            (aBoard->mPlantRow[theRow] == PlantRowType::PLANTROW_POOL) == (aBoard->mPlantRow[theZombie->mRow] == PlantRowType::PLANTROW_POOL);
    }

    // half a tile back, and maybe one lane up or down. Nobody a Chard Guard can't throw (Gargantuars, bosses, flyers...)
    void Shove(Plant* thePlant, Zombie* z, int thePushChance, int theLaneChance)
    {
        bool aPush = Sexy::Rand(100) < thePushChance, aLane = Sexy::Rand(100) < theLaneChance;
        if ((!aPush && !aLane) || z->IsDeadOrDying() || z->mJurassicBully || z->mAllOut != 0 || !ChardGuard_CanBeMoved(thePlant, z))
            return;
        if (aPush)
            z->mPosX = thePlant->mSandboxHypno ? z->mPosX - PUSH_BACK : std::max(z->mPosX, std::min(z->mPosX + PUSH_BACK, LawnRight() + 40.0f));
        if (aLane && !z->mYuckyFace)
        {
            int aWay = Sexy::Rand(2) == 0 ? 1 : -1;
            if (!LaneOpen(z, z->mRow + aWay))
                aWay = -aWay;
            if (LaneOpen(z, z->mRow + aWay))
                z->SetRow(z->mRow + aWay);   // he walks over there, like after a Garlic
        }
        if (z->mIsEating)
            z->StopEating();
    }

    void FencePulse(Plant* thePlant, Plant* theOther, bool theDown, int theTicks)
    {
        int aNow = thePlant->mBoard->mMainCounter;
        int aLeft = static_cast<int>(BallX(thePlant)) - (theDown ? FENCE_HALF : 0);
        int aRight = static_cast<int>(BallX(theOther)) + (theDown ? FENCE_HALF : 0);
        int aDamage = FENCE_DAMAGE * std::max(Electric_Times(thePlant), Electric_Times(theOther));
        bool aHurt = false;
        for (Zombie* z : ZombiesIn(thePlant, aLeft, aRight, thePlant->mRow, theOther->mRow, 1))
        {
            ZombieID aID = thePlant->mBoard->ZombieGetID(z);
            auto aLast = gFenceHit.find(aID);
            if (z->mDead || (aLast != gFenceHit.end() && aNow >= aLast->second && aNow - aLast->second < theTicks - 5))
                continue;
            gFenceHit[aID] = aNow;
            z->TakeDamage(aDamage, 0U);
            Shove(thePlant, z, FENCE_PUSH, FENCE_LANE);
            aHurt = true;
        }
        if (aHurt)
            thePlant->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);   // a short tick
        std::erase_if(gFenceHit, [aNow](const auto& h) { return aNow < h.second || aNow - h.second > 200; });
    }
}

bool ElectricCurrant_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_ELECTRIC_CURRANT);
}

void ElectricCurrant_Setup(Plant* thePlant)
{
    thePlant->mLaunchCounter = FENCE_TICKS;
    thePlant->mElecShots = 0;   // ticks until his next burst
}

void ElectricCurrant_Update(Plant* thePlant)
{
    int aSpeed = Electric_Times(thePlant);   // a Fila-mint: twice as fast, and twice the damage

    thePlant->mLaunchCounter -= aSpeed;
    if (thePlant->mLaunchCounter <= 0)
    {
        thePlant->mLaunchCounter = FENCE_TICKS;
        for (bool aDown : { false, true })
            if (Plant* aOther = NextPost(thePlant, aDown))
                FencePulse(thePlant, aOther, aDown, FENCE_TICKS / aSpeed);
    }

    if (thePlant->mElecShots > 0)
        thePlant->mElecShots -= aSpeed;
    if (thePlant->mElecShots > 0)
        return;
    std::vector<Zombie*> aHits = ZombiesIn(thePlant, thePlant->mX, thePlant->mX + 80, thePlant->mRow, thePlant->mRow, 10);
    if (aHits.empty())
        return;
    thePlant->mElecShots = BURST_TICKS;
    for (Zombie* z : aHits)
        for (int i = 0; i < 2; i++)
            LightningReed_BoltTo(BallX(thePlant), BallY(thePlant), z, BOLT_RED);
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);
    for (Zombie* z : aHits)
        if (!z->mDead)
        {
            z->TakeDamage(BURST_DAMAGE * aSpeed, 0U);
            Shove(thePlant, z, BURST_PUSH, BURST_LANE);
        }
}

// Plant Food: 3 seconds of electricity to all four sides, his whole row and his whole column
void ElectricCurrant_FoodTick(Plant* thePlant, int theTick)
{
    if (theTick % FOOD_EVERY != 0 || thePlant->mBoard == nullptr)
        return;
    std::vector<Zombie*> aHits = ZombiesIn(thePlant, 0, LawnRight(), thePlant->mRow, thePlant->mRow, 1);
    for (Zombie* z : ZombiesIn(thePlant, thePlant->mX, thePlant->mX + 80, 0, LawnRows() - 1, 10))
        if (std::find(aHits.begin(), aHits.end(), z) == aHits.end())
            aHits.push_back(z);
    for (Zombie* z : aHits)
        if (!z->mDead)
            z->TakeDamage(FOOD_DAMAGE * Electric_Times(thePlant), 0U);
    if (theTick % (FOOD_EVERY * 4) == 0)
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);
}

void ElectricCurrant_Draw(Board* theBoard, Graphics* g)
{
    for (Plant* p : theBoard->mPlants)
    {
        if (!HasPower(p))
            continue;
        unsigned int aSeed = static_cast<unsigned int>(theBoard->mMainCounter / 5) * 977u + static_cast<unsigned int>(p->mPlantCol * 31 + p->mRow * 7);
        for (bool aDown : { false, true })
            if (Plant* aOther = NextPost(p, aDown))
                for (unsigned int i = 0; i < 2; i++)
                    LightningReed_DrawJagged(g, BallX(p), BallY(p), BallX(aOther), BallY(aOther), aSeed + i * 5003u + (aDown ? 101u : 0u), i == 0 ? 235 : 130, BOLT_RED);
        if (p->mPlantFoodCountdown > 0)
        {
            const float aX = BallX(p), aY = BallY(p);
            const float kEnds[4][2] = { { 0.0f, aY }, { static_cast<float>(LawnRight()), aY }, { aX, 85.0f }, { aX, LawnBottom() - 20.0f } };
            for (unsigned int i = 0; i < 4; i++)
                for (unsigned int k = 0; k < 2; k++)
                    LightningReed_DrawJagged(g, aX, aY + (k == 0 ? 0.0f : 6.0f), kEnds[i][0], kEnds[i][1], aSeed + i * 311u + k * 7001u, 245, BOLT_RED);
        }
    }
}

// ---- The electric plants ---------------------------------------------------------------------

bool Electric_Is(const Plant* thePlant)
{
    return LightningReed_Is(thePlant) || Zaptail_Is(thePlant) || VoltShroom_Is(thePlant) || CopperReed_Is(thePlant) || MortarZapper_Is(thePlant) ||
        ElectricCurrant_Is(thePlant) || ElectricPea_Is(thePlant) || Primal_Is(thePlant, SeedType::SEED_ELECTRIC_CATTAIL) || Primal_Is(thePlant, SeedType::SEED_GIGA_CATTAIL);
}

int Electric_Times(Plant* thePlant)
{
    return Electric_Is(thePlant) && Family_IsBoosted(thePlant) ? 2 : 1;
}

void Electric_ExtraTick(Plant* thePlant)
{
    if (ElectricCurrant_Is(thePlant))
        return;   // he counts for himself
    if (CopperReed_Is(thePlant))
    {
        if (thePlant->mGrabWait > 1)
            thePlant->mGrabWait--;
        return;
    }
    if (thePlant->mLaunchRate > 0 && thePlant->mLaunchCounter > 1)
        thePlant->mLaunchCounter--;
    if (MortarZapper_Is(thePlant) && thePlant->mElecShots > 1)
        thePlant->mElecShots--;   // his zaps have a clock of their own
}

void Electric_UpdateNear(Plant* thePlant)
{
    if (thePlant->mIsAsleep || thePlant->mBoard->mMainCounter % 2 != 0 || !Electric_Is(thePlant) || ElectricCurrant_Is(thePlant))
        return;
    for (const Plant* p : thePlant->mBoard->mPlants)
        if (std::abs(p->mPlantCol - thePlant->mPlantCol) <= 1 && std::abs(p->mRow - thePlant->mRow) <= 1 &&
            p->mSandboxHypno == thePlant->mSandboxHypno && HasPower(p))
        {
            Electric_ExtraTick(thePlant);   // every 2nd tick: 1.5 times as fast (two of them don't add up)
            return;
        }
}

void Electric_MintStrikes(Board* theBoard, Plant* theMint)
{
    std::vector<Zombie*> aPicks = ZombiesIn(theMint, 0, LawnRight(), 0, LawnRows() - 1, 1);
    for (int i = 0; i < MINT_STRIKES && !aPicks.empty(); i++)
    {
        int aPick = Sexy::Rand(static_cast<int>(aPicks.size()));
        Zombie* z = aPicks[aPick];
        aPicks.erase(aPicks.begin() + aPick);
        if (z->mDead)
            continue;
        float aX = z->GetZombieRect().mX + z->GetZombieRect().mWidth / 2.0f;
        for (int k = -1; k <= 1; k++)
            LightningReed_BoltTo(aX + 20.0f + k * 5.0f, -10.0f, z, BOLT_BLUE);
        z->TakeDamage(MINT_DAMAGE, 1U << DAMAGE_BYPASSES_SHIELD);
    }
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_THUNDER);
}
