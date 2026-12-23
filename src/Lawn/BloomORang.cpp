// PvZ 1.5 (v4.51): the Bloom-o-rang. See BloomORang.h. Numbers but the 125 sun and the 5 damage are guesses.
#include "BloomORang.h"
#include "Board.h"
#include "Cheats.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "Projectile.h"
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

using namespace Sexy;

static const float FLY_SPEED = 4.8f;           // a pea does 3.33
static const float BOUNCE_SPEED = 1.8f;        // off the roof it's slow, so there's time to dig her up
static const int MAX_HITS = 3;                 // zombies each way
static const int BOUNCE_DAMAGE = 5;            // (Bubba)
static const int FOOD_MULT = 15;               // 300 each way
static const float SLOPE_CLEARANCE = 28.0f;    // as close to the roof as a pea gets
static const float MIDDLE = 20.0f;             // of the 40 x 40 shot

bool BloomORang_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_BLOOM_O_RANG);
}

static void MakeBoomerang(const Plant* thePlant, Projectile* theProjectile, bool theGiant)
{
    // a star underneath: 20 damage, and Torchwoods, lava and pea-proof zombies don't treat it as a pea
    theProjectile->mProjectileType = ProjectileType::PROJECTILE_STAR;
    theProjectile->mMotionType = ProjectileMotion::MOTION_STRAIGHT;
    theProjectile->mBoom = BOOM_OUT;
    theProjectile->mBoomGiant = theGiant;
    theProjectile->mBoomHome = static_cast<PlantID>(thePlant->mBoard->mPlants.DataArrayGetID(const_cast<Plant*>(thePlant)));
    theProjectile->mRotationSpeed = 0.35f;
}

void BloomORang_Shot(const Plant* thePlant, Projectile* theProjectile)
{
    if (theProjectile->mProjectileType == ProjectileType::PROJECTILE_PEA)
        MakeBoomerang(thePlant, theProjectile, false);
}

// Three giant boomerangs, in her lane and the ones next to it, through every zombie. They follow the roof, so none bounces back at her.
void BloomORang_PlantFood(Plant* thePlant)
{
    Board* aBoard = thePlant->mBoard;
    for (int aRow = thePlant->mRow - 1; aRow <= thePlant->mRow + 1; aRow++)
    {
        if (aRow < 0 || aRow >= LawnRows() || aBoard->mPlantRow[aRow] == PlantRowType::PLANTROW_DIRT)
            continue;
        int aY = thePlant->mY + 10 + aBoard->GridToPixelY(thePlant->mPlantCol, aRow) - aBoard->GridToPixelY(thePlant->mPlantCol, thePlant->mRow);
        Projectile* aShot = aBoard->AddProjectile(thePlant->mX + 35, aY, thePlant->mRenderOrder - 1, aRow, ProjectileType::PROJECTILE_PEA);
        aShot->mDamageRangeFlags = thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);
        Cheats_OnFire(thePlant, aShot);   // turned around with a backward plant
        MakeBoomerang(thePlant, aShot, true);
        aShot->mDamageMult = FOOD_MULT;
    }
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_THROW);
}

static bool CanHit(const Projectile* theShot, Zombie* theZombie)
{
    if (theZombie->mDead || !theZombie->EffectedByDamage(static_cast<unsigned int>(theShot->mDamageRangeFlags)))
        return false;
    if (theZombie->mRow != theShot->mRow && theZombie->mZombieType != ZombieType::ZOMBIE_BOSS && !theZombie->mSkyDragon)
        return false;
    if (theZombie->mZombiePhase == ZombiePhase::PHASE_SNORKEL_WALKING_IN_POOL)
        return false;
    return GetRectOverlap(const_cast<Projectile*>(theShot)->GetProjectileRect(), theZombie->GetZombieRect()) >= 0;
}

static void TurnBack(Projectile* theShot)
{
    theShot->mBoom = BOOM_BACK;
    theShot->mBoomHits = 0;
    std::fill(std::begin(theShot->mBoomSeen), std::end(theShot->mBoomSeen), ZombieID::ZOMBIEID_NULL);
    // (a Sandbox portal may have turned it already, so it's told apart by the motion, not by the phase)
    theShot->mMotionType = theShot->mMotionType == ProjectileMotion::MOTION_BACKWARDS ? ProjectileMotion::MOTION_STRAIGHT : ProjectileMotion::MOTION_BACKWARDS;
}

static void HurtPlant(Projectile* theShot, Plant* thePlant, int theDamage)
{
    thePlant->mPlantHealth -= theDamage;
    thePlant->mEatenFlashCountdown = std::max(thePlant->mEatenFlashCountdown, 25);
    theShot->mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
}

// The next thing in a bounced one's way once she's gone. It goes over what's flat on the ground, her own empty Flower Pot too.
static Plant* PlantInTheWay(const Projectile* theShot)
{
    Board* aBoard = theShot->mBoard;
    int aX = static_cast<int>(theShot->mPosX + MIDDLE);
    int aCol = aBoard->PixelToGridX(aX, theShot->mY);
    if (aCol < 0 || std::abs(aX - (aBoard->GridToPixelX(aCol, theShot->mRow) + 40)) > 25)
        return nullptr;
    Plant* aPlant = aBoard->GetTopPlantAt(aCol, theShot->mRow, PlantPriority::TOPPLANT_EATING_ORDER);
    if (aPlant == nullptr || aPlant->mSeedType == SeedType::SEED_FLOWERPOT || aPlant->mSeedType == SeedType::SEED_LILYPAD ||
        aPlant->mSeedType == SeedType::SEED_SPIKEWEED || aPlant->mSeedType == SeedType::SEED_SPIKEROCK)
        return nullptr;
    return aPlant;
}

void BloomORang_UpdateShot(Projectile* theShot)
{
    Board* aBoard = theShot->mBoard;
    float aDir = (theShot->mMotionType == ProjectileMotion::MOTION_BACKWARDS) != theShot->mCheatReversed ? -1.0f : 1.0f;
    float aOldGround = aBoard->GetPosYBasedOnRow(theShot->mPosX, theShot->mRow);
    theShot->mPosX += aDir * (theShot->mBoom == BOOM_BOUNCED ? BOUNCE_SPEED : FLY_SPEED);
    float aClimb = aBoard->GetPosYBasedOnRow(theShot->mPosX, theShot->mRow) - aOldGround;
    theShot->mShadowY += aClimb;

    // where she is, as long as she's still ahead of it in this lane
    Plant* aHome = theShot->mBoom == BOOM_OUT ? nullptr : aBoard->mPlants.DataArrayTryToGet(static_cast<unsigned int>(theShot->mBoomHome));
    float aToHome = 0.0f;
    if (aHome != nullptr)
    {
        aToHome = (aHome->mX + 40.0f - (theShot->mPosX + MIDDLE)) * aDir;
        if (aHome->mDead || aHome->mRow != theShot->mRow || aToHome < -20.0f)
            aHome = nullptr;
    }
    if (theShot->mBoomGiant || (theShot->mBoom == BOOM_BOUNCED && aHome == nullptr))
        theShot->mPosY += aClimb;   // along the roof
    theShot->mX = static_cast<int>(theShot->mPosX);
    theShot->mY = static_cast<int>(theShot->mPosY);

    if (aHome != nullptr && aToHome <= 0.0f)
    {
        if (theShot->mBoom == BOOM_BOUNCED)
        {
            Plant* aHit = aBoard->GetTopPlantAt(aHome->mPlantCol, aHome->mRow, PlantPriority::TOPPLANT_EATING_ORDER);
            HurtPlant(theShot, aHit != nullptr ? aHit : aHome, BOUNCE_DAMAGE);   // (a Pumpkin around her takes it)
        }
        theShot->Die();   // caught
        return;
    }

    if (theShot->mPosX > LawnRight() || theShot->mPosX + theShot->mWidth < 0.0f)
    {
        if (theShot->mBoom != BOOM_OUT)
        {
            theShot->Die();
            return;
        }
        Cheats_ProjectileLeftLawn(theShot);   // Rebellion: it hurts the other side
        TurnBack(theShot);
        return;
    }

    if (theShot->mBoom == BOOM_BOUNCED)
    {
        if (aHome != nullptr)
            return;   // it only has eyes for her
        for (Zombie* aZombie : aBoard->mZombies)
        {
            if (!CanHit(theShot, aZombie))
                continue;
            theShot->PlayImpactSound(aZombie);
            aZombie->TakeDamage(BOUNCE_DAMAGE, 0U);
            theShot->Die();
            return;
        }
        if (Plant* aPlant = PlantInTheWay(theShot))
        {
            HurtPlant(theShot, aPlant, BOUNCE_DAMAGE);
            theShot->Die();
        }
        return;
    }

    for (Zombie* aZombie : aBoard->mZombies)
    {
        if (!CanHit(theShot, aZombie))
            continue;
        ZombieID aID = aBoard->ZombieGetID(aZombie);
        if (std::find(std::begin(theShot->mBoomSeen), std::end(theShot->mBoomSeen), aID) != std::end(theShot->mBoomSeen))
            continue;
        theShot->mBoomSeen[theShot->mBoomHits % Projectile::BOOM_SEEN_MAX] = aID;
        theShot->mBoomHits++;
        if (!Zombotany3_Immune(aZombie, theShot))
        {
            theShot->PlayImpactSound(aZombie);
            aZombie->TakeDamage(theShot->GetDamage(), theShot->GetDamageFlags(aZombie));
        }
        if (theShot->mBoomHits < MAX_HITS || theShot->mBoomGiant)
            continue;
        if (theShot->mBoom == BOOM_OUT)
            TurnBack(theShot);
        else
            theShot->Die();   // spent
        return;
    }

    if (theShot->mBoom != BOOM_OUT)
        return;
    if (Plant* aEnemy = Cheats_ProjectileEnemyPlant(theShot))
    {
        HurtPlant(theShot, aEnemy, theShot->GetDamage());   // the other side's plant (or, in Friendly Fire, yours)
        TurnBack(theShot);
        return;
    }
    if (!theShot->mBoomGiant && aClimb < 0.0f && theShot->mShadowY - theShot->mPosY < SLOPE_CLEARANCE)
    {
        TurnBack(theShot);
        theShot->mBoom = BOOM_BOUNCED;
        theShot->mApp->PlayFoley(FoleyType::FOLEY_BONK);
    }
}

void BloomORang_DrawShot(const Projectile* theShot, Graphics* g)
{
    Image* aImage = ModArt_Get("bloom_o_rang_shot");
    if (aImage == nullptr)
        return;
    float aScale = theShot->mBoomGiant ? 1.8f : 0.85f;
    SexyTransform2D aTransform;   // like Projectile::Draw: spinning around its middle
    PvzpScaleRotateTransformMatrix(aTransform, theShot->mPosX + MIDDLE + theShot->mBoard->mX - LawnCam(), theShot->mPosY + MIDDLE + theShot->mBoard->mY - LawnCamY(), theShot->mRotation, aScale, aScale);
    PvzpBltMatrix(g, aImage, aTransform, g->mClipRect, Color::White, g->mDrawMode, Rect(0, 0, aImage->GetWidth(), aImage->GetHeight()));
}
