// PvZ 1.5 (v4.46): the Lume-shroom. See LumeShroom.h. Numbers but the 6 seconds are guesses.
#include "LumeShroom.h"
#include "Board.h"
#include "Coin.h"
#include "Families.h"
#include "MegaGatling.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include <algorithm>
#include <cmath>

using namespace Sexy;

static const int SHINE_TICKS = 600;            // 6 seconds (Bubba)
static const int FOOD_TICKS = 800;             // Plant Food: his timer starts over, and 2 seconds more (Bubba, v4.51)
static const int FADE_TICKS = 60;              // the end of them
static const float LIGHT_RADIUS = 250.0f;      // about 3 tiles each way
static const int NUM_FRAMES = 12;
static const float ART_PAD = 10.0f;            // empty room under his feet in the pictures (PAD in gen_lume_shroom.py)

// Plant::mLumeTicks: how long he has been shining. Below 0 = Plant Food: he shines over the whole lawn, for that much longer.

bool LumeShroom_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_LUME_SHROOM);
}

float LumeShroom_Power(const Plant* thePlant)
{
    if (thePlant->mDead || thePlant->mIsAsleep || thePlant->mBoard == nullptr || !LumeShroom_Is(thePlant))
        return 0.0f;
    int aLeft = thePlant->mLumeTicks < 0 ? -thePlant->mLumeTicks : SHINE_TICKS - thePlant->mLumeTicks;
    return std::clamp(static_cast<float>(aLeft) / FADE_TICKS, 0.0f, 1.0f);
}

int LumeShroom_TicksLeft(const Plant* thePlant)
{
    return thePlant->mLumeTicks < 0 ? -thePlant->mLumeTicks : SHINE_TICKS - thePlant->mLumeTicks;   // v4.52; Plant Food counts up to 0
}

bool LumeShroom_WholeLawn(const Plant* thePlant)
{
    return thePlant->mLumeTicks < 0;
}

int LumeShroom_FogSize(const Plant* thePlant)
{
    if (LumeShroom_Power(thePlant) <= 0.0f)
        return 0;
    return LumeShroom_WholeLawn(thePlant) ? LawnCols() + LawnRows() : 5;
}

void LumeShroom_Update(Plant* thePlant)
{
    Board* aBoard = thePlant->mBoard;
    if (aBoard == nullptr || thePlant->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    if (Family_IsBoosted(thePlant) && aBoard->mMainCounter % 2 == 0)
        return;   // with an Enlighten-mint he lasts twice as long
    if (thePlant->mEndless && thePlant->mLumeTicks > 0)
        return;   // v4.95: Sandbox's DEBUG tab: he never runs out
    if (thePlant->mLumeTicks == 0)
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_CHIME);
    thePlant->mLumeTicks++;
    if (thePlant->mEndless && thePlant->mLumeTicks == 0)
        thePlant->mLumeTicks = 1;   // his Plant Food is over, he shines on
    else if (thePlant->mLumeTicks == 0 || thePlant->mLumeTicks >= SHINE_TICKS)   // 0 = the end of his Plant Food
        thePlant->Die();
}

void LumeShroom_PlantFood(Plant* thePlant)
{
    thePlant->mLumeTicks = -FOOD_TICKS;
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_CHIME);
}

// (his Plant Food's light also marks the zombie for good: no buffs, and the sun, even once the light is gone)
static bool InLight(Zombie* theZombie)
{
    if (theZombie->mMindControlled || theZombie->IsDeadOrDying())
        return false;
    Rect aRect = theZombie->GetZombieRect();
    float aX = aRect.mX + aRect.mWidth / 2.0f, aY = aRect.mY + aRect.mHeight / 2.0f;
    bool aLit = false;
    for (Plant* aPlant : theZombie->mBoard->mPlants)
    {
        if (LumeShroom_Power(aPlant) <= 0.0f || aPlant->mSandboxHypno)
            continue;
        if (LumeShroom_WholeLawn(aPlant))
            theZombie->mLumeMarked = aLit = true;
        else if (std::hypot(aX - (aPlant->mX + 40.0f), aY - (aPlant->mY + 40.0f)) <= LIGHT_RADIUS)
            aLit = true;
    }
    return aLit;
}

void LumeShroom_UpdateZombie(Zombie* theZombie)
{
    if (theZombie->mBoard == nullptr || !theZombie->IsOnBoard() || theZombie->IsDeadOrDying())
        return;   // a dying one keeps what he had, for the sun
    bool aShone = theZombie->mLumeShine;
    theZombie->mLumeShine = InLight(theZombie);
    bool aLit = theZombie->mLumeShine || (theZombie->mLumeMarked && !theZombie->mMindControlled);
    if (aLit == theZombie->mLumeLit)
    {
        if (aShone != theZombie->mLumeShine && theZombie->mVampire)
            theZombie->UpdateAnimSpeed();   // the light is gone: he walks again
        return;
    }
    theZombie->mLumeLit = aLit;
    if (theZombie->mZombiePhase == ZombiePhase::PHASE_NEWSPAPER_MAD || (theZombie->mZTDBoost & 1))
        theZombie->PickRandomSpeed();   // slow in the light, fast again out of it
    else
        theZombie->UpdateAnimSpeed();   // the Giga-Gladiantuar's roar
}

void LumeShroom_ZombieDied(Zombie* theZombie)
{
    if (!theZombie->mLumeLit || theZombie->mLumeSun || theZombie->mMindControlled || theZombie->mBoard->HasConveyorBeltSeedBank() ||
        theZombie->mApp->IsIZombieLevel())
        return;   // sun does nothing on a conveyor belt level
    theZombie->mLumeSun = true;
    Rect aRect = theZombie->GetZombieRect();
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_SPAWN_SUN);
    theZombie->mBoard->AddCoin(aRect.mX + aRect.mWidth / 2, aRect.mY + aRect.mHeight / 4, CoinType::COIN_SMALLSUN, CoinMotion::COIN_MOTION_COIN);
}

bool LumeShroom_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    static const char* kFrames[NUM_FRAMES] = { "lume_shroom_0", "lume_shroom_1", "lume_shroom_2", "lume_shroom_3", "lume_shroom_4", "lume_shroom_5",
        "lume_shroom_6", "lume_shroom_7", "lume_shroom_8", "lume_shroom_9", "lume_shroom_10", "lume_shroom_11" };
    int aCounter = static_cast<int>(thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41 + 100;
    if (thePlant->mIsAsleep)
    {
        // his asleep picture is dark already, so none of the gray that other sleeping plants get
        thePlant->mIsAsleep = false;
        bool aDrawn = MegaGatling_DrawPlantPicture(thePlant, g, theX, theY + ART_PAD, "lume_shroom_asleep");
        thePlant->mIsAsleep = true;
        return aDrawn;
    }

    float aPower = thePlant->IsInPlay() ? LumeShroom_Power(thePlant) : 0.0f;
    Image* aLight = aPower > 0.0f ? ModArt_Get("lume_light") : nullptr;
    if (aLight != nullptr)
    {
        float aRadius = (LumeShroom_WholeLawn(thePlant) ? 900.0f : LIGHT_RADIUS) + std::sin(aCounter * 0.07f) * 6.0f;
        Graphics aG(*g);
        aG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
        aG.SetColorizeImages(true);
        aG.SetColor(Color(255, 215, 110, static_cast<int>(95 * aPower)));
        aG.DrawImage(aLight, Rect(static_cast<int>(theX + 40.0f - aRadius), static_cast<int>(theY + 40.0f - aRadius), static_cast<int>(aRadius * 2), static_cast<int>(aRadius * 2)),
            Rect(0, 0, aLight->GetWidth(), aLight->GetHeight()));
    }
    return MegaGatling_DrawPlantPicture(thePlant, g, theX, theY + ART_PAD, kFrames[(aCounter / 9) % NUM_FRAMES]);
}
