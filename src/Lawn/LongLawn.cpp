// PvZ 1.5 (v4.69, Bubba): the 19 Columns mini-game. See LongLawn.h.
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

    constexpr int MAX_CAM = (LONG_LAWN_COLS - 9) * TILE + 80;   // a bit of the street too, to see them coming
    constexpr int KEY_SPEED = 9, EDGE_SPEED = 7, WHEEL_STEP = 120, GLIDE = 14;
    constexpr int EDGE = 16;                  // pixels at the screen's sides that scroll
    constexpr int OFF_SCREEN_SUN_AGE = 300;   // ticks before sun you can't see picks itself up

    // The little map: 19 x 5 tiles. The spots are guesses.
    constexpr int MAP_TW = 12, MAP_TH = 5;
    const Rect kMap(262, 569, LONG_LAWN_COLS * MAP_TW, 5 * MAP_TH);
    const Rect kButton(190, 569, 64, 25);
    const Rect kPanel(80, 80, 640, 420);

    float gCam = 0.0f;        // where the screen is
    float gGoal = -1.0f;      // where it glides to (the wheel, the map), -1 = nowhere
    bool  gShowPanel = false;
    bool  gToldThem = false;

    struct Change { const char* mName; const char* mText; bool mBetter; };
    const Change kChanges[] = {
        { "Bowling Bulbs",     "Balls do 1.5x damage, and grow the whole way. Free to use here!", true },
        { "Cactus",            "Spikes get stronger every tile they fly, up to double", true },
        { "Fume-shroom",       "Fumes reach twice as far", true },
        { "Scaredy-shroom",    "The farther the zombie, the faster he shoots, up to 4x. Awake!", true },
        { "Spikeweed, Spikerock", "Double damage", true },
        { "Potato Mine",       "Ready 3 times as fast", true },
        { "Pea plants",        "Peas get tired after 9 tiles, down to half damage", false },
        { "Pults",             "They can only throw 8 tiles", false },
        { "Cattails",          "Half damage", false },
        { "Cob Cannon",        "Takes twice as long to reload", false },
    };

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

    void SetCam(float theCam)
    {
        gCam = std::clamp(theCam, 0.0f, static_cast<float>(MAX_CAM));
        gLawnCam = static_cast<int>(gCam);
    }
}

bool LongLawn_Active()
{
    return Cheats_IsLongLawn();
}

void LongLawn_SetSize(bool theNewBoard)
{
    gLawnCols = !theNewBoard && LongLawn_Active() ? LONG_LAWN_COLS : MAX_GRID_SIZE_X;
    gCam = 0.0f;
    gLawnCam = 0;
    gGoal = -1.0f;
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
        SetCam(0.0f);   // the intro and the zombies eating your brains are at the house
        gGoal = -1.0f;
        return;
    }
    if (!gToldThem)
    {
        gToldThem = true;
        theBoard->DisplayAdvice("This lawn has 19 columns! Arrow keys, the wheel or the screen's sides scroll it.",
            MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
    }

    WidgetManager* aManager = aApp->mWidgetManager.get();
    float aMove = 0.0f;
    if (!gShowPanel && aApp->GetDialogCount() == 0)
    {
        if (aManager->mKeyDown[KeyCode::KEYCODE_LEFT])
            aMove -= KEY_SPEED;
        if (aManager->mKeyDown[KeyCode::KEYCODE_RIGHT])
            aMove += KEY_SPEED;
        int mx = aManager->mLastMouseX, my = aManager->mLastMouseY;
        if (aMove == 0.0f && aManager->mMouseIn && aApp->mActive && my >= 100 && my < 560)   // not up by the seeds and the Menu button
            aMove = mx < EDGE ? -EDGE_SPEED : mx >= BOARD_WIDTH - EDGE ? EDGE_SPEED : 0.0f;
    }
    if (aMove != 0.0f)
    {
        gGoal = -1.0f;
        SetCam(gCam + aMove);
    }
    else if (gGoal >= 0.0f)
    {
        float aLeft = gGoal - gCam;
        if (std::abs(aLeft) <= 1.0f)
        {
            SetCam(gGoal);
            gGoal = -1.0f;
        }
        else
            SetCam(gCam + std::clamp(aLeft / 6.0f, static_cast<float>(-GLIDE * 3), static_cast<float>(GLIDE * 3)));
    }

    if (theBoard->mPaused)
        return;
    for (Coin* aCoin : theBoard->mCoins)
    {
        if (aCoin->mDead || aCoin->mIsBeingCollected || aCoin->mFadeCount != 0 || aCoin->mCoinAge < OFF_SCREEN_SUN_AGE || !(aCoin->IsSun() || aCoin->IsMoney()))
            continue;
        float aX = aCoin->mPosX - gLawnCam;
        if (aX < -aCoin->mWidth || aX > BOARD_WIDTH)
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
    float aFrom = gGoal >= 0.0f ? gGoal : gCam;
    gGoal = std::clamp(aFrom + (theDelta > 0 ? -WHEEL_STEP : WHEEL_STEP), 0.0f, static_cast<float>(MAX_CAM));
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
    if (kMap.Contains(x, y))
    {
        // the middle of the screen goes to the tile you clicked (a held seed stays in your hand)
        float aLawnX = LAWN_XMIN + static_cast<float>(x - kMap.mX) / MAP_TW * TILE;
        gGoal = std::clamp(aLawnX - BOARD_WIDTH / 2.0f, 0.0f, static_cast<float>(MAX_CAM));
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
    auto aPiece = [&](int theSrcX, int theWidth, int theLawnX)
    {
        g->DrawImage(theImage, theLawnX, 0, Rect(theSrcX, 0, theWidth, theImage->GetHeight()));
    };
    // v4.70: where two pieces meet there was a hard line. What comes before the new piece in the picture fades in over the end
    // of the last one (it's always the same kind of tile, light or dark).
    auto aBlend = [&](int theSrcX, int theLawnX)
    {
        const int WIDTH = 64, STRIP = 2;
        Graphics aFadeG(*g);
        aFadeG.SetColorizeImages(true);
        for (int i = 0; i < WIDTH; i += STRIP)
        {
            aFadeG.SetColor(Color(255, 255, 255, 255 * (i + STRIP) / (WIDTH + STRIP)));
            aFadeG.DrawImage(theImage, theLawnX - WIDTH + i, 0, Rect(theSrcX - WIDTH + i, 0, STRIP, theImage->GetHeight()));
        }
    };
    // columns 1-7 and the house, then 10 more cut from columns 2-7 (light and dark tiles keep taking turns), then 8, 9 and the street
    aPiece(0, aLawn + 7 * TILE, -BOARD_OFFSET);
    int x = LAWN_XMIN + 7 * TILE;
    for (int aLeft = LONG_LAWN_COLS - 9; aLeft > 0; aLeft -= 6)
    {
        int aCols = std::min(aLeft, 6);
        aPiece(aLawn + TILE, aCols * TILE, x);
        aBlend(aLawn + TILE, x);
        x += aCols * TILE;
    }
    aPiece(aLawn + 7 * TILE, theImage->GetWidth() - aLawn - 7 * TILE, x);
    aBlend(aLawn + 7 * TILE, x);
    return true;
}

int LongLawn_Change(SeedType theSeed)
{
    switch (theSeed)
    {
    case SeedType::SEED_BOWLING_BULB:
    case SeedType::SEED_MEGA_BOWLING_BULB:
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
    case SeedType::SEED_CATTAIL:
    case SeedType::SEED_ELECTRIC_CATTAIL:
    case SeedType::SEED_GIGA_CATTAIL:
    case SeedType::SEED_COBCANNON:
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
    int aFlown = static_cast<int>(std::abs(theProjectile->mPosX - theProjectile->mStartX));
    switch (theProjectile->mProjectileType)
    {
    case ProjectileType::PROJECTILE_PEA:
    case ProjectileType::PROJECTILE_SNOWPEA:
    case ProjectileType::PROJECTILE_FIREBALL:
        return aFlown <= PEA_FRESH ? 100 : std::max(50, 100 - 50 * (aFlown - PEA_FRESH) / (PEA_TIRED - PEA_FRESH));
    case ProjectileType::PROJECTILE_SPIKE:
        if (theProjectile->mMotionType == ProjectileMotion::MOTION_HOMING)
            return 50;   // Cattails
        return std::min(CACTUS_MAX, 100 + CACTUS_PER_TILE * (aFlown / TILE));
    default:
        return 100;
    }
}

int LongLawn_BallDamage(int theDamage) { return LongLawn_Active() ? theDamage * 3 / 2 : theDamage; }
int LongLawn_SpikeDamage(int theDamage) { return LongLawn_Active() ? theDamage * 2 : theDamage; }
int LongLawn_FumeRange(int theRange) { return LongLawn_Active() ? theRange * 2 : theRange; }
int LongLawn_MineTime(int theTicks) { return LongLawn_Active() ? theTicks / 3 : theTicks; }
int LongLawn_CobTime(int theTicks) { return LongLawn_Active() ? theTicks * 2 : theTicks; }

int LongLawn_WaveTime(int theTicks, int theWave)
{
    return LongLawn_Active() ? static_cast<int>(theTicks * (1.0f - 0.45f * LatePart(theWave))) : theTicks;
}

int LongLawn_ZombiePoints(int thePoints, int theWave)
{
    return LongLawn_Active() ? static_cast<int>(thePoints * (1.0f + 2.0f * LatePart(theWave))) : thePoints;
}

bool LongLawn_StaysAwake(SeedType theSeed)
{
    return LongLawn_Active() && theSeed == SeedType::SEED_SCAREDYSHROOM;
}

int LongLawn_LaunchTime(Plant* thePlant, int theTicks)
{
    if (!LongLawn_Active() || thePlant->mSeedType != SeedType::SEED_SCAREDYSHROOM)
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
    if (!LongLawn_Active())
        return 0;
    return theSeed == SeedType::SEED_CABBAGEPULT || theSeed == SeedType::SEED_KERNELPULT || theSeed == SeedType::SEED_MELONPULT ||
        theSeed == SeedType::SEED_WINTERMELON ? LOB_REACH : 0;
}

static void DrawMap(Board* theBoard, Graphics* g)
{
    g->SetColor(Color(40, 25, 10));
    g->FillRect(kMap.mX - 3, kMap.mY - 3, kMap.mWidth + 6, kMap.mHeight + 6);
    for (int c = 0; c < LONG_LAWN_COLS; c++)
        for (int r = 0; r < 5; r++)
        {
            g->SetColor((c + r) % 2 ? Color(60, 140, 40) : Color(75, 160, 50));
            g->FillRect(kMap.mX + c * MAP_TW, kMap.mY + r * MAP_TH, MAP_TW, MAP_TH);
        }
    g->SetColor(Color(190, 255, 90));
    for (Plant* aPlant : theBoard->mPlants)
        if (!aPlant->mDead && aPlant->mPlantCol >= 0 && aPlant->mPlantCol < LONG_LAWN_COLS && aPlant->mRow >= 0 && aPlant->mRow < 5)
            g->FillRect(kMap.mX + aPlant->mPlantCol * MAP_TW + 3, kMap.mY + aPlant->mRow * MAP_TH + 1, MAP_TW - 6, MAP_TH - 2);
    for (Zombie* aZombie : theBoard->mZombies)
    {
        if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mRow < 0 || aZombie->mRow >= 5)
            continue;
        int aX = static_cast<int>((aZombie->mPosX + 40.0f - LAWN_XMIN) / TILE * MAP_TW);
        if (aX < 0 || aX > kMap.mWidth)
            continue;
        g->SetColor(aZombie->mMindControlled ? Color(200, 90, 255) : Color(255, 50, 40));
        g->FillRect(kMap.mX + std::min(aX, kMap.mWidth - 4), kMap.mY + aZombie->mRow * MAP_TH, 4, MAP_TH);
    }
    // what the screen shows
    int aFrom = std::max(0, (gLawnCam - LAWN_XMIN) * MAP_TW / TILE);
    int aTo = std::min(kMap.mWidth, (gLawnCam + BOARD_WIDTH - LAWN_XMIN) * MAP_TW / TILE);
    g->SetColor(Color(255, 255, 255));
    g->DrawRect(Rect(kMap.mX + aFrom, kMap.mY - 2, std::max(1, aTo - aFrom - 1), kMap.mHeight + 3));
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
    int aMid = kPanel.mX + kPanel.mWidth / 2;
    PvzpDrawString(g, "19 COLUMNS", aMid, kPanel.mY + 34, FONT_HOUSEOFTERROR16, Color(255, 240, 120), DS_ALIGN_CENTER);
    PvzpDrawString(g, "Some plants love a long lawn, and some get worn out.", aMid, kPanel.mY + 58, FONT_BRIANNETOD12,
        Color(220, 235, 210), DS_ALIGN_CENTER);
    int y = kPanel.mY + 82;
    for (const Change& aChange : kChanges)
    {
        DrawArrow(g, kPanel.mX + 22, y, aChange.mBetter);
        PvzpDrawString(g, aChange.mName, kPanel.mX + 44, y + 11, FONT_BRIANNETOD12,
            aChange.mBetter ? Color(150, 255, 130) : Color(255, 150, 130), DS_ALIGN_LEFT);
        PvzpDrawString(g, aChange.mText, kPanel.mX + 200, y + 11, FONT_BRIANNETOD12, Color(255, 250, 225), DS_ALIGN_LEFT);
        y += 31;
    }
    PvzpDrawString(g, "Sun you can't see picks itself up.  Click anywhere to close.", aMid, kPanel.mY + kPanel.mHeight - 14,
        FONT_BRIANNETOD12, Color(190, 200, 180), DS_ALIGN_CENTER);
}
