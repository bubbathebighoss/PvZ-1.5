// PvZ 1.5 (v3.91, Bubba): the Chrono Zombie. See Chrono.h.
#include "Chrono.h"
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "Projectile.h"
#include "Blizzard.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "graphics/Graphics.h"
#include <algorithm>

using namespace Sexy;

bool DeepSea_DrawPictureZombie(Zombie* theZombie, Graphics* g, const char* theName, float theScale);   // DeepSea.cpp

namespace
{
    constexpr int CHRONO_HEALTH = 500;      // a guess
    constexpr int SHOT_EVERY = 150;         // like the Peashooter Zombie
    constexpr int CALL_EVERY = 600;         // Bubba: every 6 seconds
    constexpr int CHRONO_SLOW = 500;        // a chrono pea slows the plant it hits for 5 s (a guess, Bubba didn't say)
    constexpr float SNOUT_X = 10.0f, SNOUT_Y = 20.0f;    // where the pea comes out, from mPosX/mPosY (a guess from the picture)
    constexpr float PORTAL_X = 30.0f, PORTAL_Y = 80.0f;  // middle of the portal (a guess)

    bool OnLawn(Zombie* theZombie)
    {
        return theZombie->mPosX < 760.0f && !theZombie->IsDeadOrDying();
    }

    void Shoot(Zombie* theZombie)
    {
        Board* aBoard = theZombie->mBoard;
        theZombie->mApp->PlayFoley(FoleyType::FOLEY_THROW);
        float aX = theZombie->mPosX + SNOUT_X;
        float aY = theZombie->mPosY + SNOUT_Y - theZombie->mAltitude;
        if (theZombie->mMindControlled)
        {
            // on your side: a snow pea at the zombies
            Projectile* aPea = aBoard->AddProjectile(aX + 60.0f, aY, theZombie->mRenderOrder, theZombie->mRow, ProjectileType::PROJECTILE_SNOWPEA);
            aPea->mDamageRangeFlags = 1;
            return;
        }
        Projectile* aPea = aBoard->AddProjectile(aX, aY, theZombie->mRenderOrder, theZombie->mRow, ProjectileType::PROJECTILE_ZOMBIE_PEA);
        aPea->mMotionType = ProjectileMotion::MOTION_BACKWARDS;
        aPea->mZombieSnow = CHRONO_PEA;
    }

    void Call(Zombie* theZombie)
    {
        static const ZombieType kTypes[] = { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_TRAFFIC_CONE,
                                             ZombieType::ZOMBIE_PAIL, ZombieType::ZOMBIE_DOOR };
        Board* aBoard = theZombie->mBoard;
        ZombieType aType = kTypes[RandRangeInt(0, 3)];
        Zombie* aNew = aBoard->AddZombieInRow(aType, theZombie->mRow, Zombie::ZOMBIE_WAVE_DEBUG);
        if (aNew == nullptr)
            return;
        aNew->mPosX = std::max(-40.0f, theZombie->mPosX - 30.0f);   // steps out of the portal, just in front of him
        aNew->mX = static_cast<int>(aNew->mPosX);
        if (theZombie->mMindControlled)
            aNew->StartMindControlled();
        LawnApp* aApp = theZombie->mApp;
        aApp->PlayFoley(FoleyType::FOLEY_PORTAL);
        aApp->AddPvzpParticle(static_cast<int>(theZombie->mPosX + PORTAL_X), static_cast<int>(theZombie->mPosY + PORTAL_Y),
            theZombie->mRenderOrder + 1, ParticleEffect::PARTICLE_PLANTING);
    }
}

void Chrono_Make(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mChrono = 1;
    theZombie->mChronoShot = SHOT_EVERY;
    theZombie->mChronoCall = CALL_EVERY;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = CHRONO_HEALTH;
}

void Chrono_Update(Zombie* theZombie)
{
    if (!theZombie->mChrono || !OnLawn(theZombie) || theZombie->IsImmobilizied())
        return;
    if (--theZombie->mChronoShot <= 0)
    {
        theZombie->mChronoShot = SHOT_EVERY;
        Shoot(theZombie);
    }
    if (--theZombie->mChronoCall <= 0)
    {
        theZombie->mChronoCall = CALL_EVERY;
        Call(theZombie);
    }
}

bool Chrono_DrawZombie(Zombie* theZombie, Graphics* g)
{
    return DeepSea_DrawPictureZombie(theZombie, g, "chrono_zombie", 1.0f);
}

void Chrono_PeaHitPlant(Projectile* theProjectile, Plant* thePlant)
{
    if (theProjectile->mZombieSnow != CHRONO_PEA || thePlant == nullptr)
        return;
    Blizzard_SlowPlant(thePlant, CHRONO_SLOW);
    theProjectile->mApp->PlayFoley(FoleyType::FOLEY_FROZEN);
}
