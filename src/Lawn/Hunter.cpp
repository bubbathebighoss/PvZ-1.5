// PvZ 1.5 (v4.47): the Hunter Zombie. See Hunter.h. Numbers are guesses, except the 13 seconds (Bubba).
#include "Hunter.h"
#include "Board.h"
#include "Challenge.h"
#include "Cheats.h"
#include "Plant.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpParticle.h"
#include "graphics/Graphics.h"
#include <cmath>

using namespace Sexy;

bool DeepSea_DrawPictureZombie(Zombie* theZombie, Graphics* g, const char* theName, float theScale);   // DeepSea.cpp

enum HunterState
{
    HUNTER_NONE,
    HUNTER_RIFLE,
    HUNTER_BARE      // a Magnet-shroom took it: a normal zombie from here on
};

static const int HUNTER_HEALTH = 600;         // a Basic Zombie has 270
static const int HUNTER_LEVEL = 5;            // Bubba: Forest 5
static const int HUNTER_FIRST_WAVE = 2;       // from the third wave on
static const int HUNTER_CHANCE = 12;          // % of the level's Basic Zombies
static const int SHOT_DAMAGE = 2000;          // a Wall-nut has 4000, most plants 300
static const int FIRST_SHOT = 400;            // ticks on the lawn before the first one
static const int SHOT_WAIT_MIN = 1200;        // about 13 seconds from one shot to the next, with the aiming
static const int SHOT_WAIT_MAX = 1300;
static const int AIM_TICKS = 80;              // he stands still this long...
static const int FIRE_AT = 25;                // ...and shoots with this many left
static const int FLASH_TICKS = 8;
static const int NUM_FRAMES = 13;
static const float LOOP_DISTANCE = 23.0f;     // his picture loops once in this many px, like the Leaf Blower's
static const float MUZZLE_X = -26.0f, MUZZLE_Y = 58.0f;   // the end of the barrel, from his corner

void Hunter_Make(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mHunter = HUNTER_RIFLE;
    theZombie->mHunterTimer = FIRST_SHOT;
    theZombie->mHunterAim = 0;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = HUNTER_HEALTH;
}

void Hunter_OnZombieInit(Zombie* theZombie)
{
    if (Cheats_ForestLevel() < HUNTER_LEVEL || theZombie->mZombieType != ZombieType::ZOMBIE_NORMAL ||
        theZombie->mFromWave < HUNTER_FIRST_WAVE || theZombie->mLeafBlower || theZombie->mLumberjack)
        return;
    if (Sexy::Rand(100) < HUNTER_CHANCE)
        Hunter_Make(theZombie);
}

bool Hunter_Busy(const Zombie* theZombie)
{
    return theZombie->mHunterAim > 0;
}

bool Hunter_EatPlant(Zombie* theZombie)
{
    if (!Hunter_Busy(theZombie))
        return false;
    if (theZombie->mIsEating)
        theZombie->StopEating();
    return true;
}

// The plant closest to the zombies in his lane, as long as he hasn't walked past it
static Plant* FrontPlant(Zombie* theZombie)
{
    Board* aBoard = theZombie->mBoard;
    Plant* aFront = nullptr;
    for (Plant* aPlant : aBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->mSquished || aPlant->mRow != theZombie->mRow || aPlant->mSandboxHypno ||
            aPlant->mState == PlantState::STATE_DOINGSPECIAL || aPlant->mX > theZombie->mPosX + 40.0f ||
            !theZombie->CanTargetPlant(aPlant, ZombieAttackType::ATTACKTYPE_CHEW))
            continue;
        if (aFront == nullptr || aPlant->mPlantCol > aFront->mPlantCol)
            aFront = aPlant;
    }
    return aFront;
}

// Hypnotized he hunts zombies: the closest one ahead of him
static Zombie* FrontZombie(Zombie* theZombie)
{
    Zombie* aFront = nullptr;
    for (Zombie* aOther : theZombie->mBoard->mZombies)
        if (!aOther->mDead && aOther->mRow == theZombie->mRow && !aOther->mMindControlled && !aOther->IsDeadOrDying() &&
            aOther->mPosX > theZombie->mPosX && aOther->mPosX < 780.0f + LawnExtra() && aOther->EffectedByDamage(1U) &&
            (aFront == nullptr || aOther->mPosX < aFront->mPosX))
            aFront = aOther;
    return aFront;
}

static void Shoot(Zombie* theZombie)
{
    Board* aBoard = theZombie->mBoard;
    LawnApp* aApp = theZombie->mApp;
    aApp->PlaySample(SOUND_POTATO_MINE);
    if (theZombie->mMindControlled)
    {
        if (Zombie* aPrey = FrontZombie(theZombie))
            aPrey->TakeDamage(SHOT_DAMAGE, 0U);
        return;
    }
    Plant* aPlant = FrontPlant(theZombie);
    if (aPlant == nullptr)
    {
        theZombie->mHunterHitX = 0;   // it went away while he was aiming: he hits nothing
        return;
    }
    theZombie->mHunterHitX = aPlant->mX + 50;
    aApp->AddPvzpParticle(aPlant->mX + 45, aPlant->mY + 45, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_PLANTING);
    aPlant->mPlantHealth -= SHOT_DAMAGE;
    aPlant->mRecentlyEatenCountdown = 50;
    if (aPlant->mPlantHealth <= 0)
    {
        aBoard->mPlantsEaten++;
        aPlant->Die();
        aBoard->mChallenge->ZombieAtePlant(aPlant);
    }
}

void Hunter_Update(Zombie* theZombie)
{
    if (theZombie->mHunter != HUNTER_RIFLE)
        return;
    if (theZombie->mBoard == nullptr || theZombie->mDead || theZombie->IsDeadOrDying() || !theZombie->mHasHead)
    {
        theZombie->mHunterAim = 0;
        return;
    }
    if (theZombie->IsImmobilizied())
        return;   // frozen, buttered: his clock stops too
    if (theZombie->mHunterAim > 0)
    {
        if (--theZombie->mHunterAim == FIRE_AT)
            Shoot(theZombie);
        return;
    }
    if (theZombie->mPosX > 720.0f + LawnExtra() || theZombie->mZombiePhase != ZombiePhase::PHASE_ZOMBIE_NORMAL ||
        theZombie->mZombieHeight != ZombieHeight::HEIGHT_ZOMBIE_NORMAL)
        return;   // not before you can see him
    if (theZombie->mHunterTimer > 0 && --theZombie->mHunterTimer > 0)
        return;
    if (theZombie->mMindControlled ? FrontZombie(theZombie) == nullptr : FrontPlant(theZombie) == nullptr)
        return;   // nothing to shoot yet: ready as soon as there is
    if (theZombie->mIsEating)
        theZombie->StopEating();
    theZombie->mHunterAim = AIM_TICKS;
    theZombie->mHunterTimer = RandRangeInt(SHOT_WAIT_MIN, SHOT_WAIT_MAX) - AIM_TICKS / 2;
}

bool Hunter_MagnetCanSteal(Zombie* theZombie)
{
    return theZombie->mHunter == HUNTER_RIFLE && !theZombie->IsDeadOrDying();
}

bool Hunter_MagnetSteal(Zombie* theZombie)
{
    if (!Hunter_MagnetCanSteal(theZombie))
        return false;
    theZombie->mHunter = HUNTER_BARE;
    theZombie->mHunterAim = 0;
    return true;
}

bool Hunter_DrawZombie(Zombie* theZombie, Graphics* g)
{
    static const char* kRifle[NUM_FRAMES] = { "hunter_0", "hunter_1", "hunter_2", "hunter_3", "hunter_4", "hunter_5", "hunter_6",
        "hunter_7", "hunter_8", "hunter_9", "hunter_10", "hunter_11", "hunter_12" };
    static const char* kBare[NUM_FRAMES] = { "hunter_bare_0", "hunter_bare_1", "hunter_bare_2", "hunter_bare_3", "hunter_bare_4", "hunter_bare_5", "hunter_bare_6",
        "hunter_bare_7", "hunter_bare_8", "hunter_bare_9", "hunter_bare_10", "hunter_bare_11", "hunter_bare_12" };
    int aAim = theZombie->mHunterAim;
    int aFrame;
    if (!theZombie->IsOnBoard())
        aFrame = static_cast<int>(theZombie->mApp->mAppCounter / 8);   // the Almanac
    else if (aAim > 0)
        aFrame = 0;   // his steadiest pose, the rifle level
    else if (theZombie->mIsEating && !theZombie->IsImmobilizied())
        aFrame = theZombie->mZombieAge / 6;
    else
        aFrame = static_cast<int>(std::floor(-theZombie->mPosX * NUM_FRAMES / LOOP_DISTANCE));
    aFrame = ((aFrame % NUM_FRAMES) + NUM_FRAMES) % NUM_FRAMES;

    Graphics aBodyG(*g);
    if (theZombie->mZombiePhase == ZombiePhase::PHASE_RISING_FROM_GRAVE)
        aBodyG.ClipRect(-100, -200, 400, 324);   // nothing below his feet while he comes out of a bush or the ground
    if (aAim > 0 && aAim <= FIRE_AT)
        aBodyG.Translate(aAim * 6 / FIRE_AT, 0);   // the kick
    if (!DeepSea_DrawPictureZombie(theZombie, &aBodyG, theZombie->mHunter == HUNTER_BARE ? kBare[aFrame] : kRifle[aFrame], 1.0f))
        return false;

    if (aAim > FIRE_AT - FLASH_TICKS && aAim <= FIRE_AT)
    {
        // the flash and the bullet's streak (drawn shapes, spots are guesses)
        int aX = static_cast<int>(MUZZLE_X), aY = static_cast<int>(MUZZLE_Y);
        int aLeft = aAim - (FIRE_AT - FLASH_TICKS);   // FLASH_TICKS..1
        Graphics aG(*g);
        int aHit = theZombie->mHunterHitX - static_cast<int>(theZombie->mPosX);
        if (!theZombie->mMindControlled && theZombie->mHunterHitX > 0 && aHit < aX)
        {
            aG.SetColor(Color(255, 240, 170, 200 * aLeft / FLASH_TICKS));
            aG.FillRect(aHit, aY - 1, aX - aHit, 3);
        }
        int aSize = 6 + aLeft;
        aG.SetColor(Color(255, 150, 30, 230));
        aG.FillRect(aX - aSize * 2, aY - aSize / 2, aSize * 2, aSize);
        aG.FillRect(aX - aSize, aY - aSize, aSize, aSize * 2);
        aG.SetColor(Color(255, 245, 180, 255));
        aG.FillRect(aX - aSize, aY - aSize / 4, aSize, aSize / 2);
    }
    return true;
}
