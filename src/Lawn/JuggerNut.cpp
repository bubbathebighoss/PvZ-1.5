// PvZ 1.5 (v5.28): see JuggerNut.h
#include "KernelTitans.h"
#include "JuggerNut.h"
#include "../LawnApp.h"
#include "ArmorTitans.h"
#include "Board.h"
#include "GatlingTurret.h"
#include "ModArt.h"
#include "MelonCannon.h"
#include "CabbageCannon.h"
#include "NutTitans.h"
#include "Plant.h"
#include "Primal.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpParticle.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include <algorithm>
#include <cmath>
#include <cstdint>

using namespace Sexy;

namespace
{
    constexpr int CRUSH_WAIT = 10;    // a ball rolling over him hits every tick, but it's one hit

    // the nuts he counts. Plants that only have a Wall-nut underneath (Chard Guard, Jicamagicker...) aren't nuts
    bool IsNut(const Plant* thePlant)
    {
        if (JuggerNut_IsTough(thePlant))
            return true;
        if (thePlant->mMegaFusion != SeedType::SEED_NONE)
            return false;
        switch (thePlant->mSeedType)
        {
        case SeedType::SEED_WALLNUT:
        case SeedType::SEED_TALLNUT:
        case SeedType::SEED_MACADAMIA:
        case SeedType::SEED_EXPLODE_O_NUT:
        case SeedType::SEED_GIANT_WALLNUT:
            return true;
        default:
            return false;
        }
    }
}

int JuggerNut_Stage(int theHealth, int theMax)
{
    return theHealth < theMax / 3 ? 3 : theHealth < theMax * 2 / 3 ? 2 : 1;
}

bool JuggerNut_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_JUGGER_NUT);
}

bool JuggerNut_IsTough(const Plant* thePlant)
{
    return JuggerNut_Is(thePlant) || NutTitans_Is(thePlant) || MelonTank_Is(thePlant) || JuggerPumpkin_Is(thePlant) || CabbageTank_Is(thePlant) || KernelNut_Is(thePlant);
}

int JuggerNut_Nuts(const Plant* thePlant)
{
    if (thePlant->mBoard == nullptr)
        return 1;
    int aNuts = 0;
    for (const Plant* aPlant : thePlant->mBoard->mPlants)
        if (!aPlant->mDead && !aPlant->mSquished && aPlant->mSandboxHypno == thePlant->mSandboxHypno && IsNut(aPlant))
            aNuts++;
    return std::max(aNuts, 1);
}

double JuggerNut_Share(int theNuts)
{
    return std::max(10.0 / (theNuts + 10), 1.0 / 3.0);
}

void JuggerNut_Setup(Plant* thePlant)
{
    thePlant->mPlantHealth = JUGGER_HEALTH;
    thePlant->mPlantMaxHealth = JUGGER_HEALTH;
    thePlant->mState = PlantState::STATE_NOTREADY;   // never the Cob Cannon's "ready", so a click doesn't aim him
    thePlant->mStateCountdown = 0;
    JuggerNut_SyncHealth(thePlant);
}

void JuggerNut_SyncHealth(Plant* thePlant)
{
    if (JuggerNut_IsTough(thePlant))
        thePlant->mNutHealth = thePlant->mPlantHealth * 1000;
}

// Dozens of places take health off a plant directly, so he looks at how much is gone since last time: every tick, after
// every bite, and before he'd die. mNutHealth is his real health in thousandths, so small bites aren't rounded away.
void JuggerNut_Settle(Plant* thePlant)
{
    if (!JuggerNut_IsTough(thePlant))
        return;
    int aBefore = (thePlant->mNutHealth + 999) / 1000;
    int aLost = aBefore - thePlant->mPlantHealth;
    if (aLost == 0)
        return;
    if (aLost < 0)
    {
        thePlant->mNutHealth -= aLost * 1000;   // healed
        return;
    }
    int64_t aLeft = thePlant->mNutHealth - std::llround(aLost * 1000.0 * JuggerNut_Share(JuggerNut_Nuts(thePlant)));
    thePlant->mNutHealth = static_cast<int>(std::max<int64_t>(aLeft, 0));
    thePlant->mPlantHealth = (thePlant->mNutHealth + 999) / 1000;
    CabbageCannon_Hurt(thePlant, aBefore - thePlant->mPlantHealth);   // v5.83: a Cabbage Tank shoots back
    if (thePlant->mPlantHealth > 0 && JuggerNut_Stage(thePlant->mPlantHealth, thePlant->mPlantMaxHealth) > JuggerNut_Stage(aBefore, thePlant->mPlantMaxHealth))
        thePlant->mApp->AddPvzpParticle(thePlant->mX + 120.0f, thePlant->mY + 10.0f, thePlant->mRenderOrder + 4, ParticleEffect::PARTICLE_WALLNUT_EAT_LARGE);
}

// Plant Food (Claude's pick): the same as a Wall-nut's, all his health back and as much again on top
void JuggerNut_PlantFood(Plant* thePlant)
{
    if (!JuggerNut_IsTough(thePlant))
        return;
    JuggerNut_Settle(thePlant);
    thePlant->mPlantHealth = std::max(thePlant->mPlantHealth, thePlant->mPlantMaxHealth * 2);
    JuggerNut_SyncHealth(thePlant);
}

bool JuggerNut_Shields(const Plant* thePlant)
{
    if (JuggerNut_IsTough(thePlant))
        return true;
    if (thePlant == nullptr || thePlant->mBoard == nullptr || !thePlant->mIsOnBoard)
        return false;
    for (const Plant* aPlant : thePlant->mBoard->mPlants)
        if (!aPlant->mDead && aPlant->mRow == thePlant->mRow && (aPlant->mPlantCol == thePlant->mPlantCol || aPlant->mPlantCol + 1 == thePlant->mPlantCol) && JuggerNut_IsTough(aPlant))
            return true;
    return false;
}

void JuggerNut_Clank(Plant* thePlant)
{
    if (!JuggerNut_IsTough(thePlant) || thePlant->mDead)
        return;
    bool aStill = thePlant->mCrushWait > 0;
    thePlant->mCrushWait = CRUSH_WAIT;
    if (aStill)
        return;
    thePlant->mEatenFlashCountdown = std::max(thePlant->mEatenFlashCountdown, 25);
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);
    thePlant->mPlantHealth -= JUGGER_CRUSH_DAMAGE;
    JuggerNut_Settle(thePlant);
    if (thePlant->mPlantHealth <= 0)
    {
        thePlant->mBoard->mPlantsEaten++;
        thePlant->Die();
    }
}

static Plant* StoppedBy(Zombie* theZombie);

void JuggerNut_Grind(Zombie* theZombie)
{
    Plant* aPlant = StoppedBy(theZombie);
    if (aPlant == nullptr || theZombie->mZombieAge % 4 != 0)
        return;
    aPlant->mPlantHealth -= 4;   // like a biting zombie
    aPlant->mRecentlyEatenCountdown = 50;
    JuggerNut_Settle(aPlant);
    if (aPlant->mPlantHealth <= 0)
    {
        aPlant->mBoard->mPlantsEaten++;
        aPlant->Die();
    }
}

static Plant* StoppedBy(Zombie* theZombie)
{
    if (theZombie->mMindControlled)
        return nullptr;
    Rect aAttackRect = theZombie->GetZombieAttackRect();
    for (Plant* aPlant : theZombie->mBoard->mPlants)
        if (!aPlant->mDead && !aPlant->mSandboxHypno && aPlant->mRow == theZombie->mRow && JuggerNut_IsTough(aPlant) && aPlant->mX + 80 < aAttackRect.mX + aAttackRect.mWidth &&
            GetRectOverlap(aAttackRect, aPlant->GetPlantRect()) >= 20 && theZombie->CanTargetPlant(aPlant, ZombieAttackType::ATTACKTYPE_DRIVE_OVER))
            return aPlant;
    return nullptr;
}

bool JuggerNut_Stops(Zombie* theZombie)
{
    return StoppedBy(theZombie) != nullptr;
}

bool JuggerNut_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    static const char* const kArt[] = { "jugger_nut_1", "jugger_nut_2", "jugger_nut_3" };
    static const char* const kArmored[] = { "jugger_nut_1_magnet", "jugger_nut_2_magnet", "jugger_nut_3_magnet" };   // v5.77: the Jugger-pumpkin's OG skin
    static const char* const kKernel[] = { "kernel_nut_1", "kernel_nut_2", "kernel_nut_3" };   // v5.94
    Image* aArt = ModArt_Get((KernelNut_Is(thePlant) ? kKernel : thePlant->mOgSkin ? kArmored : kArt)[JuggerNut_Stage(thePlant->mPlantHealth, thePlant->mPlantMaxHealth) - 1]);
    if (aArt == nullptr)
        return false;

    float aLeft = theX + 80.0f - aArt->GetWidth() / 2.0f;
    float aTop = theY + 86.0f - aArt->GetHeight();
    if (thePlant->mBoard && thePlant->mRecentlyEatenCountdown > 0)
        aLeft += thePlant->mBoard->mMainCounter % 8 < 4 ? 0.7f : -0.7f;   // he shakes a little while he's eaten
    auto aDraw = [&](Graphics& theG)
    {
        if (thePlant->mBoard == nullptr && KernelNut_Is(thePlant))   // v5.94: smaller in the Almanac, so his butter stays in the frame
            theG.DrawImage(aArt, static_cast<int>(aLeft) + 16, static_cast<int>(aTop) + 42, aArt->GetWidth() * 4 / 5, aArt->GetHeight() * 4 / 5);
        else if (thePlant->mSandboxBackward)
            theG.DrawImageMirror(aArt, static_cast<int>(aLeft), static_cast<int>(aTop));
        else
            theG.DrawImageF(aArt, aLeft, aTop);
    };
    bool aArmor = thePlant->mPlantHealth > thePlant->mPlantMaxHealth;
    Graphics aG(*g);
    if (thePlant->mSandboxHypno || aArmor)
    {
        aG.SetColorizeImages(true);
        aG.SetColor(thePlant->mSandboxHypno ? Color(235, 120, 255) : Color(175, 195, 235));   // steel while his Plant Food lasts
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
