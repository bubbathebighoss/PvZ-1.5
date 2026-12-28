// PvZ 1.5 (v5.56): see ElectricCurrant.h. The damage, the half tile and the 1.5 seconds are Bubba's, 150 sun and 10 seconds are
// PvZ 2's, the rest are Claude's picks.
#include "ElectricCurrant.h"
#include "Board.h"
#include "ChardGuard.h"
#include "CopperReed.h"
#include "ElectricPea.h"
#include "Families.h"
#include "LightningReed.h"
#include "ModArt.h"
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
#include "graphics/MemoryImage.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <memory>
#include <string>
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

    // v5.60 (Bubba): the tiles where electric plants are boosted: the 3x3 around every Electric Currant with power, and the
    // 3x3 around every tile his fences go over. [1] is for hypnotized ones. Made new once a tick.
    bool gBoostTiles[2][MAX_LAWN_COLS][MAX_LAWN_ROWS];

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

    void MarkBoost(bool theHypno, int theLeft, int theTop, int theRight, int theBottom)   // and one tile around it
    {
        for (int c = std::max(theLeft - 1, 0); c <= std::min(theRight + 1, MAX_LAWN_COLS - 1); c++)
            for (int r = std::max(theTop - 1, 0); r <= std::min(theBottom + 1, MAX_LAWN_ROWS - 1); r++)
                gBoostTiles[theHypno ? 1 : 0][c][r] = true;
    }

    void MakeBoostTiles(Board* theBoard)
    {
        static Board* sBoard = nullptr;
        static int sCounter = -1;
        if (sBoard == theBoard && sCounter == theBoard->mMainCounter)
            return;
        sBoard = theBoard;
        sCounter = theBoard->mMainCounter;
        std::fill_n(&gBoostTiles[0][0][0], 2 * MAX_LAWN_COLS * MAX_LAWN_ROWS, false);
        for (Plant* p : theBoard->mPlants)
        {
            if (!HasPower(p))
                continue;
            MarkBoost(p->mSandboxHypno, p->mPlantCol, p->mRow, p->mPlantCol, p->mRow);
            for (bool aDown : { false, true })
                if (Plant* aOther = NextPost(p, aDown))
                    MarkBoost(p->mSandboxHypno, p->mPlantCol, p->mRow, aOther->mPlantCol, aOther->mRow);
        }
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
    int aTimes = Electric_Times(thePlant);   // a Fila-mint: twice as fast, and twice the damage
    int aSpeed = aTimes + (thePlant->mPowered ? 1 : 0);   // v5.60: lightning struck him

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
            z->TakeDamage(BURST_DAMAGE * aTimes, 0U);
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
    if (thePlant->mLaunchRate > 0 && thePlant->mLaunchCounter > 1 && !Primal_IsSpikeMark(thePlant, thePlant->mLaunchCounter - 1))
        thePlant->mLaunchCounter--;   // (never past the tick a Cattail's next spike goes off at)
    if (MortarZapper_Is(thePlant) && thePlant->mElecShots > 1)
        thePlant->mElecShots--;   // his zaps have a clock of their own
}

void Electric_UpdateNear(Plant* thePlant)
{
    thePlant->mElecNear = false;
    if (!Electric_Is(thePlant))
        return;
    if (!ElectricCurrant_Is(thePlant) && thePlant->mPlantCol >= 0 && thePlant->mPlantCol < MAX_LAWN_COLS && thePlant->mRow >= 0 && thePlant->mRow < MAX_LAWN_ROWS)
    {
        MakeBoostTiles(thePlant->mBoard);
        thePlant->mElecNear = gBoostTiles[thePlant->mSandboxHypno ? 1 : 0][thePlant->mPlantCol][thePlant->mRow];
    }
    if (thePlant->mIsAsleep)
        return;
    if (thePlant->mElecNear && thePlant->mBoard->mMainCounter % 2 == 0)
        Electric_ExtraTick(thePlant);   // every 2nd tick: 1.5 times as fast (two Currants don't add up)
    if (thePlant->mPowered && !LightningReed_Is(thePlant) && !Zaptail_Is(thePlant))
        Electric_ExtraTick(thePlant);   // v5.60: twice as fast (those two count double in LightningReed_Update)
}

void Electric_PowerUp(Plant* thePlant, int theTicks)
{
    if (thePlant->mPowered && thePlant->mPowerTicks == 0)
        return;   // for good already
    thePlant->mPowered = true;
    thePlant->mPowerTicks = theTicks == 0 ? 0 : std::max(thePlant->mPowerTicks, theTicks);
    thePlant->mEatenFlashCountdown = std::max(thePlant->mEatenFlashCountdown, 25);
}

void Electric_UpdatePower(Plant* thePlant)
{
    if (thePlant->mPowerTicks > 0 && --thePlant->mPowerTicks == 0)
        thePlant->mPowered = false;
}

// The same picture in red. Made from the colors of the real one the first time it's needed, so there are no files for it.
Image* Electric_RedPicture(const char* theArt)
{
    Image* aSource = ModArt_Get(theArt);
    if (aSource == nullptr)
        return nullptr;
    static std::unordered_map<std::string, std::unique_ptr<MemoryImage>> sRed;
    std::unique_ptr<MemoryImage>& aRed = sRed[theArt];
    if (!aRed)
    {
        auto* aFrom = static_cast<MemoryImage*>(aSource);
        const uint32_t* aSrc = aFrom->GetBits();
        int aCount = aFrom->mWidth * aFrom->mHeight;
        aRed = std::make_unique<MemoryImage>();
        aRed->mBits = std::make_unique<uint32_t[]>(aCount + 1);
        aRed->mWidth = aFrom->mWidth;
        aRed->mHeight = aFrom->mHeight;
        aRed->mHasTrans = true;
        aRed->mHasAlpha = true;
        for (int i = 0; i < aCount; i++)
        {
            int r = (aSrc[i] >> 16) & 255, g = (aSrc[i] >> 8) & 255, b = aSrc[i] & 255;
            int aHigh = std::max({ r, g, b }), aLow = std::min({ r, g, b });
            // white eyes and teeth and black lines stay; the more color a spot has, the redder it gets
            int aColor = aHigh > 0 ? std::min(256, (aHigh - aLow) * 640 / aHigh) : 0;
            int aLight = (r * 3 + g * 5 + b) / 9;
            int aToR = std::min(255, aHigh * 21 / 20), aToG = aLight * 7 / 20, aToB = aLight * 6 / 20;
            r += (aToR - r) * aColor / 256;
            g += (aToG - g) * aColor / 256;
            b += (aToB - b) * aColor / 256;
            aRed->mBits[i] = (aSrc[i] & 0xFF000000u) | (r << 16) | (g << 8) | b;
        }
        aRed->mBits[aCount] = Sexy::MEMORYCHECK_ID;
        aRed->mBitsChangedCount++;
    }
    return aRed.get();
}

Image* Electric_Look(const Plant* thePlant, const char* theArt)
{
    // a Lightning Reed has Bubba's own picture for it (LightningReed_Art)
    bool aRed = (thePlant->mPowered || thePlant->mElecNear) && !thePlant->mIsAsleep && Electric_Is(thePlant) && !LightningReed_Is(thePlant);
    return aRed ? Electric_RedPicture(theArt) : ModArt_Get(theArt);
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
