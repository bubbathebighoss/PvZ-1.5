// PvZ 1.5 (v4.69, Bubba): the 19 Columns mini-game, and 19 Rows and 19 19 19! (v4.73). See LongLawn.h.
#include "LongLawn.h"
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "Coin.h"
#include "Projectile.h"
#include "Cheats.h"
#include "Challenge.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include "widget/WidgetManager.h"
#include <algorithm>
#include <cmath>
#include <format>
#include <string>
#include <vector>

using namespace Sexy;

namespace
{
    // The zombies that come. Only ones that walk in from the right on land: the lawn is longer than the game was made for,
    // so Bungees, Zombonis, Catapults, Dancers and Diggers stay home. Weights are guesses.
    // mWeight counts up to wave 10 and turns into mLateWeight by wave 25 (v4.71, Bubba: the start is fine, the later game
    // was won with one Bowling Bulb in each lane).
    struct Pick { ZombieType mType; int mWeight; int mLateWeight; int mFromWave; };
    const Pick kPicks[] = {
        { ZombieType::ZOMBIE_NORMAL,          30,  6, 0 },
        { ZombieType::ZOMBIE_TRAFFIC_CONE,    16, 12, 2 },
        { ZombieType::ZOMBIE_POLEVAULTER,      8,  8, 4 },
        { ZombieType::ZOMBIE_NEWSPAPER,        7,  6, 5 },
        { ZombieType::ZOMBIE_PAIL,            10, 22, 6 },
        { ZombieType::ZOMBIE_DOOR,             7, 10, 8 },
        { ZombieType::ZOMBIE_FOOTBALL,         6, 20, 10 },
        { ZombieType::ZOMBIE_JACK_IN_THE_BOX,  4,  5, 11 },
        { ZombieType::ZOMBIE_GARGANTUAR,       2, 10, 13 },
        { ZombieType::ZOMBIE_REDEYE_GARGANTUAR, 0, 8, 19 },
    };

    // What the long lawn does to the plants (Bubba asked for buffs and debuffs; which ones are Claude's picks)
    constexpr int TILE = 80;
    constexpr int PEA_FRESH = 9 * TILE;       // peas are as strong as ever this far...
    constexpr int PEA_TIRED = 14 * TILE;      // ...and down to half from here on
    constexpr int CACTUS_PER_TILE = 10;       // % more damage for every tile a spike flies
    constexpr int CACTUS_MAX = 200;
    constexpr int LOB_REACH = 8 * TILE;
    constexpr int SCAREDY_CLOSE = 3 * TILE;   // v4.71 (Bubba): a Scaredy-shroom shoots like always at a zombie this close...
    constexpr int SCAREDY_FAR = 15 * TILE;    // ...and SCAREDY_FASTEST times as fast from here on
    constexpr int SCAREDY_FASTEST = 4;

    constexpr int ROW = 100;
    constexpr int KEY_SPEED = 9, EDGE_SPEED = 7, WHEEL_STEP = 120, GLIDE = 14;
    constexpr int EDGE = 16;                  // pixels at the screen's sides that scroll
    constexpr int EDGE_Y = 5;                 // ...and at its top and bottom
    constexpr int OFF_SCREEN_SUN_AGE = 300;   // ticks before sun you can't see picks itself up

    constexpr int SANDBOX_BAR = 520;          // v4.80: the Sandbox's zombie bar and its tabs start here

    // The little map. The spots are guesses.
    constexpr int MAP_X = 262, MAP_BOTTOM = 594;
    const Rect kButton(190, 569, 64, 25);
    const Rect kPanel(80, 80, 640, 420);

    float gCam = 0.0f, gCamY = 0.0f;          // where the screen is
    float gGoal = -1.0f, gGoalY = -1.0f;      // where it glides to (the wheel, the map), -1 = nowhere
    bool  gShowPanel = false;
    bool  gToldThem = false;

    // v4.80: the size picker (Sandbox's SIZE button and the Map Editor's SETTINGS)
    bool gSizePanel = false;
    int  gPickCols = 9, gPickRows = 5;
    const Rect kSizePanel(190, 130, 420, 290);
    const Rect kSizeOK(300, 376, 95, 30), kSizeCancel(405, 376, 95, 30);
    Rect SizeButton(int theRow, bool thePlus) { return Rect(thePlus ? 500 : 380, 182 + theRow * 46, 44, 34); }
    struct SizePreset { const char* mName; int mCols, mRows; };   // rows 0 = the lawn's own 5 or 6
    const SizePreset kSizePresets[] = { { "NORMAL", 9, 0 }, { "16 COLUMNS", 16, 0 }, { "16 ROWS", 9, 16 }, { "16 x 16", 16, 16 }, { "25 x 25", 25, 25 } };
    Rect PresetRect(int i) { return Rect(204 + i * 79, 300, 76, 26); }

    // Claude's picks, all but the Scaredy-shroom's. v4.75 (Bubba): 19 Rows has none of them, every plant is normal there.
    // mOnlyBoth: 19 19 19! only, the others are in 19 Columns too.
    struct Change { const char* mName; const char* mText; bool mBetter; bool mOnlyBoth; };
    const Change kChanges[] = {
        { "Bowling Bulbs",     "Balls do 1.5x damage, and grow the whole way. Free to use here!", true, false },
        { "Threepeater",       "Shoots twice as fast", true, true },
        { "Starfruit",         "Shoots twice as fast", true, true },
        { "Seed packets",      "Ready 3 times as fast", true, true },
        { "The sky",           "Drops 3 times as much sun", true, true },
        { "Cactus",            "Spikes get stronger every tile they fly, up to double", true, false },
        { "Fume-shroom",       "Fumes reach twice as far", true, false },
        { "Scaredy-shroom",    "The farther the zombie, the faster he shoots, up to 4x", true, false },
        { "Spikeweed, Spikerock", "Double damage", true, false },
        { "Potato Mine",       "Ready 3 times as fast", true, false },
        { "Pea plants",        "Peas get tired after 9 tiles, down to half damage", false, false },
        { "Pults",             "They can only throw 8 tiles", false, false },
        { "Cattails",          "Half damage", false, false },
        { "Cob Cannon",        "Takes twice as long to reload", false, false },
    };

    bool HasLongCols() { return LongLawn_Active() && Cheats_LongLawnHasCols(); }
    bool HasLongRows() { return LongLawn_Active() && Cheats_LongLawnHasRows(); }
    bool HasChanges() { return HasLongCols(); }   // v4.75 (Bubba): no buffs or nerfs in 19 Rows, so no BUFFS button either

    // How far below the lawn it scrolls, so the last lane isn't behind the little map (v4.80: or the Sandbox's zombie bar)
    int UnderLawn() { return Cheats_IsSandbox() ? 100 : 40; }

    float MaxCam() { return gLawnCols > MAX_GRID_SIZE_X ? static_cast<float>(LawnExtra() + 80) : 0.0f; }   // a bit of the street too, to see them coming
    float MaxCamY() { return LawnTall() ? static_cast<float>(LawnExtraY() + UnderLawn()) : 0.0f; }

    // v4.80: the map's tiles get smaller the more there are, and in Sandbox it sits above the zombie bar on the right
    int MapTileWidth() { return Cheats_IsSandbox() ? std::min(8, 160 / LawnCols()) : std::min(12, 228 / LawnCols()); }
    int MapTileHeight(Board* theBoard)
    {
        int aLanes = LawnLanes(theBoard->StageHas6Rows());
        return Cheats_IsSandbox() ? std::min(5, 100 / aLanes) : std::min(LawnTall() ? 6 : 5, 114 / aLanes);
    }
    Rect MapRect(Board* theBoard)
    {
        int aWidth = LawnCols() * MapTileWidth(), aHeight = LawnLanes(theBoard->StageHas6Rows()) * MapTileHeight(theBoard);
        if (Cheats_IsSandbox())
            return Rect(BOARD_WIDTH - 8 - aWidth, SANDBOX_BAR - 8 - aHeight, aWidth, aHeight);
        return Rect(MAP_X, MAP_BOTTOM - aHeight, aWidth, aHeight);
    }
    int LaneHeight(Board* theBoard) { return theBoard->StageHasPool() || theBoard->StageHasRoof() ? 85 : ROW; }

    // 0 up to the first huge wave (wave 10), then up to 1 at wave 25 (waves count from 0 here)
    float LatePart(int theWave)
    {
        return std::clamp((theWave - 9) / 15.0f, 0.0f, 1.0f);
    }

    int PickWeight(const Pick& thePick, int theWave)
    {
        return thePick.mWeight + static_cast<int>((thePick.mLateWeight - thePick.mWeight) * LatePart(theWave));
    }

    bool IsGarg(ZombieType theType)
    {
        return theType == ZombieType::ZOMBIE_GARGANTUAR || theType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR;
    }

    void SetCam(float theCam, float theCamY)
    {
        gCam = std::clamp(theCam, 0.0f, MaxCam());
        gCamY = std::clamp(theCamY, 0.0f, MaxCamY());
        gLawnCam = static_cast<int>(gCam);
        gLawnCamY = static_cast<int>(gCamY);
    }

    // One step of the glide to theGoal, which turns to -1 on arriving
    float Glide(float theCam, float& theGoal)
    {
        if (theGoal < 0.0f)
            return theCam;
        float aLeft = theGoal - theCam;
        if (std::abs(aLeft) <= 1.0f)
        {
            theCam = theGoal;
            theGoal = -1.0f;
            return theCam;
        }
        return theCam + std::clamp(aLeft / 6.0f, static_cast<float>(-GLIDE * 3), static_cast<float>(GLIDE * 3));
    }
}

bool LongLawn_Active()
{
    return Cheats_IsLongLawn();
}

void LongLawn_SetSize(bool theNewBoard)
{
    int aCols = MAX_GRID_SIZE_X, aRows = 0;
    if (!theNewBoard && LongLawn_Active())
    {
        aCols = HasLongCols() ? 19 : MAX_GRID_SIZE_X;
        aRows = HasLongRows() ? 19 : 0;
    }
    else if (!theNewBoard)
        Cheats_PickedLawnSize(aCols, aRows);   // v4.80: the rows wait for LongLawn_PickRows, they depend on the world
    gLawnCols = std::clamp(aCols, MAX_GRID_SIZE_X, MAX_LAWN_COLS);
    gLawnRows = MAX_GRID_SIZE_Y;
    gLawnTall = false;
    gLawnLaneH = ROW;
    gLawnBase = 5;
    gSizePanel = false;
    gCam = gCamY = 0.0f;
    gLawnCam = gLawnCamY = 0;
    gGoal = gGoalY = -1.0f;
    gShowPanel = false;
    gToldThem = false;
}

void LongLawn_PickRows(Board* theBoard)
{
    int aCols = MAX_GRID_SIZE_X, aRows = 0;
    if (LongLawn_Active())
        aRows = HasLongRows() ? 19 : 0;
    else
        Cheats_PickedLawnSize(aCols, aRows);
    gLawnLaneH = LaneHeight(theBoard);
    gLawnBase = theBoard->StageHas6Rows() ? 6 : 5;
    gLawnTall = aRows > gLawnBase;
    gLawnRows = gLawnTall ? std::min(aRows, MAX_LAWN_ROWS) : MAX_GRID_SIZE_Y;
}

bool LongLawn_WaterLane(int theRow)
{
    // The pool lawn's lanes over and over: 2 of grass, 2 of water. Water always has grass under it, so the last 1 or 2 may stay dry.
    int aLast = gLawnRows - 1;
    return (theRow % 4 == 2 && theRow + 2 <= aLast) || (theRow % 4 == 3 && theRow + 1 <= aLast);
}

bool LongLawn_Scrolls()
{
    return LawnCols() > MAX_GRID_SIZE_X || LawnTall();
}

void LongLawn_OverrideWaves(Board* theBoard)
{
    if (!LongLawn_Active())
        return;
    std::fill(std::begin(theBoard->mZombieAllowed), std::end(theBoard->mZombieAllowed), false);
    theBoard->mZombieAllowed[ZombieType::ZOMBIE_NORMAL] = true;
    for (int w = 0; w < theBoard->mNumWaves && w < MAX_ZOMBIE_WAVES; w++)
    {
        // v4.71: the big ones have a limit, and every huge wave after the first brings some for sure
        bool aHuge = theBoard->IsFlagWave(w);
        int aGargsLeft = aHuge ? (w < 20 ? 4 : 8) : w < 20 ? 2 : 4;
        int aGargsSure = aHuge ? w / 10 * 2 : 0;   // 0, 2, 4
        if (HasLongRows())   // v4.73: nearly 4 times the lanes
            aGargsLeft *= 2;
        int aTotal = 0;
        for (const Pick& aPick : kPicks)
            if (w >= aPick.mFromWave)
                aTotal += PickWeight(aPick, w);
        for (int i = 0; i < MAX_ZOMBIES_IN_WAVE && theBoard->mZombiesInWave[w][i] != ZombieType::ZOMBIE_INVALID; i++)
        {
            ZombieType& aType = theBoard->mZombiesInWave[w][i];
            if (aType == ZombieType::ZOMBIE_FLAG)
                continue;
            int aRoll = Rand(aTotal);
            for (const Pick& aPick : kPicks)
            {
                if (w < aPick.mFromWave)
                    continue;
                if (aRoll < PickWeight(aPick, w))
                {
                    aType = aPick.mType;
                    if (IsGarg(aType) && aGargsLeft-- <= 0)
                        aType = ZombieType::ZOMBIE_PAIL;
                    break;
                }
                aRoll -= PickWeight(aPick, w);
            }
            if (aGargsSure > 0 && !IsGarg(aType))
            {
                aGargsSure--;
                aGargsLeft--;
                aType = w >= 20 ? ZombieType::ZOMBIE_REDEYE_GARGANTUAR : ZombieType::ZOMBIE_GARGANTUAR;
            }
            theBoard->mZombieAllowed[aType] = true;
        }
    }
}

void LongLawn_Update(Board* theBoard)
{
    if (!LongLawn_Scrolls())
        return;
    LawnApp* aApp = theBoard->mApp;
    if (aApp->mGameScene != GameScenes::SCENE_PLAYING)
    {
        SetCam(0.0f, 0.0f);   // the intro and the zombies eating your brains are at the house
        gGoal = gGoalY = -1.0f;
        return;
    }
    bool aCols = LawnCols() > MAX_GRID_SIZE_X, aRows = LawnTall();
    bool aSandbox = Cheats_IsSandbox();
    if (!gToldThem)
    {
        gToldThem = true;
        theBoard->DisplayAdvice(
            !LongLawn_Active() ? std::format("This lawn is {} by {}! Arrow keys, the wheel, the screen's sides or the little map scroll it.",
                LawnCols(), LawnLanes(theBoard->StageHas6Rows())) :
            aCols && aRows ? "19 columns, 19 rows, 1900 sun! Arrow keys, the screen's sides or the little map scroll it." :
            aRows ? "This lawn has 19 rows! Arrow keys, the wheel, or the top and bottom of the screen scroll it." :
            "This lawn has 19 columns! Arrow keys, the wheel or the screen's sides scroll it.",
            MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
    }

    WidgetManager* aManager = aApp->mWidgetManager.get();
    float aMove = 0.0f, aMoveY = 0.0f;
    if (!gShowPanel && !Cheats_PanelOpen() && aApp->GetDialogCount() == 0)
    {
        if (aCols && aManager->mKeyDown[KeyCode::KEYCODE_LEFT])
            aMove -= KEY_SPEED;
        if (aCols && aManager->mKeyDown[KeyCode::KEYCODE_RIGHT])
            aMove += KEY_SPEED;
        if (aRows && aManager->mKeyDown[KeyCode::KEYCODE_UP])
            aMoveY -= KEY_SPEED;
        if (aRows && aManager->mKeyDown[KeyCode::KEYCODE_DOWN])
            aMoveY += KEY_SPEED;
        int mx = aManager->mLastMouseX, my = aManager->mLastMouseY;
        if (aMove == 0.0f && aMoveY == 0.0f && aManager->mMouseIn && aApp->mActive)
        {
            if (aCols && my >= (aSandbox && mx > EDGE ? 190 : 100) && my < (aSandbox ? SANDBOX_BAR : 560))   // not up by the seeds and the Menu button
                aMove = mx < EDGE ? -EDGE_SPEED : mx >= BOARD_WIDTH - EDGE ? EDGE_SPEED : 0.0f;
            if (aRows)   // only the very edge, the seeds and the buttons are close to it
                aMoveY = my < EDGE_Y ? -EDGE_SPEED : my >= BOARD_HEIGHT - EDGE_Y ? EDGE_SPEED : 0.0f;
        }
    }
    if (aMove != 0.0f)
        gGoal = -1.0f;
    if (aMoveY != 0.0f)
        gGoalY = -1.0f;
    SetCam(Glide(gCam + aMove, gGoal), Glide(gCamY + aMoveY, gGoalY));

    if (theBoard->mPaused)
        return;
    for (Coin* aCoin : theBoard->mCoins)
    {
        if (aCoin->mDead || aCoin->mIsBeingCollected || aCoin->mFadeCount != 0 || aCoin->mCoinAge < OFF_SCREEN_SUN_AGE || !(aCoin->IsSun() || aCoin->IsMoney()))
            continue;
        float aX = aCoin->mPosX - gLawnCam, aY = aCoin->mPosY - gLawnCamY;
        if (aX < -aCoin->mWidth || aX > BOARD_WIDTH || aY < -aCoin->mHeight || aY > BOARD_HEIGHT)
        {
            aCoin->PlayCollectSound();
            aCoin->Collect();
        }
    }
}

void LongLawn_Wheel(int theDelta)
{
    if (!LongLawn_Scrolls() || gLawnApp->mGameScene != GameScenes::SCENE_PLAYING || gShowPanel || theDelta == 0 ||
        (Cheats_IsSandbox() && !LongLawn_WheelOnLawn()))
        return;
    // v4.73: up and down when there are 19 rows, sideways with Shift
    bool aSideways = !LawnTall() || (LawnCols() > MAX_GRID_SIZE_X && gLawnApp->mWidgetManager->mKeyDown[KeyCode::KEYCODE_SHIFT]);
    float& aGoal = aSideways ? gGoal : gGoalY;
    float aFrom = aGoal >= 0.0f ? aGoal : aSideways ? gCam : gCamY;
    aGoal = std::clamp(aFrom + (theDelta > 0 ? -WHEEL_STEP : WHEEL_STEP), 0.0f, aSideways ? MaxCam() : MaxCamY());
}

bool LongLawn_WheelOnLawn()
{
    // v4.80: in Sandbox the wheel scrolls the lawn when the mouse is over it, and the plants and zombies over their lists
    int my = gLawnApp->mWidgetManager->mLastMouseY;
    return LongLawn_Scrolls() && !Cheats_PanelOpen() && my >= 110 && my < SANDBOX_BAR;
}

bool LongLawn_OnMap(Board* theBoard, int x, int y)
{
    return LongLawn_Scrolls() && MapRect(theBoard).Contains(x, y);
}

bool LongLawn_MouseDown(Board* theBoard, int x, int y)
{
    if (!LongLawn_Scrolls() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING || Cheats_PanelOpen())
        return false;
    if (HasChanges() && (gShowPanel || kButton.Contains(x, y)))
    {
        gShowPanel = !gShowPanel;
        theBoard->mApp->PlaySample(Sexy::SOUND_TAP);
        return true;
    }
    Rect aMap = MapRect(theBoard);
    if (aMap.Contains(x, y))
    {
        // the middle of the screen goes to the tile you clicked (a held seed stays in your hand)
        float aLawnX = LAWN_XMIN + static_cast<float>(x - aMap.mX) / MapTileWidth() * TILE;
        float aLawnY = LAWN_YMIN + static_cast<float>(y - aMap.mY) / MapTileHeight(theBoard) * LaneHeight(theBoard);
        gGoal = std::clamp(aLawnX - BOARD_WIDTH / 2.0f, 0.0f, MaxCam());
        gGoalY = std::clamp(aLawnY - (BOARD_HEIGHT + LAWN_YMIN) / 2.0f, 0.0f, MaxCamY());
        return true;
    }
    return false;
}

namespace
{
    // One piece of the lawn along one side: theSize pixels of the normal lawn from mSrc are drawn at mDst (lawn pixels, both).
    // v4.70: where two pieces meet there was a hard line, so what comes before the piece in the picture fades in over the end of
    // the last one, mFade pixels long.
    struct Piece { int mSrc, mSize, mDst, mFade; };
    constexpr int ENOUGH = 2000;              // more than any picture has past the lawn

    void AddPieces(std::vector<Piece>& theList, int theOrigin, int theTile, int theAt, int theCount, int theFrom, int theRun, int theFade)
    {
        // tiles theAt, theAt + 1... are copies of theFrom.. (theRun of them, over and over)
        for (; theCount > 0; theCount -= theRun)
        {
            int aRun = std::min(theCount, theRun);
            theList.push_back({ theOrigin + theFrom * theTile, aRun * theTile, theOrigin + theAt * theTile, theFade });
            theAt += aRun;
        }
    }

    std::vector<Piece> ColumnPieces(Board* theBoard)
    {
        const int aCols = LawnCols();
        if (aCols == MAX_GRID_SIZE_X)
            return { { -ENOUGH, 2 * ENOUGH, -ENOUGH, 0 } };
        // the first columns with the house, then copies, then the last ones with the street. Light and dark tiles keep taking turns.
        int aFirst = 7, aFrom = 1, aRun = 6, aLast = 7;
        if (theBoard->StageHasRoof())
            aFirst = 8, aFrom = 6, aRun = 2, aLast = 8;     // only the flat part gets longer
        else if (Cheats_IsSkyMap())
            aFirst = 8, aFrom = 4, aRun = 4, aLast = 8;     // the sky, not the ship
        bool aEven = aCols % 2 == 0 && aFirst == 7;   // the last column is the other shade then: column 8, not 9
        int aEnd = aEven ? 1 : MAX_GRID_SIZE_X - aLast;
        std::vector<Piece> aList = { { -ENOUGH, ENOUGH + LAWN_XMIN + aFirst * TILE, -ENOUGH, 0 } };
        AddPieces(aList, LAWN_XMIN, TILE, aFirst, aCols - aFirst - aEnd, aFrom, aRun, 64);
        if (aEven)
        {
            AddPieces(aList, LAWN_XMIN, TILE, aCols - 1, 1, 7, 1, 64);
            aList.push_back({ LAWN_XMIN + 9 * TILE, ENOUGH, LAWN_XMIN + aCols * TILE, 16 });
        }
        else
            aList.push_back({ LAWN_XMIN + aLast * TILE, ENOUGH, LAWN_XMIN + (aCols - aEnd) * TILE, 64 });
        return aList;
    }

    std::vector<Piece> LanePieces(Board* theBoard)
    {
        if (!LawnTall())
            return { { -ENOUGH, 2 * ENOUGH, -ENOUGH, 0 } };
        const int H = gLawnLaneH, N = gLawnRows;
        std::vector<Piece> aList;
        if (theBoard->StageHasRoof())
        {
            // (not lane 5 but at the end: its far left is past the bottom of the picture)
            aList.push_back({ -ENOUGH, ENOUGH + LAWN_YMIN + 4 * H, -ENOUGH, 0 });
            AddPieces(aList, LAWN_YMIN, H, 4, N - 5, 2, 2, 0);
            aList.push_back({ LAWN_YMIN + 4 * H, ENOUGH, LAWN_YMIN + (N - 1) * H, 0 });
        }
        else if (theBoard->StageHasPool())
        {
            // each lane looks like the one of its kind in the picture: the grass over the pool has its edge, the one under it too
            int aFrom = -1;
            for (int r = 0; r < N; r++)
            {
                int aSrc = r == 0 ? 0 : LongLawn_WaterLane(r) ? r % 4 : r % 4 == 0 ? 4 : r % 4 == 1 && LongLawn_WaterLane(r + 1) ? 1 : 5;
                if (r == 0)
                    aList.push_back({ -ENOUGH, ENOUGH + LAWN_YMIN + H, -ENOUGH, 0 });
                else if (aSrc == aFrom + 1)
                    aList.back().mSize += H;
                else
                    aList.push_back({ LAWN_YMIN + aSrc * H, H, LAWN_YMIN + r * H, 48 });
                aFrom = aSrc;
            }
            aList.push_back({ LAWN_YMIN + 6 * H, ENOUGH, LAWN_YMIN + N * H, aFrom == 5 ? 0 : 8 });
        }
        else
        {
            // rows 1-5 with the top of the picture, then rows 2-5 over and over, then 4, 5 and the bottom (just 4 when that's its shade)
            bool aEven = N % 2 == 0;
            int aEnd = aEven ? 1 : 2;
            aList.push_back({ -ENOUGH, ENOUGH + LAWN_YMIN + 5 * H, -ENOUGH, 0 });
            AddPieces(aList, LAWN_YMIN, H, 5, N - 5 - aEnd, 1, 4, 48);
            if (aEven)
            {
                AddPieces(aList, LAWN_YMIN, H, N - 1, 1, 3, 1, 48);
                aList.push_back({ LAWN_YMIN + 5 * H, ENOUGH, LAWN_YMIN + N * H, 8 });
            }
            else
                aList.push_back({ LAWN_YMIN + 3 * H, ENOUGH, LAWN_YMIN + (N - 2) * H, 48 });
        }
        return aList;
    }

    struct Layer { Image* mImage; int mX, mY; };   // a picture and where the normal lawn has it

    void DrawLayers(Graphics& g, const std::vector<Layer>& theLayers, int theSrcX, int theSrcY, int theWidth, int theHeight, int theX, int theY, int theAlpha)
    {
        // cut to the screen first, then to each picture
        int aCutX = std::max(0, gLawnCam - theX), aCutY = std::max(0, gLawnCamY - theY);
        theSrcX += aCutX; theX += aCutX; theWidth = std::min(theWidth - aCutX, gLawnCam + BOARD_WIDTH - theX);
        theSrcY += aCutY; theY += aCutY; theHeight = std::min(theHeight - aCutY, gLawnCamY + BOARD_HEIGHT - theY);
        if (theWidth <= 0 || theHeight <= 0)
            return;
        g.SetColorizeImages(theAlpha < 255);
        g.SetColor(Color(255, 255, 255, theAlpha));
        for (size_t i = 0; i < theLayers.size(); i++)
        {
            const Layer& aLayer = theLayers[i];
            int aLeft = std::max(theSrcX, aLayer.mX), aRight = std::min(theSrcX + theWidth, aLayer.mX + aLayer.mImage->GetWidth());
            auto aPart = [&](int theFrom, int theTo)
            {
                int aTop = std::max({ theSrcY, aLayer.mY, theFrom }), aBottom = std::min({ theSrcY + theHeight, aLayer.mY + aLayer.mImage->GetHeight(), theTo });
                if (aRight > aLeft && aBottom > aTop)
                    g.DrawImage(aLayer.mImage, theX + aLeft - theSrcX, theY + aTop - theSrcY, Rect(aLeft - aLayer.mX, aTop - aLayer.mY, aRight - aLeft, aBottom - aTop));
            };
            if (i + 1 < theLayers.size() && theAlpha < 255 && aLeft >= theLayers[i + 1].mX && aRight <= theLayers[i + 1].mX + theLayers[i + 1].mImage->GetWidth())
            {
                // fading in: not under the water, or what's under it shines through
                aPart(-ENOUGH, theLayers[i + 1].mY);
                aPart(theLayers[i + 1].mY + theLayers[i + 1].mImage->GetHeight(), ENOUGH);
            }
            else
                aPart(-ENOUGH, ENOUGH);
        }
    }

    // A strip of the lawn over all the columns: theHeight pixels from theSrcY, at theY
    void DrawBand(Graphics& g, const std::vector<Layer>& theLayers, const std::vector<Piece>& theColumns, bool theRoof, int theSrcY, int theHeight, int theY, int theAlpha)
    {
        for (const Piece& c : theColumns)
        {
            int aSrcX = c.mSrc, aWidth = c.mSize, aX = c.mDst;
            const int aFlat = 440;   // a roof goes down to the left of here
            if (theRoof && LawnTall() && aSrcX < aFlat)
            {
                const int STRIP = 4;
                for (int x = std::max(aSrcX, gLawnCam / STRIP * STRIP); x < std::min(aFlat, gLawnCam + BOARD_WIDTH); x += STRIP)
                {
                    int aSlope = (aFlat - x) / 4;
                    // the first strip has everything over the roof, the last one everything under it
                    int aTop = theSrcY <= -ENOUGH ? theSrcY : theSrcY + aSlope;
                    DrawLayers(g, theLayers, x, aTop, STRIP, theSrcY + theHeight + aSlope - aTop, x, theY + aTop - theSrcY, theAlpha);
                }
                aWidth -= aFlat - aSrcX;
                aSrcX = aX = aFlat;
            }
            DrawLayers(g, theLayers, aSrcX, theSrcY, aWidth, theHeight, aX, theY, theAlpha);
            const int STRIP = theAlpha < 255 ? 8 : 2;
            for (int i = 0; i < c.mFade; i += STRIP)
                DrawLayers(g, theLayers, aSrcX - c.mFade + i, theSrcY, STRIP, theHeight, aX - c.mFade + i, theY, theAlpha * (i + STRIP) / (c.mFade + STRIP));
        }
    }
}

bool LongLawn_DrawPicture(Board* theBoard, Graphics* g, Image* theImage, int theX, int theY)
{
    // The intro shows the game's own picture, with the zombies on the street. Its first 7 columns are the same as the long
    // lawn's, so nothing jumps when the level starts.
    if (!LongLawn_Scrolls() || theImage == nullptr || theBoard->mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO)
        return false;
    std::vector<Layer> aLayers = { { theImage, theX, theY } };
    bool aPool = theBoard->StageHasPool();
    if (aPool)
        aLayers.push_back({ theBoard->StageIsNight() ? Sexy::IMAGE_POOL_NIGHT : Sexy::IMAGE_POOL, 34, 278 });
    const std::vector<Piece> aColumns = ColumnPieces(theBoard), aLanes = LanePieces(theBoard);
    const bool aRoof = theBoard->StageHasRoof();
    Graphics aG(*g);
    for (const Piece& r : aLanes)
    {
        const int STRIP = 4;
        DrawBand(aG, aLayers, aColumns, aRoof, r.mSrc, r.mSize, r.mDst, 255);
        for (int i = 0; i < r.mFade; i += STRIP)
            DrawBand(aG, aLayers, aColumns, aRoof, r.mSrc - r.mFade + i, STRIP, r.mDst - r.mFade + i, 255 * (i + STRIP) / (r.mFade + STRIP));
    }
    aG.SetColorizeImages(false);
    if (aPool)
    {
        // v4.80: the game's moving water only knows the normal pool, so here it's a still picture with little waves on it
        int aTime = theBoard->mMainCounter;
        for (int y = 0; y < LawnRows(); y++)
        {
            if (theBoard->mPlantRow[y] != PlantRowType::PLANTROW_POOL)
                continue;
            for (int x = std::max(0, (gLawnCam - LAWN_XMIN) / TILE); x < LawnCols() && LAWN_XMIN + x * TILE < gLawnCam + BOARD_WIDTH; x++)
            {
                int aX = LAWN_XMIN + x * TILE + 10 + (x * 37 + y * 23) % 30, aY = LAWN_YMIN + y * gLawnLaneH + 30 + (x * 29 + y * 41) % 30;
                float aWave = std::sin(aTime * 0.02f + x * 1.7f + y * 2.3f);
                aG.SetColor(Color(255, 255, 255, 30 + static_cast<int>(25 * aWave)));
                aG.FillRect(aX + static_cast<int>(6 * aWave), aY, 26, 2);
                aG.FillRect(aX + 8 + static_cast<int>(6 * aWave), aY + 4, 14, 1);
            }
        }
    }
    if (LawnTall())
    {
        // and what's under it, for the little map: the last bit of the picture again, darker
        const int SLICE = theBoard->StageHasRoof() || theBoard->StageHasPool() ? 10 : 20;   // (only what's under the last lane)
        const int aPicBottom = theY + theImage->GetHeight();
        int aFrom = std::min(LawnBottom(), LawnExtraY() + aPicBottom);
        for (int y = aFrom; y < LawnBottom() + UnderLawn(); y += SLICE)
            DrawBand(aG, aLayers, aColumns, false, std::min(aPicBottom, BOARD_HEIGHT) - SLICE, SLICE, y, 255);
        aG.SetColorizeImages(false);
        aG.SetColor(Color(0, 0, 0, 110));
        aG.FillRect(gLawnCam, LawnBottom(), BOARD_WIDTH, UnderLawn());
    }
    return true;
}

bool LongLawn_DrawBackground(Board* theBoard, Graphics* g, Image* theImage)
{
    return LongLawn_DrawPicture(theBoard, g, theImage, -BOARD_OFFSET, 0);
}

bool LongLawn_PastNormal(float theX, float theY)
{
    return theX >= LAWN_XMIN + 9 * TILE - 20 || theY >= LAWN_YMIN + gLawnBase * gLawnLaneH - 20;
}

bool LongLawn_OffScreen(float theX, float theY)
{
    if (!LongLawn_Scrolls())
        return false;
    if (gLawnApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO)
        return !LongLawn_Active() && LongLawn_PastNormal(theX, theY);   // v4.80: the intro shows the normal picture
    if (gLawnApp->mGameScene != GameScenes::SCENE_PLAYING)
        return false;
    const float FAR_AWAY = 250.0f;   // the tall ones and the ones with wide pictures still show
    return theX < gLawnCam - FAR_AWAY || theX > gLawnCam + BOARD_WIDTH + FAR_AWAY ||
        theY < gLawnCamY - FAR_AWAY || theY > gLawnCamY + BOARD_HEIGHT + FAR_AWAY;
}

int LongLawn_Change(SeedType theSeed)
{
    if (!HasChanges())
        return 0;
    switch (theSeed)   // the ones that beat the list below
    {
    case SeedType::SEED_BOWLING_BULB:
    case SeedType::SEED_MEGA_BOWLING_BULB:
        return 1;
    case SeedType::SEED_THREEPEATER:
    case SeedType::SEED_MEGA_THREEPEATER:
    case SeedType::SEED_STARFRUIT:
    case SeedType::SEED_STAR_SHROOM:   // v4.87: a Starfruit underneath
        if (HasLongRows())
            return 1;
        break;
    case SeedType::SEED_CATTAIL:
    case SeedType::SEED_ELECTRIC_CATTAIL:
    case SeedType::SEED_GIGA_CATTAIL:
    case SeedType::SEED_COBCANNON:
        return -1;
    default:
        break;
    }
    switch (theSeed)
    {
    case SeedType::SEED_CACTUS:
    case SeedType::SEED_FUMESHROOM:
    case SeedType::SEED_SCAREDYSHROOM:
    case SeedType::SEED_SPIKEWEED:
    case SeedType::SEED_SPIKEROCK:
    case SeedType::SEED_POTATOMINE:
        return 1;
    case SeedType::SEED_PEASHOOTER:
    case SeedType::SEED_SNOWPEA:
    case SeedType::SEED_BLOVEPEATER:   // v4.94
    case SeedType::SEED_REPEATER:
    case SeedType::SEED_THREEPEATER:
    case SeedType::SEED_SPLITPEA:
    case SeedType::SEED_GATLINGPEA:
    case SeedType::SEED_SKYSHOOTER:
    case SeedType::SEED_MEGA_GATLING:
    case SeedType::SEED_MEGA_THREEPEATER:
    case SeedType::SEED_PRIMAL_PEASHOOTER:
    case SeedType::SEED_APPLEJACK_SHOOTER:
    case SeedType::SEED_SEASHOOTER:
    case SeedType::SEED_GOO_PEASHOOTER:   // v5.33
    case SeedType::SEED_FIRE_PEA:
    case SeedType::SEED_CABBAGEPULT:
    case SeedType::SEED_KERNELPULT:
    case SeedType::SEED_MELONPULT:
    case SeedType::SEED_WINTERMELON:
    case SeedType::SEED_CORNUCOPIA_PULT:
    case SeedType::SEED_MORTAR_ZAPPER:   // v4.93: a Melon-pult underneath
    case SeedType::SEED_POPCORN_PULT:    // v5.35
    case SeedType::SEED_PUMPKIN_PULT:
    case SeedType::SEED_CANTALOUPE_PULT:
        return -1;
    default:
        return 0;
    }
}

static void DrawArrow(Graphics* g, int x, int y, bool theUp)
{
    // an 11 x 12 arrow with a dark edge
    auto aShape = [&](int theGrow)
    {
        for (int i = 0; i < 6; i++)
        {
            int aHalf = i + theGrow, aRow = theUp ? i : 11 - i;
            g->FillRect(x + 5 - aHalf, y + aRow - theGrow, aHalf * 2 + 1, 1 + theGrow * 2);
        }
        g->FillRect(x + 3 - theGrow, y + (theUp ? 6 : 0) - theGrow, 5 + theGrow * 2, 6 + theGrow * 2);
    };
    g->SetColor(Color(20, 20, 20));
    aShape(1);
    g->SetColor(theUp ? Color(70, 230, 70) : Color(240, 60, 50));
    aShape(0);
}

void LongLawn_DrawPacketMark(Graphics* g, float x, float y, SeedType theSeed)
{
    if (!LongLawn_Active() || g->mScaleX != 1.0f)
        return;
    if (int aChange = LongLawn_Change(theSeed))
    {
        g->SetColorizeImages(false);
        DrawArrow(g, static_cast<int>(x) + 36, static_cast<int>(y) + 3, aChange > 0);
    }
}

int LongLawn_ShotPercent(Projectile* theProjectile)
{
    if (!HasChanges())
        return 100;
    if (theProjectile->mProjectileType == ProjectileType::PROJECTILE_SPIKE && theProjectile->mMotionType == ProjectileMotion::MOTION_HOMING)
        return 50;   // Cattails
    int aFlown = static_cast<int>(std::abs(theProjectile->mPosX - theProjectile->mStartX));
    switch (theProjectile->mProjectileType)
    {
    case ProjectileType::PROJECTILE_PEA:
    case ProjectileType::PROJECTILE_SNOWPEA:
    case ProjectileType::PROJECTILE_FIREBALL:
        return aFlown <= PEA_FRESH ? 100 : std::max(50, 100 - 50 * (aFlown - PEA_FRESH) / (PEA_TIRED - PEA_FRESH));
    case ProjectileType::PROJECTILE_SPIKE:
        return std::min(CACTUS_MAX, 100 + CACTUS_PER_TILE * (aFlown / TILE));
    default:
        return 100;
    }
}

int LongLawn_BallDamage(int theDamage) { return HasChanges() ? theDamage * 3 / 2 : theDamage; }
int LongLawn_SpikeDamage(int theDamage) { return HasChanges() ? theDamage * 2 : theDamage; }
int LongLawn_FumeRange(int theRange) { return HasChanges() ? theRange * 2 : theRange; }
int LongLawn_MineTime(int theTicks) { return HasChanges() ? theTicks / 3 : theTicks; }
int LongLawn_CobTime(int theTicks) { return HasChanges() ? theTicks * 2 : theTicks; }

int LongLawn_WaveTime(int theTicks, int theWave)
{
    return LongLawn_Active() ? static_cast<int>(theTicks * (1.0f - 0.45f * LatePart(theWave))) : theTicks;
}

int LongLawn_ZombiePoints(int thePoints, int theWave)
{
    float aMore = HasLongRows() ? 3.0f : 2.0f;   // v4.73: there are more lanes to come down
    return LongLawn_Active() ? static_cast<int>(thePoints * (1.0f + aMore * LatePart(theWave))) : thePoints;
}

int LongLawn_Waves() { return HasLongCols() ? 30 : 20; }                  // v4.71: 19 Columns has 3 huge waves (2 before)
int LongLawn_StartSun() { return !HasLongRows() ? 200 : HasLongCols() ? 1900 : 500; }   // a lot to fill. 1900: the third 19
int LongLawn_FirstWave(int theTicks) { return HasLongRows() ? std::max(theTicks, 4000) : theTicks; }
int LongLawn_SunTime(int theTicks) { return HasLongRows() ? theTicks / 3 : theTicks; }
int LongLawn_RefreshSpeed() { return HasLongRows() ? 3 : 1; }
bool LongLawn_HasMowers() { return HasLongRows(); }

int LongLawn_LaunchTime(Plant* thePlant, int theTicks)
{
    if (!HasChanges())
        return theTicks;
    if (HasLongRows() && (thePlant->mSeedType == SeedType::SEED_THREEPEATER || thePlant->mSeedType == SeedType::SEED_STARFRUIT))
        return theTicks / 2;
    if (thePlant->mSeedType != SeedType::SEED_SCAREDYSHROOM)
        return theTicks;
    Zombie* aZombie = thePlant->FindTargetZombie(thePlant->mRow, PlantWeapon::WEAPON_PRIMARY);   // the closest one in his lane
    if (aZombie == nullptr)
        return theTicks;
    int aAway = std::clamp(aZombie->GetZombieRect().mX - thePlant->mX, SCAREDY_CLOSE, SCAREDY_FAR) - SCAREDY_CLOSE;
    // his speed goes up evenly with the distance, from 1x to 4x
    float aSpeed = 1.0f + static_cast<float>(SCAREDY_FASTEST - 1) * aAway / (SCAREDY_FAR - SCAREDY_CLOSE);
    return static_cast<int>(theTicks / aSpeed);
}

int LongLawn_LobRange(SeedType theSeed)
{
    if (!HasChanges())
        return 0;
    return theSeed == SeedType::SEED_CABBAGEPULT || theSeed == SeedType::SEED_KERNELPULT || theSeed == SeedType::SEED_MELONPULT ||
        theSeed == SeedType::SEED_WINTERMELON ? LOB_REACH : 0;
}

static void DrawMap(Board* theBoard, Graphics* g)
{
    const Rect aMap = MapRect(theBoard);
    const int MAP_TW = MapTileWidth(), MAP_TH = MapTileHeight(theBoard), aCols = LawnCols(), aLanes = LawnLanes(theBoard->StageHas6Rows());
    g->SetColor(Color(40, 25, 10));
    g->FillRect(aMap.mX - 3, aMap.mY - 3, aMap.mWidth + 6, aMap.mHeight + 6);
    for (int c = 0; c < aCols; c++)
        for (int r = 0; r < aLanes; r++)
        {
            int aShade = (c + r) % 2 ? 0 : 15;
            GridSquareType aSquare = theBoard->mGridSquareType[c][r];
            g->SetColor(aSquare == GridSquareType::GRIDSQUARE_POOL ? Color(40 + aShade, 120 + aShade, 200 + aShade) :
                aSquare == GridSquareType::GRIDSQUARE_DIRT ? Color(110 + aShade, 80 + aShade, 45 + aShade) :
                theBoard->StageHasRoof() ? Color(150 + aShade, 75 + aShade, 50 + aShade) : Color(60 + aShade, 140 + aShade, 40 + aShade));
            g->FillRect(aMap.mX + c * MAP_TW, aMap.mY + r * MAP_TH, MAP_TW, MAP_TH);
        }
    g->SetColor(Color(190, 255, 90));
    for (Plant* aPlant : theBoard->mPlants)
        if (!aPlant->mDead && aPlant->mPlantCol >= 0 && aPlant->mPlantCol < aCols && aPlant->mRow >= 0 && aPlant->mRow < aLanes)
            g->FillRect(aMap.mX + aPlant->mPlantCol * MAP_TW + MAP_TW / 4, aMap.mY + aPlant->mRow * MAP_TH + 1, MAP_TW - MAP_TW / 4 * 2, MAP_TH - 2);
    for (Zombie* aZombie : theBoard->mZombies)
    {
        if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mRow < 0 || aZombie->mRow >= aLanes)
            continue;
        bool aBoss = aZombie->mZombieType == ZombieType::ZOMBIE_BOSS;   // v5.49: Dr. Zomboss is 5 lanes tall, at the right end
        int aX = static_cast<int>((aZombie->mPosX + (aBoss ? 700.0f : 40.0f) - LAWN_XMIN) / TILE * MAP_TW);
        if (aX < 0 || aX > aMap.mWidth)
            continue;
        g->SetColor(aZombie->mMindControlled ? Color(200, 90, 255) : Color(255, 50, 40));
        g->FillRect(aMap.mX + std::min(aX, aMap.mWidth - 4), aMap.mY + (aBoss ? aZombie->BossTopLane() : aZombie->mRow) * MAP_TH, 4, aBoss ? 5 * MAP_TH : MAP_TH);
    }
    // what the screen shows
    int aFrom = std::max(0, (gLawnCam - LAWN_XMIN) * MAP_TW / TILE);
    int aTo = std::min(aMap.mWidth, (gLawnCam + BOARD_WIDTH - LAWN_XMIN) * MAP_TW / TILE);
    g->SetColor(Color(255, 255, 255));
    int aTop = 0, aBottom = aMap.mHeight;
    if (LawnTall())
    {
        aTop = std::max(0, gLawnCamY * MAP_TH / LaneHeight(theBoard));   // from under the seed bank down
        aBottom = std::min(aMap.mHeight, (gLawnCamY + (Cheats_IsSandbox() ? SANDBOX_BAR : BOARD_HEIGHT) - LAWN_YMIN) * MAP_TH / LaneHeight(theBoard));
    }
    g->DrawRect(Rect(aMap.mX + aFrom, aMap.mY + aTop - 2, std::max(1, aTo - aFrom - 1), aBottom - aTop + 3));
}

void LongLawn_Draw(Board* theBoard, Graphics* g)
{
    if (!LongLawn_Scrolls() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING || Cheats_PanelOpen())
        return;
    WidgetManager* aManager = theBoard->mApp->mWidgetManager.get();
    int mx = aManager->mLastMouseX - theBoard->mX, my = aManager->mLastMouseY - theBoard->mY;
    DrawMap(theBoard, g);
    if (!HasChanges())
        return;

    bool aOver = kButton.Contains(mx, my);
    g->SetColor(aOver ? Color(60, 110, 40, 235) : Color(35, 70, 25, 220));
    g->FillRect(kButton);
    g->SetColor(Color(255, 240, 120));
    g->DrawRect(kButton);
    PvzpDrawString(g, "BUFFS", kButton.mX + kButton.mWidth / 2, kButton.mY + 18, FONT_BRIANNETOD12,
        aOver ? Color(255, 255, 255) : Color(255, 240, 120), DS_ALIGN_CENTER);

    if (!gShowPanel)
        return;
    g->SetColor(Color(0, 0, 0, 120));
    g->FillRect(0, 0, BOARD_WIDTH, BOARD_HEIGHT);
    g->SetColor(Color(30, 50, 20, 240));
    g->FillRect(kPanel);
    g->SetColor(Color(255, 240, 120));
    g->DrawRect(kPanel);
    bool aRows = HasLongRows();
    int aMid = kPanel.mX + kPanel.mWidth / 2;
    PvzpDrawString(g, aRows ? "19 19 19!" : "19 COLUMNS", aMid, kPanel.mY + 34, FONT_HOUSEOFTERROR16, Color(255, 240, 120), DS_ALIGN_CENTER);
    PvzpDrawString(g, aRows ? "Every lane has a lawn mower. Some plants love it here, and some get worn out." :
        "Some plants love a long lawn, and some get worn out.", aMid, kPanel.mY + 58, FONT_BRIANNETOD12,
        Color(220, 235, 210), DS_ALIGN_CENTER);
    int y = kPanel.mY + 82;
    int aCount = static_cast<int>(std::count_if(std::begin(kChanges), std::end(kChanges), [&](const Change& theChange) { return aRows || !theChange.mOnlyBoth; }));
    int aStep = std::min(31, 310 / aCount);
    for (const Change& aChange : kChanges)
    {
        if (aChange.mOnlyBoth && !aRows)
            continue;
        DrawArrow(g, kPanel.mX + 22, y, aChange.mBetter);
        PvzpDrawString(g, aChange.mName, kPanel.mX + 44, y + 11, FONT_BRIANNETOD12,
            aChange.mBetter ? Color(150, 255, 130) : Color(255, 150, 130), DS_ALIGN_LEFT);
        PvzpDrawString(g, aChange.mText, kPanel.mX + 200, y + 11, FONT_BRIANNETOD12, Color(255, 250, 225), DS_ALIGN_LEFT);
        y += aStep;
    }
    PvzpDrawString(g, "Sun you can't see picks itself up.  Click anywhere to close.", aMid, kPanel.mY + kPanel.mHeight - 14,
        FONT_BRIANNETOD12, Color(190, 200, 180), DS_ALIGN_CENTER);
}

// ---- v4.80 (Bubba): "Add 16 rows and collums and both in level editor and sandbox, you can pick up to 25" -----------------
bool LongLawn_SizeOpen()
{
    return gSizePanel;
}

void LongLawn_CloseSize()
{
    gSizePanel = false;
}

void LongLawn_OpenSize(Board* theBoard)
{
    gSizePanel = true;
    gPickCols = LawnCols();
    gPickRows = LawnLanes(theBoard->StageHas6Rows());
}

bool LongLawn_SizeMouseDown(Board* theBoard, int x, int y, int theClickCount)
{
    if (!gSizePanel)
        return false;
    LawnApp* aApp = theBoard->mApp;
    const int aBase = theBoard->StageHas6Rows() ? 6 : 5;
    int aStep = theClickCount < 0 ? 5 : 1;   // a right click is a big step
    for (int aRow = 0; aRow < 2; aRow++)
        for (bool aPlus : { false, true })
            if (SizeButton(aRow, aPlus).Contains(x, y))
            {
                int& aPick = aRow == 0 ? gPickCols : gPickRows;
                aPick = std::clamp(aPick + (aPlus ? aStep : -aStep), aRow == 0 ? MAX_GRID_SIZE_X : aBase, aRow == 0 ? MAX_LAWN_COLS : MAX_LAWN_ROWS);
                aApp->PlaySample(Sexy::SOUND_TAP);
                return true;
            }
    if (theClickCount < 0)
        return true;
    for (int i = 0; i < static_cast<int>(std::size(kSizePresets)); i++)
        if (PresetRect(i).Contains(x, y))
        {
            gPickCols = kSizePresets[i].mCols;
            gPickRows = std::max(aBase, kSizePresets[i].mRows);
            aApp->PlaySample(Sexy::SOUND_TAP);
            return true;
        }
    if (kSizeOK.Contains(x, y))
    {
        gSizePanel = false;
        aApp->PlaySample(Sexy::SOUND_GRAVEBUTTON);
        if (gPickCols != LawnCols() || gPickRows != LawnLanes(theBoard->StageHas6Rows()))
            Cheats_SetLawnSize(theBoard, gPickCols, gPickRows > aBase ? gPickRows : 0);
        return true;
    }
    if (kSizeCancel.Contains(x, y) || !kSizePanel.Contains(x, y))
    {
        gSizePanel = false;
        aApp->PlaySample(Sexy::SOUND_TAP);
    }
    return true;   // the panel takes every click while it's open
}

void LongLawn_DrawSize(Board* theBoard, Graphics* g)
{
    if (!gSizePanel)
        return;
    int mx = theBoard->mApp->mWidgetManager->mLastMouseX - theBoard->mX, my = theBoard->mApp->mWidgetManager->mLastMouseY - theBoard->mY;
    auto aButton = [&](const Rect& theRect, const std::string& theText, bool theOn)
    {
        bool aOver = theRect.Contains(mx, my);
        g->SetColor(aOver || theOn ? Color(60, 90, 40, 240) : Color(30, 45, 25, 230));
        g->FillRect(theRect);
        g->SetColor(theOn ? Color(255, 230, 110) : Color(140, 200, 100));
        g->DrawRect(theRect.mX, theRect.mY, theRect.mWidth - 1, theRect.mHeight - 1);
        PvzpDrawString(g, theText, theRect.mX + theRect.mWidth / 2, theRect.mY + theRect.mHeight / 2 + 5, FONT_BRIANNETOD12,
            theOn ? Color(255, 240, 150) : Color(235, 240, 220), DS_ALIGN_CENTER);
    };
    const int aBase = theBoard->StageHas6Rows() ? 6 : 5, aMid = kSizePanel.mX + kSizePanel.mWidth / 2;
    g->SetColor(Color(0, 0, 0, 130));
    g->FillRect(0, 0, BOARD_WIDTH, BOARD_HEIGHT);
    g->SetColor(Color(25, 32, 22, 245));
    g->FillRect(kSizePanel);
    g->SetColor(Color(140, 230, 90));
    g->DrawRect(kSizePanel.mX, kSizePanel.mY, kSizePanel.mWidth - 1, kSizePanel.mHeight - 1);
    PvzpDrawString(g, "LAWN SIZE", aMid, kSizePanel.mY + 32, FONT_HOUSEOFTERROR20, Color(255, 230, 120), DS_ALIGN_CENTER);
    for (int aRow = 0; aRow < 2; aRow++)
    {
        PvzpDrawString(g, aRow == 0 ? "COLUMNS (across)" : "ROWS (lanes)", 210, SizeButton(aRow, false).mY + 23, FONT_BRIANNETOD16, Color(235, 235, 210), DS_ALIGN_LEFT);
        aButton(SizeButton(aRow, false), "-", false);
        aButton(SizeButton(aRow, true), "+", false);
        PvzpDrawString(g, std::to_string(aRow == 0 ? gPickCols : gPickRows), 462, SizeButton(aRow, false).mY + 25, FONT_HOUSEOFTERROR20, Color(255, 255, 255), DS_ALIGN_CENTER);
    }
    for (int i = 0; i < static_cast<int>(std::size(kSizePresets)); i++)
        aButton(PresetRect(i), kSizePresets[i].mName, gPickCols == kSizePresets[i].mCols && gPickRows == std::max(aBase, kSizePresets[i].mRows));
    PvzpDrawString(g, "Up to 25 of each. Right click - or + for a step of 5.", aMid, 344, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
    PvzpDrawString(g, "Your tiles and plants stay (if their tile is still there).", aMid, 362, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
    aButton(kSizeOK, "OK", false);
    aButton(kSizeCancel, "CANCEL", false);
}
