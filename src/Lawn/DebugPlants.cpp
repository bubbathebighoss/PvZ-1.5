// PvZ 1.5 (v4.95): see DebugPlants.h
#include "DebugPlants.h"
#include "Board.h"
#include "LumeShroom.h"
#include "ModArt.h"
#include "Plant.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include "System/ReanimationLawn.h"
#include <algorithm>
#include <iterator>

using namespace Sexy;

namespace
{
    struct DebugPlant { SeedType mSeed; const char* mLabel; const char* mName; const char* mPicture; };
    const DebugPlant kDebugPlants[] = {
        { SeedType::SEED_LIGHTNING_REED, "POWERED", "Powered Lightning Reed", "lightning_reed_powered" },
        { SeedType::SEED_LUME_SHROOM, "ENDLESS", "Lume-shroom that never runs out", "lume_shroom_0" },
        { SeedType::SEED_INSTANT_COFFEE, "SITS", "Coffee Bean. He just sits there.", nullptr },   // nullptr: the game's own picture
    };
    static_assert(std::size(kDebugPlants) == NUM_DEBUG_PLANTS);
}

const char* DebugPlants_Label(int theKind) { return kDebugPlants[theKind].mLabel; }
const char* DebugPlants_Name(int theKind) { return kDebugPlants[theKind].mName; }

bool SittingBean_Is(const Plant* thePlant)
{
    return thePlant->mEndless && thePlant->mSeedType == SeedType::SEED_INSTANT_COFFEE;
}

int DebugPlants_KindOf(const Plant* thePlant)
{
    if (thePlant->mPowered && thePlant->mPowerTicks == 0)   // (v5.03: a Copper Reed's wears off)
        return DEBUG_PLANT_POWERED_REED;
    if (SittingBean_Is(thePlant))
        return DEBUG_PLANT_SITTING_BEAN;
    return thePlant->mEndless ? DEBUG_PLANT_ENDLESS_LUME : -1;
}

Plant* DebugPlants_Place(Board* theBoard, int theKind, int theCol, int theRow)
{
    if (theKind < 0 || theKind >= NUM_DEBUG_PLANTS)
        return nullptr;
    // the bean needs no sleeping mushroom under him: he goes wherever a Peashooter could stand
    bool aBean = theKind == DEBUG_PLANT_SITTING_BEAN;
    if (theBoard->CanPlantAt(theCol, theRow, aBean ? SeedType::SEED_PEASHOOTER : kDebugPlants[theKind].mSeed) != PlantingReason::PLANTING_OK ||
        (aBean && theBoard->GetTopPlantAt(theCol, theRow, PlantPriority::TOPPLANT_ONLY_FLYING) != nullptr))
        return nullptr;
    Plant* aPlant = theBoard->AddPlant(theCol, theRow, kDebugPlants[theKind].mSeed, SeedType::SEED_NONE);
    if (aPlant == nullptr)
        return nullptr;
    if (theKind == DEBUG_PLANT_POWERED_REED)
        aPlant->mPowered = true;
    else
        aPlant->mEndless = true;
    if (theKind == DEBUG_PLANT_ENDLESS_LUME)
        aPlant->SetSleeping(false);       // awake by day too
    if (aBean)
        aPlant->mDoSpecialCountdown = 0;  // he never goes off
    return aPlant;
}

void DebugPlants_DrawIcon(Graphics* g, LawnApp* theApp, int theKind, float x, float y, float theSize)
{
    const DebugPlant& aDebug = kDebugPlants[theKind];
    if (Image* anImage = aDebug.mPicture ? ModArt_Get(aDebug.mPicture) : nullptr)
    {
        float aScale = theSize / std::max(anImage->mWidth, anImage->mHeight);
        ModArt_DrawScaled(g, aDebug.mPicture, x + (theSize - anImage->mWidth * aScale) / 2.0f, y + (theSize - anImage->mHeight * aScale) / 2.0f, aScale);
        return;
    }
    Graphics aG(*g);
    aG.mScaleX = aG.mScaleY = theSize / 80.0f;
    theApp->mReanimatorCache->DrawCachedPlant(&aG, x, y, aDebug.mSeed, DrawVariation::VARIATION_NORMAL);
}
