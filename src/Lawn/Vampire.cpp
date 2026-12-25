// PvZ 1.5 (v4.50): the Vampire Zombie. See Vampire.h. Numbers are guesses.
#include "Vampire.h"
#include "Badges.h"
#include "Board.h"
#include "Cheats.h"
#include "LightsOut.h"
#include "Plant.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include <algorithm>
#include <cmath>

using namespace Sexy;

bool DeepSea_DrawPictureZombie(Zombie* theZombie, Graphics* g, const char* theName, float theScale);   // DeepSea.cpp

static const int VAMPIRE_HEALTH = 600;        // a Basic Zombie has 270
static const int VAMPIRE_FIRST_WAVE = 2;      // from the third wave on
static const int VAMPIRE_CHANCE = 15;         // % of the Moon's Basic Zombies
static const int HEAL_BITE = 1;               // each bite: about 25 health a second
static const int HEAL_PLANT = 150;            // and this for finishing a plant
static const int BURN_TICKS = 2;              // the light takes 1 health every so many ticks: 8 seconds from full health to ash
static const int NUM_FRAMES = 10;
static const float LOOP_DISTANCE = 23.0f;     // his picture loops once in this many px, like the Hunter Zombie's

void Vampire_Make(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mVampire = 1;
    theZombie->mVampireTimer = 0;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = VAMPIRE_HEALTH;
}

void Vampire_OnZombieInit(Zombie* theZombie)
{
    if (Cheats_MoonLevel() < 1 || theZombie->mZombieType != ZombieType::ZOMBIE_NORMAL || theZombie->mFromWave < VAMPIRE_FIRST_WAVE)
        return;
    if (Sexy::Rand(100) < VAMPIRE_CHANCE)
        Vampire_Make(theZombie);
}

// Is the sun out? Not the same as "mushrooms sleep": the Fusion Lab and the day puzzles keep them awake in broad daylight
static bool Daylight(Board* theBoard)
{
    int aWeather = Cheats_SandboxWeather();
    return !theBoard->StageIsNight() && !Cheats_SkyStorm() && aWeather != WEATHER_STORM && aWeather != WEATHER_LIGHTNING && aWeather != WEATHER_STORMY_NIGHT &&
        !LightsOut_Active() && !Cheats_IsZombieLab() && !Cheats_IsLabMap();   // the lab is indoors
}

bool Vampire_Burning(Zombie* theZombie)
{
    return theZombie->mVampire != 0 && theZombie->mBoard != nullptr && theZombie->IsOnBoard() && !theZombie->IsDeadOrDying() &&
        (theZombie->mMindControlled || theZombie->mPosX <= 720.0f + LawnExtra()) && (theZombie->mLumeShine || Daylight(theZombie->mBoard));
}

void Vampire_Update(Zombie* theZombie)
{
    if (theZombie->mApp->mGameScene != GameScenes::SCENE_PLAYING || !Vampire_Burning(theZombie))
        return;
    if (theZombie->mVampireTimer++ % 150 == 0)
        theZombie->mApp->PlayFoley(FoleyType::FOLEY_IGNITE);
    if (theZombie->mVampireTimer % BURN_TICKS == 0)
        theZombie->mBodyHealth--;
    // a third of his health left: other zombies lose their head there, he goes up in ash
    if (theZombie->mBodyHealth <= theZombie->mBodyMaxHealth / 3)
        theZombie->ApplyBurn();
}

bool Vampire_EatPlant(Zombie* theZombie, Plant* thePlant)
{
    if (Vampire_Burning(theZombie))
    {
        if (theZombie->mIsEating)
            theZombie->StopEating();   // v4.51 (Bubba): he stands there and covers his face
        return true;
    }
    if (!theZombie->mVampire || thePlant->mSeedType != SeedType::SEED_GARLIC || theZombie->mBoard->GetLadderAt(thePlant->mPlantCol, thePlant->mRow))
        return false;   // up a ladder he goes right over it
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_YUCK);
    if (!Cheats_IsSandbox())
        Badges_Give(theZombie->mApp, BADGE_GARLIC_BREATH);   // v4.55
    theZombie->ApplyBurn();
    return true;
}

void Vampire_Bite(Zombie* theZombie, bool thePlantDied)
{
    if (!theZombie->mVampire || theZombie->IsDeadOrDying() || !theZombie->mHasHead)
        return;
    theZombie->mBodyHealth = std::min(theZombie->mBodyHealth + HEAL_BITE + (thePlantDied ? HEAL_PLANT : 0), theZombie->mBodyMaxHealth);
}

bool Vampire_DrawZombie(Zombie* theZombie, Graphics* g)
{
    static const char* kFrames[NUM_FRAMES] = { "vampire_0", "vampire_1", "vampire_2", "vampire_3", "vampire_4",
        "vampire_5", "vampire_6", "vampire_7", "vampire_8", "vampire_9" };
    int aFrame;
    const char* aCover = nullptr;
    if (Vampire_Burning(theZombie))
        aCover = theZombie->mZombieAge / 8 % 2 ? "vampire_cover_1" : "vampire_cover_0";   // v4.51: his hands over his eyes, shaking
    if (!theZombie->IsOnBoard())
        aFrame = static_cast<int>(theZombie->mApp->mAppCounter / 10);   // the Almanac
    else if (theZombie->mIsEating && !theZombie->IsImmobilizied())
        aFrame = theZombie->mZombieAge / 6;
    else
        aFrame = static_cast<int>(std::floor(-theZombie->mPosX * NUM_FRAMES / LOOP_DISTANCE));
    aFrame = ((aFrame % NUM_FRAMES) + NUM_FRAMES) % NUM_FRAMES;

    Graphics aG(*g);
    if (theZombie->mZombiePhase == ZombiePhase::PHASE_RISING_FROM_GRAVE)
        aG.ClipRect(-100, -200, 400, 324);   // nothing below his feet while he comes out of the ground
    return DeepSea_DrawPictureZombie(theZombie, &aG, aCover != nullptr ? aCover : kFrames[aFrame], 1.0f);
}
