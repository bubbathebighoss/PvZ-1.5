// PvZ 1.5 (v3.85, Bubba): the Magic Paintbrush mini-game. See Paintbrush.h.
// Bubba: "you must draw ur plants, painting costs 25 sun and painting with a color wheel costs 100", "the 25 one you get
// main colors", "if you drew a peashooter it will spawn one". The guess compares the painting with each plant's own
// picture (the one the seed packets use): its colors (how much red, green, yellow...) count the most, then its shape on
// a 10x10 grid, then how tall / wide it is.
#include "Paintbrush.h"
#include "Board.h"
#include "Plant.h"
#include "Cheats.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "System/ReanimationLawn.h"
#include "graphics/Graphics.h"
#include "graphics/MemoryImage.h"
#include "widget/WidgetManager.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <format>
#include <memory>
#include <vector>

using namespace Sexy;

static bool gPaintbrush = false;

void Paintbrush_Start(LawnApp* theApp)
{
    Cheats_ClearModeVariants();
    gPaintbrush = true;
    // The (hidden) Sunny Day mini-game: a day lawn with big suns, since every plant costs paint
    theApp->PreNewGame(GameMode::GAMEMODE_CHALLENGE_SUNNY_DAY, true);
}

bool Paintbrush_Active()
{
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    return gPaintbrush && aApp && aApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_SUNNY_DAY;
}

void Paintbrush_ClearFlag()
{
    gPaintbrush = false;
}

const char* Paintbrush_SaveTag()
{
    return Paintbrush_Active() ? "_paint" : "";
}

// ---------------------------------------------------------------------------------------------------------------
// the picture and the panel

static const int PIC = 80;              // the painting is 80x80
static const int ZOOM = 3;              // shown 3x on the panel
static const int MAIN_COST = 25;
static const int WHEEL_COST = 100;

static const Rect kPanel(130, 40, 540, 520);
static const Rect kCanvas(150, 100, PIC * ZOOM, PIC * ZOOM);
static Rect TabRect(int i) { return Rect(410, 100 + i * 36, 240, 30); }
static Rect SwatchRect(int i) { return Rect(415 + (i % 5) * 46, 182 + (i / 5) * 46, 38, 38); }
static const int WHEEL_R = 62;
static const int WHEEL_CX = 530, WHEEL_CY = 248;
static const Rect kBright(420, 318, 220, 16);
static Rect SizeRect(int i) { return Rect(415 + i * 58, 350, 50, 30); }
static const Rect kEraser(415, 390, 110, 30);
static const Rect kClear(535, 390, 110, 30);
static const Rect kPlant(160, 490, 220, 44);
static const Rect kCancel(420, 490, 220, 44);

static const Color kMainColors[10] = {
    Color(220, 30, 30), Color(255, 140, 0), Color(255, 225, 0), Color(40, 170, 40), Color(30, 90, 230),
    Color(140, 50, 200), Color(255, 130, 190), Color(130, 80, 35), Color(20, 20, 20), Color(255, 255, 255) };
static const char* kSizeNames[3] = { "S", "M", "L" };
static const int kSizes[3] = { 1, 3, 6 };

struct PaintState
{
    bool mOpen = false;
    int mCol = 0, mRow = 0;
    bool mWheel = false;        // the color wheel tab
    bool mUsedWheel = false;    // painted with a wheel color (costs 100)
    Color mColor = kMainColors[3];
    bool mColorFromWheel = false;
    float mHue = 120.0f, mSat = 1.0f, mVal = 1.0f;
    int mSize = 1;
    bool mEraser = false;
    bool mDrawing = false;
    bool mDraggingBright = false;
    bool mDraggingWheel = false;
    int mLastX = 0, mLastY = 0;
    int mInk = 0;
    SeedType mGuess = SeedType::SEED_NONE;
    std::string mMessage;
    int mMessageTime = 0;
    std::unique_ptr<MemoryImage> mPicture;
};
static PaintState gPaint;
static std::unique_ptr<MemoryImage> gWheelImage;

bool Paintbrush_IsOpen()
{
    return gPaint.mOpen && Paintbrush_Active();
}

static std::unique_ptr<MemoryImage> BlankImage(int theW, int theH)
{
    auto aImage = std::make_unique<MemoryImage>();
    aImage->mBits = std::make_unique<uint32_t[]>(theW * theH + 1);
    aImage->mWidth = theW;
    aImage->mHeight = theH;
    aImage->mHasTrans = true;
    aImage->mHasAlpha = true;
    memset(aImage->mBits.get(), 0, theW * theH * 4);
    aImage->mBits[theW * theH] = MEMORYCHECK_ID;
    return aImage;
}

static Color HsvColor(float theHue, float theSat, float theVal)
{
    float c = theVal * theSat;
    float h = std::fmod(theHue, 360.0f) / 60.0f;
    float x = c * (1.0f - std::fabs(std::fmod(h, 2.0f) - 1.0f));
    float r = 0, g = 0, b = 0;
    if (h < 1) { r = c; g = x; }
    else if (h < 2) { r = x; g = c; }
    else if (h < 3) { g = c; b = x; }
    else if (h < 4) { g = x; b = c; }
    else if (h < 5) { r = x; b = c; }
    else { r = c; b = x; }
    float m = theVal - c;
    return Color(static_cast<int>((r + m) * 255), static_cast<int>((g + m) * 255), static_cast<int>((b + m) * 255));
}

static MemoryImage* WheelImage()
{
    if (gWheelImage)
        return gWheelImage.get();
    int aSize = WHEEL_R * 2;
    gWheelImage = BlankImage(aSize, aSize);
    uint32_t* aBits = gWheelImage->mBits.get();
    for (int y = 0; y < aSize; y++)
        for (int x = 0; x < aSize; x++)
        {
            float dx = x + 0.5f - WHEEL_R, dy = y + 0.5f - WHEEL_R;
            float d = std::sqrt(dx * dx + dy * dy);
            if (d > WHEEL_R)
                continue;
            float aHue = std::atan2(dy, dx) * 180.0f / 3.14159265f;
            if (aHue < 0)
                aHue += 360.0f;
            Color c = HsvColor(aHue, std::min(1.0f, d / WHEEL_R), 1.0f);
            aBits[y * aSize + x] = 0xFF000000u | (c.mRed << 16) | (c.mGreen << 8) | c.mBlue;
        }
    gWheelImage->BitsChanged();
    return gWheelImage.get();
}

// ---------------------------------------------------------------------------------------------------------------
// the guess

static const int GRID = 10;
static const int NUM_BUCKETS = 10;   // red, orange, yellow, green, cyan, blue, purple, pink, brown, white, (black/gray)

struct Print
{
    float mHist[NUM_BUCKETS + 1] = {};
    float mCover[GRID * GRID] = {};
    float mR[GRID * GRID] = {}, mG[GRID * GRID] = {}, mB[GRID * GRID] = {};
    float mAspect = 1.0f;
    bool mEmpty = true;
};

static int Bucket(int r, int g, int b)
{
    int aMax = std::max({ r, g, b }), aMin = std::min({ r, g, b });
    float v = aMax / 255.0f;
    float s = aMax == 0 ? 0.0f : (aMax - aMin) / static_cast<float>(aMax);
    if (v < 0.22f)
        return NUM_BUCKETS;   // black
    if (s < 0.2f)
        return v > 0.78f ? 9 : NUM_BUCKETS;   // white, or gray (with black)
    float h;
    if (aMax == r) h = 60.0f * std::fmod((g - b) / static_cast<float>(aMax - aMin), 6.0f);
    else if (aMax == g) h = 60.0f * ((b - r) / static_cast<float>(aMax - aMin) + 2.0f);
    else h = 60.0f * ((r - g) / static_cast<float>(aMax - aMin) + 4.0f);
    if (h < 0) h += 360.0f;
    if ((h < 45.0f || h >= 340.0f) && (v < 0.6f || s < 0.45f) && h >= 10.0f && h < 45.0f)
        return 8;   // brown
    if (h < 12.0f || h >= 340.0f) return 0;   // red
    if (h < 42.0f) return v < 0.62f ? 8 : 1;  // orange (dark orange is brown)
    if (h < 70.0f) return v < 0.5f ? 8 : 2;   // yellow (dark yellow is brown too)
    if (h < 165.0f) return 3;                 // green
    if (h < 200.0f) return 4;                 // cyan
    if (h < 255.0f) return 5;                 // blue
    if (h < 295.0f) return 6;                 // purple
    return 7;                                 // pink
}

static Print MakePrint(const uint32_t* theBits, int theW, int theH)
{
    Print aPrint;
    int aLeft = theW, aTop = theH, aRight = -1, aBottom = -1, aCount = 0;
    for (int y = 0; y < theH; y++)
        for (int x = 0; x < theW; x++)
        {
            uint32_t p = theBits[y * theW + x];
            if ((p >> 24) < 128)
                continue;
            aLeft = std::min(aLeft, x); aRight = std::max(aRight, x);
            aTop = std::min(aTop, y); aBottom = std::max(aBottom, y);
            aPrint.mHist[Bucket((p >> 16) & 255, (p >> 8) & 255, p & 255)] += 1.0f;
            aCount++;
        }
    if (aCount == 0)
        return aPrint;
    aPrint.mEmpty = false;
    for (float& h : aPrint.mHist)
        h /= aCount;
    int aW = aRight - aLeft + 1, aH = aBottom - aTop + 1;
    aPrint.mAspect = aH / static_cast<float>(aW);
    // fit the box into a square (keeping its shape, centered) and cut it into GRID x GRID cells
    int aSide = std::max(aW, aH);
    float aOffX = aLeft - (aSide - aW) / 2.0f, aOffY = aTop - (aSide - aH) / 2.0f;
    float aCells[GRID * GRID] = {};
    for (int y = aTop; y <= aBottom; y++)
        for (int x = aLeft; x <= aRight; x++)
        {
            uint32_t p = theBits[y * theW + x];
            if ((p >> 24) < 128)
                continue;
            int cx = std::clamp(static_cast<int>((x - aOffX) * GRID / aSide), 0, GRID - 1);
            int cy = std::clamp(static_cast<int>((y - aOffY) * GRID / aSide), 0, GRID - 1);
            int i = cy * GRID + cx;
            aCells[i] += 1.0f;
            aPrint.mR[i] += (p >> 16) & 255;
            aPrint.mG[i] += (p >> 8) & 255;
            aPrint.mB[i] += p & 255;
        }
    float aCellArea = (aSide / static_cast<float>(GRID)) * (aSide / static_cast<float>(GRID));
    for (int i = 0; i < GRID * GRID; i++)
    {
        if (aCells[i] > 0)
        {
            aPrint.mR[i] /= aCells[i]; aPrint.mG[i] /= aCells[i]; aPrint.mB[i] /= aCells[i];
        }
        aPrint.mCover[i] = std::min(1.0f, aCells[i] / std::max(1.0f, aCellArea));
    }
    return aPrint;
}

static float Distance(const Print& a, const Print& b)
{
    float aHist = 0;
    for (int i = 0; i <= NUM_BUCKETS; i++)
        aHist += std::fabs(a.mHist[i] - b.mHist[i]);
    float aShape = 0, aColor = 0, aBoth = 0;
    for (int i = 0; i < GRID * GRID; i++)
    {
        aShape += std::fabs(a.mCover[i] - b.mCover[i]);
        float w = std::min(a.mCover[i], b.mCover[i]);
        if (w > 0.05f)
        {
            float dr = a.mR[i] - b.mR[i], dg = a.mG[i] - b.mG[i], db = a.mB[i] - b.mB[i];
            aColor += w * std::sqrt(dr * dr + dg * dg + db * db) / 441.0f;
            aBoth += w;
        }
    }
    aShape /= GRID * GRID;
    aColor = aBoth > 0 ? aColor / aBoth : 0.5f;
    float aAspect = std::fabs(std::log(std::max(0.05f, a.mAspect)) - std::log(std::max(0.05f, b.mAspect)));
    return aHist * 1.0f + aShape * 0.9f + aColor * 0.5f + aAspect * 0.3f;
}

struct Template
{
    SeedType mSeed;
    Print mPrint;
};
static std::vector<Template> gTemplates;

// the 40 normal plants (no upgrades), each from the picture the seed packets use
static void MakeTemplates(LawnApp* theApp)
{
    if (!gTemplates.empty() || theApp->mReanimatorCache == nullptr)
        return;
    for (int i = SeedType::SEED_PEASHOOTER; i <= SeedType::SEED_MELONPULT; i++)
    {
        SeedType aSeed = static_cast<SeedType>(i);
        if (Plant::IsUpgrade(aSeed))
            continue;
        std::unique_ptr<MemoryImage> aImage = theApp->mReanimatorCache->MakeCachedPlantFrame(aSeed, DrawVariation::VARIATION_NORMAL);
        if (!aImage || !aImage->mBits)
            continue;
        Print aPrint = MakePrint(aImage->mBits.get(), aImage->mWidth, aImage->mHeight);
        if (!aPrint.mEmpty)
            gTemplates.push_back({ aSeed, aPrint });
    }
}

// best first; only plants the player has, and (with theBoard) that can go on the tile
static std::vector<SeedType> Ranked(Board* theBoard, bool theCheckTile)
{
    std::vector<std::pair<float, SeedType>> aScores;
    if (!gPaint.mPicture)
        return {};
    Print aPrint = MakePrint(gPaint.mPicture->mBits.get(), PIC, PIC);
    if (aPrint.mEmpty)
        return {};
    for (const Template& t : gTemplates)
    {
        if (!theBoard->mApp->HasSeedType(t.mSeed))
            continue;
        if (theCheckTile && theBoard->CanPlantAt(gPaint.mCol, gPaint.mRow, t.mSeed) != PlantingReason::PLANTING_OK)
            continue;
        aScores.push_back({ Distance(aPrint, t.mPrint), t.mSeed });
    }
    std::sort(aScores.begin(), aScores.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    std::vector<SeedType> aOut;
    for (const auto& s : aScores)
        aOut.push_back(s.second);
    return aOut;
}

static void UpdateGuess(Board* theBoard)
{
    std::vector<SeedType> aRanked = Ranked(theBoard, true);
    gPaint.mGuess = aRanked.empty() ? SeedType::SEED_NONE : aRanked[0];
}

// ---------------------------------------------------------------------------------------------------------------

void Paintbrush_OnInitLevel(Board* theBoard)
{
    (void)theBoard;
    gPaint.mOpen = false;
    gPaint.mDrawing = false;
}

static void Say(const std::string& theText)
{
    gPaint.mMessage = theText;
    gPaint.mMessageTime = 200;
}

static void ClearPicture()
{
    if (!gPaint.mPicture)
        gPaint.mPicture = BlankImage(PIC, PIC);
    memset(gPaint.mPicture->mBits.get(), 0, PIC * PIC * 4);
    gPaint.mPicture->BitsChanged();
    gPaint.mInk = 0;
    gPaint.mUsedWheel = false;
    gPaint.mGuess = SeedType::SEED_NONE;
}

bool Paintbrush_TileClick(Board* theBoard, int x, int y, int theClickCount)
{
    if (!Paintbrush_Active() || gPaint.mOpen || theClickCount <= 0 || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return false;
    int aCol = theBoard->PixelToGridX(x, y), aRow = theBoard->PixelToGridY(x, y);
    if (aCol < 0 || aRow < 0 || aCol >= MAX_GRID_SIZE_X || aRow >= MAX_GRID_SIZE_Y)
        return false;
    MakeTemplates(theBoard->mApp);
    bool aAny = false;
    for (const Template& t : gTemplates)
        if (theBoard->mApp->HasSeedType(t.mSeed) && theBoard->CanPlantAt(aCol, aRow, t.mSeed) == PlantingReason::PLANTING_OK)
        {
            aAny = true;
            break;
        }
    if (!aAny)
    {
        theBoard->mApp->PlaySample(SOUND_BUZZER);
        return true;   // nothing can be painted there (a plant is already on it)
    }
    gPaint.mOpen = true;
    gPaint.mCol = aCol;
    gPaint.mRow = aRow;
    gPaint.mDrawing = false;
    gPaint.mEraser = false;
    gPaint.mMessage.clear();
    ClearPicture();
    theBoard->mApp->PlaySample(SOUND_PAPER);
    return true;
}

static void Dab(int theX, int theY)
{
    uint32_t* aBits = gPaint.mPicture->mBits.get();
    int r = kSizes[gPaint.mSize];
    uint32_t aPixel = gPaint.mEraser ? 0u :
        0xFF000000u | (static_cast<uint32_t>(gPaint.mColor.mRed) << 16) | (static_cast<uint32_t>(gPaint.mColor.mGreen) << 8) | gPaint.mColor.mBlue;
    for (int y = theY - r; y <= theY + r; y++)
        for (int x = theX - r; x <= theX + r; x++)
        {
            if (x < 0 || y < 0 || x >= PIC || y >= PIC || (x - theX) * (x - theX) + (y - theY) * (y - theY) > r * r + r)
                continue;
            uint32_t& p = aBits[y * PIC + x];
            if (p == 0 && aPixel != 0)
                gPaint.mInk++;
            else if (p != 0 && aPixel == 0)
                gPaint.mInk--;
            p = aPixel;
        }
}

static void Stroke(int theFromX, int theFromY, int theToX, int theToY)
{
    int aSteps = std::max({ std::abs(theToX - theFromX), std::abs(theToY - theFromY), 1 });
    for (int i = 0; i <= aSteps; i++)
        Dab(theFromX + (theToX - theFromX) * i / aSteps, theFromY + (theToY - theFromY) * i / aSteps);
    if (!gPaint.mEraser && gPaint.mColorFromWheel)
        gPaint.mUsedWheel = true;
    gPaint.mPicture->BitsChanged();
}

static int Cost()
{
    return gPaint.mUsedWheel ? WHEEL_COST : MAIN_COST;
}

static void PickWheel(int x, int y)
{
    float dx = static_cast<float>(x - WHEEL_CX), dy = static_cast<float>(y - WHEEL_CY);
    float d = std::sqrt(dx * dx + dy * dy);
    float aHue = std::atan2(dy, dx) * 180.0f / 3.14159265f;
    if (aHue < 0)
        aHue += 360.0f;
    gPaint.mHue = aHue;
    gPaint.mSat = std::min(1.0f, d / WHEEL_R);
    gPaint.mColor = HsvColor(gPaint.mHue, gPaint.mSat, gPaint.mVal);
    gPaint.mColorFromWheel = true;
    gPaint.mEraser = false;
}

static void PickBright(int x)
{
    gPaint.mVal = std::clamp((x - kBright.mX) / static_cast<float>(kBright.mWidth), 0.0f, 1.0f);
    gPaint.mColor = HsvColor(gPaint.mHue, gPaint.mSat, gPaint.mVal);
    gPaint.mColorFromWheel = true;
    gPaint.mEraser = false;
}

static void Close()
{
    gPaint.mOpen = false;
    gPaint.mDrawing = false;
    gPaint.mDraggingBright = false;
    gPaint.mDraggingWheel = false;
}

static void PlantIt(Board* theBoard)
{
    LawnApp* aApp = theBoard->mApp;
    if (gPaint.mInk < 12)
    {
        aApp->PlaySample(SOUND_BUZZER);
        Say("Paint your plant first!");
        return;
    }
    std::vector<SeedType> aRanked = Ranked(theBoard, true);
    if (aRanked.empty())
    {
        aApp->PlaySample(SOUND_BUZZER);
        Say("Nothing can grow there.");
        return;
    }
    int aCost = Cost();
    if (theBoard->mSunMoney < aCost)
    {
        aApp->PlaySample(SOUND_BUZZER);
        Say(std::format("You need {} sun for this painting.", aCost));
        return;
    }
    theBoard->TakeSunMoney(aCost);
    Plant* aPlant = theBoard->AddPlant(gPaint.mCol, gPaint.mRow, aRanked[0]);
    if (aPlant)
    {
        if (aPlant->mIsAsleep)
            aPlant->SetSleeping(false);   // a painted mushroom is awake (it's magic paint)
        theBoard->DoPlantingEffects(gPaint.mCol, gPaint.mRow, aPlant);
    }
    Close();
}

bool Paintbrush_MouseDown(Board* theBoard, int x, int y, int theClickCount)
{
    if (!Paintbrush_IsOpen())
        return false;
    LawnApp* aApp = theBoard->mApp;
    if (theClickCount < 0)
    {
        Close();   // right click: put the brush away
        return true;
    }
    if (kCanvas.Contains(x, y))
    {
        gPaint.mDrawing = true;
        gPaint.mLastX = (x - kCanvas.mX) / ZOOM;
        gPaint.mLastY = (y - kCanvas.mY) / ZOOM;
        Stroke(gPaint.mLastX, gPaint.mLastY, gPaint.mLastX, gPaint.mLastY);
        return true;
    }
    for (int i = 0; i < 2; i++)
        if (TabRect(i).Contains(x, y))
        {
            gPaint.mWheel = i == 1;
            aApp->PlaySample(SOUND_BUTTONCLICK);
            return true;
        }
    if (!gPaint.mWheel)
    {
        for (int i = 0; i < 10; i++)
            if (SwatchRect(i).Contains(x, y))
            {
                gPaint.mColor = kMainColors[i];
                gPaint.mColorFromWheel = false;
                gPaint.mEraser = false;
                aApp->PlaySample(SOUND_BUTTONCLICK);
                return true;
            }
    }
    else
    {
        int dx = x - WHEEL_CX, dy = y - WHEEL_CY;
        if (dx * dx + dy * dy <= WHEEL_R * WHEEL_R)
        {
            gPaint.mDraggingWheel = true;
            PickWheel(x, y);
            return true;
        }
        if (Rect(kBright.mX - 4, kBright.mY - 6, kBright.mWidth + 8, kBright.mHeight + 12).Contains(x, y))
        {
            gPaint.mDraggingBright = true;
            PickBright(x);
            return true;
        }
    }
    for (int i = 0; i < 3; i++)
        if (SizeRect(i).Contains(x, y))
        {
            gPaint.mSize = i;
            aApp->PlaySample(SOUND_BUTTONCLICK);
            return true;
        }
    if (kEraser.Contains(x, y))
    {
        gPaint.mEraser = !gPaint.mEraser;
        aApp->PlaySample(SOUND_BUTTONCLICK);
        return true;
    }
    if (kClear.Contains(x, y))
    {
        ClearPicture();
        aApp->PlaySample(SOUND_PAPER);
        return true;
    }
    if (kPlant.Contains(x, y))
    {
        PlantIt(theBoard);
        return true;
    }
    if (kCancel.Contains(x, y))
    {
        aApp->PlaySample(SOUND_BUTTONCLICK);
        Close();
        return true;
    }
    return true;   // the panel takes every click while it's up
}

bool Paintbrush_MouseDrag(Board* theBoard, int x, int y)
{
    (void)theBoard;
    if (!Paintbrush_IsOpen())
        return false;
    if (gPaint.mDrawing)
    {
        int aX = std::clamp((x - kCanvas.mX) / ZOOM, -8, PIC + 8), aY = std::clamp((y - kCanvas.mY) / ZOOM, -8, PIC + 8);
        Stroke(gPaint.mLastX, gPaint.mLastY, aX, aY);
        gPaint.mLastX = aX;
        gPaint.mLastY = aY;
    }
    else if (gPaint.mDraggingWheel)
    {
        int dx = x - WHEEL_CX, dy = y - WHEEL_CY;
        float d = std::sqrt(static_cast<float>(dx * dx + dy * dy));
        if (d > WHEEL_R)
        {
            x = WHEEL_CX + static_cast<int>(dx * WHEEL_R / d);
            y = WHEEL_CY + static_cast<int>(dy * WHEEL_R / d);
        }
        PickWheel(x, y);
    }
    else if (gPaint.mDraggingBright)
        PickBright(x);
    return true;
}

bool Paintbrush_MouseUp(Board* theBoard, int x, int y)
{
    (void)x; (void)y;
    if (!Paintbrush_IsOpen())
        return false;
    if (gPaint.mDrawing)
        UpdateGuess(theBoard);
    gPaint.mDrawing = false;
    gPaint.mDraggingWheel = false;
    gPaint.mDraggingBright = false;
    return true;
}

// ---------------------------------------------------------------------------------------------------------------

static void Button(Graphics* g, const Rect& theRect, const std::string& theText, bool theOn, bool theOver, Color theFill = Color(70, 50, 110))
{
    g->SetColor(theOn ? Color(150, 110, 230) : theOver ? Color(theFill.mRed + 30, theFill.mGreen + 30, theFill.mBlue + 30) : theFill);
    g->FillRect(theRect);
    g->SetColor(Color(255, 230, 120));
    g->DrawRect(theRect);
    PvzpDrawString(g, theText, theRect.mX + theRect.mWidth / 2, theRect.mY + theRect.mHeight / 2 + 6, FONT_BRIANNETOD12,
        theOn ? Color(255, 255, 255) : Color(255, 240, 0), DS_ALIGN_CENTER);
}

void Paintbrush_Draw(Board* theBoard, Graphics* g)
{
    if (!Paintbrush_Active())
        return;
    LawnApp* aApp = theBoard->mApp;
    if (!gPaint.mOpen)
    {
        if (aApp->mGameScene == GameScenes::SCENE_PLAYING)
            PvzpDrawString(g, "MAGIC PAINTBRUSH: click an empty tile to paint a plant", 400, 594, FONT_BRIANNETOD12, Color(255, 240, 120), DS_ALIGN_CENTER);
        return;
    }
    int mx = aApp->mWidgetManager->mLastMouseX - theBoard->mX, my = aApp->mWidgetManager->mLastMouseY - theBoard->mY;

    g->SetColor(Color(0, 0, 0, 120));
    g->FillRect(0, 0, BOARD_WIDTH, BOARD_HEIGHT);
    g->SetColor(Color(40, 25, 60, 240));
    g->FillRect(kPanel);
    g->SetColor(Color(255, 230, 120));
    g->DrawRect(kPanel);
    PvzpDrawString(g, "MAGIC PAINTBRUSH", kPanel.mX + kPanel.mWidth / 2, kPanel.mY + 32, FONT_HOUSEOFTERROR16, Color(255, 230, 120), DS_ALIGN_CENTER);
    PvzpDrawString(g, "Paint a plant! The paint guesses which plant it is.", kPanel.mX + kPanel.mWidth / 2, kPanel.mY + 52,
        FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);

    // the canvas, with the tile it will grow on drawn faintly behind (a light grass color)
    g->SetColor(Color(245, 245, 235));
    g->FillRect(kCanvas);
    g->SetColor(Color(200, 230, 190));
    g->FillRect(kCanvas.mX, kCanvas.mY + kCanvas.mHeight - 30, kCanvas.mWidth, 30);
    if (gPaint.mPicture)
        g->DrawImage(gPaint.mPicture.get(), kCanvas.mX, kCanvas.mY, kCanvas.mWidth, kCanvas.mHeight);
    g->SetColor(Color(255, 230, 120));
    g->DrawRect(kCanvas);
    if (kCanvas.Contains(mx, my))
    {
        int r = (kSizes[gPaint.mSize] * 2 + 1) * ZOOM;
        g->SetColor(Color(0, 0, 0, 150));
        g->DrawRect(mx - r / 2, my - r / 2, r, r);
    }

    // the guess
    std::string aGuess = gPaint.mInk < 12 ? "Looks like: ...paint something!" :
        gPaint.mGuess == SeedType::SEED_NONE ? "Looks like: nothing that grows here" :
        "Looks like: " + Plant::GetNameString(gPaint.mGuess);
    PvzpDrawString(g, aGuess, kCanvas.mX + kCanvas.mWidth / 2, kCanvas.mY + kCanvas.mHeight + 26, FONT_BRIANNETOD16, Color(255, 255, 255), DS_ALIGN_CENTER);
    if (gPaint.mInk >= 12 && gPaint.mGuess != SeedType::SEED_NONE)
    {
        Graphics aG(*g);
        aG.mScaleX = aG.mScaleY = 0.6f;
        Plant::DrawSeedType(&aG, gPaint.mGuess, SeedType::SEED_NONE, DrawVariation::VARIATION_NORMAL,
            (kCanvas.mX + kCanvas.mWidth / 2 - 24) / 0.6f, (kCanvas.mY + kCanvas.mHeight + 34) / 0.6f);
    }

    // palette
    Button(g, TabRect(0), std::format("MAIN COLORS - {} SUN", MAIN_COST), !gPaint.mWheel, TabRect(0).Contains(mx, my));
    Button(g, TabRect(1), std::format("COLOR WHEEL - {} SUN", WHEEL_COST), gPaint.mWheel, TabRect(1).Contains(mx, my));
    if (!gPaint.mWheel)
    {
        for (int i = 0; i < 10; i++)
        {
            Rect r = SwatchRect(i);
            g->SetColor(kMainColors[i]);
            g->FillRect(r);
            bool aPicked = !gPaint.mEraser && !gPaint.mColorFromWheel && gPaint.mColor.mRed == kMainColors[i].mRed &&
                gPaint.mColor.mGreen == kMainColors[i].mGreen && gPaint.mColor.mBlue == kMainColors[i].mBlue;
            g->SetColor(aPicked ? Color(255, 255, 255) : Color(90, 90, 90));
            g->DrawRect(r);
            if (aPicked)
                g->DrawRect(r.mX - 2, r.mY - 2, r.mWidth + 4, r.mHeight + 4);
        }
        PvzpDrawString(g, "Painting with these costs 25 sun.", 530, 296, FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
    }
    else
    {
        g->DrawImage(WheelImage(), WHEEL_CX - WHEEL_R, WHEEL_CY - WHEEL_R);
        for (int i = 0; i < kBright.mWidth; i += 4)
        {
            g->SetColor(HsvColor(gPaint.mHue, gPaint.mSat, i / static_cast<float>(kBright.mWidth)));
            g->FillRect(kBright.mX + i, kBright.mY, 4, kBright.mHeight);
        }
        g->SetColor(Color(255, 255, 255));
        g->DrawRect(kBright);
        int aKnob = kBright.mX + static_cast<int>(gPaint.mVal * kBright.mWidth);
        g->FillRect(aKnob - 2, kBright.mY - 4, 4, kBright.mHeight + 8);
        if (gPaint.mColorFromWheel)
        {
            float rad = gPaint.mHue * 3.14159265f / 180.0f;
            int px = WHEEL_CX + static_cast<int>(std::cos(rad) * gPaint.mSat * WHEEL_R);
            int py = WHEEL_CY + static_cast<int>(std::sin(rad) * gPaint.mSat * WHEEL_R);
            g->SetColor(Color(0, 0, 0));
            g->DrawRect(px - 3, py - 3, 6, 6);
        }
    }
    // the color now
    Rect aNow(608, 350, 40, 30);
    g->SetColor(gPaint.mEraser ? Color(245, 245, 235) : gPaint.mColor);
    g->FillRect(aNow);
    g->SetColor(Color(255, 230, 120));
    g->DrawRect(aNow);
    for (int i = 0; i < 3; i++)
        Button(g, SizeRect(i), kSizeNames[i], gPaint.mSize == i, SizeRect(i).Contains(mx, my));
    Button(g, kEraser, "ERASER", gPaint.mEraser, kEraser.Contains(mx, my));
    Button(g, kClear, "CLEAR", false, kClear.Contains(mx, my));

    // cost and buttons
    int aCost = Cost();
    PvzpDrawString(g, std::format("This painting costs {} sun{}", aCost, gPaint.mUsedWheel ? " (color wheel)" : ""),
        kPanel.mX + kPanel.mWidth / 2, 472, FONT_BRIANNETOD12, theBoard->mSunMoney >= aCost ? Color(255, 240, 0) : Color(255, 90, 90), DS_ALIGN_CENTER);
    Button(g, kPlant, "PLANT IT!", false, kPlant.Contains(mx, my), Color(40, 110, 40));
    Button(g, kCancel, "CANCEL", false, kCancel.Contains(mx, my), Color(110, 40, 40));
    if (!gPaint.mMessage.empty() && gPaint.mMessageTime > 0)
    {
        gPaint.mMessageTime--;
        PvzpDrawString(g, gPaint.mMessage, kPanel.mX + kPanel.mWidth / 2, 452, FONT_BRIANNETOD16, Color(255, 120, 120), DS_ALIGN_CENTER);
    }
}
