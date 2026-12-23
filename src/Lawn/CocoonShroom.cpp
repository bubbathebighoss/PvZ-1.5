// PvZ 1.5 (v4.77): the Spore Shooter and the Cocoon-shroom. See CocoonShroom.h.
#include "CocoonShroom.h"
#include "AllOut.h"
#include "Board.h"
#include "Cheats.h"
#include "Plant.h"
#include "Primal.h"
#include "SandboxTiles.h"
#include "StarShroom.h"
#include <algorithm>

bool SporeShooter_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_SPORE_SHOOTER);
}

SeedType Cocoon_FormAt(Board* theBoard, int theGridX, int theGridY)
{
    if (AllOut_Active())
        return SeedType::SEED_STAR_SHROOM;   // v4.87 (Bubba): zombies come from every side there
    PlantsOnLawn aOn;
    theBoard->GetPlantsOnLawn(theGridX, theGridY, &aOn);
    bool aLily = false, aPot = false, aWaterPot = false;
    for (Plant* aUnder : { aOn.mUnderPlant, aOn.mUnderPlant2 })
    {
        if (aUnder == nullptr)
            continue;
        bool aEarthPad = Primal_Is(aUnder, SeedType::SEED_EARTH_PAD);   // counts as both
        aLily = aLily || aUnder->mSeedType == SeedType::SEED_LILYPAD;
        aPot = aPot || aUnder->mSeedType == SeedType::SEED_FLOWERPOT || aEarthPad;
        aWaterPot = aWaterPot || Primal_Is(aUnder, SeedType::SEED_WATER_POT);
    }
    // on water, or in a pot full of it, with nothing to stand on (a Metal Pot or Sky Pot floats, so it holds him too)
    if (aWaterPot ? !aLily : theBoard->IsPoolSquare(theGridX, theGridY) && !aLily && !aPot)
        return SeedType::SEED_SEASHROOM;
    bool aRoof = SandboxTiles_IsRoof(theBoard, theGridX, theGridY) ||
        ((theBoard->StageHasRoof() || Cheats_IsGreatWall()) && !SandboxTiles_IsGrass(theBoard, theGridX, theGridY));
    if (aRoof)
        return aPot ? SeedType::SEED_PULT_SHROOM : SeedType::SEED_UNROOTED_SHROOM;
    return theBoard->StageIsNight() ? SeedType::SEED_PUFFSHROOM : SeedType::SEED_SPORE_SHOOTER;
}

void Cocoon_Setup(Plant* thePlant)
{
    thePlant->mCocoon = true;
    thePlant->mCocoonTicks = COCOON_OPEN_TICKS;
    if (thePlant->mSeedType == SeedType::SEED_SEASHROOM || StarShroom_Is(thePlant))
    {
        thePlant->mCoffeeAwake = false;   // v4.79 (Bubba): as a Sea-shroom he sleeps in the day pool like any other (v4.90: as a Star-shroom too)
        return;
    }
    thePlant->mCoffeeAwake = true;
    if (thePlant->mIsAsleep && !Cheats_ForceSleep(thePlant))   // (the Sleep Deprived challenge puts everything to sleep)
        thePlant->SetSleeping(false);
}

const char* Cocoon_OpeningArt(const Plant* thePlant)
{
    static const char* const kArt[6] = { "cocoon_shroom_open_0", "cocoon_shroom_open_1", "cocoon_shroom_open_2",
        "cocoon_shroom_open_3", "cocoon_shroom_open_4", "cocoon_shroom_open_5" };
    int aLeft = thePlant->mCocoonTicks;
    return aLeft > 5 * COCOON_FRAME_TICKS ? kArt[0] : kArt[5 - std::max(0, aLeft - 1) / COCOON_FRAME_TICKS];   // whole for a moment, then the cracks and the light
}

Plant* Cocoon_Moved(Board* theBoard, Plant* thePlant, int theGridX, int theGridY)
{
    if (!thePlant->mCocoon)
        return nullptr;
    SeedType aNow = Primal_BaseSeed(thePlant->mMegaFusion) == thePlant->mSeedType ? thePlant->mMegaFusion : thePlant->mSeedType;
    if (Cocoon_FormAt(theBoard, theGridX, theGridY) == aNow)
        return nullptr;
    int aHealth = thePlant->mPlantHealth;
    Plant* aNew = theBoard->NewPlant(theGridX, theGridY, SeedType::SEED_COCOON_SHROOM, thePlant->mImitaterType);
    aNew->mPlantHealth = std::clamp(aHealth, 1, aNew->mPlantMaxHealth);
    aNew->mSandboxHypno = thePlant->mSandboxHypno;
    aNew->mSandboxBackward = thePlant->mSandboxBackward;
    aNew->mSandboxCardboard = thePlant->mSandboxCardboard;
    thePlant->Die();
    return aNew;
}
