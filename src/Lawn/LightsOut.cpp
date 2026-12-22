#include "LightsOut.h"
#include "Board.h"
#include "Cheats.h"
#include "Plant.h"
#include "LumeShroom.h"
#include "SeedPacket.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "graphics/Graphics.h"
#include "graphics/MemoryImage.h"
#include "graphics/TriVertex.h"
#include "widget/WidgetManager.h"
#include <algorithm>
#include <cmath>
#include <memory>
#include <vector>

using namespace Sexy;

static const int LIGHTS_OUT_FOREST_LEVEL = 4;
// how far each light reaches: all of it up to IN, fading to nothing at OUT (guesses)
static const float MOUSE_IN = 70.0f, MOUSE_OUT = 140.0f;
static const float PLANTERN_IN = 100.0f, PLANTERN_OUT = 185.0f;
static const float LUME_IN = 200.0f, LUME_OUT = 330.0f;   // v4.46
static const float LANE_EDGE = 35.0f;
static const int LANE_TICKS = 250;       // a Jalapeno's lane stays bright this long
static const int FLASH_TICKS = 120;
static const int FLASH_FADE = 80;        // the end of both
static const int FADE_TICKS = 150;       // the lights going out at the start, and on again after a win

static const int CELL = 20;              // the dark is a mesh of squares this big, each corner as dark as it should be
static const int COLS = BOARD_WIDTH / CELL;
static const int ROWS = BOARD_HEIGHT / CELL;

struct Flash
{
    float mX = 0.0f, mY = 0.0f, mRadius = 0.0f;
    int mTicks = 0;
};
static std::vector<Flash> gFlashes;
static int gLaneTicks[MAX_GRID_SIZE_Y] = {};
static int gColumnTicks[MAX_GRID_SIZE_X] = {};   // v4.48: a Mega Jalapeno's column
static int gFade = 0;                    // 0 = lights on, FADE_TICKS = pitch black
static std::unique_ptr<MemoryImage> gWhite;

bool LightsOut_Active()
{
    return Cheats_ForestLevel() == LIGHTS_OUT_FOREST_LEVEL;   // the mini-game counts as it too
}

void LightsOut_OnInitLevel()
{
    gFlashes.clear();
    std::fill(std::begin(gLaneTicks), std::end(gLaneTicks), 0);
    std::fill(std::begin(gColumnTicks), std::end(gColumnTicks), 0);
    gFade = 0;
}

void LightsOut_UpdateBoard(Board* theBoard)
{
    if (!LightsOut_Active())
        return;
    if (theBoard->mApp->mGameScene == GameScenes::SCENE_PLAYING)
        gFade = theBoard->HasLevelAwardDropped() ? std::max(gFade - 1, 0) : std::min(gFade + 1, FADE_TICKS);
    for (int& aTicks : gLaneTicks)
        if (aTicks > 0)
            aTicks--;
    for (int& aTicks : gColumnTicks)
        if (aTicks > 0)
            aTicks--;
    for (Flash& aFlash : gFlashes)
        aFlash.mTicks--;
    std::erase_if(gFlashes, [](const Flash& f) { return f.mTicks <= 0; });
}

void LightsOut_FlashRow(Board* theBoard, int theRow)
{
    if (LightsOut_Active() && theRow >= 0 && theRow < MAX_GRID_SIZE_Y && theBoard->mPlantRow[theRow] != PlantRowType::PLANTROW_DIRT)
        gLaneTicks[theRow] = LANE_TICKS;
}

void LightsOut_FlashColumn(int theCol)
{
    if (LightsOut_Active() && theCol >= 0 && theCol < MAX_GRID_SIZE_X)
        gColumnTicks[theCol] = LANE_TICKS;
}

void LightsOut_FlashAt(int theX, int theY, int theRadius)
{
    if (LightsOut_Active())
        gFlashes.push_back({ static_cast<float>(theX), static_cast<float>(theY), theRadius + 60.0f, FLASH_TICKS });
}

int LightsOut_ConveyorSeeds(Board* theBoard, PvzpWeightedArray* theArray)
{
    if (!LightsOut_Active())
        return 0;
    struct Entry { SeedType mSeed; int mWeight; };
    // Bubba: Jalapeno and Plantern for light. Cactus is a flower for the bees.
    static const Entry kBelt[] = {
        { SeedType::SEED_BEESHOOTER, 24 }, { SeedType::SEED_BONK_CHOY, 14 }, { SeedType::SEED_REPEATER, 12 }, { SeedType::SEED_CACTUS, 8 },
        { SeedType::SEED_CHARD_GUARD, 10 }, { SeedType::SEED_WALLNUT, 8 }, { SeedType::SEED_PLANTERN, 12 }, { SeedType::SEED_JALAPENO, 12 },
        { SeedType::SEED_LUME_SHROOM, 10 } };   // v4.46
    int aPlanterns = theBoard->CountPlantByType(SeedType::SEED_PLANTERN) + theBoard->mSeedBank->CountOfTypeOnConveyorBelt(SeedType::SEED_PLANTERN);
    int aCount = 0;
    for (const Entry& aEntry : kBelt)
    {
        if (aEntry.mSeed == SeedType::SEED_LUME_SHROOM && !Cheats_LumeShroomUnlocked(theBoard->mApp))
            continue;   // once he's won
        theArray[aCount].mItem = aEntry.mSeed;
        theArray[aCount].mWeight = aEntry.mWeight;
        if (aEntry.mSeed == SeedType::SEED_PLANTERN)
            theArray[aCount].mWeight = aPlanterns == 0 ? 30 : aPlanterns >= 5 ? 1 : aEntry.mWeight;   // a first one soon, never too many
        aCount++;
    }
    return aCount;
}

// 1 up to theIn, 0 from theOut on
static float Falloff(float theDistance, float theIn, float theOut)
{
    float t = std::clamp((theOut - theDistance) / (theOut - theIn), 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

void LightsOut_Draw(Board* theBoard, Graphics* g)
{
    if (!LightsOut_Active() || gFade <= 0 || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    if (gWhite == nullptr)
    {
        static const int SIZE = 8;
        gWhite = std::make_unique<MemoryImage>();
        gWhite->mBits = std::make_unique<uint32_t[]>(SIZE * SIZE + 1);
        gWhite->mWidth = gWhite->mHeight = SIZE;
        gWhite->mHasTrans = gWhite->mHasAlpha = true;
        std::fill_n(gWhite->mBits.get(), SIZE * SIZE, 0xFFFFFFFFu);
        gWhite->mBits[SIZE * SIZE] = Sexy::MEMORYCHECK_ID;
    }

    struct Light { float mX, mY, mIn, mOut, mPower; };
    std::vector<Light> aLights;
    WidgetManager* aManager = theBoard->mApp->mWidgetManager.get();
    aLights.push_back({ static_cast<float>(aManager->mLastMouseX - theBoard->mX), static_cast<float>(aManager->mLastMouseY - theBoard->mY), MOUSE_IN, MOUSE_OUT, 1.0f });
    for (Plant* aPlant : theBoard->mPlants)
    {
        if (float aPower = LumeShroom_Power(aPlant); aPower > 0.0f)
        {
            float aMore = LumeShroom_WholeLawn(aPlant) ? 900.0f : 0.0f;
            aLights.push_back({ aPlant->mX + 40.0f, aPlant->mY + 40.0f, LUME_IN + aMore, LUME_OUT + aMore, aPower });
            continue;
        }
        if (aPlant->mDead || aPlant->mSeedType != SeedType::SEED_PLANTERN)
            continue;
        float aFlicker = sinf(theBoard->mMainCounter * 0.05f + aPlant->mPlantCol * 2.0f) * 4.0f;
        aLights.push_back({ aPlant->mX + 40.0f, aPlant->mY + 35.0f, PLANTERN_IN + aFlicker, PLANTERN_OUT + aFlicker, 1.0f });
    }
    for (const Flash& aFlash : gFlashes)
        aLights.push_back({ aFlash.mX, aFlash.mY, aFlash.mRadius * 0.6f, aFlash.mRadius, std::min(1.0f, static_cast<float>(aFlash.mTicks) / FLASH_FADE) });

    static uint32_t aDark[COLS + 1][ROWS + 1];
    float aFade = static_cast<float>(gFade) / FADE_TICKS;
    for (int i = 0; i <= COLS; i++)
    {
        for (int j = 0; j <= ROWS; j++)
        {
            float aX = static_cast<float>(i * CELL), aY = static_cast<float>(j * CELL);
            float aLeft = 1.0f;   // how much of the dark is left here
            for (const Light& aLight : aLights)
                aLeft *= 1.0f - aLight.mPower * Falloff(hypotf(aX - aLight.mX, aY - aLight.mY), aLight.mIn, aLight.mOut);
            for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
            {
                if (gLaneTicks[aRow] <= 0)
                    continue;
                float aTop = static_cast<float>(theBoard->GridToPixelY(0, aRow));
                float aOff = std::max({ aTop - 10.0f - aY, aY - (aTop + 100.0f), 0.0f });
                aLeft *= 1.0f - std::min(1.0f, static_cast<float>(gLaneTicks[aRow]) / FLASH_FADE) * Falloff(aOff, 0.0f, LANE_EDGE);
            }
            for (int aCol = 0; aCol < MAX_GRID_SIZE_X; aCol++)
            {
                if (gColumnTicks[aCol] <= 0)
                    continue;
                float aColLeft = static_cast<float>(theBoard->GridToPixelX(aCol, 0));
                float aOff = std::max({ aColLeft - aX, aX - (aColLeft + 80.0f), 0.0f });
                aLeft *= 1.0f - std::min(1.0f, static_cast<float>(gColumnTicks[aCol]) / FLASH_FADE) * Falloff(aOff, 0.0f, LANE_EDGE);
            }
            uint32_t aAlpha = static_cast<uint32_t>(std::clamp(aLeft * aFade, 0.0f, 1.0f) * 255.0f);
            aDark[i][j] = (aAlpha << 24) | 1u;   // almost black: a color of plain 0 means "not set" to the triangle drawing
        }
    }

    static TriVertex aVerts[COLS * ROWS * 2][3];
    int aCount = 0;
    auto aCorner = [](int i, int j) { return TriVertex(static_cast<float>(i * CELL), static_cast<float>(j * CELL), 0.5f, 0.5f, aDark[i][j]); };
    for (int i = 0; i < COLS; i++)
    {
        for (int j = 0; j < ROWS; j++)
        {
            aVerts[aCount][0] = aCorner(i, j);
            aVerts[aCount][1] = aCorner(i, j + 1);
            aVerts[aCount++][2] = aCorner(i + 1, j + 1);
            aVerts[aCount][0] = aCorner(i, j);
            aVerts[aCount][1] = aCorner(i + 1, j + 1);
            aVerts[aCount++][2] = aCorner(i + 1, j);
        }
    }
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    aG.SetDrawMode(Graphics::DRAWMODE_NORMAL);
    aG.DrawTrianglesTex(gWhite.get(), aVerts, aCount);
}
