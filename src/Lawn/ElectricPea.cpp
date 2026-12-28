// PvZ 1.5 (v5.64): see ElectricPea.h. The damage, 2 zombies a bolt, half a second, 3 big orbs and 6 small ones are PvZ 2's (level 1);
// how far a bolt reaches and how fast the Plant Food's orbs fly are Claude's picks.
#include "ElectricPea.h"
#include "Board.h"
#include "Cheats.h"
#include "Families.h"
#include "LightningReed.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "Projectile.h"
#include "SandboxTiles.h"
#include "Zombie.h"
#include "Zombotany3.h"
#include "../ConstEnums.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include "misc/SexyMatrix.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iterator>
#include <vector>

using namespace Sexy;

namespace
{
    constexpr int   ORB_DAMAGE = 5, BIG_DAMAGE = 350, SMALL_DAMAGE = 20;
    constexpr int   BOLT_DAMAGE = 20;
    constexpr int   BOLT_EVERY = 50, BOLT_FIRST = 10;   // ticks; the first one soon after he shot
    constexpr int   BOLT_ZOMBIES = 2;
    constexpr float BOLT_REACH = 120.0f;                // a tile and a half to each side
    constexpr float ORB_SPEED = 3.33f, BIG_SPEED = 5.0f, SMALL_SPEED = 4.0f;
    constexpr int   FOOD_ORBS = 3, FOOD_EVERY = 25;
    constexpr int   SMALL_ORBS = 6;
    constexpr float MIDDLE = 20.0f;                     // of the 40 x 40 shot
    constexpr float MOUTH_X = 67.0f, MOUTH_Y = 27.0f;   // in Bubba's picture

    float MiddleX(Zombie* z) { Rect r = z->GetZombieRect(); return r.mX + r.mWidth / 2.0f; }
    float MiddleY(Zombie* z) { Rect r = z->GetZombieRect(); return r.mY + r.mHeight / 2.0f; }

    bool CanHurt(const Projectile* theOrb, Zombie* z)
    {
        return !z->mDead && !z->IsDeadOrDying() && z->IsOnBoard() && z->mZombiePhase != ZombiePhase::PHASE_SNORKEL_WALKING_IN_POOL &&
            z->EffectedByDamage(static_cast<unsigned int>(theOrb->mDamageRangeFlags)) && !SandboxTiles_PitShotMisses(const_cast<Projectile*>(theOrb), z);
    }

    // touched for the first time? (mBoomSeen and mBoomHits are the Bloom-o-rang's: who was hit already, and how many)
    bool Touches(Projectile* theOrb, Zombie* z)
    {
        if (!CanHurt(theOrb, z) || (z->mRow != theOrb->mRow && !z->CoversRow(theOrb->mRow)) || GetRectOverlap(theOrb->GetProjectileRect(), z->GetZombieRect()) < 0)
            return false;
        ZombieID aID = theOrb->mBoard->ZombieGetID(z);
        return std::find(std::begin(theOrb->mBoomSeen), std::end(theOrb->mBoomSeen), aID) == std::end(theOrb->mBoomSeen);
    }

    void Remember(Projectile* theOrb, Zombie* z)
    {
        theOrb->mBoomSeen[theOrb->mBoomHits++ % Projectile::BOOM_SEEN_MAX] = theOrb->mBoard->ZombieGetID(z);
    }

    void HitWithOrb(Projectile* theOrb, Zombie* z)
    {
        Remember(theOrb, z);
        if (!Zombotany3_Immune(z, theOrb))
            z->TakeDamage(theOrb->GetDamage(), 0U);
        theOrb->mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
    }

    // a star underneath: Torchwoods and lava leave it alone, like in PvZ 2
    void MakeOrb(Projectile* theOrb, ElectricOrb theKind)
    {
        theOrb->mProjectileType = ProjectileType::PROJECTILE_STAR;
        theOrb->mOrb = theKind;
        theOrb->mRotationSpeed = 0.1f;
    }

    bool LeftLawn(Projectile* theOrb)
    {
        if (theOrb->mPosX <= LawnRight() && theOrb->mPosX + theOrb->mWidth >= 0.0f)
            return false;
        Cheats_ProjectileLeftLawn(theOrb);   // Rebellion: it hurts the other side
        theOrb->Die();
        return true;
    }

    void SetPixels(Projectile* theOrb)
    {
        theOrb->mX = static_cast<int>(theOrb->mPosX);
        theOrb->mY = static_cast<int>(theOrb->mPosY);
    }

    void Lightning(Projectile* theOrb)
    {
        const float aX = theOrb->mPosX + MIDDLE, aY = theOrb->mPosY + MIDDLE;
        std::vector<Zombie*> aNear;
        for (Zombie* z : theOrb->mBoard->mZombies)
            if (CanHurt(theOrb, z) && (std::abs(z->mRow - theOrb->mRow) <= 1 || z->CoversRow(theOrb->mRow)) && std::fabs(MiddleX(z) - aX) <= BOLT_REACH && MiddleX(z) < LawnRight())
                aNear.push_back(z);
        std::sort(aNear.begin(), aNear.end(), [&](Zombie* a, Zombie* b) { return std::hypot(MiddleX(a) - aX, MiddleY(a) - aY) < std::hypot(MiddleX(b) - aX, MiddleY(b) - aY); });
        if (aNear.size() > BOLT_ZOMBIES)
            aNear.resize(BOLT_ZOMBIES);
        const int aDamage = BOLT_DAMAGE * std::max(theOrb->mDamageMult, 1);
        for (Zombie* z : aNear)
            LightningReed_BoltTo(aX, aY, z, BOLT_BLUE);
        for (Zombie* z : aNear)
            if (!z->mDead)
                z->TakeDamage(aDamage, 0U);
        bool aZapped = !aNear.empty();
        if (!aZapped)
            if (Plant* aEnemy = Cheats_ProjectileEnemyPlant(theOrb))   // the other side's plant it's flying over
            {
                LightningReed_AddBolt(aX, aY, aEnemy->mX + 40.0f, aEnemy->mY + 40.0f, BOLT_BLUE);
                aEnemy->mPlantHealth -= aDamage;
                aEnemy->mEatenFlashCountdown = std::max(aEnemy->mEatenFlashCountdown, 25);
                aZapped = true;
            }
        if (aZapped)
            theOrb->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);
    }

    void UpdateNormal(Projectile* theOrb)
    {
        Board* aBoard = theOrb->mBoard;
        const bool aLeft = (theOrb->mMotionType == ProjectileMotion::MOTION_BACKWARDS) != theOrb->mCheatReversed;
        const float aOldY = aBoard->GetPosYBasedOnRow(theOrb->mPosX + MIDDLE, theOrb->mRow);
        theOrb->mPosX += aLeft ? -ORB_SPEED : ORB_SPEED;
        const float aClimb = aBoard->GetPosYBasedOnRow(theOrb->mPosX + MIDDLE, theOrb->mRow) - aOldY;   // Bubba: "he can shoot up roofs"
        theOrb->mPosY += aClimb;
        theOrb->mShadowY += aClimb;
        SetPixels(theOrb);
        if (LeftLawn(theOrb))
            return;

        for (Zombie* z : aBoard->mZombies)
            if (Touches(theOrb, z))
                HitWithOrb(theOrb, z);
        Plant* aEnemy = Cheats_ProjectileEnemyPlant(theOrb);
        if (aEnemy != nullptr && aEnemy->mPlantCol != theOrb->mBeeCol)   // (mBeeCol: the last plant it went through)
        {
            theOrb->mBeeCol = aEnemy->mPlantCol;
            aEnemy->mPlantHealth -= theOrb->GetDamage();
            aEnemy->mEatenFlashCountdown = std::max(aEnemy->mEatenFlashCountdown, 25);
        }
        if (theOrb->mProjectileAge % BOLT_EVERY == BOLT_FIRST)
            Lightning(theOrb);
    }

    Zombie* Closest(Projectile* theOrb, const std::vector<ZombieID>& theNotThese)
    {
        Zombie* aBest = nullptr;
        float aBestAway = 0.0f;
        for (Zombie* z : theOrb->mBoard->mZombies)
        {
            if (!CanHurt(theOrb, z) || MiddleX(z) >= LawnRight() || std::find(theNotThese.begin(), theNotThese.end(), theOrb->mBoard->ZombieGetID(z)) != theNotThese.end())
                continue;
            float aAway = std::hypot(MiddleX(z) - theOrb->mPosX - MIDDLE, MiddleY(z) - theOrb->mPosY - MIDDLE);
            if (aBest == nullptr || aAway < aBestAway)
            {
                aBest = z;
                aBestAway = aAway;
            }
        }
        return aBest;
    }

    void Burst(Projectile* theBig, Zombie* theHit)
    {
        for (int i = 0; i < SMALL_ORBS; i++)
        {
            Projectile* aSmall = theBig->mBoard->AddProjectile(theBig->mX, theBig->mY, theBig->mRenderOrder, theBig->mRow, ProjectileType::PROJECTILE_PEA);
            MakeOrb(aSmall, ORB_SMALL);
            const float anAngle = (i + 0.5f) * 2.0f * PI / SMALL_ORBS;
            aSmall->mMotionType = ProjectileMotion::MOTION_STAR;
            aSmall->mVelX = std::cos(anAngle) * SMALL_SPEED;
            aSmall->mVelY = std::sin(anAngle) * SMALL_SPEED;
            aSmall->mDamageRangeFlags = theBig->mDamageRangeFlags;
            aSmall->mDamageMult = theBig->mDamageMult;
            aSmall->mShooterCol = theBig->mShooterCol;
            aSmall->mPitShot = false;
            Remember(aSmall, theHit);   // the big one already hit him
        }
    }

    void UpdateBig(Projectile* theOrb)
    {
        Zombie* aTarget = theOrb->mBoard->ZombieTryToGet(theOrb->mTargetZombieID);
        if (aTarget == nullptr || !CanHurt(theOrb, aTarget))
        {
            aTarget = Closest(theOrb, {});
            theOrb->mTargetZombieID = aTarget ? theOrb->mBoard->ZombieGetID(aTarget) : ZombieID::ZOMBIEID_NULL;
        }
        if (aTarget != nullptr)
        {
            const float aDX = MiddleX(aTarget) - theOrb->mPosX - MIDDLE, aDY = MiddleY(aTarget) - theOrb->mPosY - MIDDLE;
            const float aAway = std::hypot(aDX, aDY);
            if (aAway <= BIG_SPEED * 2.0f)
            {
                theOrb->mRow = aTarget->mRow;
                HitWithOrb(theOrb, aTarget);
                Burst(theOrb, aTarget);
                theOrb->Die();
                return;
            }
            theOrb->mVelX = aDX / aAway * BIG_SPEED;
            theOrb->mVelY = aDY / aAway * BIG_SPEED;
        }
        theOrb->mPosX += theOrb->mVelX;
        theOrb->mPosY += theOrb->mVelY;
        SetPixels(theOrb);
        if (theOrb->mPosY < -40.0f || theOrb->mPosY > LawnBottom())
            theOrb->Die();
        else
            LeftLawn(theOrb);
    }

    void UpdateSmall(Projectile* theOrb)
    {
        theOrb->mPosX += theOrb->mVelX;
        theOrb->mPosY += theOrb->mVelY;
        SetPixels(theOrb);
        if (theOrb->mPosY < 40.0f || theOrb->mPosY > LawnBottom())
        {
            theOrb->Die();
            return;
        }
        if (LeftLawn(theOrb))
            return;
        theOrb->mRow = theOrb->mBoard->PixelToGridYKeepOnBoard(theOrb->mPosX + MIDDLE, theOrb->mPosY + MIDDLE);
        for (Zombie* z : theOrb->mBoard->mZombies)
            if (Touches(theOrb, z))
            {
                HitWithOrb(theOrb, z);
                theOrb->Die();
                return;
            }
    }
}

bool ElectricPea_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_ELECTRIC_PEA);
}

void ElectricPea_Shot(Projectile* theProjectile)
{
    if (theProjectile->mProjectileType == ProjectileType::PROJECTILE_PEA)
        MakeOrb(theProjectile, ORB_NORMAL);
}

void ElectricPea_FoodTick(Plant* thePlant, int theTick)
{
    if (theTick % FOOD_EVERY != 0 || theTick / FOOD_EVERY >= FOOD_ORBS)
        return;
    Board* aBoard = thePlant->mBoard;
    const float aX = thePlant->mX + (thePlant->mSandboxBackward ? 80.0f - MOUTH_X : MOUTH_X), aY = thePlant->mY + MOUTH_Y;
    Projectile* aBig = aBoard->AddProjectile(static_cast<int>(aX - MIDDLE), static_cast<int>(aY - MIDDLE), thePlant->mRenderOrder - 1, thePlant->mRow, ProjectileType::PROJECTILE_PEA);
    MakeOrb(aBig, ORB_BIG);
    aBig->mMotionType = ProjectileMotion::MOTION_HOMING;   // over bushes, logs and pit walls
    aBig->mDamageRangeFlags = thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);
    aBig->mDamageMult = Family_IsBoosted(thePlant) ? 2 : 1;
    aBig->mShooterCol = thePlant->mPlantCol;
    aBig->mPitShot = false;   // out of a Concrete Pit too
    aBig->mVelX = thePlant->mSandboxBackward ? -BIG_SPEED : BIG_SPEED;

    // each of the 3 takes another zombie, as long as there are enough
    std::vector<ZombieID> aTaken;
    for (Projectile* p : aBoard->mProjectiles)
        if (!p->mDead && p != aBig && p->mOrb == ORB_BIG)
            aTaken.push_back(p->mTargetZombieID);
    Zombie* aTarget = Closest(aBig, aTaken);
    if (aTarget == nullptr)
        aTarget = Closest(aBig, {});
    if (aTarget != nullptr)
        aBig->mTargetZombieID = aBoard->ZombieGetID(aTarget);
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_THROW);
}

void ElectricPea_UpdateOrb(Projectile* theOrb)
{
    if (theOrb->mOrb == ORB_BIG)
        UpdateBig(theOrb);
    else if (theOrb->mOrb == ORB_SMALL)
        UpdateSmall(theOrb);
    else
        UpdateNormal(theOrb);
}

int ElectricPea_OrbDamage(const Projectile* theOrb)
{
    return (theOrb->mOrb == ORB_BIG ? BIG_DAMAGE : theOrb->mOrb == ORB_SMALL ? SMALL_DAMAGE : ORB_DAMAGE) * std::max(theOrb->mDamageMult, 1);
}

void ElectricPea_DrawOrb(Projectile* theOrb, Graphics* g)
{
    const float aScale = theOrb->mOrb == ORB_BIG ? 1.5f : theOrb->mOrb == ORB_SMALL ? 0.55f : 1.0f;
    if (Image* anOrb = ModArt_Get("electric_pea_orb"))
    {
        SexyTransform2D aTransform;
        PvzpScaleRotateTransformMatrix(aTransform, theOrb->mPosX + MIDDLE + theOrb->mBoard->mX - LawnCam(), theOrb->mPosY + MIDDLE + theOrb->mBoard->mY - LawnCamY(), 0.0f, aScale, aScale);
        PvzpBltMatrix(g, anOrb, aTransform, g->mClipRect, Color::White, g->mDrawMode, Rect(0, 0, anOrb->GetWidth(), anOrb->GetHeight()));
    }
    if (theOrb->mOrb == ORB_SMALL)
        return;
    // little sparks that keep jumping around it
    for (unsigned int i = 0; i < 3; i++)
    {
        const unsigned int aSeed = static_cast<unsigned int>(theOrb->mProjectileAge / 4) * 977u + i * 5003u;
        const float anAngle = static_cast<float>(aSeed % 628u) / 100.0f;
        LightningReed_DrawJagged(g, MIDDLE + std::cos(anAngle) * 8.0f * aScale, MIDDLE + std::sin(anAngle) * 8.0f * aScale,
            MIDDLE + std::cos(anAngle + 0.5f) * 23.0f * aScale, MIDDLE + std::sin(anAngle + 0.5f) * 23.0f * aScale, aSeed, 210, BOLT_BLUE);
    }
}
