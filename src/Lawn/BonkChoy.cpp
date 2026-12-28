#include "BonkChoy.h"
#include "Board.h"
#include "Cheats.h"
#include "Families.h"
#include "Forest.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "Zombie.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpFoley.h"
#include <algorithm>
#include <cstdlib>

using namespace Sexy;

static const int PUNCH_TICKS = 36;             // 0.36 seconds (Bubba)
static const int PUNCH_DAMAGE = 20;            // a pea's (a guess)
static const int REACH = 65;                   // past the edge of his tile, both ways (a guess)
static const int FOOD_TICKS = 300;
static const int FOOD_PUNCH_TICKS = 12;
static const int FOOD_PUNCH_DAMAGE = 75;       // 25 rounds of it: 1875 each

bool BonkChoy_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_BONK_CHOY);
}

const char* BonkChoy_Art(const Plant* thePlant)
{
    static const char* kIdle[12] = { "bonk_choy_0", "bonk_choy_1", "bonk_choy_2", "bonk_choy_3", "bonk_choy_4", "bonk_choy_5",
        "bonk_choy_6", "bonk_choy_7", "bonk_choy_8", "bonk_choy_9", "bonk_choy_10", "bonk_choy_11" };
    static const char* kRight[3] = { "bonk_choy_right_0", "bonk_choy_right_1", "bonk_choy_right_2" };
    static const char* kLeft[3] = { "bonk_choy_left_0", "bonk_choy_left_1", "bonk_choy_left_2" };

    if (thePlant->mBoard != nullptr && thePlant->mStateCountdown > 0)
    {
        const char* const* aPunch = thePlant->mTargetX < 0 ? kLeft : kRight;
        if (thePlant->mPlantFoodCountdown > 0)
            return aPunch[thePlant->mStateCountdown > FOOD_PUNCH_TICKS / 2 ? 2 : 1];
        int aTicks = PUNCH_TICKS - thePlant->mStateCountdown;   // since the punch landed
        if (aTicks < 2)
            return aPunch[1];
        if (aTicks < 10)
            return aPunch[2];
        if (aTicks < 14)
            return aPunch[1];
        if (aTicks < 18)
            return aPunch[0];
    }
    int aCounter = static_cast<int>(thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41 + 100;
    return kIdle[(aCounter / 10) % 12];
}

static bool CanPunch(Plant* thePlant, Zombie* theZombie, int theRows)
{
    if (theZombie->mDead || !theZombie->IsOnBoard() || Forest_ZombieHidden(thePlant, theZombie))
        return false;
    bool aAnyRow = theZombie->mZombieType == ZombieType::ZOMBIE_BOSS || theZombie->mSkyDragon;
    if (!aAnyRow && std::abs(theZombie->mRow - thePlant->mRow) > theRows)
        return false;
    if (!theZombie->EffectedByDamage(thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY)))
        return false;
    Rect aRect = theZombie->GetZombieRect();
    return aRect.mX <= thePlant->mX + 80 + REACH && aRect.mX + aRect.mWidth >= thePlant->mX - REACH;
}

static int MiddleOff(const Plant* thePlant, Zombie* theZombie)   // < 0 = behind him
{
    Rect aRect = theZombie->GetZombieRect();
    return aRect.mX + aRect.mWidth / 2 - (thePlant->mX + 40);
}

void BonkChoy_Update(Plant* thePlant)
{
    Board* aBoard = thePlant->mBoard;
    if (aBoard == nullptr)
        return;
    if (Family_IsBoosted(thePlant) && thePlant->mStateCountdown > 1)
        thePlant->mStateCountdown--;   // an Enforce-mint: twice as fast
    if (thePlant->mStateCountdown > 0)
        return;

    if (thePlant->mPlantFoodCountdown > 0)
    {
        // left, right, left, right; everyone around him gets hit
        thePlant->mTargetX = thePlant->mTargetX < 0 ? 1 : -1;
        thePlant->mStateCountdown = FOOD_PUNCH_TICKS;
        bool aHit = false;
        for (Zombie* aZombie : aBoard->mZombies)
        {
            if (!CanPunch(thePlant, aZombie, 1))
                continue;
            aZombie->TakeDamage(FOOD_PUNCH_DAMAGE, 0U);
            aHit = true;
        }
        thePlant->mApp->PlayFoley(aHit ? FoleyType::FOLEY_SPLAT : FoleyType::FOLEY_THROW);
        return;
    }

    Zombie* aTarget = nullptr;
    int aBest = 0;
    for (Zombie* aZombie : aBoard->mZombies)
    {
        if (!CanPunch(thePlant, aZombie, 0))
            continue;
        int aOff = std::abs(MiddleOff(thePlant, aZombie));
        if (aTarget == nullptr || aOff < aBest)
        {
            aTarget = aZombie;
            aBest = aOff;
        }
    }
    if (aTarget != nullptr)
    {
        thePlant->mTargetX = MiddleOff(thePlant, aTarget) < 0 ? -1 : 1;
        thePlant->mStateCountdown = PUNCH_TICKS;
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
        aTarget->TakeDamage(PUNCH_DAMAGE, 0U);
        return;
    }
    if (Plant* aEnemy = Cheats_ChomperEnemyPlant(thePlant))   // a hypnotized plant in front of him
    {
        thePlant->mTargetX = 1;
        thePlant->mStateCountdown = PUNCH_TICKS;
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
        aEnemy->mPlantHealth -= PUNCH_DAMAGE;
        aEnemy->mEatenFlashCountdown = std::max(aEnemy->mEatenFlashCountdown, 25);
    }
}

void BonkChoy_PlantFood(Plant* thePlant)
{
    thePlant->mPlantFoodCountdown = FOOD_TICKS;
    thePlant->mStateCountdown = 0;
}
