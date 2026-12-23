// PvZ 1.5 (v4.58): the Skeleton Zombie. See Skeleton.h. The healths and the 7 seconds are Bubba's, the rest are Claude's picks.
#include "Skeleton.h"
#include "Board.h"
#include "Cheats.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include <algorithm>
#include <cmath>

using namespace Sexy;

bool DeepSea_DrawPictureZombie(Zombie* theZombie, Graphics* g, const char* theName, float theScale);   // DeepSea.cpp

static const int SKELETON_HEALTH = 200;       // Bubba
static const int PILE_HEALTH = 500;           // Bubba
static const int PILE_TICKS = 700;            // Bubba: about 7 seconds
static const int SKELETON_FIRST_WAVE = 2;     // from the third wave on
static const int SKELETON_CHANCE = 15;        // % of the Basic Zombies from Moon level 2 on
static const int FALL_TICKS = 14;             // the bones drop
static const int SHAKE_TICKS = 100;           // they rattle before he gets up
static const int RISE_TICKS = 25;
static const int NUM_FRAMES = 12;
static const float LOOP_DISTANCE = 23.0f;     // like the Vampire Zombie's

void Skeleton_Make(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mSkeleton = SKELETON_WALKING;
    theZombie->mSkeletonTimer = 0;
    theZombie->mSkeletonPile = PILE_HEALTH;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = SKELETON_HEALTH;
}

void Skeleton_OnZombieInit(Zombie* theZombie)
{
    if ((Cheats_MoonLevel() < 2 && !Cheats_IsPlantoween()) || theZombie->mZombieType != ZombieType::ZOMBIE_NORMAL || theZombie->mVampire || theZombie->mFromWave < SKELETON_FIRST_WAVE)
        return;
    if (Sexy::Rand(100) < SKELETON_CHANCE)
        Skeleton_Make(theZombie);
}

bool Skeleton_Down(const Zombie* theZombie)
{
    return theZombie->mSkeleton == SKELETON_PILE;
}

static void Rattle(Zombie* theZombie)
{
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_LIMBS_POP);
    theZombie->mApp->AddPvzpParticle(theZombie->mPosX + 60.0f, theZombie->mPosY + 110.0f, theZombie->mRenderOrder + 1, ParticleEffect::PARTICLE_DUST_SQUASH);
}

static void FallApart(Zombie* theZombie)
{
    theZombie->mPossessed = false;   // v4.63: his bones shake the ghost off
    theZombie->StopEating();
    if (theZombie->mIceTrapCounter > 0)
        theZombie->RemoveIceTrap();
    if (theZombie->mButteredCounter > 0)
    {
        theZombie->mButteredCounter = 0;
        theZombie->RemoveButter();
    }
    if (theZombie->mZombieHeight == ZombieHeight::HEIGHT_UP_LADDER)
        theZombie->mZombieHeight = ZombieHeight::HEIGHT_FALLING;
    theZombie->mSkeleton = SKELETON_PILE;
    theZombie->mSkeletonTimer = PILE_TICKS;
    theZombie->mBodyHealth = theZombie->mSkeletonPile;
    theZombie->mBodyMaxHealth = PILE_HEALTH;
    Rattle(theZombie);
}

static void Destroy(Zombie* theZombie)
{
    theZombie->mBodyHealth = theZombie->mSkeletonPile = 0;
    Rattle(theZombie);
    theZombie->DieWithLoot();
}

void Skeleton_Update(Zombie* theZombie)
{
    if (theZombie->mSkeletonTimer <= 0 || theZombie->IsDeadOrDying())
        return;
    theZombie->mSkeletonTimer--;
    if (!Skeleton_Down(theZombie) || theZombie->mSkeletonTimer > 0)
        return;
    theZombie->mSkeletonPile = theZombie->mBodyHealth;   // what the bones have left is kept for next time
    theZombie->mSkeleton = SKELETON_WALKING;
    theZombie->mSkeletonTimer = RISE_TICKS;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = SKELETON_HEALTH;
    Rattle(theZombie);
}

void Skeleton_TakeBodyDamage(Zombie* theZombie, int theDamage)
{
    theZombie->mBodyHealth -= theDamage;
    if (theZombie->mBodyHealth > 0)
        return;
    if (Skeleton_Down(theZombie))
        Destroy(theZombie);
    else
        FallApart(theZombie);   // however hard the hit was: only the pile can be destroyed
}

bool Skeleton_ApplyBurn(Zombie* theZombie)
{
    if (!theZombie->mSkeleton || theZombie->IsDeadOrDying() || theZombie->mZombiePhase != ZombiePhase::PHASE_ZOMBIE_NORMAL)
        return false;
    if (Skeleton_Down(theZombie))
        Destroy(theZombie);
    else
        FallApart(theZombie);
    return true;
}

bool Skeleton_DrawZombie(Zombie* theZombie, Graphics* g)
{
    static const char* kFrames[NUM_FRAMES] = { "skeleton_0", "skeleton_1", "skeleton_2", "skeleton_3", "skeleton_4", "skeleton_5",
        "skeleton_6", "skeleton_7", "skeleton_8", "skeleton_9", "skeleton_10", "skeleton_11" };
    Graphics aG(*g);
    int aTimer = theZombie->mSkeletonTimer;
    if (Skeleton_Down(theZombie))
    {
        int aAge = PILE_TICKS - aTimer;
        if (aAge < FALL_TICKS)
            aG.Translate(0, -40 * (FALL_TICKS - aAge) / FALL_TICKS);
        else if (aTimer < SHAKE_TICKS)
            aG.Translate(aTimer / 3 % 2 ? 2 : -2, 0);
        return DeepSea_DrawPictureZombie(theZombie, &aG, "skeleton_pile", 1.0f);
    }

    int aFrame;
    if (!theZombie->IsOnBoard())
        aFrame = static_cast<int>(theZombie->mApp->mAppCounter / 8);   // the Almanac
    else if (theZombie->mIsEating && !theZombie->IsImmobilizied())
        aFrame = theZombie->mZombieAge / 5;
    else
        aFrame = static_cast<int>(std::floor(-theZombie->mPosX * NUM_FRAMES / LOOP_DISTANCE));
    aFrame = ((aFrame % NUM_FRAMES) + NUM_FRAMES) % NUM_FRAMES;

    if (theZombie->mZombiePhase == ZombiePhase::PHASE_RISING_FROM_GRAVE || aTimer > 0)
        aG.ClipRect(-100, -200, 400, 324);   // nothing below his feet while he comes up
    if (aTimer > 0)
        aG.Translate(0, 70 * aTimer / RISE_TICKS);
    return DeepSea_DrawPictureZombie(theZombie, &aG, kFrames[aFrame], 1.0f);
}
