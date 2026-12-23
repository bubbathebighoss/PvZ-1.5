#include "Moon.h"
#include "Badges.h"
#include "PultShroom.h"
#include "Board.h"
#include "Cheats.h"
#include "ModArt.h"
#include "Versus.h"
#include "Zombie.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include <algorithm>
#include <cmath>

using namespace Sexy;

// Bubba: "it lasts for a couple seconds, mostly during huge waves". The numbers are guesses.
static const int MOON_RISE_TICKS = 100;       // it fades in: the warning
static const int MOON_RED_TICKS = 500;        // 5 seconds of fast, red zombies
static const int MOON_FADE_TICKS = 75;
static const int MOON_FIRST_DELAY = 300;      // after the huge wave starts, so its zombies are walking in
static const int MOON_AGAIN_DELAY = 1200;     // from the start of one to the start of the next in the same huge wave
static const int kMoonsPerHugeWave[10] = { 1, 1, 2, 2, 3, 3, 3, 4, 4, 4 };
static const int kNormalWaveChance[10] = { 0, 10, 10, 15, 20, 20, 25, 30, 35, 40 };   // % of the other waves (never the first two)
static const int MOON_CENTER_X = 655;         // the top right, between the seed bank and the Menu button
static const int MOON_CENTER_Y = 100;

// Not saved with the board: a game continued in the middle of one just goes on without it
static Board* gMoonBoard = nullptr;
static int    gMoonAge = -1;                  // -1: no blood moon
static int    gMoonsLeft = 0;                 // still to come in this wave
static int    gMoonDelay = 0;                 // ticks until the next one
static bool   gMoonHintShown = false;
static int    gMoonKills = 0;                 // v4.55: zombies beaten while this blood moon is up

// A Moon level, or Versus on the Moon lawn (v4.64)
static bool OnTheMoon() { return Cheats_MoonLevel() > 0 || Versus_IsOnLawn(VERSUS_LAWN_MOON); }

static void ResetMoon(Board* theBoard)
{
    gMoonBoard = theBoard;
    gMoonAge = -1;
    gMoonsLeft = 0;
    gMoonDelay = 0;
}

void Moon_OnInitLevel(Board* theBoard)
{
    ResetMoon(theBoard);
    gMoonHintShown = false;
}

bool Moon_BloodMoonUp(const Board* theBoard)
{
    return theBoard != nullptr && theBoard == gMoonBoard && gMoonAge >= MOON_RISE_TICKS && gMoonAge < MOON_RISE_TICKS + MOON_RED_TICKS;
}

void Moon_OnWave(Board* theBoard, int theWave)
{
    int aLevel = Cheats_MoonLevel();
    if (aLevel <= 0)
        return;
    if (gMoonBoard != theBoard)
        ResetMoon(theBoard);
    if (theBoard->IsFlagWave(theWave))
        gMoonsLeft = kMoonsPerHugeWave[aLevel - 1];
    else if (theWave >= 2 && gMoonAge < 0 && gMoonsLeft == 0 && Rand(100) < kNormalWaveChance[aLevel - 1])
        gMoonsLeft = 1;
    else
        return;
    gMoonDelay = MOON_FIRST_DELAY;
}

void Moon_Rise(Board* theBoard)
{
    if (gMoonBoard != theBoard)
        ResetMoon(theBoard);
    gMoonsLeft = 1;
    gMoonDelay = 0;
}

static void RefreshSpeeds(Board* theBoard)
{
    for (Zombie* aZombie : theBoard->mZombies)
        if (!aZombie->mDead)
            aZombie->UpdateAnimSpeed();
}

void Moon_ZombieDied(Zombie* theZombie)
{
    if (theZombie->mMindControlled || Cheats_MoonLevel() <= 0 || !Moon_BloodMoonUp(theZombie->mBoard))
        return;
    if (++gMoonKills == 8)
        Badges_Give(theZombie->mApp, BADGE_SEEING_RED);
}

void Moon_UpdateBoard(Board* theBoard)
{
    if (!OnTheMoon() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    if (gMoonBoard != theBoard)
        ResetMoon(theBoard);
    if (!gMoonHintShown && Cheats_MoonLevel() > 0)
    {
        gMoonHintShown = true;
        if (theBoard->mMainCounter < 1000)   // not again when a saved game is continued
            theBoard->DisplayAdvice("When the blood moon rises, zombies get fast and strong!", MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
    }
    if (Cheats_MoonLevel() > 0 && theBoard->mMainCounter % 25 == 0 && PultShroom_AllColors(theBoard))
        Badges_Give(theBoard->mApp, BADGE_RAINBOW);   // v4.55 (Bubba)
    if (theBoard->mLevelAwardSpawned)
        gMoonsLeft = 0;   // the level is won

    if (gMoonsLeft > 0 && --gMoonDelay <= 0 && gMoonAge < 0)
    {
        gMoonsLeft--;
        gMoonDelay = MOON_AGAIN_DELAY;
        gMoonAge = 0;
        gMoonKills = 0;
        theBoard->mApp->PlayFoley(FoleyType::FOLEY_LOW_GROAN);
        theBoard->DisplayAdvice("The blood moon is rising!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    }
    if (gMoonAge < 0)
        return;
    gMoonAge++;
    if (gMoonAge == MOON_RISE_TICKS)
    {
        theBoard->mApp->PlaySample(SOUND_LOWGROAN);
        theBoard->ShakeBoard(3, 2);
        RefreshSpeeds(theBoard);
    }
    else if (gMoonAge == MOON_RISE_TICKS + MOON_RED_TICKS)
        RefreshSpeeds(theBoard);   // back to normal
    else if (Moon_BloodMoonUp(theBoard) && gMoonAge % 50 == 0)
        RefreshSpeeds(theBoard);   // zombies that came in while it's up
    if (gMoonAge >= MOON_RISE_TICKS + MOON_RED_TICKS + MOON_FADE_TICKS)
        gMoonAge = -1;
}

void Moon_DrawGround(Board* theBoard, Graphics* g)
{
    if (theBoard != gMoonBoard || gMoonAge < 0 || !OnTheMoon())
        return;
    float aUp = std::min(1.0f, gMoonAge / static_cast<float>(MOON_RISE_TICKS));
    float aLeft = std::clamp((MOON_RISE_TICKS + MOON_RED_TICKS + MOON_FADE_TICKS - gMoonAge) / static_cast<float>(MOON_FADE_TICKS), 0.0f, 1.0f);
    float aShow = std::min(aUp, aLeft);
    float aPulse = 0.5f + 0.5f * std::sin(gMoonAge * 0.08f);

    Graphics aG(*g);
    aG.SetColor(Color(130, 0, 0, static_cast<int>((60.0f + 30.0f * aPulse) * aShow)));
    aG.FillRect(-BOARD_OFFSET, 0, 1400 + BOARD_OFFSET, 600);
    if (Image* aMoon = ModArt_Get("blood_moon"))
    {
        aG.SetColorizeImages(true);
        aG.SetColor(Color(255, 255, 255, static_cast<int>(200.0f * aShow)));   // the lawn shows through a little
        aG.DrawImage(aMoon, MOON_CENTER_X - aMoon->GetWidth() / 2, MOON_CENTER_Y - aMoon->GetHeight() / 2 + static_cast<int>(60.0f * (1.0f - aUp)));
        aG.SetColorizeImages(false);
    }
}
