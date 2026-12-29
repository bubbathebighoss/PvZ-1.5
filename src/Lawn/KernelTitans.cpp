// PvZ 1.5 (v5.94): see KernelTitans.h
#include "KernelTitans.h"
#include "ArmorTitans.h"
#include "Board.h"
#include "BroodShroom.h"
#include "CabbageCannon.h"
#include "Cheats.h"
#include "DeepSea.h"
#include "JuggerNut.h"
#include "MelonCannon.h"
#include "Plant.h"
#include "Primal.h"
#include "SandboxTiles.h"
#include "TitanChomper.h"
#include "Zombie.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include <algorithm>
#include <utility>

using namespace Sexy;

namespace
{
    constexpr int KICK_TICKS = 8;
    constexpr int BACK_GAP = 15;      // ticks between two of the shots he owes for what he ate
    constexpr int BACK_MOST = 60;     // how many of each kind he keeps until there's somebody to shoot at
    constexpr int FOOD_GAP = 10;
    constexpr int BUTTER_CHANCE = 4;  // v5.97: a Kernel-pult's, 1 in 4

    ProjectileType gShot = ProjectileType::PROJECTILE_KERNEL;
    float gSpread = 0.0f;

    bool Shoot(Plant* thePlant, ProjectileType theShot, int theCount)
    {
        Zombie* aTarget = thePlant->FindTargetZombie(thePlant->mRow, PlantWeapon::WEAPON_PRIMARY);
        if (aTarget == nullptr && !Cheats_HasEnemyPlantTarget(thePlant, thePlant->mRow, PlantWeapon::WEAPON_PRIMARY))
            return false;
        theCount *= ArmorTitans_Shots(thePlant);
        gShot = theShot;
        for (int i = 0; i < theCount; i++)
        {
            gSpread = (i - (theCount - 1) / 2.0f) * 14.0f;
            thePlant->Fire(aTarget, thePlant->mRow, PlantWeapon::WEAPON_PRIMARY);
        }
        gSpread = 0.0f;
        gShot = ProjectileType::PROJECTILE_KERNEL;
        thePlant->mCabbageKick = KICK_TICKS;
        return true;
    }

    // the 3x3 around a tile. Hypnotized ones leave none: the tiles butter everybody but the hypnotized
    void ButterTiles(Plant* thePlant, int theCol)
    {
        if (thePlant->mSandboxHypno)
            return;
        Board* aBoard = thePlant->mBoard;
        for (int aRow = std::max(thePlant->mRow - 1, 0); aRow <= std::min(thePlant->mRow + 1, LawnRows() - 1); aRow++)
            for (int aCol = std::max(theCol - 1, 0); aCol <= std::min(theCol + 1, LawnCols() - 1); aCol++)
                if (aBoard->mPlantRow[aRow] != PlantRowType::PLANTROW_DIRT)
                    SandboxTiles_LeaveButter(aBoard, aCol, aRow, false);
    }
}

bool KernelNut_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_KERNEL_NUT); }
bool KernelMaw_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_KERNEL_MAW); }

bool BrutterShroom_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_BRUTTER_SHROOM); }
bool CabbageKernel_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_CABBAGE_KERNEL); }
bool KernelCannon_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_KERNEL_CANNON); }

const char* KernelTitans_FusionText(SeedType theTitan)
{
    switch (theTitan)
    {
    case SeedType::SEED_KERNEL_NUT:     return "You unlocked the KERNEL NUT! Whoever bites him gets buttered.";
    case SeedType::SEED_KERNEL_MAW:     return "You unlocked the KERNEL MAW! He pays back every zombie in butter.";
    case SeedType::SEED_BRUTTER_SHROOM: return "You unlocked the BRUTTER-SHROOM! Spores, kernels and butter all around.";
    case SeedType::SEED_CABBAGE_KERNEL: return "You unlocked the CABBAGE KERNEL! Cabbages with butter, in 3 lanes.";
    case SeedType::SEED_KERNEL_CANNON:  return "You unlocked the KERNEL CANNON! Click him and aim a storm of corn and butter.";
    default:                            return "You unlocked the KERNEL PEA! 12 kernels a shot, and some of them are butter.";
    }
}

// Claude's pick how many of each: 1 butter, 3 kernels and 4 spores, each time in other directions
ProjectileType BrutterShroom_Shot(int theIndex)
{
    static ProjectileType sRing[8];
    if (theIndex == 0)
    {
        for (int i = 0; i < 8; i++)
            sRing[i] = i == 0 ? ProjectileType::PROJECTILE_BUTTER : i < 4 ? ProjectileType::PROJECTILE_KERNEL : ProjectileType::PROJECTILE_PUFF;
        for (int i = 7; i > 0; i--)
            std::swap(sRing[i], sRing[Rand(i + 1)]);
    }
    return sRing[theIndex];
}

ProjectileType KernelTitans_CornShot(ProjectileType theOther)
{
    return Rand(BUTTER_CHANCE) == 0 ? ProjectileType::PROJECTILE_BUTTER : theOther;
}

void KernelTitans_Setup(Plant* thePlant)
{
    if (BrutterShroom_Is(thePlant))
        return BroodShroom_Setup(thePlant);
    if (CabbageKernel_Is(thePlant))
        return CabbageCannon_Setup(thePlant);
    if (KernelCannon_Is(thePlant))
        return MelonCannon_Setup(thePlant);
    if (KernelNut_Is(thePlant))
    {
        JuggerNut_Setup(thePlant);
        return;
    }
    TitanChomper_Setup(thePlant);
    thePlant->mCabbageWait = 60;
    thePlant->mCabbageKick = 0;
    thePlant->mCabbageQueue = 0;   // butters he owes
    thePlant->mCabbageHurt = 0;    // kernels he owes
}

void KernelNut_Bitten(Plant* thePlant, Zombie* theZombie)
{
    if (!KernelNut_Is(thePlant) || theZombie->mButteredCounter > 0)
        return;
    theZombie->ApplyButter();   // (it looks itself whether butter sticks to him)
    if (theZombie->mButteredCounter > 0)
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_BUTTER);
}

void KernelNut_Died(Plant* thePlant)
{
    // not when he's dug up or moved
    if (!KernelNut_Is(thePlant) || thePlant->mDead || !thePlant->IsOnBoard() || (thePlant->mPlantHealth > 0 && !thePlant->mSquished) || thePlant->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    ButterTiles(thePlant, thePlant->mPlantCol + 1);   // around his front half, where whoever ate him stands
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_BUTTER);
}

void KernelMaw_Ate(Plant* thePlant, Zombie* theZombie)
{
    if (!KernelMaw_Is(thePlant))
        return;
    bool anImp = theZombie->mZombieType == ZombieType::ZOMBIE_IMP;
    bool aGarg = theZombie->mZombieType == ZombieType::ZOMBIE_GARGANTUAR || theZombie->mZombieType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR;
    thePlant->mCabbageQueue = std::min(thePlant->mCabbageQueue + (aGarg ? 2 : anImp ? 0 : 1), BACK_MOST);
    thePlant->mCabbageHurt = std::min(thePlant->mCabbageHurt + (aGarg || anImp ? 1 : 0), BACK_MOST);
}

void KernelMaw_Chomped(Plant* thePlant)
{
    if (!KernelMaw_Is(thePlant))
        return;
    int aCol = thePlant->mPlantCol + (thePlant->mSandboxBackward ? -1 : 2);   // the tile in front of his mouth
    float aX = thePlant->mX + (thePlant->mSandboxBackward ? -40.0f : 200.0f);
    for (Zombie* z : thePlant->mBoard->mZombies)   // whoever is still there: the ones he can't swallow, and at the corners
    {
        Rect aRect = z->GetZombieRect();
        if (!z->mDead && !z->IsDeadOrDying() && z->mMindControlled == thePlant->mSandboxHypno && std::abs(z->mRow - thePlant->mRow) <= 1 &&
            std::abs(aRect.mX + aRect.mWidth / 2.0f - aX) <= 120.0f)
            z->ApplyButter();
    }
    ButterTiles(thePlant, aCol);
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_BUTTER);
}

void KernelMaw_Update(Plant* thePlant)
{
    if (!KernelMaw_Is(thePlant))
        return;
    if (thePlant->mCabbageKick > 0)
        thePlant->mCabbageKick--;
    if (thePlant->mState != PlantState::STATE_READY && thePlant->mState != PlantState::STATE_CHOMPER_DIGESTING)
        return;   // his mouth is busy: he shoots before a bite and while he chews
    if (thePlant->mPlantFoodCountdown > 0)
        return;   // FoodTick has him
    if (--thePlant->mCabbageWait > 0)
        return;

    int& anOwed = thePlant->mCabbageQueue > 0 ? thePlant->mCabbageQueue : thePlant->mCabbageHurt;   // the butters first
    if (anOwed > 0)
    {
        bool aShot = Shoot(thePlant, thePlant->mCabbageQueue > 0 ? ProjectileType::PROJECTILE_BUTTER : ProjectileType::PROJECTILE_KERNEL, 1);
        anOwed -= aShot;
        thePlant->mCabbageWait = aShot ? BACK_GAP : 5;
        return;
    }
    thePlant->mCabbageWait = Shoot(thePlant, ProjectileType::PROJECTILE_KERNEL, MAW_KERNELS) ? DeepSea_LaunchTime(thePlant, MAW_KERNEL_WAIT) : 5;
}

// Plant Food (Claude's pick): TitanChomper_PlantFood swallows the 5 closest zombies, then 3 seconds of kernels, then what he owes for them
void KernelMaw_FoodTick(Plant* thePlant, int theTick)
{
    if (!KernelMaw_Is(thePlant) || thePlant->mState == PlantState::STATE_CHOMPER_BITING)
        return;
    thePlant->mCabbageWait = BACK_GAP;
    if (theTick % FOOD_GAP == 0)
        Shoot(thePlant, ProjectileType::PROJECTILE_KERNEL, MAW_KERNELS);
}

ProjectileType KernelMaw_Shot() { return gShot; }
float KernelMaw_Spread() { return gSpread; }

void KernelMaw_Muzzle(const Plant* thePlant, int& theX, int& theY)
{
    theX = static_cast<int>(thePlant->mX) + 60;   // the cobs behind his jaw, like the Cabbage Maw's cabbages
    theY = static_cast<int>(thePlant->mY) - 10;
}
