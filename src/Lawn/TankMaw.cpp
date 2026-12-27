// PvZ 1.5 (v5.25): see TankMaw.h
#include "TankMaw.h"
#include "Board.h"
#include "Cheats.h"
#include "GatlingTurret.h"
#include "Plant.h"
#include "Primal.h"
#include "Projectile.h"
#include "ShroomTitans.h"
#include "TitanChomper.h"
#include "Zombie.h"
#include "ZombieMaker.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include "graphics/MemoryImage.h"
#include "misc/SexyMatrix.h"
#include <algorithm>
#include <map>
#include <memory>

using namespace Sexy;

namespace
{
    // Plant::mTankHeads: one number for each zombie he ate, in the order he'll shoot them; 0 = none
    constexpr int DAMAGE_BITS = 21, TYPE_BITS = 8;
    int  Pack(int theDamage, ZombieType theType, int theLeft) { return std::min(theDamage, (1 << DAMAGE_BITS) - 1) | static_cast<int>(theType) << DAMAGE_BITS | theLeft << (DAMAGE_BITS + TYPE_BITS); }
    int  DamageOf(int theHead) { return theHead & ((1 << DAMAGE_BITS) - 1); }
    ZombieType TypeOf(int theHead) { return static_cast<ZombieType>(theHead >> DAMAGE_BITS & ((1 << TYPE_BITS) - 1)); }
    int  LeftOf(int theHead) { return theHead >> (DAMAGE_BITS + TYPE_BITS); }

    int gHead = 0;   // the head Plant::Fire is shooting right now; 0 = a pea

    void UseHead(Plant* thePlant)   // the first one is on its way
    {
        int& aHead = thePlant->mTankHeads[0];
        if (LeftOf(aHead) > 1)
        {
            aHead = Pack(DamageOf(aHead), TypeOf(aHead), LeftOf(aHead) - 1);
            return;
        }
        std::rotate(std::begin(thePlant->mTankHeads), std::begin(thePlant->mTankHeads) + 1, std::end(thePlant->mTankHeads));
        thePlant->mTankHeads[TANK_HEADS_KEPT - 1] = 0;
    }

    void ShootHead(Plant* thePlant, Zombie* theTarget)
    {
        gHead = thePlant->mTankHeads[0];
        thePlant->Fire(theTarget, thePlant->mRow, PlantWeapon::WEAPON_PRIMARY);
        gHead = 0;
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_LIMBS_POP);
        UseHead(thePlant);
    }

    // that zombie's own head, drawn from its animation; a plain Zombie's if it has none by that name
    Image* HeadImage(ZombieType theType)
    {
        static std::map<ZombieType, std::unique_ptr<MemoryImage>> sHeads;
        auto it = sHeads.find(theType);
        if (it == sHeads.end())
            it = sHeads.emplace(theType, ZombieMaker_RenderHead(theType)).first;
        if (it->second)
            return it->second.get();
        return theType == ZombieType::ZOMBIE_NORMAL ? nullptr : HeadImage(ZombieType::ZOMBIE_NORMAL);
    }
}

bool TankMaw_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_TANK_MAW);
}

bool TankMaw_KeepsHeads(const Plant* thePlant)
{
    return TankMaw_Is(thePlant) || AnglerShroom_Is(thePlant);
}

Plant* TankMaw_Target(Board* theBoard, int theCol, int theRow, SeedType theSeed)
{
    if (theSeed != SeedType::SEED_GATLING_TURRET && theSeed != SeedType::SEED_TITAN_CHOMPER)
        return nullptr;
    for (Plant* aPlant : theBoard->mPlants)
        if (!aPlant->mDead && aPlant->mRow == theRow && (aPlant->mPlantCol == theCol || aPlant->mPlantCol + 1 == theCol) &&
            (theSeed == SeedType::SEED_GATLING_TURRET ? TitanChomper_Is(aPlant) : GatlingTurret_Is(aPlant)) && !aPlant->mSandboxHypno && !aPlant->NotOnGround())
            return aPlant;
    return nullptr;
}

void TankMaw_Make(Plant* theMaw)
{
    theMaw->mMegaFusion = SeedType::SEED_TANK_MAW;
    TankMaw_Setup(theMaw);
    LawnApp* aApp = theMaw->mApp;
    aApp->PlayFoley(FoleyType::FOLEY_POLEVAULT);
    aApp->AddPvzpParticle(theMaw->mX + 80.0f, theMaw->mY + 40.0f, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_IMITATER_MORPH);
    if (Titan_Unlock(aApp, SeedType::SEED_TANK_MAW))
        theMaw->mBoard->DisplayAdvice("You unlocked the TANK MAW! He shoots, he chews, and he shoots what he chewed.", MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
}

void TankMaw_Setup(Plant* thePlant)
{
    TitanChomper_Setup(thePlant);
    thePlant->mTurretShots = 0;
    thePlant->mLaunchCounter = TURRET_WAIT;
    std::fill(std::begin(thePlant->mTankHeads), std::end(thePlant->mTankHeads), 0);
}

void TankMaw_Update(Plant* thePlant)
{
    if (thePlant->mState != PlantState::STATE_READY)
    {
        TitanChomper_Update(thePlant);
        if (thePlant->mState == PlantState::STATE_READY)
            thePlant->mLaunchCounter = TANK_HEAD_WAIT;   // done chewing
        return;
    }
    if (TankMaw_HeadsLeft(thePlant) > 0)
    {
        // the heads go first, even with the next zombie in his face; he holds on to them until there's somebody to shoot
        Zombie* aTarget = thePlant->FindTargetZombie(thePlant->mRow, PlantWeapon::WEAPON_PRIMARY);
        if (aTarget || Cheats_HasEnemyPlantTarget(thePlant, thePlant->mRow, PlantWeapon::WEAPON_PRIMARY))
        {
            if (--thePlant->mLaunchCounter > 0)
                return;
            ShootHead(thePlant, aTarget);
            thePlant->mLaunchCounter = TANK_HEAD_WAIT;
            return;
        }
    }
    if (TitanChomper_Lock(thePlant))
    {
        thePlant->mTurretShots = 0;
        thePlant->mLaunchCounter = 0;
        return;
    }
    GatlingTurret_Update(thePlant);
}

void TankMaw_KeepHead(Plant* thePlant, Zombie* theZombie)
{
    int aHealth = std::max(theZombie->mBodyHealth, 0) + std::max(theZombie->mHelmHealth, 0) + std::max(theZombie->mShieldHealth, 0) + std::max(theZombie->mFlyingHealth, 0);
    int aHead = Pack(std::max(aHealth, 1), theZombie->mZombieType, AnglerShroom_Is(thePlant) ? 1 : TANK_HEADS);   // (v5.40: one X for each)
    int* aSpot = std::find(std::begin(thePlant->mTankHeads), std::end(thePlant->mTankHeads), 0);
    if (aSpot == std::end(thePlant->mTankHeads))   // no more room: the weakest one goes
    {
        aSpot = std::min_element(std::begin(thePlant->mTankHeads), std::end(thePlant->mTankHeads), [](int a, int b) { return DamageOf(a) < DamageOf(b); });
        if (DamageOf(*aSpot) >= DamageOf(aHead))
            return;
    }
    *aSpot = aHead;
}

bool TankMaw_TakeHead(Plant* thePlant, int& theDamage, ZombieType& theType)
{
    int aHead = thePlant->mTankHeads[0];
    if (aHead == 0)
        return false;
    theDamage = DamageOf(aHead);
    theType = TypeOf(aHead);
    UseHead(thePlant);
    return true;
}

int TankMaw_HeadsLeft(const Plant* thePlant)
{
    int aLeft = 0;
    for (int aHead : thePlant->mTankHeads)
        aLeft += LeftOf(aHead);
    return aLeft;
}

void TankMaw_Muzzle(const Plant* thePlant, int thePea, int& theX, int& theY)
{
    theX = thePlant->mX + 134;
    theY = thePlant->mY + (gHead ? 6 : -11 + thePea * 17);   // his barrels are lower than the turret's, but a pea any lower would hit the roof
}

bool TankMaw_Fired(Projectile* theProjectile)
{
    if (gHead == 0)
        return false;
    theProjectile->mHeadDamage = DamageOf(gHead);
    theProjectile->mHeadType = TypeOf(gHead);
    theProjectile->mRotationSpeed = 0.12f;
    return true;
}

void TankMaw_DrawHead(Projectile* theProjectile, Graphics* g)
{
    Image* aHead = HeadImage(theProjectile->mHeadType);
    if (aHead == nullptr)
        return;
    bool aBig = theProjectile->mHeadType == ZombieType::ZOMBIE_GARGANTUAR || theProjectile->mHeadType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR;
    float aScale = std::min(1.0f, (aBig ? 64.0f : 44.0f) / std::max(aHead->GetWidth(), aHead->GetHeight()));
    SexyTransform2D aMatrix;
    PvzpScaleRotateTransformMatrix(aMatrix, theProjectile->mPosX + 14.0f + theProjectile->mBoard->mX - LawnCam(),
        theProjectile->mPosY + theProjectile->mPosZ + 14.0f + theProjectile->mBoard->mY - LawnCamY(),
        theProjectile->mCheatReversed ? theProjectile->mRotation : -theProjectile->mRotation, aScale, aScale);
    PvzpBltMatrix(g, aHead, aMatrix, g->mClipRect, Color::White, g->mDrawMode, Rect(0, 0, aHead->mWidth, aHead->mHeight));
}
