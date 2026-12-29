// PvZ 1.5 (v5.38): see NutTitans.h
#include "NutTitans.h"
#include "ArmorPumpkin.h"
#include "ArmorTitans.h"
#include "Board.h"
#include "BroodShroom.h"
#include "GatlingTurret.h"
#include "KernelTitans.h"
#include "JuggerNut.h"
#include "MelonCannon.h"
#include "CabbageCannon.h"
#include "CobTitans.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "TitanChomper.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include <algorithm>

using namespace Sexy;

namespace
{
    constexpr float NUT_WIDTH = 156.0f;   // the Jugger-nut's part of the Peanut Titan's pictures; the barrels stick out past it

    // what a titan on the lawn turns into when that one is planted on him
    SeedType Fusion(const Plant* thePlant, SeedType theSeed)
    {
        if ((JuggerNut_Is(thePlant) && theSeed == SeedType::SEED_GATLING_TURRET) || (GatlingTurret_Is(thePlant) && theSeed == SeedType::SEED_JUGGER_NUT))
            return SeedType::SEED_PEANUT_TITAN;
        if ((JuggerNut_Is(thePlant) && theSeed == SeedType::SEED_TITAN_CHOMPER) || (TitanChomper_Is(thePlant) && theSeed == SeedType::SEED_JUGGER_NUT))
            return SeedType::SEED_CHOMPIZILLA;
        if ((JuggerNut_Is(thePlant) && theSeed == SeedType::SEED_BROOD_SHROOM) || (BroodShroom_Is(thePlant) && theSeed == SeedType::SEED_JUGGER_NUT))
            return SeedType::SEED_JUGGERBOARD;   // v5.39
        if (ArmorPumpkin_Is(thePlant) && !CrownPumpkin_Is(thePlant) && theSeed == SeedType::SEED_ARMOR_PUMPKIN)
            return SeedType::SEED_CROWN_PUMPKIN;   // v5.96: he can't go on another any other way, so no F needed
        if (SeedType aKernel = KernelPea_Fusion(thePlant, theSeed); aKernel != SeedType::SEED_NONE)
            return aKernel;   // v5.85
        SeedType aMelon = MelonCannon_Fusion(thePlant, theSeed);   // v5.42
        if (aMelon != SeedType::SEED_NONE)
            return aMelon;
        SeedType aCabbage = CabbageCannon_Fusion(thePlant, theSeed);   // v5.83
        return aCabbage != SeedType::SEED_NONE ? aCabbage : ArmorTitans_Fusion(thePlant, theSeed);   // v5.58
    }
}

bool PeanutTitan_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_PEANUT_TITAN); }
bool Chompizilla_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_CHOMPIZILLA); }
bool Juggerboard_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_JUGGERBOARD); }
bool NutTitans_Is(const Plant* thePlant) { return PeanutTitan_Is(thePlant) || Chompizilla_Is(thePlant) || Juggerboard_Is(thePlant); }

Plant* NutTitans_Target(Board* theBoard, int theCol, int theRow, SeedType theSeed)
{
    if (!Titan_IsSeed(theSeed))
        return nullptr;
    for (Plant* aPlant : theBoard->mPlants)
        if (!aPlant->mDead && aPlant->mRow == theRow && (aPlant->mPlantCol == theCol || aPlant->mPlantCol + 1 == theCol) &&
            Fusion(aPlant, theSeed) != SeedType::SEED_NONE && (!ArmorTitans_IsSeed(Fusion(aPlant, theSeed)) || ArmorTitans_KeyHeld()) &&   // v5.67 (Bubba): the Armor Pumpkin only fuses with F held
            !aPlant->mSandboxHypno && !aPlant->NotOnGround())
            return aPlant;
    return nullptr;
}

Plant* NutTitans_Make(Plant* theHalf, SeedType theSeed, bool theAwake)
{
    SeedType aTitan = Fusion(theHalf, theSeed);
    if (aTitan == SeedType::SEED_NONE)
        return theHalf;
    bool aWasShroom = BroodShroom_Is(theHalf);
    if (ArmorPumpkin_Is(theHalf) && aTitan != SeedType::SEED_CROWN_PUMPKIN)   // v5.58: a Pumpkin underneath, so he can't turn into one of the others in place
    {
        Board* aBoard = theHalf->mBoard;
        int aCol = theHalf->mPlantCol, aRow = theHalf->mRow;
        theHalf->Die();
        theHalf = aBoard->AddPlant(aCol, aRow, aTitan, SeedType::SEED_NONE);
    }
    theHalf->mMegaFusion = aTitan;
    theHalf->mPlantFoodCountdown = 0;
    if (CrownPumpkin_Is(theHalf))
    {
        ArmorPumpkin_Setup(theHalf);   // v5.96: still a Pumpkin, and whoever is inside stays
        theHalf->mArmorSpark = ARMOR_SPARK_TICKS;
    }
    else if (ArmorTitans_IsSeed(aTitan))
        ArmorTitans_Setup(theHalf);   // v5.58
    else if (MelonCannon_IsSeed(aTitan))
        MelonCannon_Setup(theHalf);   // v5.42
    else if (CabbageCannon_IsSeed(aTitan))
        CabbageCannon_Setup(theHalf);   // v5.83
    else if (KernelPea_Is(theHalf))
        GatlingTurret_Setup(theHalf);   // v5.85
    else if (KernelNut_Is(theHalf) || KernelMaw_Is(theHalf))
        KernelTitans_Setup(theHalf);   // v5.94
    else
        NutTitans_Setup(theHalf);
    if (aTitan == SeedType::SEED_JUGGERBOARD || aTitan == SeedType::SEED_BROAD_CANNON || aTitan == SeedType::SEED_BROODKIN || aTitan == SeedType::SEED_BROOD_CANNON)
    {
        // v5.39: a Brood-shroom somebody woke up stays awake, whichever way round they fuse; v5.42: the Broad Cannon too
        bool aSleeps = theHalf->StartsAsleep();
        bool anAsleep = aWasShroom ? theHalf->mIsAsleep : aSleeps && !theAwake;
        if (aSleeps && !anAsleep)
            theHalf->mCoffeeAwake = true;
        theHalf->SetSleeping(false);   // the Zs go up to his new cap
        theHalf->SetSleeping(anAsleep);
    }
    LawnApp* aApp = theHalf->mApp;
    aApp->PlayFoley(FoleyType::FOLEY_POLEVAULT);
    aApp->AddPvzpParticle(theHalf->mX + 80.0f, theHalf->mY + 40.0f, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_IMITATER_MORPH);
    if (Titan_Unlock(aApp, aTitan))
        theHalf->mBoard->DisplayAdvice(CrownPumpkin_Is(theHalf) ? "You unlocked the CROWN PUMPKIN! The first golden titan." : ArmorTitans_IsSeed(aTitan) ? ArmorTitans_FusionText(aTitan) : MelonCannon_IsSeed(aTitan) ? MelonCannon_FusionText(aTitan) : CabbageCannon_IsSeed(aTitan) ? CabbageCannon_FusionText(aTitan) : KernelPea_Is(theHalf) ? "You unlocked the KERNEL PEA! 12 kernels a shot, and some of them are butter." :
            KernelNut_Is(theHalf) ? "You unlocked the KERNEL NUT! Whoever bites him gets buttered." : KernelMaw_Is(theHalf) ? "You unlocked the KERNEL MAW! He pays back every zombie in butter." : aTitan == SeedType::SEED_JUGGERBOARD ? "You unlocked JUGGERBOARD! A Jugger-nut full of fumes and spores." : aTitan == SeedType::SEED_PEANUT_TITAN ? "You unlocked the PEANUT TITAN! A Jugger-nut that shoots back." :
            "You unlocked CHOMPIZILLA! A Jugger-nut that bites back.", MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
    return theHalf;
}

void NutTitans_Setup(Plant* thePlant)
{
    if (PeanutTitan_Is(thePlant))
        GatlingTurret_Setup(thePlant);
    else if (Juggerboard_Is(thePlant))
        BroodShroom_Ready(thePlant);
    else
        TitanChomper_Setup(thePlant);
    thePlant->mPlantHealth = thePlant->mPlantMaxHealth = JUGGER_HEALTH;
    JuggerNut_SyncHealth(thePlant);
}

void PeanutTitan_Muzzle(const Plant* thePlant, int thePea, int& theX, int& theY)
{
    theX = thePlant->mX + 146;
    theY = thePlant->mY - 11 + thePea * 17;   // like the Tank Maw's: a pea any lower would hit the roof
}

bool PeanutTitan_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    static const char* const kArt[] = { "peanut_titan_1", "peanut_titan_2", "peanut_titan_3" };
    Image* aBody = ModArt_Get(kArt[JuggerNut_Stage(thePlant->mPlantHealth, thePlant->mPlantMaxHealth) - 1]);
    Image* aGun = ModArt_Get("peanut_titan_gun");
    if (aBody == nullptr || aGun == nullptr)
        return false;

    bool aBack = thePlant->mSandboxBackward;
    float aTop = theY + 86.0f - aBody->GetHeight();
    float aLeft = theX + 80.0f - NUT_WIDTH / 2.0f;
    if (aBack)
        aLeft = theX + 80.0f + NUT_WIDTH / 2.0f - aBody->GetWidth();
    if (thePlant->mBoard && thePlant->mRecentlyEatenCountdown > 0)
        aLeft += thePlant->mBoard->mMainCounter % 8 < 4 ? 0.7f : -0.7f;   // he shakes a little while he's eaten
    float aGunX = aLeft;
    bool aRapid = thePlant->mTurretShots >= TURRET_RAPID_SHOTS;
    if (thePlant->mBoard && thePlant->mTurretShots > 0 && thePlant->mLaunchCounter > (aRapid ? TURRET_WAIT_RAPID : TURRET_WAIT) - 8)
        aGunX += aBack ? 3.0f : -3.0f;   // a kick with every shot

    auto aDraw = [&](Graphics& theG)
    {
        if (aBack)
        {
            theG.DrawImageMirror(aBody, static_cast<int>(aLeft), static_cast<int>(aTop));
            theG.DrawImageMirror(aGun, static_cast<int>(aGunX), static_cast<int>(aTop));
            return;
        }
        theG.DrawImageF(aBody, aLeft, aTop);
        theG.DrawImageF(aGun, aGunX, aTop);
    };
    Graphics aG(*g);
    if (thePlant->mSandboxHypno || thePlant->mPlantHealth > thePlant->mPlantMaxHealth)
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
