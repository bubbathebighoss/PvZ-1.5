// PvZ 1.5 (v5.21): see GatlingTurret.h
#include "GatlingTurret.h"
#include "Badges.h"
#include "ArmorTitans.h"
#include "ArmorPumpkin.h"   // PvZ 1.5 (v5.45)
#include "Board.h"
#include "Cheats.h"
#include "Coin.h"
#include "DeepSea.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "Projectile.h"
#include "ShroomTitans.h"
#include "SurvivalDeluxe.h"
#include "JuggerNut.h"
#include "BroodShroom.h"
#include "MelonCannon.h"
#include "CabbageCannon.h"
#include "CobTitans.h"
#include "NutTitans.h"
#include "TankMaw.h"
#include "TitanChomper.h"
#include "TitanRigDraw.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "System/PlayerInfo.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include "misc/SexyMatrix.h"
#include <algorithm>
#include <cmath>

using namespace Sexy;

namespace
{
    constexpr int      TURRET_SLOT = 76;             // mPurchases
    constexpr uint32_t TURRET_BIT = 1u << 14;
    constexpr uint32_t MAW_BIT = 1u << 15;           // v5.24
    constexpr uint32_t TANK_BIT = 1u << 16;          // v5.25
    constexpr uint32_t JUGGER_BIT = 1u << 17;        // v5.28
    constexpr uint32_t BROOD_BIT = 1u << 21;         // v5.34 (18 to 20 are kLabPlants in Gods.cpp)
    constexpr uint32_t PEANUT_BIT = 1u << 26;        // v5.38
    constexpr uint32_t ZILLA_BIT = 1u << 27;
    constexpr uint32_t BOARD_BIT = 1u << 28;         // v5.39: Juggerboard
    constexpr uint32_t FORCE_BIT = 1u << 29;         // v5.40
    constexpr uint32_t ANGLER_BIT = 1u << 30;
    constexpr uint32_t ARMOR_BIT = 1u << 31;         // v5.45
    constexpr int      TURRET_RISE_TICKS = 60;       // he comes up on his stem when he's planted (mStateCountdown)
    constexpr float    TURRET_RISE = 26.0f;          // px his head starts lower
    constexpr int      TURRET_KICK_TICKS = 8;
    constexpr int      PEAS = 3;
    constexpr int      PEA_GAP = 21;                 // px from one pea to the next

    constexpr int TRICK_TICKS = 250;
    constexpr int TRICK_POP_TICKS = 20;              // he pops in
    constexpr int TRICK_HAT_START = 160;             // ticks left when the hat goes up
    constexpr int TRICK_HAT_TICKS = 40;
    constexpr float TRICK_HAT_UP = 34.0f;
    constexpr float TRICK_ABOVE = 44.0f;             // px over the plant (v5.41)
    constexpr float TRICK_SIZE = 0.8f;
    constexpr int TRICK_WAKE_TICKS = 61;             // v5.61: after his trick; the wake up sound comes at 60

    int gPea = -1;   // which pea of a shot Plant::Fire is making, 0 is the top one
    unsigned gButter = 0;   // v5.85: which of the Kernel Pea's 12 are butter, a bit each
    int gVolley = 0; // v5.40: and in which volley, they fly behind each other

    int Wait(Plant* thePlant)
    {
        return DeepSea_LaunchTime(thePlant, thePlant->mTurretShots >= TURRET_RAPID_SHOTS ? TURRET_WAIT_RAPID : TURRET_WAIT);
    }

    void Shoot(Plant* thePlant, Zombie* theTarget)
    {
        int aCount = GatlingCannon_Is(thePlant) ? GATLING_MELONS : KernelPea_Is(thePlant) ? KERNEL_SHOTS : PEAS;   // v5.42 (Bubba)
        int aVolleys = (ForceShroom_Is(thePlant) ? FORCE_VOLLEYS : 1) * ArmorTitans_Shots(thePlant);   // v5.40, v5.84
        for (gVolley = 0; gVolley < aVolleys; gVolley++)
        {
            gButter = 0;   // v5.85 (Bubba: "3 (or 6 when boosted) of these can be butter")
            for (int i = 0; i < KERNEL_BUTTERS && KernelPea_Is(thePlant); i++)
                if (Rand(4) == 0)
                    gButter |= 1u << Rand(KERNEL_SHOTS);
            for (gPea = 0; gPea < aCount; gPea++)
                thePlant->Fire(theTarget, thePlant->mRow, PlantWeapon::WEAPON_PRIMARY);
        }
        gPea = -1;
        gVolley = 0;
    }

    Plant* PlainPlantAt(Board* theBoard, int theCol, int theRow, SeedType theSeed)
    {
        Plant* aPlant = theBoard->GetTopPlantAt(theCol, theRow, theSeed == SeedType::SEED_PUMPKINSHELL ? PlantPriority::TOPPLANT_ONLY_PUMPKIN : PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
        return aPlant && aPlant->mSeedType == theSeed && aPlant->mMegaFusion == SeedType::SEED_NONE && !aPlant->mMegaGatling && !aPlant->mSandboxHypno ? aPlant : nullptr;
    }

    void Puff(Plant* thePlant)
    {
        thePlant->mApp->AddPvzpParticle(thePlant->mX + 40.0f, thePlant->mY + 40.0f, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_IMITATER_MORPH);
    }

    // v5.24: his tricks. The middle plant tells them apart
    struct Trick
    {
        SeedType    mMiddle, mSides, mResult;
        uint32_t    mBit;       // in mPurchases[TURRET_SLOT]: made one before (0: the Melon Cannon has a slot of his own)
        const char* mHint;
        const char* mUnlocked;
    };
    const Trick kTricks[] = {
        { SeedType::SEED_THREEPEATER, SeedType::SEED_REPEATER, SeedType::SEED_GATLING_TURRET, TURRET_BIT,
          "His trick needs a Repeater on each side of the Threepeater", "You unlocked the GATLING PEA TURRET! It needs 2 tiles side by side." },
        { SeedType::SEED_CHOMPER, SeedType::SEED_CHOMPER, SeedType::SEED_TITAN_CHOMPER, MAW_BIT,
          "His trick needs a Chomper on each side of this one", "You unlocked the TITAN CHOMPER MAW! It needs 2 tiles side by side." },
        { SeedType::SEED_TALLNUT, SeedType::SEED_WALLNUT, SeedType::SEED_JUGGER_NUT, JUGGER_BIT,   // v5.28
          "His trick needs a Wall-nut on each side of the Tall-nut", "You unlocked the JUGGER-NUT! It needs 2 tiles side by side." },
        { SeedType::SEED_GLOOMSHROOM, SeedType::SEED_PUFFSHROOM, SeedType::SEED_BROOD_SHROOM, BROOD_BIT,   // v5.34
          "His trick needs a Puff-shroom on each side of the Gloom-shroom", "You unlocked the BROOD-SHROOM! It needs 2 tiles side by side." },
        { SeedType::SEED_KERNELPULT, SeedType::SEED_MELONPULT, SeedType::SEED_MELON_CANNON, 0u,   // v5.42
          "His trick needs a Melon-pult on each side of the Kernel-pult", "You unlocked the MELON CANNON! It needs 2 tiles side by side. Click him to aim." },
        { SeedType::SEED_MAGNETSHROOM, SeedType::SEED_PUMPKINSHELL, SeedType::SEED_ARMOR_PUMPKIN, ARMOR_BIT,   // v5.45: what's inside the Pumpkins stays
          "His trick needs a Pumpkin on each side of the Magnet-shroom", "You unlocked the ARMOR PUMPKIN! It covers 2 tiles." },
        { SeedType::SEED_CABBAGEPULT, SeedType::SEED_CABBAGEPULT, SeedType::SEED_CABBAGE_CANNON, 0u,   // v5.83
          "His trick needs a Cabbage-pult on each side of this one", "You unlocked the CABBAGE CANNON! It needs 2 tiles side by side." },
    };

    const Trick* TrickOf(const Plant* theMiddle)
    {
        for (const Trick& aTrick : kTricks)
            if (theMiddle && theMiddle->mSeedType == aTrick.mMiddle)
                return &aTrick;
        return nullptr;
    }

    bool Unlocked(LawnApp* theApp, uint32_t theBit)
    {
        return theApp && theApp->mPlayerInfo && (static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[TURRET_SLOT]) & theBit) != 0;
    }

    bool Unlock(LawnApp* theApp, uint32_t theBit)   // true the first time
    {
        if (theApp->mPlayerInfo == nullptr || Unlocked(theApp, theBit))
            return false;
        theApp->mPlayerInfo->mPurchases[TURRET_SLOT] |= theBit;
        theApp->WriteCurrentUserConfig();
        return true;
    }
}

bool GatlingTurret_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_GATLING_TURRET);
}

bool GatlingTurret_HasGun(const Plant* thePlant)
{
    return GatlingTurret_Is(thePlant) || TankMaw_Is(thePlant) || PeanutTitan_Is(thePlant) || ShroomTitans_Is(thePlant) || GatlingCannon_Is(thePlant) || GatlingPumpkin_Is(thePlant) || KernelPea_Is(thePlant);
}

bool Titan_Unlock(LawnApp* theApp, SeedType theTitan)
{
    // v5.88: every fusion comes through here, and so do the tricks with no bit of their own. A Cob Cannon with an Ice-shroom or a
    // Jalapeno isn't two titans
    bool aTrick = std::any_of(std::begin(kTricks), std::end(kTricks), [&](const Trick& t) { return t.mResult == theTitan; });
    if (!aTrick && theTitan != SeedType::SEED_CRYO_CANNON && theTitan != SeedType::SEED_PYRO_CANNON && !Cheats_IsSandbox())
        Badges_Give(theApp, BADGE_TITAN_TEAM_UP);
    if (MelonCannon_IsSeed(theTitan))
        return MelonCannon_Unlock(theApp, theTitan);   // v5.42
    if (ArmorTitans_IsSeed(theTitan))
        return ArmorTitans_Unlock(theApp, theTitan);   // v5.58
    if (CabbageCannon_IsSeed(theTitan))
        return CabbageCannon_Unlock(theApp, theTitan);   // v5.83
    if (theTitan == SeedType::SEED_CROWN_PUMPKIN)
        return CrownPumpkin_Unlock(theApp);   // v5.96
    if (CobTitans_IsSeed(theTitan))
        return CobTitans_Unlock(theApp, theTitan);
    return Unlock(theApp, theTitan == SeedType::SEED_JUGGERBOARD ? BOARD_BIT : theTitan == SeedType::SEED_FORCE_SHROOM ? FORCE_BIT : theTitan == SeedType::SEED_ANGLER_SHROOM ? ANGLER_BIT :
        theTitan == SeedType::SEED_PEANUT_TITAN ? PEANUT_BIT : theTitan == SeedType::SEED_CHOMPIZILLA ? ZILLA_BIT : theTitan == SeedType::SEED_TANK_MAW ? TANK_BIT : theTitan == SeedType::SEED_TITAN_CHOMPER ? MAW_BIT : TURRET_BIT);
}

bool BroodShroom_Unlocked(LawnApp* theApp) { return Unlocked(theApp, BROOD_BIT); }
bool ArmorPumpkin_Unlocked(LawnApp* theApp) { return Unlocked(theApp, ARMOR_BIT); }
bool JuggerNut_Unlocked(LawnApp* theApp) { return Unlocked(theApp, JUGGER_BIT); }
bool PeanutTitan_Unlocked(LawnApp* theApp) { return Unlocked(theApp, PEANUT_BIT); }
bool Chompizilla_Unlocked(LawnApp* theApp) { return Unlocked(theApp, ZILLA_BIT); }
bool Juggerboard_Unlocked(LawnApp* theApp) { return Unlocked(theApp, BOARD_BIT); }
bool ForceShroom_Unlocked(LawnApp* theApp) { return Unlocked(theApp, FORCE_BIT); }
bool AnglerShroom_Unlocked(LawnApp* theApp) { return Unlocked(theApp, ANGLER_BIT); }
bool TankMaw_Unlocked(LawnApp* theApp) { return Unlocked(theApp, TANK_BIT); }
bool GatlingTurret_Unlocked(LawnApp* theApp) { return Unlocked(theApp, TURRET_BIT); }
bool TitanChomper_Unlocked(LawnApp* theApp) { return Unlocked(theApp, MAW_BIT); }

bool GatlingTurret_CanStand(Board* theBoard, int theCol, int theRow)
{
    theCol = ArmorPumpkin_TitanCol(theBoard, theCol, theRow);   // v5.67
    Plant* aArmor = theBoard->GetPumpkinAt(theCol, theRow);
    if (!ArmorPumpkin_Armored(aArmor) || aArmor->mPlantCol != theCol)
        aArmor = nullptr;   // v5.45: an Armor Pumpkin around the same two tiles isn't in the way
    for (int aCol = theCol; aCol <= theCol + 1; aCol++)
        if (aCol >= LawnCols() || theBoard->CanPlantAt(aCol, theRow, SeedType::SEED_PEASHOOTER) != PlantingReason::PLANTING_OK ||
            theBoard->GetTopPlantAt(aCol, theRow, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION) ||
            theBoard->GetTopPlantAt(aCol, theRow, PlantPriority::TOPPLANT_ONLY_PUMPKIN) != aArmor)
            return false;
    return !theBoard->GetFlowerPotAt(theCol, theRow) == !theBoard->GetFlowerPotAt(theCol + 1, theRow);
}

void GatlingTurret_Setup(Plant* thePlant)
{
    thePlant->mPlantHealth = TITAN_HEALTH;
    thePlant->mPlantMaxHealth = TITAN_HEALTH;
    thePlant->mTurretShots = 0;
    thePlant->mState = PlantState::STATE_NOTREADY;   // never the Cob Cannon's "ready", so a click doesn't aim him
    thePlant->mStateCountdown = thePlant->IsInPlay() ? TURRET_RISE_TICKS : 0;
    thePlant->mLaunchCounter = TURRET_RISE_TICKS;
}

void GatlingTurret_Update(Plant* thePlant)
{
    if (thePlant->mStateCountdown > 0 || --thePlant->mLaunchCounter > 0)
        return;
    Zombie* aTarget = thePlant->FindTargetZombie(thePlant->mRow, PlantWeapon::WEAPON_PRIMARY);
    if (aTarget == nullptr && !Cheats_HasEnemyPlantTarget(thePlant, thePlant->mRow, PlantWeapon::WEAPON_PRIMARY))
    {
        thePlant->mTurretShots = 0;   // he stopped, so the Rapid Charge starts over
        thePlant->mLaunchCounter = 5;
        return;
    }
    Shoot(thePlant, aTarget);
    thePlant->mTurretShots++;
    if (thePlant->mTurretShots == TURRET_RAPID_SHOTS)
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_POLEVAULT);
    thePlant->mLaunchCounter = Wait(thePlant);
}

// Plant Food (Claude's pick): a storm of peas, and he comes out of it in Rapid Charge
void GatlingTurret_FoodTick(Plant* thePlant, int theTick)
{
    thePlant->mTurretShots = TURRET_RAPID_SHOTS;
    thePlant->mLaunchCounter = TURRET_WAIT_RAPID;
    if (GatlingCannon_Is(thePlant) || KernelPea_Is(thePlant))
    {
        if (theTick % 10 == 0)   // v5.42: melons (and kernels) need somebody to fall on
            Shoot(thePlant, thePlant->FindTargetZombie(thePlant->mRow, PlantWeapon::WEAPON_PRIMARY));
        return;
    }
    if (theTick % 5 == 0)
        Shoot(thePlant, nullptr);
}

void GatlingTurret_Muzzle(const Plant* thePlant, int& theX, int& theY)
{
    if (TankMaw_Is(thePlant))
    {
        TankMaw_Muzzle(thePlant, std::max(gPea, 0), theX, theY);   // v5.25
        return;
    }
    if (PeanutTitan_Is(thePlant))
    {
        PeanutTitan_Muzzle(thePlant, std::max(gPea, 0), theX, theY);   // v5.38
        return;
    }
    if (ForceShroom_Is(thePlant))
    {
        ForceShroom_Muzzle(thePlant, std::max(gPea, 0), gVolley, theX, theY);   // v5.40
        return;
    }
    if (AnglerShroom_Is(thePlant))
    {
        AnglerShroom_Muzzle(thePlant, theX, theY);
        return;
    }
    if (GatlingCannon_Is(thePlant))
    {
        static const int kBarrels[GATLING_MELONS][2] = { { 122, -46 }, { 104, -24 }, { 104, -4 }, { 124, -8 }, { 118, 10 } };   // v5.42
        const int* aSpot = kBarrels[std::max(gPea, 0)];
        theX = thePlant->mX + aSpot[0];
        theY = thePlant->mY + aSpot[1];
        return;
    }
    if (GatlingPumpkin_Is(thePlant) && !thePlant->mOgSkin)
    {
        theX = thePlant->mX + 134;   // v5.67: his gun is built into the front of the shell; as low as the Peanut Titan's, so they clear the roof
        theY = thePlant->mY - 11 + std::max(gPea, 0) * 17;
        return;
    }
    if (KernelPea_Is(thePlant))
    {
        float aTurn = std::max(gPea, 0) * 6.2831853f / KERNEL_SHOTS;   // v5.85: all around his barrels
        theX = thePlant->mX + 104 + static_cast<int>(8.0f * std::cos(aTurn));
        theY = thePlant->mY - 12 + static_cast<int>(16.0f * std::sin(aTurn));
        return;
    }
    theX = thePlant->mX + 112;
    theY = thePlant->mY - 21 + std::max(gPea, 0) * PEA_GAP - ArmorTitans_Lift(thePlant);
}

bool GatlingTurret_Butter()
{
    return gPea >= 0 && (gButter >> gPea & 1u) != 0;
}

int GatlingTurret_Shot()
{
    return std::max(gPea, 0);
}

// v5.84: a boosted one's second shot flies right behind the first (a Force-shroom's muzzle does that by itself)
void GatlingTurret_SetVolley(int theVolley) { gVolley = theVolley; }
int GatlingTurret_VolleyBack(const Plant* thePlant) { return ForceShroom_Is(thePlant) ? 0 : gVolley * 24; }

void GatlingTurret_Fired(Projectile* theProjectile)
{
    theProjectile->mHitsTiny = true;   // v5.68 (the top pea still flies over every Imp)
    if (!TankMaw_Fired(theProjectile) && theProjectile->mProjectileType != ProjectileType::PROJECTILE_MELON)   // v5.25; v5.42: a lobbed melon is no high pea
        theProjectile->mHighPea = gPea == 0;
}

bool GatlingTurret_FliesOver(const Projectile* theProjectile, const Zombie* theZombie)
{
    return theProjectile->mHighPea && theZombie->mZombieType == ZombieType::ZOMBIE_IMP && theZombie->mAltitude < 25.0f;   // not one in the air
}

bool GatlingTurret_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    // v5.41: he moves piece by piece; the two still pictures below are only for when that picture is missing
    bool aFood = thePlant->mPlantFoodCountdown > 0;   // in the pea storm the wait never counts down
    float aSince = aFood && thePlant->mBoard ? static_cast<float>(thePlant->mBoard->mMainCounter % 10) : static_cast<float>(std::max(0, Wait(thePlant) - thePlant->mLaunchCounter));
    if (TitanRig_DrawTurret(thePlant, g, theX, theY, std::clamp(thePlant->mStateCountdown / static_cast<float>(TURRET_RISE_TICKS), 0.0f, 1.0f), aSince))
        return true;

    Image* aHead = ModArt_Get("gatling_turret_head");
    Image* aBase = ModArt_Get("gatling_turret_base");
    if (aHead == nullptr || aBase == nullptr)
        return false;

    int aCounter = (thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41;
    float aRise = std::clamp(thePlant->mStateCountdown / static_cast<float>(TURRET_RISE_TICKS), 0.0f, 1.0f);
    float aLeft = theX + 80.0f - aBase->GetWidth() / 2.0f;
    float aTop = theY + 84.0f - aBase->GetHeight();
    float aHeadX = aLeft;
    float aHeadY = aTop + aRise * aRise * TURRET_RISE + 1.0f + sinf(aCounter * 0.045f);
    bool aShooting = thePlant->mTurretShots > 0 && thePlant->mBoard != nullptr;
    if (aShooting && thePlant->mLaunchCounter > Wait(thePlant) - TURRET_KICK_TICKS)
        aHeadX -= thePlant->mSandboxBackward ? -2.0f : 2.0f;
    if (aShooting && thePlant->mTurretShots >= TURRET_RAPID_SHOTS)
        aHeadY += aCounter % 4 < 2 ? 0.7f : -0.7f;   // Rapid Charge: he shakes

    auto aDraw = [&](Graphics& theG)
    {
        if (thePlant->mSandboxBackward)
        {
            theG.DrawImageMirror(aHead, static_cast<int>(aHeadX), static_cast<int>(aHeadY));
            theG.DrawImageMirror(aBase, static_cast<int>(aLeft), static_cast<int>(aTop));
            return;
        }
        theG.DrawImageF(aHead, aHeadX, aHeadY);
        theG.DrawImageF(aBase, aLeft, aTop);
    };
    Graphics aG(*g);
    if (thePlant->mIsAsleep || thePlant->mSandboxHypno)
    {
        aG.SetColorizeImages(true);
        aG.SetColor(thePlant->mIsAsleep ? Color(150, 150, 170) : Color(235, 120, 255));
    }
    aDraw(aG);

    int aFlash = thePlant->mHighlighted ? 196 : std::clamp(thePlant->mEatenFlashCountdown * 3, 0, 255);
    if (aFlash > 0)
    {
        Graphics aFlashG(*g);
        aFlashG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
        aFlashG.SetColorizeImages(true);
        aFlashG.SetColor(Color(255, 255, 255, aFlash));
        aDraw(aFlashG);
    }
    return true;
}

// ---- Jicamagicker's trick -------------------------------------------------------------------------------------------

bool Titan_Recipe(SeedType theTitan, SeedType& theMiddle, SeedType& theSides)
{
    for (const Trick& aTrick : kTricks)
        if (aTrick.mResult == theTitan)
        {
            theMiddle = aTrick.mMiddle;
            theSides = aTrick.mSides;
            return true;
        }
    return false;
}

Plant* JicamaTrick_Middle(Board* theBoard, int theCol, int theRow)
{
    for (const Trick& aTrick : kTricks)
        if (Plant* aPlant = PlainPlantAt(theBoard, theCol, theRow, aTrick.mMiddle))
            return aPlant;
    return nullptr;
}

const char* JicamaTrick_Hint(Board* theBoard, int theCol, int theRow)
{
    const Trick* aTrick = TrickOf(JicamaTrick_Middle(theBoard, theCol, theRow));
    return aTrick ? aTrick->mHint : "";
}

Plant* JicamaTrick_Target(Board* theBoard, int theCol, int theRow)
{
    if (theCol < 1 || theCol + 1 >= LawnCols() || theRow < 0 || theRow >= LawnRows())
        return nullptr;
    Plant* aMiddle = JicamaTrick_Middle(theBoard, theCol, theRow);
    if (aMiddle == nullptr || aMiddle->mJicamaTicks > 0)
        return nullptr;
    SeedType aSides = TrickOf(aMiddle)->mSides;
    return PlainPlantAt(theBoard, theCol - 1, theRow, aSides) && PlainPlantAt(theBoard, theCol + 1, theRow, aSides) ? aMiddle : nullptr;
}

// v5.61 (Bubba): "make jikimagicer a coffe bean for titans too": the shroom titans sleep by day
Plant* JicamaTrick_Sleeper(Board* theBoard, int theCol, int theRow)
{
    for (Plant* aPlant : theBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->mRow != theRow || (aPlant->mPlantCol != theCol && aPlant->mPlantCol + 1 != theCol) || !Titan_IsSeed(aPlant->mMegaFusion) ||
            aPlant->NotOnGround() || aPlant->mWakeUpCounter > 0 || aPlant->mJicamaTicks > 0)
            continue;
        if (aPlant->mIsAsleep || (SurvivalDeluxe_Rules() && aPlant->SleepsByDay() && !aPlant->mCoffeeAwake))   // there at night too, like a Coffee Bean
            return aPlant;
    }
    return nullptr;
}

void JicamaTrick_Start(Plant* theMiddle)
{
    theMiddle->mJicamaTicks = TRICK_TICKS;
}

void JicamaTrick_Update(Plant* theMiddle)
{
    if (theMiddle->mJicamaTicks <= 0 || theMiddle->mDead)
        return;
    theMiddle->mJicamaTicks--;
    if (theMiddle->mJicamaTicks == TRICK_HAT_START)
        theMiddle->mApp->PlayFoley(FoleyType::FOLEY_SWING);
    if (theMiddle->mJicamaTicks > 0)
        return;

    Board* aBoard = theMiddle->mBoard;
    LawnApp* aApp = theMiddle->mApp;
    aApp->PlayFoley(FoleyType::FOLEY_POLEVAULT);
    if (Titan_IsSeed(theMiddle->mMegaFusion))   // v5.61: a sleeping titan: it wakes up, and only he goes away
    {
        aApp->AddPvzpParticle(theMiddle->mX + 80.0f, theMiddle->mY - TRICK_ABOVE + 40.0f, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_IMITATER_MORPH);
        theMiddle->mWakeUpCounter = TRICK_WAKE_TICKS;   // Plant::Update does the rest
        return;
    }
    Puff(theMiddle);
    if (JicamaTrick_Target(aBoard, theMiddle->mPlantCol, theMiddle->mRow) == nullptr)
    {
        aBoard->DisplayAdvice(TrickOf(theMiddle)->mHint, MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        return;   // one was eaten meanwhile: he only goes away himself
    }

    const Trick& aTrick = *TrickOf(theMiddle);
    int aX = theMiddle->mX, aY = theMiddle->mY;
    for (int aCol : { theMiddle->mPlantCol - 1, theMiddle->mPlantCol + 1 })
    {
        Plant* aSide = PlainPlantAt(aBoard, aCol, theMiddle->mRow, aTrick.mSides);
        Puff(aSide);
        aSide->Die();
    }
    theMiddle->Die();
    if (Coin* aCoin = aBoard->AddCoin(aX + 15, aY, CoinType::COIN_USABLE_SEED_PACKET, CoinMotion::COIN_MOTION_FROM_PLANT))
        aCoin->mUsableSeedType = aTrick.mResult;
    if (!Cheats_IsSandbox())
        Badges_Give(aApp, BADGE_ABRACADABRA);   // v5.88
    if (aTrick.mBit ? Unlock(aApp, aTrick.mBit) : Titan_Unlock(aApp, aTrick.mResult))
        aBoard->DisplayAdvice(aTrick.mUnlocked, MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
}

void JicamaTrick_Draw(Plant* theMiddle, Graphics* g, float theX, float theY)
{
    int aTicks = theMiddle->mJicamaTicks;
    theY -= TRICK_ABOVE;   // v5.41 (Bubba): like a Coffee Bean, over the plant's head
    if (Titan_IsSeed(theMiddle->mMegaFusion))
        theX += 40.0f;     // v5.61: over the middle of its 2 tiles
    if (aTicks <= 0 || TitanRig_DrawJicama(theMiddle, g, theX, theY, TRICK_SIZE * std::clamp((TRICK_TICKS - aTicks) / static_cast<float>(TRICK_POP_TICKS), 0.05f, 1.0f),
        std::clamp((TRICK_HAT_START - aTicks) / static_cast<float>(TRICK_HAT_TICKS), 0.0f, 1.0f)))
        return;
    Image* aWhole = ModArt_Get("jicamagicker");
    Image* aBare = ModArt_Get("jicamagicker_bare");
    Image* aHat = ModArt_Get("jicamagicker_hat");
    if (aTicks <= 0 || aWhole == nullptr || aBare == nullptr || aHat == nullptr)
        return;

    float aLeft = theX + 42.0f - aWhole->GetWidth() / 2.0f;
    float aTop = theY + 90.0f - aWhole->GetHeight();
    if (aTicks > TRICK_TICKS - TRICK_POP_TICKS)
    {
        float aScale = std::max(0.05f, (TRICK_TICKS - aTicks) / static_cast<float>(TRICK_POP_TICKS));
        SexyTransform2D aMatrix;
        PvzpScaleRotateTransformMatrix(aMatrix, g->mTransX + theX + 42.0f, g->mTransY + theY + 90.0f - aWhole->GetHeight() * aScale / 2.0f, 0.0f, aScale, aScale);
        PvzpBltMatrix(g, aWhole, aMatrix, g->mClipRect, Color::White, Graphics::DRAWMODE_NORMAL, Rect(0, 0, aWhole->mWidth, aWhole->mHeight));
        return;
    }
    if (aTicks > TRICK_HAT_START)
    {
        g->DrawImageF(aWhole, aLeft, aTop);
        return;
    }
    float aUp = std::min(1.0f, (TRICK_HAT_START - aTicks) / static_cast<float>(TRICK_HAT_TICKS));
    aUp = aUp * aUp * (3.0f - 2.0f * aUp);
    g->DrawImageF(aBare, aLeft, aTop);
    g->DrawImageF(aHat, aLeft - 6.0f * aUp, aTop - TRICK_HAT_UP * aUp);
}
