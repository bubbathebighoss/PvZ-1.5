// PvZ 1.5 (v5.42): see MelonCannon.h
#include "MelonCannon.h"
#include "ArmorTitans.h"
#include "Board.h"
#include "Cheats.h"
#include "BroodShroom.h"
#include "CabbageCannon.h"
#include "CursorObject.h"
#include "GatlingTurret.h"
#include "JuggerNut.h"
#include "KernelTitans.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "Projectile.h"
#include "TitanChomper.h"
#include "Zombie.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "System/PlayerInfo.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include "graphics/MemoryImage.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <map>
#include <memory>
#include <vector>

using namespace Sexy;

namespace
{
    constexpr int   MELON_SLOT = 49;        // mPurchases: a bit for each of the five, in seed order
    constexpr float RISE_SPEED = 8.0f;      // px a tick up, and down again
    constexpr float TOP_Z = -700.0f;        // off the screen: here it turns around (a cob's)
    constexpr float FALL_TICKS = 88.0f;     // from there to the ground
    constexpr int   RAIN_FLAGS = 127 & ~32; // what the melons hit: everything a cob does, but not zombies already falling over

    constexpr int   HYPNO_FLAG = 1 << static_cast<int>(DamageRangeFlags::DAMAGES_ONLY_MINDCONTROLLED);   // a hypnotized cannon's melons

    enum { RAIN_UP = 1, RAIN_DOWN = 2 };

    bool InBarrage(const Zombie* theZombie, float theX, int theRow, int theFlags)
    {
        if (theZombie->mDead || !const_cast<Zombie*>(theZombie)->EffectedByDamage(static_cast<unsigned int>(theFlags)))
            return false;
        bool aBoss = theZombie->mZombieType == ZombieType::ZOMBIE_BOSS || theZombie->mSkyDragon;
        if (!aBoss && std::abs(theZombie->mRow - theRow) > 1)
            return false;
        Rect aRect = const_cast<Zombie*>(theZombie)->GetZombieRect();
        return aRect.mX < LawnRight() && std::fabs(aRect.mX + aRect.mWidth / 2.0f - theX) <= MELON_REACH;
    }

    // v5.63: a plant of the other side (a hypnotized cannon against yours, or yours against a hypnotized one)
    bool PlantInBarrage(Plant* thePlant, float theX, int theRow, int theFlags)
    {
        Rect aRect = thePlant->GetPlantRect();
        return Cheats_IsEnemyPlant(thePlant, (theFlags & HYPNO_FLAG) != 0) && !thePlant->NotOnGround() &&
            std::abs(thePlant->mRow - theRow) <= 1 && std::fabs(aRect.mX + aRect.mWidth / 2.0f - theX) <= MELON_REACH;
    }

    int RainFlags(Plant* thePlant)
    {
        return RAIN_FLAGS | (thePlant->mSandboxHypno ? HYPNO_FLAG : 0);
    }

    // v5.83 (Bubba): "a barrage of kernels cabbages melons and butters"; how many of each is Claude's pick
    ProjectileType PickSalad()
    {
        int aRoll = Rand(100);
        return aRoll < 30 ? ProjectileType::PROJECTILE_KERNEL : aRoll < 60 ? ProjectileType::PROJECTILE_CABBAGE : aRoll < 85 ? ProjectileType::PROJECTILE_MELON : ProjectileType::PROJECTILE_BUTTER;
    }

    void ShootOne(Plant* thePlant)
    {
        static const int kBarrels[4][2] = { { 128, -4 }, { 124, 16 }, { 144, 12 }, { 138, 30 } };
        static const int kPumpkin[4][2] = { { 162, 28 }, { 158, 44 }, { 174, 40 }, { 168, 56 } };   // v5.76
        static const int kMaw[4][2] = { { 45, -22 }, { 62, -14 }, { 52, -2 }, { 40, -14 } };
        static const int kSalad[4][2] = { { 130, -8 }, { 128, 4 }, { 138, 2 }, { 134, 12 } };
        const int* aSpot = (SaladCannon_Is(thePlant) ? kSalad : Chompomelon_Is(thePlant) ? kMaw : PumpkinCannon_Is(thePlant) && !thePlant->mOgSkin ? kPumpkin : kBarrels)[thePlant->mMelonLeft % 4];
        int aX = thePlant->mSandboxBackward ? 160 - aSpot[0] : aSpot[0];
        Board* aBoard = thePlant->mBoard;
        Projectile* aMelon = aBoard->AddProjectile(thePlant->mX + aX - 20, thePlant->mY + aSpot[1] - 20 - ArmorTitans_Lift(thePlant), thePlant->mRenderOrder - 1, thePlant->mRow, SaladCannon_Is(thePlant) ? PickSalad() :
            KernelCannon_Is(thePlant) ? KernelTitans_CornShot(ProjectileType::PROJECTILE_KERNEL) : ProjectileType::PROJECTILE_MELON);
        aMelon->mMelonRain = RAIN_UP;
        aMelon->mMotionType = ProjectileMotion::MOTION_LOBBED;
        aMelon->mVelX = (thePlant->mSandboxBackward ? -1.0f : 1.0f) * (Chompomelon_Is(thePlant) ? 0.6f : 2.0f);
        aMelon->mVelZ = -RISE_SPEED;
        aMelon->mAccZ = 0.0f;
        aMelon->mDamageRangeFlags = RainFlags(thePlant);
        aMelon->mCobTargetX = thePlant->mMelonX;
        aMelon->mCobTargetRow = thePlant->mMelonRow;
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_THROW);
    }

    // Plant Food: the zombie with the most health in the 5x3 around him
    Zombie* Crowd(Plant* thePlant)
    {
        int aFlags = RainFlags(thePlant);
        Zombie* aBest = nullptr;
        int64_t aMost = 0;
        for (Zombie* aMiddle : thePlant->mBoard->mZombies)
        {
            Rect aRect = aMiddle->GetZombieRect();
            float aX = aRect.mX + aRect.mWidth / 2.0f;
            if (!InBarrage(aMiddle, aX, aMiddle->mRow, aFlags))
                continue;
            int64_t aSum = 0;
            for (Zombie* z : thePlant->mBoard->mZombies)
                if (InBarrage(z, aX, aMiddle->mRow, aFlags))
                    aSum += z->mBodyHealth + z->mHelmHealth + z->mShieldHealth;
            if (aSum > aMost)
            {
                aMost = aSum;
                aBest = aMiddle;
            }
        }
        return aBest;
    }

    // v5.63: no zombies to shoot at, so the 5x3 with the most enemy plants
    Plant* PlantCrowd(Plant* thePlant)
    {
        int aFlags = RainFlags(thePlant), aMost = 0;
        Plant* aBest = nullptr;
        for (Plant* aMiddle : thePlant->mBoard->mPlants)
        {
            if (!PlantInBarrage(aMiddle, aMiddle->mX + 40.0f, aMiddle->mRow, aFlags))
                continue;
            int aCount = 0;
            for (Plant* p : thePlant->mBoard->mPlants)
                aCount += PlantInBarrage(p, aMiddle->mX + 40.0f, aMiddle->mRow, aFlags);
            if (aCount > aMost)
            {
                aMost = aCount;
                aBest = aMiddle;
            }
        }
        return aBest;
    }

    void Start(Plant* thePlant, float theX, int theRow)
    {
        thePlant->mMelonX = static_cast<int>(theX);
        thePlant->mMelonRow = theRow;
        thePlant->mMelonLeft = KernelCannon_Is(thePlant) ? KERNEL_BARRAGE : MELON_BARRAGE;
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_COB_LAUNCH);
    }
}

bool MelonCannon_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_MELON_CANNON); }
bool MelonTank_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_MELON_TANK); }
bool GatlingCannon_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_GATLING_CANNON); }
bool Chompomelon_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_CHOMPOMELON); }
bool BroadCannon_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_BROAD_CANNON); }
bool MelonCannon_Any(const Plant* thePlant) { return PumpkinCannon_Is(thePlant) || SaladCannon_Is(thePlant) || KernelCannon_Is(thePlant) || (thePlant && MelonCannon_IsSeed(thePlant->mMegaFusion) && Primal_Is(thePlant, thePlant->mMegaFusion)); }   // v5.58: the Pumpkin Cannon too
bool MelonCannon_Aims(const Plant* thePlant) { return MelonCannon_Any(thePlant) && !GatlingCannon_Is(thePlant); }

bool MelonCannon_Unlocked(LawnApp* theApp, SeedType theTitan)
{
    return theApp && theApp->mPlayerInfo && (static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[MELON_SLOT]) >> (theTitan - SeedType::SEED_MELON_CANNON) & 1u) != 0;
}

bool MelonCannon_Unlock(LawnApp* theApp, SeedType theTitan)
{
    if (theApp->mPlayerInfo == nullptr || MelonCannon_Unlocked(theApp, theTitan))
        return false;
    theApp->mPlayerInfo->mPurchases[MELON_SLOT] |= 1u << (theTitan - SeedType::SEED_MELON_CANNON);
    theApp->WriteCurrentUserConfig();
    return true;
}

SeedType MelonCannon_Fusion(const Plant* thePlant, SeedType theSeed)
{
    struct Pair { SeedType mOther, mResult; };
    static const Pair kPairs[] = {
        { SeedType::SEED_JUGGER_NUT,     SeedType::SEED_MELON_TANK },
        { SeedType::SEED_GATLING_TURRET, SeedType::SEED_GATLING_CANNON },
        { SeedType::SEED_TITAN_CHOMPER,  SeedType::SEED_CHOMPOMELON },
        { SeedType::SEED_BROOD_SHROOM,   SeedType::SEED_BROAD_CANNON },
    };
    for (const Pair& aPair : kPairs)
        if ((MelonCannon_Is(thePlant) && theSeed == aPair.mOther) || (theSeed == SeedType::SEED_MELON_CANNON && Primal_Is(thePlant, aPair.mOther)))
            return aPair.mResult;
    return SeedType::SEED_NONE;
}

const char* MelonCannon_FusionText(SeedType theTitan)
{
    switch (theTitan)
    {
    case SeedType::SEED_MELON_TANK:     return "You unlocked the MELON TANK! Click him and aim, he isn't going anywhere.";
    case SeedType::SEED_GATLING_CANNON: return "You unlocked the GATLING CANNON! 5 melons a shot, all by himself.";
    case SeedType::SEED_CHOMPOMELON:    return "You unlocked the CHOMPOMELON! He bites, or you click him and aim.";
    default:                            return "You unlocked the BROAD CANNON! Fumes, spores, and you click him and aim.";
    }
}

void MelonCannon_Setup(Plant* thePlant)
{
    if (GatlingCannon_Is(thePlant))
        GatlingTurret_Setup(thePlant);
    else if (Chompomelon_Is(thePlant))
        TitanChomper_Setup(thePlant);
    else if (BroadCannon_Is(thePlant))
        BroodShroom_Setup(thePlant);
    else
    {
        thePlant->mPlantHealth = thePlant->mPlantMaxHealth = MelonTank_Is(thePlant) ? JUGGER_HEALTH : TITAN_HEALTH;
        thePlant->mState = PlantState::STATE_NOTREADY;
        thePlant->mStateCountdown = 0;
        JuggerNut_SyncHealth(thePlant);
    }
    thePlant->mMelonLoad = MelonCannon_Aims(thePlant) ? MELON_FIRST_LOAD : 0;
    thePlant->mMelonLeft = 0;
}

void MelonCannon_Update(Plant* thePlant)
{
    if (!MelonCannon_Aims(thePlant))
        return;
    if (thePlant->mMelonLeft > 0)
    {
        if (thePlant->mBoard->mMainCounter % (KernelCannon_Is(thePlant) ? KERNEL_GAP : MELON_GAP) == 0)
        {
            ShootOne(thePlant);
            thePlant->mMelonLeft--;
        }
        return;
    }
    if (thePlant->mMelonLoad <= 0)
        return;
    thePlant->mMelonLoad -= Chompomelon_Is(thePlant) && TitanChomper_ZombieClose(thePlant) ? 2 : 1;   // Bubba: 2x with a zombie close by
    if (thePlant->mMelonLoad <= 0)
    {
        thePlant->mMelonLoad = 0;
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_SHOOP);
    }
}

bool MelonCannon_Busy(const Plant* thePlant)
{
    return MelonCannon_Aims(thePlant) && (thePlant->mMelonLoad > 0 || thePlant->mMelonLeft > 0);
}

bool MelonCannon_Ready(const Plant* thePlant)
{
    return MelonCannon_Aims(thePlant) && !MelonCannon_Busy(thePlant) && !thePlant->mDead && !thePlant->mIsAsleep && !thePlant->mSquished &&
        !(Chompomelon_Is(thePlant) && thePlant->mState != PlantState::STATE_READY);
}

void MelonCannon_Fire(Plant* thePlant, int theX, int theY)
{
    if (!MelonCannon_Ready(thePlant))
    {
        // a zombie walked into a Chompomelon's mouth while you were aiming
        thePlant->mBoard->DisplayAdvice("He can't shoot while he's eating", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        return;
    }
    Start(thePlant, static_cast<float>(theX), thePlant->mBoard->PixelToGridYKeepOnBoard(theX, theY));
    thePlant->mMelonLoad = MELON_RELOAD;
}

// Plant Food (Claude's pick): a free barrage on the biggest crowd, and he's loaded for the next one. The others do their
// other half's Plant Food too (PlantFood.cpp)
void MelonCannon_PlantFood(Plant* thePlant)
{
    thePlant->mMelonLoad = 0;
    if (Zombie* aCrowd = Crowd(thePlant))
    {
        Rect aRect = aCrowd->GetZombieRect();
        Start(thePlant, aRect.mX + aRect.mWidth / 2.0f, aCrowd->mRow);
    }
    else if (Plant* aPlants = PlantCrowd(thePlant))
        Start(thePlant, aPlants->mX + 40.0f, aPlants->mRow);
}

bool MelonCannon_ComeDown(Projectile* theMelon)
{
    if (theMelon->mMelonRain != RAIN_UP)
        return false;
    if (theMelon->mPosZ > TOP_Z)
        return true;

    Board* aBoard = theMelon->mBoard;
    float aMiddle = theMelon->mCobTargetX;
    float aX = aMiddle + RandRangeFloat(-MELON_REACH + 20.0f, MELON_REACH - 20.0f);
    int aRow = std::clamp(theMelon->mCobTargetRow + Rand(3) - 1, 0, LawnRows() - 1);
    if (Rand(2) == 0)
    {
        std::vector<Zombie*> aIn;
        for (Zombie* z : aBoard->mZombies)
            if (InBarrage(z, aMiddle, theMelon->mCobTargetRow, theMelon->mDamageRangeFlags))
                aIn.push_back(z);
        std::vector<Plant*> aPlants;
        for (Plant* p : aBoard->mPlants)
            if (PlantInBarrage(p, aMiddle, theMelon->mCobTargetRow, theMelon->mDamageRangeFlags))
                aPlants.push_back(p);
        if (aIn.empty() && !aPlants.empty())   // zombies first, like every plant that lobs
        {
            Plant* aPlant = aPlants[Rand(static_cast<int>(aPlants.size()))];
            Rect aRect = aPlant->GetPlantRect();
            aX = aRect.mX + aRect.mWidth / 2.0f;
            aRow = aPlant->mRow;
        }
        else if (!aIn.empty())
        {
            Zombie* aZombie = aIn[Rand(static_cast<int>(aIn.size()))];
            aX = aZombie->ZombieTargetLeadX(FALL_TICKS);
            if (aZombie->mZombieType != ZombieType::ZOMBIE_BOSS && !aZombie->mSkyDragon)
                aRow = aZombie->mRow;
        }
    }
    while (aRow > 0 && aBoard->mPlantRow[aRow] == PlantRowType::PLANTROW_DIRT)
        aRow--;   // a 5 lane lawn has no 6th
    theMelon->mMelonRain = RAIN_DOWN;
    theMelon->mPosX = std::clamp(aX - 20.0f, 0.0f, LawnRight() - 40.0f);
    theMelon->mStartX = theMelon->mPosX;
    theMelon->mRow = aRow;
    int aCol = aBoard->PixelToGridXKeepOnBoard(static_cast<int>(theMelon->mPosX) + 20, 0);
    theMelon->mPosY = static_cast<float>(aBoard->GridToPixelY(aCol, aRow));
    theMelon->mShadowY = theMelon->mPosY + 67.0f;
    theMelon->mOnHighGround = aBoard->mGridSquareType[aCol][aRow] == GridSquareType::GRIDSQUARE_HIGH_GROUND;
    theMelon->mVelX = 0.0f;
    theMelon->mVelZ = RISE_SPEED;
    return false;
}

// v5.63 (Bubba: "hypno melons"): the splash zombies get, for the other side's plants. An Umbrella Leaf keeps it off
void MelonCannon_Landed(Projectile* theMelon, Plant* theHit)
{
    if (!theMelon->mMelonRain || theMelon->mProjectileType != ProjectileType::PROJECTILE_MELON)   // v5.83: the rest of a salad doesn't splash
        return;
    Rect aSplash = theMelon->GetProjectileRect();
    for (Plant* aPlant : theMelon->mBoard->mPlants)
    {
        if (aPlant == theHit || !PlantInBarrage(aPlant, aSplash.mX + aSplash.mWidth / 2.0f, theMelon->mRow, theMelon->mDamageRangeFlags) ||
            GetRectOverlap(aSplash, aPlant->GetPlantRect()) < 0 || theMelon->mBoard->FindUmbrellaPlant(aPlant->mPlantCol, aPlant->mRow))
            continue;
        aPlant->mPlantHealth -= theMelon->GetDamage() / 3;
        aPlant->mEatenFlashCountdown = std::max(aPlant->mEatenFlashCountdown, 25);
    }
}

// The game's own picture recolored, made the first time (a tint can't do it: there's no blue in green)
Image* MelonCannon_Recolored(Image* theShot, ShotLook theLook)
{
    static std::map<std::pair<Image*, ShotLook>, std::unique_ptr<MemoryImage>> sShots;
    std::unique_ptr<MemoryImage>& aImage = sShots[{ theShot, theLook }];
    if (!aImage)
    {
        auto* aSource = static_cast<MemoryImage*>(theShot);
        uint32_t* aSrc = aSource->GetBits();
        int aCount = aSource->mWidth * aSource->mHeight;
        aImage = std::make_unique<MemoryImage>();
        aImage->mBits = std::make_unique<uint32_t[]>(aCount + 1);
        aImage->mWidth = aSource->mWidth;
        aImage->mHeight = aSource->mHeight;
        aImage->mHasTrans = true;
        aImage->mHasAlpha = true;
        for (int i = 0; i < aCount; i++)
        {
            uint32_t p = aSrc[i];
            int aLum = (((p >> 16) & 255) * 3 + ((p >> 8) & 255) * 5 + (p & 255)) / 9;
            static const int kTimes[][3] = { { 13, 5, 17 }, { 8, 15, 20 }, { 19, 8, 3 } };   // tenths, by ShotLook
            const int* aTimes = kTimes[theLook];
            uint32_t r = std::min(255, aLum * aTimes[0] / 10), gr = std::min(255, aLum * aTimes[1] / 10), b = std::min(255, aLum * aTimes[2] / 10);
            aImage->mBits[i] = (p & 0xFF000000u) | (r << 16) | (gr << 8) | b;
        }
        aImage->mBits[aCount] = Sexy::MEMORYCHECK_ID;
        aImage->mBitsChangedCount++;
    }
    return aImage.get();
}

bool MelonCannon_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    static const char* const kTank[] = { "melon_tank_1", "melon_tank_2", "melon_tank_3" };
    bool aTank = MelonTank_Is(thePlant), aGatling = GatlingCannon_Is(thePlant), aBroad = BroadCannon_Is(thePlant), aKernel = KernelCannon_Is(thePlant);
    Image* aBody = ModArt_Get(aTank ? kTank[JuggerNut_Stage(thePlant->mPlantHealth, thePlant->mPlantMaxHealth) - 1] :
        aGatling ? "gatling_cannon_body" : aBroad ? "broad_cannon_body" : aKernel ? "kernel_cannon_body" : thePlant->mOgSkin ? "melon_cannon_body_magnet" : "melon_cannon_body");
    Image* aGun = ModArt_Get(aTank ? "melon_tank_gun" : aGatling ? "gatling_cannon_gun" : aBroad ? "broad_cannon_gun" : aKernel ? "kernel_cannon_gun" : thePlant->mOgSkin ? "melon_cannon_gun_magnet" : "melon_cannon_gun");
    if (aBody == nullptr || aGun == nullptr || Chompomelon_Is(thePlant))
        return false;

    bool aBack = thePlant->mSandboxBackward;
    int aCounter = (thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41;
    float aLeft = theX + 80.0f - aBody->GetWidth() / 2.0f;
    float aTop = theY + 86.0f - aBody->GetHeight();
    if (thePlant->mBoard && thePlant->mRecentlyEatenCountdown > 0)
        aLeft += thePlant->mBoard->mMainCounter % 8 < 4 ? 0.7f : -0.7f;   // he shakes a little while he's eaten
    float aKick = 0.0f;
    if (thePlant->mBoard && thePlant->mMelonLeft > 0)
        aKick = 2.0f + thePlant->mBoard->mMainCounter % MELON_GAP;
    else if (thePlant->mBoard && aGatling && thePlant->mTurretShots > 0 &&
        thePlant->mLaunchCounter > (thePlant->mTurretShots >= TURRET_RAPID_SHOTS ? TURRET_WAIT_RAPID : TURRET_WAIT) - 8)
        aKick = 4.0f;   // a kick with every shot
    float aGunX = aLeft + (aBack ? aKick : -aKick);
    float aGunY = aTop + (thePlant->mIsAsleep ? 0.0f : 0.8f * sinf(aCounter * 0.045f));
    bool aLoading = thePlant->mBoard && thePlant->mMelonLoad > 0 && thePlant->mMelonLeft == 0;

    auto aDraw = [&](Graphics& theG, const Color& theColor, const Color& theGunColor)
    {
        theG.SetColorizeImages(true);
        for (int i = 0; i < 2; i++)
        {
            Image* aPart = i == 0 ? aGun : aBody;   // the vines around the barrels are the body's
            float aX = i == 0 ? aGunX : aLeft, aY = i == 0 ? aGunY : aTop;
            theG.SetColor(i == 0 ? theGunColor : theColor);
            if (aBack)
                theG.DrawImageMirror(aPart, static_cast<int>(aX), static_cast<int>(aY));
            else
                theG.DrawImageF(aPart, aX, aY);
        }
    };
    Color aColor = thePlant->mIsAsleep ? Color(150, 150, 170) : thePlant->mSandboxHypno ? Color(235, 120, 255) :
        thePlant->mPlantHealth > thePlant->mPlantMaxHealth ? Color(175, 195, 235) : Color(255, 255, 255);   // steel while a Melon Tank's Plant Food lasts
    Graphics aG(*g);
    aDraw(aG, aColor, aLoading ? Color(aColor.mRed * 5 / 8, aColor.mGreen * 5 / 8, aColor.mBlue * 5 / 8) : aColor);   // dark barrels: he's reloading

    int aFlash = thePlant->mHighlighted ? 196 : std::clamp(thePlant->mEatenFlashCountdown * 3, 0, 255);
    if (aFlash > 0)
    {
        Graphics aFlashG(*g);
        aFlashG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
        aDraw(aFlashG, Color(255, 255, 255, aFlash), Color(255, 255, 255, aFlash));
    }
    return true;
}

void MelonCannon_DrawAim(Board* theBoard, Graphics* g)
{
    Plant* aPlant = theBoard->mPlants.DataArrayTryToGet(static_cast<unsigned int>(theBoard->mCursorObject->mCobCannonPlantID));
    if (!MelonCannon_Aims(aPlant))
        return;
    int aX = theBoard->mPrevMouseX + LawnCam(), aY = theBoard->mPrevMouseY + LawnCamY();
    int aRow = theBoard->PixelToGridYKeepOnBoard(aX, aY);
    Graphics aG(*g);
    aG.SetColor(Color(120, 255, 90, 60));
    for (int aLane = std::max(aRow - 1, 0); aLane <= std::min(aRow + 1, LawnRows() - 1); aLane++)
    {
        if (theBoard->mPlantRow[aLane] == PlantRowType::PLANTROW_DIRT)
            continue;
        int aCol = theBoard->PixelToGridXKeepOnBoard(aX, aY);
        int aTop = theBoard->GridToPixelY(aCol, aLane);
        int aBottom = aLane + 1 < LawnRows() ? theBoard->GridToPixelY(aCol, aLane + 1) : aTop + 85;
        aG.FillRect(aX - MELON_REACH - LawnCam() - static_cast<int>(g->mTransX), aTop - LawnCamY() - static_cast<int>(g->mTransY), MELON_REACH * 2, aBottom - aTop - 2);
    }
}
