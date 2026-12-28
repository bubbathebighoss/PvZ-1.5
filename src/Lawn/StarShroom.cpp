// PvZ 1.5 (v4.87): the Star-shroom's Plant Food, his shooting star. See StarShroom.h.
#include "StarShroom.h"
#include "../LawnApp.h"
#include "Board.h"
#include "LongLawn.h"
#include "Plant.h"
#include "Projectile.h"
#include "Zombie.h"
#include "../PvzpLib/PvzpFoley.h"
#include <cmath>

namespace
{
    constexpr float STAR_SPEED = 8.0f;   // pixels a tick (a guess)

    // the most health with everything he wears, anywhere on the screen
    Zombie* Strongest(Board* theBoard, unsigned int theFlags)
    {
        Zombie* aBest = nullptr;
        int aMost = 0;
        for (Zombie* z : theBoard->mZombies)
        {
            if (z->mDead || z->IsDeadOrDying() || !z->mHasHead || !z->EffectedByDamage(theFlags))
                continue;
            Rect aRect = z->GetZombieRect();
            if (aRect.mX >= LawnRight() || aRect.mX + aRect.mWidth <= 0)
                continue;
            int aHealth = z->mBodyHealth + z->mHelmHealth + z->mShieldHealth + z->mFlyingHealth;
            if (aBest == nullptr || aHealth > aMost)
            {
                aBest = z;
                aMost = aHealth;
            }
        }
        return aBest;
    }
}

void StarShroom_FoodTick(Plant* thePlant, int theTick)
{
    // he glows a moment first, then throws it as soon as there's a zombie to throw it at (he waits up to about 2.5 seconds)
    if (theTick < STAR_FOOD_WAIT || thePlant->mPlantFoodCountdown <= STAR_FOOD_AFTER)
        return;
    Board* aBoard = thePlant->mBoard;
    int aFlags = thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY) | 11;   // like a Cattail: flying ones too
    Zombie* aZombie = Strongest(aBoard, static_cast<unsigned int>(aFlags));
    if (aZombie == nullptr)
        return;
    thePlant->mPlantFoodCountdown = STAR_FOOD_AFTER;
    Projectile* aStar = aBoard->AddProjectile(thePlant->mX + 25, thePlant->mY + 15, thePlant->mRenderOrder + 1, thePlant->mRow, ProjectileType::PROJECTILE_STAR);
    aStar->mShootingStar = true;
    aStar->mMotionType = ProjectileMotion::MOTION_HOMING;
    aStar->mDamageRangeFlags = aFlags;
    aStar->mTargetZombieID = aBoard->ZombieGetID(aZombie);
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_THROW);
}

void StarShroom_UpdateShootingStar(Projectile* theStar)
{
    Board* aBoard = theStar->mBoard;
    unsigned int aFlags = static_cast<unsigned int>(theStar->mDamageRangeFlags);
    Zombie* aZombie = aBoard->ZombieTryToGet(theStar->mTargetZombieID);
    if (aZombie == nullptr || aZombie->mDead || !aZombie->EffectedByDamage(aFlags))
    {
        aZombie = Strongest(aBoard, aFlags);   // somebody else got him first: on to the next strongest
        if (aZombie == nullptr)
        {
            theStar->Die();
            return;
        }
        theStar->mTargetZombieID = aBoard->ZombieGetID(aZombie);
    }
    Rect aRect = aZombie->GetZombieRect();
    float aX = aRect.mX + aRect.mWidth / 2.0f - (theStar->mPosX + theStar->mWidth / 2.0f);
    float aY = aRect.mY + aRect.mHeight / 2.0f - (theStar->mPosY + theStar->mHeight / 2.0f);
    float aAway = std::sqrt(aX * aX + aY * aY);
    bool aHit = aAway <= STAR_SPEED * 2.0f;
    if (!aHit)
    {
        theStar->mVelX = aX / aAway * STAR_SPEED;
        theStar->mVelY = aY / aAway * STAR_SPEED;
        theStar->mPosX += theStar->mVelX;
        theStar->mPosY += theStar->mVelY;
        theStar->mShadowY += theStar->mVelY;
    }
    theStar->mX = static_cast<int>(theStar->mPosX);
    theStar->mY = static_cast<int>(theStar->mPosY);
    theStar->mRow = aHit ? aZombie->mRow : aBoard->PixelToGridYKeepOnBoard(theStar->mPosX, theStar->mPosY);
    if (aHit)
    {
        aBoard->ShakeBoard(1, -2);
        theStar->DoImpact(aZombie);
    }
}
