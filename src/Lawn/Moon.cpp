#include "Moon.h"
#include "AbandonedDave.h"
#include "Badges.h"
#include "PultShroom.h"
#include "Board.h"
#include "Cheats.h"
#include "ModArt.h"
#include "PhantomKnight.h"
#include "Skeleton.h"
#include "Vampire.h"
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
#include <iterator>

using namespace Sexy;

// Bubba: "it lasts for a couple seconds, mostly during huge waves". The numbers are guesses.
static const int MOON_RISE_TICKS = 100;       // it fades in: the warning
static int RedTicks() { return AbandonedDave_BigMoon() ? 800 : 500; }   // 5 seconds of fast, red zombies (v5.10: 8 on Abandoned Dave 6)
static const int MOON_FADE_TICKS = 75;
static const int MOON_FIRST_DELAY = 300;      // after the huge wave starts, so its zombies are walking in
static const int MOON_AGAIN_DELAY = 1200;     // from the start of one to the start of the next in the same huge wave
static const int kMoonsPerHugeWave[10] = { 1, 1, 2, 2, 3, 3, 3, 4, 4, 4 };
static const int kNormalWaveChance[10] = { 0, 10, 10, 15, 20, 20, 25, 30, 35, 40 };   // % of the other waves (never the first two)
static const int MOON_CENTER_X = 655;         // the top right, between the seed bank and the Menu button
static const int MOON_CENTER_Y = 100;
static const int BIG_MOON_X = 625;            // Abandoned Dave 6's, 1.8x as big
static const int BIG_MOON_Y = 200;            // v5.15: lower, or the seed bank and the Menu button hide most of it
static const float BIG_MOON_LIGHT = 270.0f;   // the fog is thinner this close to its middle

// Not saved with the board: a game continued in the middle of one just goes on without it
static Board* gMoonBoard = nullptr;
static int    gMoonAge = -1;                  // -1: no blood moon
static int    gMoonsLeft = 0;                 // still to come in this wave
static int    gMoonDelay = 0;                 // ticks until the next one
static bool   gMoonHintShown = false;
static int    gMoonKills = 0;                 // v4.55: zombies beaten while this blood moon is up

// A Moon level, or Versus on the Moon lawn (v4.64)
static bool OnTheMoon() { return Cheats_MoonLevel() > 0 || AbandonedDave_BigMoon() || Versus_IsOnLawn(VERSUS_LAWN_MOON); }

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
    return theBoard != nullptr && theBoard == gMoonBoard && gMoonAge >= MOON_RISE_TICKS && gMoonAge < MOON_RISE_TICKS + RedTicks();
}

void Moon_OnWave(Board* theBoard, int theWave)
{
    int aLevel = AbandonedDave_BigMoon() ? 10 : Cheats_MoonLevel();   // v5.10: as many as Moon 10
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

// ---- v4.68 (Bubba): Moon 10, "a harder zomboss". Numbers are guesses. ----
void Moon_BossHurry(Zombie* theBoss)
{
    // his clocks run half again as fast
    if (theBoss->mZombieAge % 2 != 0)
        return;
    for (int* aCounter : { &theBoss->mSummonCounter, &theBoss->mBossBungeeCounter, &theBoss->mBossStompCounter, &theBoss->mBossHeadCounter })
        if (*aCounter > 0)
            --*aCounter;
}

void Moon_BossSpawn(Zombie* theBoss)
{
    enum Kind { PLAIN, SKELETON, VAMPIRE, KNIGHT };
    struct Pick { ZombieType mType; Kind mKind; };
    static const Pick kStart[] = { { ZombieType::ZOMBIE_TRAFFIC_CONE, PLAIN }, { ZombieType::ZOMBIE_NEWSPAPER, PLAIN }, { ZombieType::ZOMBIE_NORMAL, SKELETON } };
    static const Pick kMiddle[] = { { ZombieType::ZOMBIE_PAIL, PLAIN }, { ZombieType::ZOMBIE_DOOR, PLAIN }, { ZombieType::ZOMBIE_LADDER, PLAIN },
        { ZombieType::ZOMBIE_NORMAL, SKELETON }, { ZombieType::ZOMBIE_NORMAL, VAMPIRE } };
    static const Pick kEnd[] = { { ZombieType::ZOMBIE_PAIL, PLAIN }, { ZombieType::ZOMBIE_FOOTBALL, PLAIN }, { ZombieType::ZOMBIE_JACK_IN_THE_BOX, PLAIN },
        { ZombieType::ZOMBIE_POGO, PLAIN }, { ZombieType::ZOMBIE_CATAPULT, PLAIN }, { ZombieType::ZOMBIE_NORMAL, VAMPIRE }, { ZombieType::ZOMBIE_NORMAL, KNIGHT },
        { ZombieType::ZOMBIE_GARGANTUAR, PLAIN } };
    for (int i = 0; i < 2; i++)
    {
        Pick aPick;
        if (theBoss->mZombieAge < 4000)
            aPick = kStart[Rand(static_cast<int>(std::size(kStart)))];
        else if (theBoss->mZombieAge < 9000)
            aPick = kMiddle[Rand(static_cast<int>(std::size(kMiddle)))];
        else   // (no Gargantuar in the top lane, like the real Dr. Zomboss, and none as the second one)
            aPick = kEnd[Rand(static_cast<int>(std::size(kEnd)) - (theBoss->mTargetRow == 0 || i > 0 ? 1 : 0))];
        Zombie* aZombie = theBoss->mBoard->AddZombieInRow(aPick.mType, theBoss->mTargetRow, 0);
        if (aZombie == nullptr)
            return;
        if (aPick.mKind == SKELETON)
            Skeleton_Make(aZombie);
        else if (aPick.mKind == VAMPIRE)
            Vampire_Make(aZombie);
        else if (aPick.mKind == KNIGHT)
            PhantomKnight_Make(aZombie);
        aZombie->mPosX = theBoss->mPosX + 600.0f + i * 55.0f;
        if (aPick.mType == ZombieType::ZOMBIE_GARGANTUAR)
            return;   // he's enough
    }
}

// The blood moon comes up again and again while he's there, more often once he's badly hurt
static void UpdateBossMoons(Board* theBoard)
{
    if (!Cheats_MoonBoss() || gMoonAge >= 0 || theBoard->mLevelAwardSpawned)
        return;
    Zombie* aBoss = theBoard->GetBossZombie();
    if (aBoss == nullptr || aBoss->IsDeadOrDying() || aBoss->mBodyHealth <= 1)
        return;
    int aEvery = aBoss->mBossMode == 0 ? 3500 : aBoss->mBossMode == 1 ? 2800 : 2000;
    if (aBoss->mZombieAge > 1500 && aBoss->mZombieAge % aEvery == 0)
        Moon_Rise(theBoard);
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
    UpdateBossMoons(theBoard);   // v4.68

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
    else if (gMoonAge == MOON_RISE_TICKS + RedTicks())
        RefreshSpeeds(theBoard);   // back to normal
    else if (Moon_BloodMoonUp(theBoard) && gMoonAge % 50 == 0)
        RefreshSpeeds(theBoard);   // zombies that came in while it's up
    if (gMoonAge >= MOON_RISE_TICKS + RedTicks() + MOON_FADE_TICKS)
        gMoonAge = -1;
}

// 0 to 1: it fades in as it rises and out again at the end
static float MoonShows()
{
    float aUp = gMoonAge / static_cast<float>(MOON_RISE_TICKS);
    float aLeft = (MOON_RISE_TICKS + RedTicks() + MOON_FADE_TICKS - gMoonAge) / static_cast<float>(MOON_FADE_TICKS);
    return std::clamp(std::min(aUp, aLeft), 0.0f, 1.0f);
}

int Moon_FogAt(const Board* theBoard, float x, float y, int theFog, float& theRed)
{
    if (theBoard != gMoonBoard || gMoonAge < 0 || !AbandonedDave_BigMoon())
        return theFog;
    theRed = MoonShows();
    float aFar = std::hypot(x - BIG_MOON_X, y - BIG_MOON_Y);
    float aClear = std::clamp((BIG_MOON_LIGHT - aFar) / 90.0f, 0.0f, 1.0f);
    return static_cast<int>(theFog * (1.0f - 0.9f * aClear * theRed));
}

void Moon_DrawGround(Board* theBoard, Graphics* g)
{
    if (theBoard != gMoonBoard || gMoonAge < 0 || !OnTheMoon())
        return;
    float aUp = std::min(1.0f, gMoonAge / static_cast<float>(MOON_RISE_TICKS));
    float aShow = MoonShows();
    float aPulse = 0.5f + 0.5f * std::sin(gMoonAge * 0.08f);

    Graphics aG(*g);
    aG.SetColor(Color(130, 0, 0, static_cast<int>(((AbandonedDave_BigMoon() ? 90.0f : 60.0f) + 30.0f * aPulse) * aShow)));
    aG.FillRect(-BOARD_OFFSET, 0, 1400 + BOARD_OFFSET, 600);
    if (Image* aMoon = ModArt_Get("blood_moon"))
    {
        aG.SetColorizeImages(true);
        aG.SetColor(Color(255, 255, 255, static_cast<int>(200.0f * aShow)));   // the lawn shows through a little
        if (AbandonedDave_BigMoon())   // v5.10 (Bubba): "bigger bloon moons"
            PvzpDrawImageScaledF(&aG, aMoon, BIG_MOON_X - aMoon->GetWidth() * 0.9f, BIG_MOON_Y - aMoon->GetHeight() * 0.9f + 90.0f * (1.0f - aUp), 1.8f, 1.8f);
        else
            aG.DrawImage(aMoon, MOON_CENTER_X - aMoon->GetWidth() / 2, MOON_CENTER_Y - aMoon->GetHeight() / 2 + static_cast<int>(60.0f * (1.0f - aUp)));
        aG.SetColorizeImages(false);
    }
}
