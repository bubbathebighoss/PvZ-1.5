// PvZ 1.5 (v5.34): see BroodShroom.h
#include "BroodShroom.h"
#include "ArmorTitans.h"
#include "Board.h"
#include "Cheats.h"
#include "DeepSea.h"
#include "MelonCannon.h"
#include "CabbageCannon.h"
#include "JuggerNut.h"
#include "KernelTitans.h"
#include "ModArt.h"
#include "NutTitans.h"
#include "Plant.h"
#include "Primal.h"
#include "Projectile.h"
#include "SandboxTiles.h"
#include "TitanRigDraw.h"
#include "Zombie.h"
#include "../ConstEnums.h"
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
    constexpr float SPORE_SPEED = 3.33f;   // a star's
    constexpr int   FOOD_GAP = 12;         // ticks between two bursts of his Plant Food

    Rect Area(const Plant* thePlant)   // 5 tiles wide around his middle; the lanes are checked by row
    {
        return Rect(thePlant->mX + 80 - 200, thePlant->mY - 100, 400, 280);
    }

    bool InArea(Plant* thePlant, Zombie* theZombie)
    {
        bool aBoss = theZombie->CoversRow(thePlant->mRow);
        if (!aBoss && std::abs(theZombie->mRow - thePlant->mRow) > 1)
            return false;
        if (theZombie->mOnHighGround != thePlant->IsOnHighGround())
            return false;
        if (SandboxTiles_IsPit(thePlant->mBoard, thePlant->mPlantCol, thePlant->mRow) && !SandboxTiles_ZombieInPit(theZombie) && !theZombie->IsFlying())
            return false;   // like fumes, not over the wall of a Concrete Pit
        return GetRectOverlap(Area(thePlant), theZombie->GetZombieRect()) > 0;
    }

    bool CanHit(Plant* thePlant, Zombie* theZombie)
    {
        return !theZombie->mDead && theZombie->EffectedByDamage(static_cast<unsigned int>(thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY)));
    }

    // somebody in the 3x5, or where one of the 8 spores would go
    bool HasTarget(Plant* thePlant)
    {
        for (Zombie* aZombie : thePlant->mBoard->mZombies)
        {
            if (!CanHit(thePlant, aZombie))
                continue;
            if (InArea(thePlant, aZombie))
                return true;
            Rect aRect = aZombie->GetZombieRect();
            if (aRect.mX >= LawnRight() || aRect.mX + aRect.mWidth <= 0)
                continue;
            int aX = std::abs(aRect.mX + aRect.mWidth / 2 - (thePlant->mX + 80));
            int aY = std::abs(aRect.mY + aRect.mHeight / 2 - (thePlant->mY + 40));
            if (aZombie->mRow == thePlant->mRow || aX < 40 || std::abs(aX - aY) < 50)
                return true;
        }
        return Cheats_HasEnemyPlantTarget(thePlant, thePlant->mRow, PlantWeapon::WEAPON_PRIMARY);
    }

    void Burst(Plant* thePlant)
    {
        LawnApp* aApp = thePlant->mApp;
        Board* aBoard = thePlant->mBoard;
        int aParticleOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, thePlant->mRow, 0);
        for (int aX : { 0, 160 })   // two Gloom-shroom clouds cover the 5 tiles
            aApp->AddPvzpParticle(thePlant->mX + static_cast<float>(aX), thePlant->mY + 40.0f, aParticleOrder, ParticleEffect::PARTICLE_GLOOMCLOUD);
        aApp->PlayFoley(FoleyType::FOLEY_FUME);

        for (Zombie* aZombie : aBoard->mZombies)
            if (CanHit(thePlant, aZombie) && InArea(thePlant, aZombie))
                aZombie->TakeDamage(BROOD_DAMAGE, 1U << static_cast<int>(DamageFlags::DAMAGE_HITS_SHIELD_AND_BODY));

        for (int i = 0; i < 8 * ArmorTitans_Shots(thePlant); i++)   // v5.84: a boosted one shoots a second ring behind the first
        {
            float aAngle = i * PI / 4.0f;
            Projectile* aSpore = aBoard->AddProjectile(thePlant->mX + 68, thePlant->mY + 25, thePlant->mRenderOrder - 1, thePlant->mRow,
                BroodCannon_Is(thePlant) ? ProjectileType::PROJECTILE_CABBAGE : BrutterShroom_Is(thePlant) ? BrutterShroom_Shot(i % 8) : ProjectileType::PROJECTILE_PUFF);   // v5.83 (Bubba): "shoots cabbages not spores"
            aSpore->mDamageRangeFlags = thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);
            aSpore->mMotionType = ProjectileMotion::MOTION_STAR;
            aSpore->mVelX = i % 4 == 2 ? 0.0f : cosf(aAngle) * SPORE_SPEED;   // exactly 0 for the straight ones: they keep their lane
            aSpore->mVelY = i % 4 == 0 ? 0.0f : sinf(aAngle) * SPORE_SPEED;
            if (i >= 8)
            {
                aSpore->mPosX -= aSpore->mVelX * 8.0f;
                aSpore->mPosY -= aSpore->mVelY * 8.0f;
            }
        }
    }
}

bool BroodShroom_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_BROOD_SHROOM);
}

bool BroodShroom_Shoots(const Plant* thePlant)
{
    return BroodShroom_Is(thePlant) || Juggerboard_Is(thePlant) || BroadCannon_Is(thePlant) || Broodkin_Is(thePlant) || BroodCannon_Is(thePlant) || BrutterShroom_Is(thePlant);
}

void BroodShroom_Setup(Plant* thePlant)
{
    thePlant->mPlantHealth = BROOD_HEALTH;
    thePlant->mPlantMaxHealth = BROOD_HEALTH;
    BroodShroom_Ready(thePlant);
}

void BroodShroom_Ready(Plant* thePlant)
{
    thePlant->mState = PlantState::STATE_NOTREADY;   // never the Cob Cannon's "ready", so a click doesn't aim him
    thePlant->mStateCountdown = 0;
    thePlant->mTurretShots = 0;                      // bursts done in this attack
    thePlant->mLaunchCounter = 60;
}

void BroodShroom_Update(Plant* thePlant)
{
    if (thePlant->mPlantFoodCountdown > 0 || --thePlant->mLaunchCounter > 0)
        return;
    if (thePlant->mTurretShots == 0 && !HasTarget(thePlant))
    {
        thePlant->mLaunchCounter = 5;
        return;
    }
    Burst(thePlant);
    thePlant->mTurretShots = (thePlant->mTurretShots + 1) % BROOD_BURSTS;
    thePlant->mLaunchCounter = thePlant->mTurretShots > 0 ? BROOD_BURST_GAP : DeepSea_LaunchTime(thePlant, BROOD_WAIT) - BROOD_BURST_GAP * (BROOD_BURSTS - 1);
}

// Plant Food (Claude's pick): 3 seconds of bursts without a stop
void BroodShroom_FoodTick(Plant* thePlant, int theTick)
{
    thePlant->mTurretShots = 0;
    thePlant->mLaunchCounter = BROOD_BURST_GAP;
    if (theTick % FOOD_GAP == 0)
        Burst(thePlant);
}

bool BroodShroom_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    static const char* const kBoard[] = { "juggerboard_1", "juggerboard_2", "juggerboard_3" };   // v5.39: cracks like the Jugger-nut
    bool aNut = Juggerboard_Is(thePlant);
    // v5.41: he moves piece by piece; the still picture below is only for when that picture is missing
    float aBurst = -1.0f;
    if (thePlant->mBoard && !thePlant->mIsAsleep)
    {
        if (thePlant->mPlantFoodCountdown > 0)
            aBurst = static_cast<float>(thePlant->mBoard->mMainCounter % FOOD_GAP) / FOOD_GAP;
        else if (thePlant->mTurretShots > 0)   // from the first burst until the last one goes off
            aBurst = std::clamp((BROOD_BURST_GAP - thePlant->mLaunchCounter) / static_cast<float>(BROOD_BURST_GAP), 0.0f, 1.0f);
    }
    if (!aNut && TitanRig_DrawBrood(thePlant, g, theX, theY, aBurst))
    {
        if (BrutterShroom_Is(thePlant))   // v5.97: the butter on his cap jumps a little with every burst
            TitanRig_DrawPiece(thePlant, g, "brutter_butter", theX, theY, 80.0f, -22.0f - (aBurst >= 0.0f ? 6.0f * sinf(aBurst * PI) : 0.0f));
        return true;
    }

    Image* aArt = ModArt_Get(aNut ? kBoard[JuggerNut_Stage(thePlant->mPlantHealth, thePlant->mPlantMaxHealth) - 1] : BrutterShroom_Is(thePlant) ? "brutter_shroom" : "brood_shroom");
    if (aArt == nullptr)
        return false;

    int aCounter = (thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41;
    float aSquash = sinf(aCounter * (thePlant->mIsAsleep ? 0.025f : 0.045f)) * 0.015f;   // he breathes
    if (thePlant->mBoard && !thePlant->mIsAsleep)
    {
        if (thePlant->mPlantFoodCountdown > 0)
            aSquash = sinf(aCounter * 2.0f * PI / FOOD_GAP) * 0.06f;
        else if (thePlant->mTurretShots > 0)   // in the middle of an attack: a puff with every burst
            aSquash = sinf((BROOD_BURST_GAP - thePlant->mLaunchCounter) * 2.0f * PI / BROOD_BURST_GAP) * 0.05f;
    }
    if (aNut)
    {
        aSquash *= 0.6f;   // he's mostly shell
        if (thePlant->mBoard && thePlant->mRecentlyEatenCountdown > 0)
            theX += thePlant->mBoard->mMainCounter % 8 < 4 ? 0.7f : -0.7f;   // he shakes a little while he's eaten
    }
    float aScaleX = 1.0f + aSquash, aScaleY = 1.0f - aSquash;
    SexyTransform2D aMatrix;
    PvzpScaleRotateTransformMatrix(aMatrix, g->mTransX + theX + 80.0f, g->mTransY + theY + 86.0f - aArt->GetHeight() * aScaleY / 2.0f, 0.0f,
        thePlant->mSandboxBackward ? -aScaleX : aScaleX, aScaleY);
    Rect aSrc(0, 0, aArt->mWidth, aArt->mHeight);
    Color aColor = thePlant->mSandboxHypno ? Color(235, 120, 255) : thePlant->mIsAsleep ? Color(150, 150, 170) :
        aNut && thePlant->mPlantHealth > thePlant->mPlantMaxHealth ? Color(175, 195, 235) : Color(255, 255, 255);   // steel while his Plant Food lasts
    PvzpBltMatrix(g, aArt, aMatrix, g->mClipRect, aColor, Graphics::DRAWMODE_NORMAL, aSrc);

    int aFlash = thePlant->mHighlighted ? 196 : std::clamp(thePlant->mEatenFlashCountdown * 3, 0, 255);
    if (aFlash > 0)
        PvzpBltMatrix(g, aArt, aMatrix, g->mClipRect, Color(255, 255, 255, aFlash), Graphics::DRAWMODE_ADDITIVE, aSrc);
    return true;
}
