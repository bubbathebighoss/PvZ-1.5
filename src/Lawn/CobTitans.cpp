// PvZ 1.5 (v5.83): see CobTitans.h
#include "CobTitans.h"
#include "Badges.h"
#include "ArmorTitans.h"
#include "Board.h"
#include "GatlingTurret.h"
#include "MelonCannon.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "Projectile.h"
#include "Zombie.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpParticle.h"
#include "System/PlayerInfo.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include "misc/SexyMatrix.h"
#include <algorithm>
#include <cmath>
#include <cstdint>

using namespace Sexy;

#include "Cheats.h"   // after the namespace, like the other mod files that use its Graphics*

namespace
{
    constexpr int COB_SLOT = 47, CRYO_BIT = 1 << 17, PYRO_BIT = 1 << 18, KERNEL_BIT = 1 << 22, NUT_BIT = 1 << 30, MAW_BIT = static_cast<int>(1u << 31);   // mPurchases (the rest of 47 is PlantFood.cpp's)
    constexpr int KERNEL_SLOT = 48, BRUTTER_BIT = 1 << 1, CABBAGE_KERNEL_BIT = 1 << 2, KERNEL_CANNON_BIT = 1 << 3;   // v5.97: 47 is full. (40 to 46 are PlantFood.cpp's sale counters)
    constexpr int PYRO_BLASTS = 2;    // Claude's pick: 3600 damage, so one cob takes a Gargantuar
    constexpr int KICK_TICKS = 24;
    constexpr int BRAIN_FREEZE_ZOMBIES = 15;   // v5.88: for the Brain Freeze achievement
    constexpr int BUTTER_RADIUS = 200;   // v5.84, Claude's pick: the blast is 115

    int SlotOf(SeedType theTitan)
    {
        return theTitan == SeedType::SEED_BRUTTER_SHROOM || theTitan == SeedType::SEED_CABBAGE_KERNEL || theTitan == SeedType::SEED_KERNEL_CANNON ? KERNEL_SLOT : COB_SLOT;
    }

    int BitOf(SeedType theTitan)
    {
        if (SlotOf(theTitan) == KERNEL_SLOT)
            return theTitan == SeedType::SEED_BRUTTER_SHROOM ? BRUTTER_BIT : theTitan == SeedType::SEED_CABBAGE_KERNEL ? CABBAGE_KERNEL_BIT : KERNEL_CANNON_BIT;
        return theTitan == SeedType::SEED_CRYO_CANNON ? CRYO_BIT : theTitan == SeedType::SEED_KERNEL_PEA ? KERNEL_BIT :
            theTitan == SeedType::SEED_KERNEL_NUT ? NUT_BIT : theTitan == SeedType::SEED_KERNEL_MAW ? MAW_BIT : PYRO_BIT;
    }

    // like an Ice-shroom, everywhere on the lawn
    void FreezeAll(Plant* thePlant)
    {
        Board* aBoard = thePlant->mBoard;
        int aFrozen = 0;
        for (Zombie* aZombie : aBoard->mZombies)
            if (!aZombie->mDead && aZombie->mMindControlled == thePlant->mSandboxHypno)
            {
                aZombie->HitIceTrap();
                aFrozen += !aZombie->IsDeadOrDying() && aZombie->mIceTrapCounter > 0;
            }
        if (aFrozen >= BRAIN_FREEZE_ZOMBIES && !thePlant->mSandboxHypno && !Cheats_IsSandbox())
            Badges_Give(thePlant->mApp, BADGE_BRAIN_FREEZE);   // v5.88
        aBoard->mIceTrapCounter = 300;
        if (PvzpParticleSystem* aSparkle = thePlant->mApp->ParticleTryToGet(aBoard->mPoolSparklyParticleID))
            aSparkle->mDontUpdate = false;
        if (Zombie* aBoss = aBoard->GetBossZombie(); aBoss && !thePlant->mSandboxHypno)
            aBoss->BossDestroyFireball();
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_FROZEN);
        thePlant->mApp->AddPvzpParticle(thePlant->mX + 80.0f, thePlant->mY + 20.0f, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_ICE_TRAP);
    }
}

bool CryoCannon_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_CRYO_CANNON); }
bool PyroCannon_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_PYRO_CANNON); }
bool CobTitans_Is(const Plant* thePlant) { return CryoCannon_Is(thePlant) || PyroCannon_Is(thePlant); }
bool KernelPea_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_KERNEL_PEA); }

SeedType KernelPea_Fusion(const Plant* thePlant, SeedType theSeed)
{
    if (thePlant->mSeedType != SeedType::SEED_COBCANNON || thePlant->mMegaFusion != SeedType::SEED_NONE)
        return SeedType::SEED_NONE;
    return theSeed == SeedType::SEED_GATLING_TURRET ? SeedType::SEED_KERNEL_PEA : theSeed == SeedType::SEED_JUGGER_NUT ? SeedType::SEED_KERNEL_NUT :   // v5.94
        theSeed == SeedType::SEED_TITAN_CHOMPER ? SeedType::SEED_KERNEL_MAW : theSeed == SeedType::SEED_BROOD_SHROOM ? SeedType::SEED_BRUTTER_SHROOM :   // v5.97
        theSeed == SeedType::SEED_CABBAGE_CANNON ? SeedType::SEED_CABBAGE_KERNEL : theSeed == SeedType::SEED_MELON_CANNON ? SeedType::SEED_KERNEL_CANNON : SeedType::SEED_NONE;
}

bool CobTitans_Unlocked(LawnApp* theApp, SeedType theTitan)
{
    return theApp && theApp->mPlayerInfo && (theApp->mPlayerInfo->mPurchases[SlotOf(theTitan)] & BitOf(theTitan)) != 0;
}

bool CobTitans_Unlock(LawnApp* theApp, SeedType theTitan)
{
    if (theApp->mPlayerInfo == nullptr || CobTitans_Unlocked(theApp, theTitan))
        return false;
    theApp->mPlayerInfo->mPurchases[SlotOf(theTitan)] |= BitOf(theTitan);
    theApp->WriteCurrentUserConfig();
    return true;
}

Plant* CobTitans_Target(Board* theBoard, int theCol, int theRow, SeedType theSeed)
{
    if (theSeed != SeedType::SEED_ICESHROOM && theSeed != SeedType::SEED_JALAPENO)
        return nullptr;
    for (Plant* aPlant : theBoard->mPlants)
        if (!aPlant->mDead && aPlant->mSeedType == SeedType::SEED_COBCANNON && aPlant->mMegaFusion == SeedType::SEED_NONE && aPlant->mRow == theRow &&
            (aPlant->mPlantCol == theCol || aPlant->mPlantCol + 1 == theCol) && !aPlant->mSandboxHypno && !aPlant->NotOnGround())
            return aPlant;
    return nullptr;
}

void CobTitans_Make(Plant* theCannon, SeedType theSeed)
{
    SeedType aTitan = theSeed == SeedType::SEED_ICESHROOM ? SeedType::SEED_CRYO_CANNON : SeedType::SEED_PYRO_CANNON;
    LawnApp* aApp = theCannon->mApp;
    theCannon->mMegaFusion = aTitan;   // the rest goes on: a loaded Cob Cannon stays loaded
    CobTitans_Setup(theCannon);
    aApp->PlayFoley(FoleyType::FOLEY_POLEVAULT);
    aApp->AddPvzpParticle(theCannon->mX + 80.0f, theCannon->mY + 40.0f, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_IMITATER_MORPH);
    if (Titan_Unlock(aApp, aTitan))
        theCannon->mBoard->DisplayAdvice(aTitan == SeedType::SEED_CRYO_CANNON ? "You unlocked the CRYO CANNON! Every shot freezes the whole lawn." :
            "You unlocked the PYRO CANNON! Twice the blast, in half the time.", MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
}

void CobTitans_Setup(Plant* thePlant)
{
    thePlant->mPlantHealth = thePlant->mPlantMaxHealth = TITAN_HEALTH;
    thePlant->mCabbageKick = 0;
}

void CobTitans_Update(Plant* thePlant)
{
    if ((CobTitans_Is(thePlant) || ButterPumpkin_Is(thePlant)) && thePlant->mCabbageKick > 0)
        thePlant->mCabbageKick--;
}

int CobTitans_ReloadTicks(const Plant* thePlant, int theTicks)
{
    return PyroCannon_Is(thePlant) ? theTicks / 2 : theTicks;   // Bubba: half the recharge
}

void CobTitans_Launched(Plant* thePlant, Projectile* theCob)
{
    if (ButterPumpkin_Is(thePlant))
    {
        theCob->mCobKind = COB_BUTTER;
        thePlant->mCabbageKick = KICK_TICKS;
    }
    if (!CobTitans_Is(thePlant))
        return;
    theCob->mCobKind = CryoCannon_Is(thePlant) ? COB_ICE : COB_FIRE;
    thePlant->mCabbageKick = KICK_TICKS;
    if (CryoCannon_Is(thePlant))
        FreezeAll(thePlant);
    else
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_JALAPENO_IGNITE);
}

void CobTitans_Butter(const Projectile* theCob)
{
    if (theCob->mCobKind != COB_BUTTER)
        return;
    bool aHypnoShot = (theCob->mDamageRangeFlags & (1 << static_cast<int>(DamageRangeFlags::DAMAGES_ONLY_MINDCONTROLLED))) != 0;
    int aX = static_cast<int>(theCob->mPosX) + 80, aY = static_cast<int>(theCob->mPosY) + 40;
    for (Zombie* aZombie : theCob->mBoard->mZombies)
        if (!aZombie->mDead && !aZombie->IsDeadOrDying() && aZombie->mMindControlled == aHypnoShot && GetCircleRectOverlap(aX, aY, BUTTER_RADIUS, aZombie->GetZombieRect()))
            aZombie->ApplyButter();
    theCob->mApp->PlayFoley(FoleyType::FOLEY_BUTTER);
}

int CobTitans_Blasts(const Projectile* theCob)
{
    return theCob->mCobKind == COB_FIRE ? PYRO_BLASTS : 1;
}

Image* CobTitans_Cob(const Projectile* theCob, Image* theImage)
{
    return theCob->mCobKind == COB_PLAIN || theCob->mCobKind == COB_BUTTER ? theImage : MelonCannon_Recolored(theImage, theCob->mCobKind == COB_ICE ? SHOT_ICE : SHOT_FIRE);
}

bool CobTitans_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    Image* aArt = ModArt_Get(CryoCannon_Is(thePlant) ? "cryo_cannon" : "pyro_cannon");
    if (aArt == nullptr || !CobTitans_Is(thePlant))
        return false;

    int aCounter = (thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41;
    float aSide = thePlant->mSandboxBackward ? -1.0f : 1.0f;
    float aSquash = std::sin(aCounter * 0.045f) * 0.01f;
    bool aLoading = thePlant->mBoard && (thePlant->mState == PlantState::STATE_COBCANNON_ARMING || thePlant->mState == PlantState::STATE_COBCANNON_LOADING);
    bool aReady = thePlant->mBoard && thePlant->mState == PlantState::STATE_COBCANNON_READY;
    if (thePlant->mBoard && (thePlant->mRecentlyEatenCountdown > 0 || (thePlant->mState == PlantState::STATE_COBCANNON_FIRING && thePlant->mShootingCounter > 0)))
        theX += thePlant->mBoard->mMainCounter % 8 < 4 ? 0.9f : -0.9f;   // shakes while he's eaten, and before a shot
    if (thePlant->mCabbageKick > 0)
    {
        float aKick = static_cast<float>(thePlant->mCabbageKick) / KICK_TICKS;
        theX -= aSide * 7.0f * aKick;
        aSquash += 0.08f * aKick;
    }
    float aScaleX = 1.0f + aSquash, aScaleY = 1.0f - aSquash;
    SexyTransform2D aMatrix;
    PvzpScaleRotateTransformMatrix(aMatrix, g->mTransX + theX + 80.0f, g->mTransY + theY + 86.0f - aArt->GetHeight() * aScaleY / 2.0f, 0.0f, aSide * aScaleX, aScaleY);
    Rect aSrc(0, 0, aArt->mWidth, aArt->mHeight);
    Color aColor = thePlant->mSandboxHypno ? Color(235, 120, 255) : aLoading ? Color(165, 165, 175) : Color(255, 255, 255);   // darker until he's loaded
    PvzpBltMatrix(g, aArt, aMatrix, g->mClipRect, aColor, Graphics::DRAWMODE_NORMAL, aSrc);

    int aFlash = thePlant->mHighlighted ? 196 : std::clamp(thePlant->mEatenFlashCountdown * 3, 0, 255);
    if (aReady)
        aFlash = std::max(aFlash, static_cast<int>(35.0f + 35.0f * std::sin(aCounter * 0.084f)));   // glows like the Cob Cannon's cob
    if (aFlash > 0)
        PvzpBltMatrix(g, aArt, aMatrix, g->mClipRect, Color(255, 255, 255, aFlash), Graphics::DRAWMODE_ADDITIVE, aSrc);
    return true;
}
