// PvZ 1.5 (v5.40): see ShroomTitans.h
#include "ShroomTitans.h"
#include "ArmorTitans.h"
#include "Board.h"
#include "BroodShroom.h"
#include "Cheats.h"
#include "DeepSea.h"
#include "GatlingTurret.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "Projectile.h"
#include "TankMaw.h"
#include "TitanChomper.h"
#include "Zombie.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include "misc/SexyMatrix.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

using namespace Sexy;

namespace
{
    constexpr float HEAD_SPEED = 2.4f;      // each way, so a head is as fast as a pea
    constexpr float VOLLEY_BACK = 24.0f;    // px from one volley to the one behind it

    // what a titan on the lawn turns into when that one is planted on him
    SeedType Fusion(const Plant* thePlant, SeedType theSeed)
    {
        if ((BroodShroom_Is(thePlant) && theSeed == SeedType::SEED_GATLING_TURRET) || (GatlingTurret_Is(thePlant) && theSeed == SeedType::SEED_BROOD_SHROOM))
            return SeedType::SEED_FORCE_SHROOM;
        if ((BroodShroom_Is(thePlant) && theSeed == SeedType::SEED_TITAN_CHOMPER) || (TitanChomper_Is(thePlant) && theSeed == SeedType::SEED_BROOD_SHROOM))
            return SeedType::SEED_ANGLER_SHROOM;
        return SeedType::SEED_NONE;
    }

    bool OnDiagonal(const Plant* thePlant, int theX, int theY)
    {
        return std::abs(std::abs(theX - (thePlant->mX + 80)) - std::abs(theY - (thePlant->mY + 40))) < 50;
    }

    // somebody where one of the heads would go
    bool HasDiagonalTarget(Plant* thePlant)
    {
        for (Zombie* aZombie : thePlant->mBoard->mZombies)
        {
            if (aZombie->mDead || !aZombie->EffectedByDamage(static_cast<unsigned int>(thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY))))
                continue;
            Rect aRect = aZombie->GetZombieRect();
            if (aRect.mX < LawnRight() && aRect.mX + aRect.mWidth > 0 && OnDiagonal(thePlant, aRect.mX + aRect.mWidth / 2, aRect.mY + aRect.mHeight / 2))
                return true;
        }
        for (Plant* aPlant : thePlant->mBoard->mPlants)   // the other side's plants
            if (!aPlant->mDead && aPlant->mSandboxHypno != thePlant->mSandboxHypno && OnDiagonal(thePlant, aPlant->mX + 40, aPlant->mY + 40) &&
                Cheats_HasEnemyPlantTarget(thePlant, aPlant->mRow, PlantWeapon::WEAPON_PRIMARY))
                return true;
        return false;
    }

    // one zombie's head, four times: an X
    void ShootHeads(Plant* thePlant)
    {
        int aDamage = 0;
        ZombieType aType = ZombieType::ZOMBIE_NORMAL;
        if (!TankMaw_TakeHead(thePlant, aDamage, aType))
            return;
        for (int i = 0; i < 4; i++)
        {
            Projectile* aHead = thePlant->mBoard->AddProjectile(thePlant->mX + 66, thePlant->mY + 22, thePlant->mRenderOrder + 1, thePlant->mRow, ProjectileType::PROJECTILE_PEA);
            aHead->mDamageRangeFlags = thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);
            aHead->mMotionType = ProjectileMotion::MOTION_STAR;
            aHead->mVelX = i % 2 ? HEAD_SPEED : -HEAD_SPEED;
            aHead->mVelY = i / 2 ? HEAD_SPEED : -HEAD_SPEED;
            aHead->mHeadDamage = aDamage;
            aHead->mHeadType = aType;
            aHead->mRotationSpeed = 0.12f;
            Cheats_OnFire(thePlant, aHead);
        }
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_LIMBS_POP);
    }
}

bool ForceShroom_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_FORCE_SHROOM); }
bool AnglerShroom_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_ANGLER_SHROOM); }
bool ShroomTitans_Is(const Plant* thePlant) { return ForceShroom_Is(thePlant) || AnglerShroom_Is(thePlant); }

Plant* ShroomTitans_Target(Board* theBoard, int theCol, int theRow, SeedType theSeed)
{
    if (!Titan_IsSeed(theSeed))
        return nullptr;
    for (Plant* aPlant : theBoard->mPlants)
        if (!aPlant->mDead && aPlant->mRow == theRow && (aPlant->mPlantCol == theCol || aPlant->mPlantCol + 1 == theCol) &&
            Fusion(aPlant, theSeed) != SeedType::SEED_NONE && !aPlant->mSandboxHypno && !aPlant->NotOnGround())
            return aPlant;
    return nullptr;
}

void ShroomTitans_Make(Plant* theHalf, SeedType theSeed, bool theAwake)
{
    SeedType aTitan = Fusion(theHalf, theSeed);
    if (aTitan == SeedType::SEED_NONE)
        return;
    bool aWasShroom = BroodShroom_Is(theHalf);
    theHalf->mMegaFusion = aTitan;
    theHalf->mPlantFoodCountdown = 0;
    ShroomTitans_Setup(theHalf);
    // a Brood-shroom somebody woke up stays awake, whichever way round they fuse
    bool aSleeps = theHalf->StartsAsleep();
    bool anAsleep = aWasShroom ? theHalf->mIsAsleep : aSleeps && !theAwake;
    if (aSleeps && !anAsleep)
        theHalf->mCoffeeAwake = true;
    theHalf->SetSleeping(anAsleep);
    LawnApp* aApp = theHalf->mApp;
    aApp->PlayFoley(FoleyType::FOLEY_POLEVAULT);
    aApp->AddPvzpParticle(theHalf->mX + 80.0f, theHalf->mY + 40.0f, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_IMITATER_MORPH);
    if (Titan_Unlock(aApp, aTitan))
        theHalf->mBoard->DisplayAdvice(aTitan == SeedType::SEED_FORCE_SHROOM ? "You unlocked the FORCE-SHROOM! 9 spores with every shot." :
            "You unlocked the ANGLER-SHROOM! He shoots the heads of what he ate in an X.", MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
}

void ShroomTitans_Setup(Plant* thePlant)
{
    if (ForceShroom_Is(thePlant))
    {
        GatlingTurret_Setup(thePlant);
        thePlant->mStateCountdown = 0;   // he has no stem to come up on
    }
    else
        TankMaw_Setup(thePlant);
    thePlant->mPlantHealth = thePlant->mPlantMaxHealth = BROOD_HEALTH;
}

void AnglerShroom_Update(Plant* thePlant)
{
    if (thePlant->mState != PlantState::STATE_READY)
    {
        TitanChomper_Update(thePlant);
        if (thePlant->mState == PlantState::STATE_READY)
            thePlant->mLaunchCounter = TANK_HEAD_WAIT;   // done chewing
        return;
    }
    if (TankMaw_HeadsLeft(thePlant) > 0 && HasDiagonalTarget(thePlant))
    {
        // like the Tank Maw's they go before the next bite, but only when one of the four can hit somebody
        if (--thePlant->mLaunchCounter > 0)
            return;
        ShootHeads(thePlant);
        thePlant->mTurretShots = 0;
        thePlant->mLaunchCounter = TANK_HEAD_WAIT;
        return;
    }
    if (TitanChomper_Lock(thePlant))
    {
        thePlant->mTurretShots = 0;
        thePlant->mLaunchCounter = 0;
        return;
    }
    if (--thePlant->mLaunchCounter > 0)
        return;
    Zombie* aTarget = thePlant->FindTargetZombie(thePlant->mRow, PlantWeapon::WEAPON_PRIMARY);
    if (thePlant->mTurretShots == 0 && aTarget == nullptr && !Cheats_HasEnemyPlantTarget(thePlant, thePlant->mRow, PlantWeapon::WEAPON_PRIMARY))
    {
        thePlant->mLaunchCounter = 5;
        return;
    }
    for (int i = 0; i < ArmorTitans_Shots(thePlant); i++)   // v5.84
    {
        GatlingTurret_SetVolley(i);
        thePlant->Fire(aTarget, thePlant->mRow, PlantWeapon::WEAPON_PRIMARY);
    }
    GatlingTurret_SetVolley(0);
    thePlant->mTurretShots = (thePlant->mTurretShots + 1) % ANGLER_SPORES;   // how many of the 5 are out
    thePlant->mLaunchCounter = thePlant->mTurretShots > 0 ? ANGLER_SPORE_GAP : DeepSea_LaunchTime(thePlant, ANGLER_WAIT) - ANGLER_SPORE_GAP * (ANGLER_SPORES - 1);
}

void ForceShroom_Muzzle(const Plant* thePlant, int thePea, int theVolley, int& theX, int& theY)
{
    theX = thePlant->mX + 134 - static_cast<int>(theVolley * VOLLEY_BACK);
    theY = thePlant->mY - 3 + thePea * 13;   // like the Tank Maw's: any lower and they'd hit the roof
}

void AnglerShroom_Muzzle(const Plant* thePlant, int& theX, int& theY)
{
    theX = thePlant->mX + 112;
    theY = thePlant->mY + 14;
}

bool ForceShroom_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    Image* aBody = ModArt_Get("force_shroom_body");
    Image* aGun = ModArt_Get("force_shroom_gun");   // the same size, so they fit on top of each other
    if (aBody == nullptr || aGun == nullptr)
        return false;

    int aCounter = (thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41;
    float aSide = thePlant->mSandboxBackward ? -1.0f : 1.0f;
    float aSquash = sinf(aCounter * (thePlant->mIsAsleep ? 0.025f : 0.045f)) * 0.015f;   // he breathes, like a Brood-shroom
    float aKick = 0.0f;
    if (thePlant->mBoard && thePlant->mTurretShots > 0 && !thePlant->mIsAsleep)
    {
        bool aRapid = thePlant->mTurretShots >= TURRET_RAPID_SHOTS;
        if (thePlant->mLaunchCounter > (aRapid ? TURRET_WAIT_RAPID : TURRET_WAIT) - 8)
            aKick = -4.0f * aSide;   // a kick with every shot
        if (aRapid)
            aSquash += aCounter % 4 < 2 ? 0.008f : -0.008f;   // Rapid Charge: he shakes
    }
    float aScaleX = 1.0f + aSquash, aScaleY = 1.0f - aSquash;
    auto aDraw = [&](const Color& theColor, int theMode)
    {
        for (Image* aPart : { aBody, aGun })
        {
            SexyTransform2D aMatrix;
            PvzpScaleRotateTransformMatrix(aMatrix, g->mTransX + theX + 80.0f + (aPart == aGun ? aKick : 0.0f), g->mTransY + theY + 86.0f - aPart->GetHeight() * aScaleY / 2.0f, 0.0f,
                aSide * aScaleX, aScaleY);
            PvzpBltMatrix(g, aPart, aMatrix, g->mClipRect, theColor, theMode, Rect(0, 0, aPart->mWidth, aPart->mHeight));
        }
    };
    aDraw(thePlant->mSandboxHypno ? Color(235, 120, 255) : thePlant->mIsAsleep ? Color(150, 150, 170) : Color::White, Graphics::DRAWMODE_NORMAL);
    int aFlash = thePlant->mHighlighted ? 196 : std::clamp(thePlant->mEatenFlashCountdown * 3, 0, 255);
    if (aFlash > 0)
        aDraw(Color(255, 255, 255, aFlash), Graphics::DRAWMODE_ADDITIVE);
    return true;
}
