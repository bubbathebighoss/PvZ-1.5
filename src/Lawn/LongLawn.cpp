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
#include <string>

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
    constexpr int UNDER_LAWN = 40;            // v4.73: how far below the lawn it scrolls, so the last lane isn't behind the little map
    constexpr int KEY_SPEED = 9, EDGE_SPEED = 7, WHEEL_STEP = 120, GLIDE = 14;
    constexpr int EDGE = 16;                  // pixels at the screen's sides that scroll
    constexpr int EDGE_Y = 5;                 // ...and at its top and bottom
    constexpr int OFF_SCREEN_SUN_AGE = 300;   // ticks before sun you can't see picks itself up

    // The little map. The spots are guesses.
    constexpr int MAP_TW = 12;
    constexpr int MAP_X = 262, MAP_BOTTOM = 594;
    const Rect kButton(190, 569, 64, 25);
    const Rect kPanel(80, 80, 640, 420);

    float gCam = 0.0f, gCamY = 0.0f;          // where the screen is
    float gGoal = -1.0f, gGoalY = -1.0f;      // where it glides to (the wheel, the map), -1 = nowhere
    bool  gShowPanel = false;
    bool  gToldThem = false;

    // v4.73: which of the three mini-games a change counts in. Claude's picks, all but the Scaredy-shroom's.
    enum { IN_COLS = 1, IN_ROWS = 2, IN_BOTH = 4, LONG_COLS = IN_COLS | IN_BOTH, LONG_ROWS = IN_ROWS | IN_BOTH, IN_ALL = 7 };
    struct Change { const char* mName; const char* mText; bool mBetter; int mWhere; };
    const Change kChanges[] = {
        { "Bowling Bulbs",     "Balls do 1.5x damage, and grow the whole way. Free to use here!", true, IN_ALL },
        { "Threepeater",       "Shoots twice as fast", true, LONG_ROWS },
        { "Starfruit",         "Shoots twice as fast", true, LONG_ROWS },
        { "Seed packets",      "Ready 3 times as fast", true, LONG_ROWS },
        { "The sky",           "Drops 3 times as much sun", true, LONG_ROWS },
        { "Cactus",            "Spikes get stronger every tile they fly, up to double", true, LONG_COLS },
        { "Fume-shroom",       "Fumes reach twice as far", true, LONG_COLS },
        { "Scaredy-shroom",    "The farther the zombie, the faster he shoots, up to 4x", true, LONG_COLS },
        { "Spikeweed, Spikerock", "Double damage", true, LONG_COLS },
        { "Potato Mine",       "Ready 3 times as fast", true, LONG_COLS },
        { "Pea plants",        "Peas get tired after 9 tiles, down to half damage", false, LONG_COLS },
        { "Pults",             "They can only throw 8 tiles", false, LONG_COLS },
        { "Cattails",          "Half damage", false, IN_ALL },
        { "Cob Cannon",        "Takes twice as long to reload", false, IN_ALL },
    };

    bool HasLongCols() { return LongLawn_Active() && Cheats_LongLawnHasCols(); }
    bool HasLongRows() { return LongLawn_Active() && Cheats_LongLawnHasRows(); }
    int Where() { return !HasLongRows() ? IN_COLS : HasLongCols() ? IN_BOTH : IN_ROWS; }

    float MaxCam() { return gLawnCols > MAX_GRID_SIZE_X ? static_cast<float>(LawnExtra() + 80) : 0.0f; }   // a bit of the street too, to see them coming
    float MaxCamY() { return gLawnRows > MAX_GRID_SIZE_Y ? static_cast<float>(LawnExtraY() + UNDER_LAWN) : 0.0f; }

    int MapTileHeight() { return HasLongRows() ? 6 : 5; }
    Rect MapRect()
    {
        int aHeight = LawnLanes(false) * MapTileHeight();
        return Rect(MAP_X, MAP_BOTTOM - aHeight, LawnCols() * MAP_TW, aHeight);
    }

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
    gLawnCols = !theNewBoard && HasLongCols() ? MAX_LAWN_COLS : MAX_GRID_SIZE_X;
    gLawnRows = !theNewBoard && HasLongRows() ? MAX_LAWN_ROWS : MAX_GRID_SIZE_Y;
    gCam = gCamY = 0.0f;
    gLawnCam = gLawnCamY = 0;
    gGoal = gGoalY = -1.0f;
    gShowPanel = false;
    gToldThem = false;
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
    if (!LongLawn_Active())
        return;
    LawnApp* aApp = theBoard->mApp;
    if (aApp->mGameScene != GameScenes::SCENE_PLAYING)
    {
        SetCam(0.0f, 0.0f);   // the intro and the zombies eating your brains are at the house
        gGoal = gGoalY = -1.0f;
        return;
    }
    bool aCols = HasLongCols(), aRows = HasLongRows();
    if (!gToldThem)
    {
        gToldThem = true;
        theBoard->DisplayAdvice(
            aCols && aRows ? "19 columns, 19 rows, 1900 sun! Arrow keys, the screen's sides or the little map scroll it." :
            aRows ? "This lawn has 19 rows! Arrow keys, the wheel, or the top and bottom of the screen scroll it." :
            "This lawn has 19 columns! Arrow keys, the wheel or the screen's sides scroll it.",
            MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
    }

    WidgetManager* aManager = aApp->mWidgetManager.get();
    float aMove = 0.0f, aMoveY = 0.0f;
    if (!gShowPanel && aApp->GetDialogCount() == 0)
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
            if (aCols && my >= 100 && my < 560)   // not up by the seeds and the Menu button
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
    if (!LongLawn_Active() || gLawnApp->mGameScene != GameScenes::SCENE_PLAYING || gShowPanel || theDelta == 0)
        return;
    // v4.73: up and down when there are 19 rows, sideways with Shift
    bool aSideways = !HasLongRows() || (HasLongCols() && gLawnApp->mWidgetManager->mKeyDown[KeyCode::KEYCODE_SHIFT]);
    float& aGoal = aSideways ? gGoal : gGoalY;
    float aFrom = aGoal >= 0.0f ? aGoal : aSideways ? gCam : gCamY;
    aGoal = std::clamp(aFrom + (theDelta > 0 ? -WHEEL_STEP : WHEEL_STEP), 0.0f, aSideways ? MaxCam() : MaxCamY());
}

bool LongLawn_MouseDown(Board* theBoard, int x, int y)
{
    if (!LongLawn_Active() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return false;
    if (gShowPanel || kButton.Contains(x, y))
    {
        gShowPanel = !gShowPanel;
        theBoard->mApp->PlaySample(Sexy::SOUND_TAP);
        return true;
    }
    Rect aMap = MapRect();
    if (aMap.Contains(x, y))
    {
        // the middle of the screen goes to the tile you clicked (a held seed stays in your hand)
        float aLawnX = LAWN_XMIN + static_cast<float>(x - aMap.mX) / MAP_TW * TILE;
        float aLawnY = LAWN_YMIN + static_cast<float>(y - aMap.mY) / MapTileHeight() * ROW;
        gGoal = std::clamp(aLawnX - BOARD_WIDTH / 2.0f, 0.0f, MaxCam());
        gGoalY = std::clamp(aLawnY - (BOARD_HEIGHT + LAWN_YMIN) / 2.0f, 0.0f, MaxCamY());
        return true;
    }
    return false;
}

bool LongLawn_DrawBackground(Board* theBoard, Graphics* g, Image* theImage)
{
    // The intro shows the game's own picture, with the zombies on the street. Its first 7 columns are the same as the long
    // lawn's, so nothing jumps when the level starts.
    if (!LongLawn_Active() || theBoard->mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO)
        return false;
    const int aLawn = BOARD_OFFSET + LAWN_XMIN;   // column 1 in the picture
    const int aPicW = theImage->GetWidth(), aPicH = theImage->GetHeight();

    // One strip of the lawn across the whole width: theHeight pixels of the picture from theSrcY, at theLawnY, see-through by theAlpha
    auto aBand = [&](int theSrcY, int theHeight, int theLawnY, int theAlpha)
    {
        if (theLawnY + theHeight <= gLawnCamY || theLawnY >= gLawnCamY + BOARD_HEIGHT)
            return;
        Graphics aG(*g);
        auto aDraw = [&](int theSrcX, int theWidth, int theLawnX, int thePieceAlpha)
        {
            if (theLawnX + theWidth <= gLawnCam || theLawnX >= gLawnCam + BOARD_WIDTH)
                return;
            aG.SetColorizeImages(thePieceAlpha < 255);
            aG.SetColor(Color(255, 255, 255, thePieceAlpha));
            aG.DrawImage(theImage, theLawnX, theLawnY, Rect(theSrcX, theSrcY, theWidth, theHeight));
        };
        if (!HasLongCols())
        {
            aDraw(0, aPicW, -BOARD_OFFSET, theAlpha);
            return;
        }
        // v4.70: where two pieces meet there was a hard line. What comes before the new piece in the picture fades in over the
        // end of the last one (it's always the same kind of tile, light or dark).
        auto aBlend = [&](int theSrcX, int theLawnX)
        {
            const int WIDTH = 64, STRIP = theAlpha < 255 ? 8 : 2;
            for (int i = 0; i < WIDTH; i += STRIP)
                aDraw(theSrcX - WIDTH + i, STRIP, theLawnX - WIDTH + i, theAlpha * (i + STRIP) / (WIDTH + STRIP));
        };
        // columns 1-7 and the house, then 10 more cut from columns 2-7 (light and dark tiles keep taking turns), then 8, 9 and the street
        aDraw(0, aLawn + 7 * TILE, -BOARD_OFFSET, theAlpha);
        int x = LAWN_XMIN + 7 * TILE;
        for (int aLeft = LawnCols() - 9; aLeft > 0; aLeft -= 6)
        {
            int aCols = std::min(aLeft, 6);
            aDraw(aLawn + TILE, aCols * TILE, x, theAlpha);
            aBlend(aLawn + TILE, x);
            x += aCols * TILE;
        }
        aDraw(aLawn + 7 * TILE, aPicW - aLawn - 7 * TILE, x, theAlpha);
        aBlend(aLawn + 7 * TILE, x);
    };

    if (!HasLongRows())
    {
        aBand(0, aPicH, 0, 255);
        return true;
    }
    // v4.73: the same trick downwards. Rows 1-5 with the top of the picture, then rows 2-5 three times, then 4, 5 and the bottom.
    auto aRowsFrom = [&](int theSrcY, int theHeight, int theLawnY)
    {
        const int FADE = 48, STRIP = 4;
        aBand(theSrcY, theHeight, theLawnY, 255);
        for (int i = 0; i < FADE; i += STRIP)
            aBand(theSrcY - FADE + i, STRIP, theLawnY - FADE + i, 255 * (i + STRIP) / (FADE + STRIP));
    };
    int y = LAWN_YMIN + 5 * ROW;
    aBand(0, y, 0, 255);
    for (int i = 0; i < 3; i++)
    {
        aRowsFrom(LAWN_YMIN + ROW, 4 * ROW, y);
        y += 4 * ROW;
    }
    aRowsFrom(LAWN_YMIN + 3 * ROW, aPicH - LAWN_YMIN - 3 * ROW, y);
    // and what's under it, for the little map: the last bit of the picture upside up again, darker
    aBand(aPicH - UNDER_LAWN, UNDER_LAWN, LawnBottom(), 255);
    g->SetColor(Color(0, 0, 0, 110));
    g->FillRect(gLawnCam, LawnBottom(), BOARD_WIDTH, UNDER_LAWN);
    return true;
}

bool LongLawn_OffScreen(float theX, float theY)
{
    if (!LongLawn_Active() || gLawnApp->mGameScene != GameScenes::SCENE_PLAYING)
        return false;
    const float FAR_AWAY = 250.0f;   // the tall ones and the ones with wide pictures still show
    return theX < gLawnCam - FAR_AWAY || theX > gLawnCam + BOARD_WIDTH + FAR_AWAY ||
        theY < gLawnCamY - FAR_AWAY || theY > gLawnCamY + BOARD_HEIGHT + FAR_AWAY;
}

int LongLawn_Change(SeedType theSeed)
{
    switch (theSeed)   // v4.73: what doesn't depend on the columns
    {
    case SeedType::SEED_BOWLING_BULB:
    case SeedType::SEED_MEGA_BOWLING_BULB:
        return 1;
    case SeedType::SEED_THREEPEATER:
    case SeedType::SEED_MEGA_THREEPEATER:
    case SeedType::SEED_STARFRUIT:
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
    if (!HasLongCols())
        return 0;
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
    case SeedType::SEED_FIRE_PEA:
    case SeedType::SEED_CABBAGEPULT:
    case SeedType::SEED_KERNELPULT:
    case SeedType::SEED_MELONPULT:
    case SeedType::SEED_WINTERMELON:
    case SeedType::SEED_CORNUCOPIA_PULT:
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
    if (!LongLawn_Active())
        return 100;
    if (theProjectile->mProjectileType == ProjectileType::PROJECTILE_SPIKE && theProjectile->mMotionType == ProjectileMotion::MOTION_HOMING)
        return 50;   // Cattails
    if (!HasLongCols())
        return 100;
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

int LongLawn_BallDamage(int theDamage) { return LongLawn_Active() ? theDamage * 3 / 2 : theDamage; }
int LongLawn_SpikeDamage(int theDamage) { return HasLongCols() ? theDamage * 2 : theDamage; }
int LongLawn_FumeRange(int theRange) { return HasLongCols() ? theRange * 2 : theRange; }
int LongLawn_MineTime(int theTicks) { return HasLongCols() ? theTicks / 3 : theTicks; }
int LongLawn_CobTime(int theTicks) { return LongLawn_Active() ? theTicks * 2 : theTicks; }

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
    if (HasLongRows() && (thePlant->mSeedType == SeedType::SEED_THREEPEATER || thePlant->mSeedType == SeedType::SEED_STARFRUIT))
        return theTicks / 2;
    if (!HasLongCols() || thePlant->mSeedType != SeedType::SEED_SCAREDYSHROOM)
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
    if (!HasLongCols())
        return 0;
    return theSeed == SeedType::SEED_CABBAGEPULT || theSeed == SeedType::SEED_KERNELPULT || theSeed == SeedType::SEED_MELONPULT ||
        theSeed == SeedType::SEED_WINTERMELON ? LOB_REACH : 0;
}

static void DrawMap(Board* theBoard, Graphics* g)
{
    const Rect aMap = MapRect();
    const int MAP_TH = MapTileHeight(), aCols = LawnCols(), aLanes = LawnLanes(false);
    g->SetColor(Color(40, 25, 10));
    g->FillRect(aMap.mX - 3, aMap.mY - 3, aMap.mWidth + 6, aMap.mHeight + 6);
    for (int c = 0; c < aCols; c++)
        for (int r = 0; r < aLanes; r++)
        {
            g->SetColor((c + r) % 2 ? Color(60, 140, 40) : Color(75, 160, 50));
            g->FillRect(aMap.mX + c * MAP_TW, aMap.mY + r * MAP_TH, MAP_TW, MAP_TH);
        }
    g->SetColor(Color(190, 255, 90));
    for (Plant* aPlant : theBoard->mPlants)
        if (!aPlant->mDead && aPlant->mPlantCol >= 0 && aPlant->mPlantCol < aCols && aPlant->mRow >= 0 && aPlant->mRow < aLanes)
            g->FillRect(aMap.mX + aPlant->mPlantCol * MAP_TW + 3, aMap.mY + aPlant->mRow * MAP_TH + 1, MAP_TW - 6, MAP_TH - 2);
    for (Zombie* aZombie : theBoard->mZombies)
    {
        if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mRow < 0 || aZombie->mRow >= aLanes)
            continue;
        int aX = static_cast<int>((aZombie->mPosX + 40.0f - LAWN_XMIN) / TILE * MAP_TW);
        if (aX < 0 || aX > aMap.mWidth)
            continue;
        g->SetColor(aZombie->mMindControlled ? Color(200, 90, 255) : Color(255, 50, 40));
        g->FillRect(aMap.mX + std::min(aX, aMap.mWidth - 4), aMap.mY + aZombie->mRow * MAP_TH, 4, MAP_TH);
    }
    // what the screen shows
    int aFrom = std::max(0, (gLawnCam - LAWN_XMIN) * MAP_TW / TILE);
    int aTo = std::min(aMap.mWidth, (gLawnCam + BOARD_WIDTH - LAWN_XMIN) * MAP_TW / TILE);
    g->SetColor(Color(255, 255, 255));
    int aTop = 0, aBottom = aMap.mHeight;
    if (HasLongRows())
    {
        aTop = std::max(0, gLawnCamY * MAP_TH / ROW);   // from under the seed bank down
        aBottom = std::min(aMap.mHeight, (gLawnCamY + BOARD_HEIGHT - LAWN_YMIN) * MAP_TH / ROW);
    }
    g->DrawRect(Rect(aMap.mX + aFrom, aMap.mY + aTop - 2, std::max(1, aTo - aFrom - 1), aBottom - aTop + 3));
}

void LongLawn_Draw(Board* theBoard, Graphics* g)
{
    if (!LongLawn_Active() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    WidgetManager* aManager = theBoard->mApp->mWidgetManager.get();
    int mx = aManager->mLastMouseX - theBoard->mX, my = aManager->mLastMouseY - theBoard->mY;
    DrawMap(theBoard, g);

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
    bool aCols = HasLongCols(), aRows = HasLongRows();
    int aMid = kPanel.mX + kPanel.mWidth / 2;
    PvzpDrawString(g, aRows && aCols ? "19 19 19!" : aRows ? "19 ROWS" : "19 COLUMNS", aMid, kPanel.mY + 34, FONT_HOUSEOFTERROR16, Color(255, 240, 120), DS_ALIGN_CENTER);
    PvzpDrawString(g, aRows ? "Every lane has a lawn mower. Some plants love it here, and some get worn out." :
        "Some plants love a long lawn, and some get worn out.", aMid, kPanel.mY + 58, FONT_BRIANNETOD12,
        Color(220, 235, 210), DS_ALIGN_CENTER);
    int y = kPanel.mY + 82;
    int aCount = static_cast<int>(std::count_if(std::begin(kChanges), std::end(kChanges), [](const Change& theChange) { return (theChange.mWhere & Where()) != 0; }));
    int aStep = std::min(31, 310 / aCount);
    for (const Change& aChange : kChanges)
    {
        if (!(aChange.mWhere & Where()))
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
