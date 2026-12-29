// PvZ 1.5 (v5.83): see CabbageCannon.h
#include "CabbageCannon.h"
#include "ArmorTitans.h"
#include "Board.h"
#include "BroodShroom.h"
#include "Cheats.h"
#include "DeepSea.h"
#include "GatlingTurret.h"
#include "JuggerNut.h"
#include "KernelTitans.h"
#include "MelonCannon.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "TitanChomper.h"
#include "TitanRigDraw.h"
#include "Zombie.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpFoley.h"
#include "System/PlayerInfo.h"
#include "graphics/Graphics.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

using namespace Sexy;

namespace
{
    constexpr int CABBAGE_SLOT = 49, CABBAGE_FIRST_BIT = 26;   // mPurchases: a bit for each of the six, in seed order
    constexpr int KICK_TICKS = 8;
    constexpr int HURT_GAP = 10;      // ticks between two of a Cabbage Tank's shots
    constexpr int HURT_MOST = 20;     // shots he keeps until there's somebody to shoot at
    constexpr int FOOD_GAP = 10;

    int gShot = 0, gShots = 1;        // which one of the shot is being fired, for its spread

    struct Lane { int mRow; Zombie* mTarget; };

    // the lanes with somebody to shoot at: his own and the ones beside it (Bubba)
    std::vector<Lane> Lanes(Plant* thePlant)
    {
        std::vector<Lane> aLanes;
        Board* aBoard = thePlant->mBoard;
        for (int aRow = std::max(thePlant->mRow - 1, 0); aRow <= std::min(thePlant->mRow + 1, LawnRows() - 1); aRow++)
        {
            if (aBoard->mPlantRow[aRow] == PlantRowType::PLANTROW_DIRT)
                continue;
            Zombie* aTarget = thePlant->FindTargetZombie(aRow, PlantWeapon::WEAPON_PRIMARY);
            if (aTarget || Cheats_HasEnemyPlantTarget(thePlant, aRow, PlantWeapon::WEAPON_PRIMARY))
                aLanes.push_back({ aRow, aTarget });
        }
        return aLanes;
    }

    // one cabbage into every lane with somebody in it, or the Cabbage Barrage's 6 shared out between them
    bool Shoot(Plant* thePlant)
    {
        std::vector<Lane> aLanes = Lanes(thePlant);
        if (aLanes.empty())
            return false;
        int aCount = static_cast<int>(aLanes.size());
        int aCabbages = CabbageBarrage_Is(thePlant) ? BARRAGE_CABBAGES : aCount;
        aCabbages *= ArmorTitans_Shots(thePlant);   // v5.84
        gShots = (aCabbages + aCount - 1) / aCount;
        for (int i = 0; i < aCabbages; i++)
        {
            gShot = i / aCount;
            const Lane& aLane = aLanes[i % aCount];
            thePlant->Fire(aLane.mTarget, aLane.mRow, PlantWeapon::WEAPON_PRIMARY);
        }
        gShot = 0;
        gShots = 1;
        thePlant->mCabbageKick = KICK_TICKS;
        return true;
    }

    bool HasBarrels(const Plant* thePlant)   // shoots by himself all the time
    {
        return CabbageCannon_Lobs(thePlant) && !CabbageTank_Is(thePlant);
    }
}

bool CabbageCannon_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_CABBAGE_CANNON); }
bool CabbageBarrage_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_CABBAGE_BARRAGE); }
bool CabbageTank_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_CABBAGE_TANK); }
bool BroodCannon_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_BROOD_CANNON); }
bool SaladCannon_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_SALAD_CANNON); }
bool CabbageMaw_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_CABBAGE_MAW); }
bool CabbageCannon_Any(const Plant* thePlant) { return CabbageKernel_Is(thePlant) || (thePlant && CabbageCannon_IsSeed(thePlant->mMegaFusion) && Primal_Is(thePlant, thePlant->mMegaFusion)); }   // v5.97: the Cabbage Kernel too
bool CabbageCannon_Lobs(const Plant* thePlant) { return (CabbageCannon_Any(thePlant) && !BroodCannon_Is(thePlant) && !SaladCannon_Is(thePlant)) || CabbagePumpkin_Is(thePlant); }

bool CabbageCannon_Unlocked(LawnApp* theApp, SeedType theTitan)
{
    return theApp && theApp->mPlayerInfo && (static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[CABBAGE_SLOT]) >> (CABBAGE_FIRST_BIT + theTitan - SeedType::SEED_CABBAGE_CANNON) & 1u) != 0;
}

bool CabbageCannon_Unlock(LawnApp* theApp, SeedType theTitan)
{
    if (theApp->mPlayerInfo == nullptr || CabbageCannon_Unlocked(theApp, theTitan))
        return false;
    theApp->mPlayerInfo->mPurchases[CABBAGE_SLOT] |= 1u << (CABBAGE_FIRST_BIT + theTitan - SeedType::SEED_CABBAGE_CANNON);
    theApp->WriteCurrentUserConfig();
    return true;
}

SeedType CabbageCannon_Fusion(const Plant* thePlant, SeedType theSeed)
{
    struct Pair { SeedType mOther, mResult; };
    static const Pair kPairs[] = {
        { SeedType::SEED_GATLING_TURRET, SeedType::SEED_CABBAGE_BARRAGE },
        { SeedType::SEED_JUGGER_NUT,     SeedType::SEED_CABBAGE_TANK },
        { SeedType::SEED_BROOD_SHROOM,   SeedType::SEED_BROOD_CANNON },
        { SeedType::SEED_MELON_CANNON,   SeedType::SEED_SALAD_CANNON },
        { SeedType::SEED_TITAN_CHOMPER,  SeedType::SEED_CABBAGE_MAW },
    };
    for (const Pair& aPair : kPairs)
        if ((CabbageCannon_Is(thePlant) && theSeed == aPair.mOther) || (theSeed == SeedType::SEED_CABBAGE_CANNON && Primal_Is(thePlant, aPair.mOther)))
            return aPair.mResult;
    return SeedType::SEED_NONE;
}

const char* CabbageCannon_FusionText(SeedType theTitan)
{
    switch (theTitan)
    {
    case SeedType::SEED_CABBAGE_BARRAGE: return "You unlocked the CABBAGE BARRAGE! 6 cabbages a shot, in 3 lanes.";
    case SeedType::SEED_CABBAGE_TANK:    return "You unlocked the CABBAGE TANK! Hurt him and he shoots back.";
    case SeedType::SEED_BROOD_CANNON:    return "You unlocked the BROOD CANNON! Fumes, and cabbages all around.";
    case SeedType::SEED_SALAD_CANNON:    return "You unlocked the SALAD CANNON! Click him and aim the whole salad.";
    default:                             return "You unlocked the CABBAGE MAW! He shoots with his mouth full.";
    }
}

void CabbageCannon_Setup(Plant* thePlant)
{
    if (BroodCannon_Is(thePlant))
        BroodShroom_Setup(thePlant);
    else if (CabbageMaw_Is(thePlant))
        TitanChomper_Setup(thePlant);
    else
    {
        thePlant->mPlantHealth = thePlant->mPlantMaxHealth = CabbageTank_Is(thePlant) ? JUGGER_HEALTH : TITAN_HEALTH;
        thePlant->mState = PlantState::STATE_NOTREADY;   // never the Cob Cannon's "ready"
        thePlant->mStateCountdown = 0;
        JuggerNut_SyncHealth(thePlant);
    }
    thePlant->mTurretShots = 0;
    thePlant->mMelonLoad = SaladCannon_Is(thePlant) ? MELON_FIRST_LOAD : 0;
    thePlant->mMelonLeft = 0;
    thePlant->mCabbageWait = 60;
    thePlant->mCabbageHurt = 0;
    thePlant->mCabbageQueue = 0;
    thePlant->mCabbageKick = 0;
}

void CabbageCannon_Hurt(Plant* thePlant, int theDamage)
{
    if (!CabbageTank_Is(thePlant) || theDamage <= 0)
        return;
    thePlant->mCabbageHurt += theDamage;
    thePlant->mCabbageQueue = std::min(thePlant->mCabbageQueue + thePlant->mCabbageHurt / CABBAGE_HURT, HURT_MOST);
    thePlant->mCabbageHurt %= CABBAGE_HURT;
}

void CabbageCannon_Update(Plant* thePlant)
{
    if (!CabbageCannon_Lobs(thePlant))
        return;
    if (thePlant->mCabbageKick > 0)
        thePlant->mCabbageKick--;
    if (CabbageMaw_Is(thePlant) && thePlant->mState != PlantState::STATE_READY && thePlant->mState != PlantState::STATE_CHOMPER_DIGESTING)
        return;   // his mouth is busy: he shoots before a bite and while he chews
    if (thePlant->mPlantFoodCountdown > 0 && HasBarrels(thePlant))
        return;   // FoodTick has him
    if (--thePlant->mCabbageWait > 0)
        return;

    if (CabbageTank_Is(thePlant))
    {
        thePlant->mCabbageWait = HURT_GAP;
        if (thePlant->mCabbageQueue > 0 && Shoot(thePlant))
            thePlant->mCabbageQueue--;
        return;
    }
    if (!Shoot(thePlant))
    {
        thePlant->mTurretShots = CabbageBarrage_Is(thePlant) ? 0 : thePlant->mTurretShots;   // he stopped, so the Rapid Charge starts over
        thePlant->mCabbageWait = 5;
        return;
    }
    if (!CabbageBarrage_Is(thePlant))
    {
        thePlant->mCabbageWait = DeepSea_LaunchTime(thePlant, CABBAGE_WAIT);
        return;
    }
    if (++thePlant->mTurretShots == TURRET_RAPID_SHOTS)
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_POLEVAULT);
    thePlant->mCabbageWait = DeepSea_LaunchTime(thePlant, thePlant->mTurretShots >= TURRET_RAPID_SHOTS ? TURRET_WAIT_RAPID : TURRET_WAIT);
}

// Plant Food (Claude's pick): 3 seconds of shots without a stop, and then a Cabbage Barrage has his Rapid Charge
void CabbageCannon_FoodTick(Plant* thePlant, int theTick)
{
    if (!HasBarrels(thePlant) || (CabbageMaw_Is(thePlant) && thePlant->mState == PlantState::STATE_CHOMPER_BITING))
        return;
    if (CabbageBarrage_Is(thePlant))
        thePlant->mTurretShots = TURRET_RAPID_SHOTS;
    thePlant->mCabbageWait = TURRET_WAIT_RAPID;
    if (theTick % FOOD_GAP == 0)
        Shoot(thePlant);
}

void CabbageCannon_Muzzle(const Plant* thePlant, int& theX, int& theY)
{
    int aX = 103, aY = -13;
    if (CabbageMaw_Is(thePlant))
        aX = 60, aY = -10;
    else if (CabbagePumpkin_Is(thePlant) && !thePlant->mOgSkin)
        aX = 142, aY = 6;
    theX = static_cast<int>(thePlant->mX) + aX;
    theY = static_cast<int>(thePlant->mY) + aY - (thePlant->mOgSkin ? ArmorTitans_Lift(thePlant) : 0);
}

ProjectileType CabbageCannon_Shot(const Plant* thePlant)
{
    return CabbageKernel_Is(thePlant) ? KernelTitans_CornShot(ProjectileType::PROJECTILE_CABBAGE) : ProjectileType::PROJECTILE_CABBAGE;   // v5.97
}

float CabbageCannon_Spread()
{
    return (gShot - (gShots - 1) / 2.0f) * 18.0f;
}

float CabbageCannon_Kick(const Plant* thePlant)
{
    if (thePlant->mBoard == nullptr)
        return 0.0f;
    if (thePlant->mMelonLeft > 0)
        return 2.0f + thePlant->mBoard->mMainCounter % MELON_GAP;
    return 7.0f * thePlant->mCabbageKick / KICK_TICKS;
}

// Bubba's own cart, in two halves, with the barrels between them (gen_cabbage_cannon.py; every picture is one size)
bool CabbageCannon_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    static const char* const kTank[] = { "cabbage_tank_top_1", "cabbage_tank_top_2", "cabbage_tank_top_3" };
    if (CabbageMaw_Is(thePlant) || !(CabbageCannon_Any(thePlant) || CabbagePumpkin_Is(thePlant)))
        return false;
    const char* aTop = CabbageTank_Is(thePlant) ? kTank[JuggerNut_Stage(thePlant->mPlantHealth, thePlant->mPlantMaxHealth) - 1] : CabbageBarrage_Is(thePlant) ? "cabbage_barrage_top" :
        BroodCannon_Is(thePlant) ? "brood_cannon_top" : SaladCannon_Is(thePlant) ? "salad_cannon_top" : CabbageKernel_Is(thePlant) ? "cabbage_kernel_top" :
        thePlant->mOgSkin ? "cabbage_cannon_top_magnet" : "cabbage_cannon_top";   // the Cabbage Pumpkin's OG skin: red and blue
    if (ModArt_Get(aTop) == nullptr || ModArt_Get("cabbage_cart") == nullptr || ModArt_Get("cabbage_cart_back") == nullptr)
        return false;

    int aCounter = (thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41;
    if (thePlant->mBoard && thePlant->mRecentlyEatenCountdown > 0)
        theX += thePlant->mBoard->mMainCounter % 8 < 4 ? 0.7f : -0.7f;   // he shakes a little while he's eaten
    float aKick = CabbageCannon_Kick(thePlant);
    float aBreath = thePlant->mIsAsleep ? 0.008f * std::sin(aCounter * 0.025f) : 0.012f * std::sin(aCounter * 0.045f);
    if (BroodCannon_Is(thePlant) && thePlant->mBoard && !thePlant->mIsAsleep && (thePlant->mTurretShots > 0 || thePlant->mPlantFoodCountdown > 0))
        aBreath = 0.05f * std::sin(aCounter * (thePlant->mPlantFoodCountdown > 0 ? 0.5f : 0.22f));   // a puff with every burst
    constexpr float MIDDLE_X = 80.0f, MIDDLE_Y = 15.5f;   // so the wheels stand at the bottom of the tile
    TitanRig_DrawPiece(thePlant, g, "cabbage_cart_back", theX, theY, MIDDLE_X, MIDDLE_Y);
    TitanRig_DrawPiece(thePlant, g, aTop, theX, theY, MIDDLE_X - aKick, MIDDLE_Y + aKick * 0.4f, 0.0f, MIDDLE_X, 50.0f, 1.0f - aBreath, 1.0f + aBreath);
    TitanRig_DrawPiece(thePlant, g, "cabbage_cart", theX, theY, MIDDLE_X, MIDDLE_Y);
    return true;
}
