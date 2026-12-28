// PvZ 1.5 (v4.95): see DebugPlants.h
#include "DebugPlants.h"
#include "Board.h"
#include "Coin.h"
#include "Families.h"
#include "LumeShroom.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "ElectricCurrant.h"
#include "Iceberg.h"
#include "GatlingTurret.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/Reanimator.h"
#include "misc/SexyMatrix.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include "System/ReanimationLawn.h"
#include <algorithm>
#include <iterator>
#include <vector>

using namespace Sexy;

namespace
{
    struct DebugPlant { SeedType mSeed; const char* mLabel; const char* mName; const char* mPicture; };
    const DebugPlant kDebugPlants[] = {
        { SeedType::SEED_LIGHTNING_REED, "POWERED", "Powered Lightning Reed", "lightning_reed_powered" },
        { SeedType::SEED_LUME_SHROOM, "ENDLESS", "Lume-shroom that never runs out", "lume_shroom_0" },
        { SeedType::SEED_INSTANT_COFFEE, "SITS", "Coffee Bean. He just sits there.", nullptr },   // nullptr: the game's own picture
        { SeedType::SEED_WALLNUT, "JICAMA", "Jicamagicker. He spins and goes away.", "jicamagicker" },   // v5.08 (Bubba)
        { SeedType::SEED_SPROUT, "SPROUT", "Sprout. Plant Food: he drops a random seed packet", nullptr },
        // v5.60 (Bubba): their pictures are drawn in red
        { SeedType::SEED_VOLT_SHROOM, "VOLT", "Powered Volt-shroom", "volt_shroom" },
        { SeedType::SEED_COPPER_REED, "COPPER", "Powered Copper Reed", "copper_reed_rust_1" },
        { SeedType::SEED_MORTAR_ZAPPER, "MORTAR", "Powered Mortar Zapper-pult", "mortar_zapper" },
        { SeedType::SEED_ZAPTAIL, "ZAPTAIL", "Powered Zaptail", "zaptail_1" },
        { SeedType::SEED_ELECTRIC_CATTAIL, "E-CAT", "Powered Electric Cattail", "electric_cattail" },
        { SeedType::SEED_GIGA_CATTAIL, "GIGA CAT", "Powered Giga Cattail", "giga_cattail" },
        { SeedType::SEED_ELECTRIC_CURRANT, "CURRANT", "Powered Electric Currant", "electric_currant" },
        { SeedType::SEED_ELECTRIC_PEA, "E-PEA", "Powered Electric Pea", "electric_pea" },
    };
    static_assert(std::size(kDebugPlants) == NUM_DEBUG_PLANTS);

    // Jicamagicker counts down in mStateCountdown: stands there, spins faster and faster, shrinks away at the end
    const int JICAMA_TICKS = 260;
    const int JICAMA_SPIN_TICKS = 200;
    const int JICAMA_SHRINK_TICKS = 40;
    const float JICAMA_TURNS = 7.0f;
}

bool DebugPlants_IsPowered(int theKind) { return theKind == DEBUG_PLANT_POWERED_REED || theKind >= DEBUG_PLANT_POWERED_VOLT; }
const char* DebugPlants_Label(int theKind) { return kDebugPlants[theKind].mLabel; }
const char* DebugPlants_Name(int theKind) { return kDebugPlants[theKind].mName; }

// Any plant you have that could go somewhere on the lawn right now (so no Lily Pads without water, and a
// Gatling Pea only with a Repeater out there); on a full lawn any plant you have. Not the Imitater or a Power Mint.
void Sprout_PlantFood(Plant* thePlant)
{
    Board* aBoard = thePlant->mBoard;
    if (MarigoldSprout_Is(thePlant))
    {
        for (int i = -1; i <= 1; i++)   // side by side, so all 3 can be seen and clicked
            if (Coin* aCoin = aBoard->AddCoin(thePlant->mX + 15 + i * 35, thePlant->mY, CoinType::COIN_USABLE_SEED_PACKET, CoinMotion::COIN_MOTION_FROM_PLANT))
                aCoin->mUsableSeedType = SeedType::SEED_MARIGOLD;
        return;
    }
    std::vector<SeedType> aHave, aFits;
    for (int i = 0; i < static_cast<int>(SeedType::NUM_SEEDS_IN_CHOOSER); i++)
    {
        SeedType aSeed = static_cast<SeedType>(i);
        if (aSeed == SeedType::SEED_IMITATER || Family_IsMint(aSeed) || !thePlant->mApp->HasSeedType(aSeed))
            continue;
        aHave.push_back(aSeed);
        bool aCan = false;
        for (int aCol = 0; aCol < LawnCols() && !aCan; aCol++)
            for (int aRow = 0; aRow < LawnRows() && !aCan; aRow++)
                aCan = aBoard->CanPlantAt(aCol, aRow, aSeed) == PlantingReason::PLANTING_OK;
        if (aCan)
            aFits.push_back(aSeed);
    }
    const std::vector<SeedType>& aList = aFits.empty() ? aHave : aFits;
    if (aList.empty())
        return;
    SeedType aPick = aList[RandRangeInt(0, static_cast<int>(aList.size()) - 1)];
    if (Coin* aCoin = aBoard->AddCoin(thePlant->mX + 15, thePlant->mY, CoinType::COIN_USABLE_SEED_PACKET, CoinMotion::COIN_MOTION_FROM_PLANT))
        aCoin->mUsableSeedType = aPick;
}

bool MarigoldSprout_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_MARIGOLD_SPROUT);
}

void MarigoldSprout_Setup(Plant* thePlant)
{
    thePlant->mLaunchRate = MARIGOLD_SPROUT_RATE;   // he's made as a Sprout, which has none
    thePlant->mLaunchCounter = RandRangeInt(MARIGOLD_SPROUT_RATE / 4, MARIGOLD_SPROUT_RATE);
}

bool SittingBean_Is(const Plant* thePlant)
{
    return thePlant->mEndless && thePlant->mSeedType == SeedType::SEED_INSTANT_COFFEE;
}

bool Jicamagicker_Is(const Plant* thePlant)
{
    return (thePlant->mEndless && thePlant->mSeedType == SeedType::SEED_WALLNUT) || Primal_Is(thePlant, SeedType::SEED_JICAMAGICKER);
}

void Jicamagicker_Setup(Plant* thePlant)
{
    thePlant->mStateCountdown = JICAMA_TICKS;
}

void Jicamagicker_Update(Plant* thePlant)
{
    if (thePlant->mEatenFlashCountdown > 0)
        thePlant->mEatenFlashCountdown--;
    if (thePlant->mPlantHealth <= 0)
    {
        thePlant->Die();
        return;
    }
    thePlant->mStateCountdown--;
    if (thePlant->mStateCountdown == JICAMA_SPIN_TICKS)
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_SWING);
    if (thePlant->mStateCountdown <= 0)
    {
        thePlant->mApp->AddPvzpParticle(thePlant->mX + 40.0f, thePlant->mY + 40.0f, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_IMITATER_MORPH);
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_POLEVAULT);
        thePlant->Die();
    }
}

bool Jicamagicker_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    const char* aName = kDebugPlants[DEBUG_PLANT_JICAMAGICKER].mPicture;
    Image* anImage = ModArt_Known(aName) ? ModArt_Get(aName) : nullptr;
    if (anImage == nullptr)
        return false;

    float aSpin = std::clamp(1.0f - thePlant->mStateCountdown / static_cast<float>(JICAMA_SPIN_TICKS), 0.0f, 1.0f);
    float aScale = std::clamp(thePlant->mStateCountdown / static_cast<float>(JICAMA_SHRINK_TICKS), 0.05f, 1.0f);
    float anAngle = -2.0f * PI * JICAMA_TURNS * aSpin * aSpin;   // clockwise
    SexyTransform2D aMatrix;
    PvzpScaleRotateTransformMatrix(aMatrix, g->mTransX + theX + 42.0f, g->mTransY + theY + 84.0f - anImage->mHeight / 2.0f, anAngle, aScale, aScale);
    Rect aSrc(0, 0, anImage->mWidth, anImage->mHeight);
    PvzpBltMatrix(g, anImage, aMatrix, g->mClipRect, Color::White, Graphics::DRAWMODE_NORMAL, aSrc);

    int aFlash = thePlant->mHighlighted ? 196 : std::clamp(thePlant->mEatenFlashCountdown * 3, 0, 255);
    if (aFlash > 0)
        PvzpBltMatrix(g, anImage, aMatrix, g->mClipRect, Color(255, 255, 255, aFlash), Graphics::DRAWMODE_ADDITIVE, aSrc);
    return true;
}

int DebugPlants_KindOf(const Plant* thePlant)
{
    if (thePlant->mSeedType == SeedType::SEED_SPROUT && !MarigoldSprout_Is(thePlant) && !Iceberg_Is(thePlant) && !ElectricCurrant_Is(thePlant))
        return DEBUG_PLANT_SPROUT;
    if (thePlant->mPowered && thePlant->mPowerTicks == 0)   // (v5.11: a Copper Reed's wears off)
        for (int i = 0; i < NUM_DEBUG_PLANTS; i++)
            if (DebugPlants_IsPowered(i) && Primal_Is(thePlant, kDebugPlants[i].mSeed))
                return i;
    if (SittingBean_Is(thePlant))
        return DEBUG_PLANT_SITTING_BEAN;
    if (Jicamagicker_Is(thePlant))
        return thePlant->mEndless ? DEBUG_PLANT_JICAMAGICKER : -1;   // v5.21: not the one with his own seed
    return thePlant->mEndless ? DEBUG_PLANT_ENDLESS_LUME : -1;
}

Plant* DebugPlants_Place(Board* theBoard, int theKind, int theCol, int theRow)
{
    if (theKind < 0 || theKind >= NUM_DEBUG_PLANTS)
        return nullptr;
    if (theKind == DEBUG_PLANT_JICAMAGICKER && JicamaTrick_Middle(theBoard, theCol, theRow))
    {
        // v5.21: on the middle plant of a trick he does it, if both others are there
        Plant* aTarget = JicamaTrick_Target(theBoard, theCol, theRow);
        if (aTarget)
            JicamaTrick_Start(aTarget);
        return aTarget;
    }
    // the bean needs no sleeping mushroom under him: he goes wherever a Peashooter could stand
    bool aBean = theKind == DEBUG_PLANT_SITTING_BEAN;
    if (theBoard->CanPlantAt(theCol, theRow, aBean ? SeedType::SEED_PEASHOOTER : kDebugPlants[theKind].mSeed) != PlantingReason::PLANTING_OK ||
        (aBean && theBoard->GetTopPlantAt(theCol, theRow, PlantPriority::TOPPLANT_ONLY_FLYING) != nullptr))
        return nullptr;
    Plant* aPlant = theBoard->AddPlant(theCol, theRow, kDebugPlants[theKind].mSeed, SeedType::SEED_NONE);
    if (aPlant == nullptr)
        return nullptr;
    if (theKind == DEBUG_PLANT_SPROUT)
    {
        if (Reanimation* aReanim = theBoard->mApp->ReanimationTryToGet(aPlant->mBodyReanimID))
            aReanim->SetFramesForLayer("anim_idle_noflower");   // anim_idle is a Marigold's
        return aPlant;
    }
    if (DebugPlants_IsPowered(theKind))
        Electric_PowerUp(aPlant, 0);
    else
        aPlant->mEndless = true;
    if (theKind == DEBUG_PLANT_ENDLESS_LUME)
        aPlant->SetSleeping(false);       // awake by day too
    if (aBean)
        aPlant->mDoSpecialCountdown = 0;  // he never goes off
    if (theKind == DEBUG_PLANT_JICAMAGICKER)
        Jicamagicker_Setup(aPlant);
    return aPlant;
}

void DebugPlants_DrawIcon(Graphics* g, LawnApp* theApp, int theKind, float x, float y, float theSize)
{
    const DebugPlant& aDebug = kDebugPlants[theKind];
    if (Image* anImage = aDebug.mPicture && ModArt_Known(aDebug.mPicture) ? ModArt_Get(aDebug.mPicture) : nullptr)
    {
        float aScale = theSize / std::max(anImage->mWidth, anImage->mHeight);
        if (theKind >= DEBUG_PLANT_POWERED_VOLT)
        {
            int aW = static_cast<int>(anImage->mWidth * aScale), aH = static_cast<int>(anImage->mHeight * aScale);
            g->DrawImage(Electric_RedPicture(aDebug.mPicture), static_cast<int>(x + (theSize - aW) / 2.0f), static_cast<int>(y + (theSize - aH) / 2.0f), aW, aH);
            return;
        }
        ModArt_DrawScaled(g, aDebug.mPicture, x + (theSize - anImage->mWidth * aScale) / 2.0f, y + (theSize - anImage->mHeight * aScale) / 2.0f, aScale);
        return;
    }
    Graphics aG(*g);
    aG.mScaleX = aG.mScaleY = theSize / 80.0f;
    theApp->mReanimatorCache->DrawCachedPlant(&aG, x, y, aDebug.mSeed,
        theKind == DEBUG_PLANT_SPROUT ? DrawVariation::VARIATION_SPROUT_NO_FLOWER : DrawVariation::VARIATION_NORMAL);
}
