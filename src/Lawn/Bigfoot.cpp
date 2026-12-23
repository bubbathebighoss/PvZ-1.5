// PvZ 1.5 (v4.45): the Bigfoot Zombie. See Bigfoot.h. Numbers are guesses.
#include "Bigfoot.h"
#include "Badges.h"
#include "Board.h"
#include "Cheats.h"
#include "Coin.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include <cmath>

using namespace Sexy;

bool DeepSea_DrawPictureZombie(Zombie* theZombie, Graphics* g, const char* theName, float theScale);   // DeepSea.cpp

static const int BIGFOOT_HEALTH = 3000;        // a Zombie Yeti has 1350
static const int LEAVES_AFTER_MIN = 2500;      // ticks until he turns around and runs home (a Yeti: 1500 to 2000)
static const int LEAVES_AFTER_MAX = 3200;
static const int LANE_WAIT_MIN = 350;          // ticks between two lane changes
static const int LANE_WAIT_MAX = 600;
static const int FIRST_WAVE = 6;               // he comes in one wave of these, picked each game
static const int LAST_WAVE = 14;
static const int NUM_FRAMES = 12;
static const float LOOP_DISTANCE = 30.0f;      // his picture loops once in this many px, so he stands still when he's stopped

void Bigfoot_Make(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mBigfoot = 1;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = BIGFOOT_HEALTH;
    theZombie->mPhaseCounter = RandRangeInt(LEAVES_AFTER_MIN, LEAVES_AFTER_MAX);
    theZombie->mBigfootTimer = RandRangeInt(LANE_WAIT_MIN, LANE_WAIT_MAX);
}

void Bigfoot_OnWave(Board* theBoard, int theWave)
{
    if (!Cheats_ForestReplay4(theBoard->mApp))
        return;
    int aWave = FIRST_WAVE + static_cast<int>(static_cast<unsigned int>(theBoard->mBoardRandSeed) % (LAST_WAVE - FIRST_WAVE + 1));
    if (theWave != aWave)
        return;
    Bigfoot_Make(theBoard->AddZombieInRow(ZombieType::ZOMBIE_YETI, theBoard->PickRowForNewZombie(ZombieType::ZOMBIE_YETI), theWave));
}

// He can only step into a lane that's the same kind of ground
static bool LaneOpen(Zombie* theZombie, int theRow)
{
    Board* aBoard = theZombie->mBoard;
    return aBoard->RowCanHaveZombies(theRow) &&
        (aBoard->mPlantRow[theRow] == PlantRowType::PLANTROW_POOL) == (aBoard->mPlantRow[theZombie->mRow] == PlantRowType::PLANTROW_POOL);
}

void Bigfoot_Update(Zombie* theZombie)
{
    if (theZombie->mBoard == nullptr || !theZombie->IsOnBoard() || theZombie->mApp->IsIZombieLevel() || theZombie->IsDeadOrDying() ||
        !theZombie->mHasHead || theZombie->IsImmobilizied() || theZombie->mZombieHeight != ZombieHeight::HEIGHT_ZOMBIE_NORMAL ||
        theZombie->mPosX > 760.0f + LawnExtra() || theZombie->mPosX < 60.0f)
        return;   // not before he's on the lawn, and not at the front door
    if (theZombie->mZombiePhase != ZombiePhase::PHASE_ZOMBIE_NORMAL && theZombie->mZombiePhase != ZombiePhase::PHASE_YETI_RUNNING)
        return;
    if (theZombie->mBigfootTimer > 0 && --theZombie->mBigfootTimer > 0)
        return;
    theZombie->mBigfootTimer = RandRangeInt(LANE_WAIT_MIN, LANE_WAIT_MAX);
    bool aUp = LaneOpen(theZombie, theZombie->mRow - 1), aDown = LaneOpen(theZombie, theZombie->mRow + 1);
    if (!aUp && !aDown)
        return;
    if (theZombie->mIsEating)
        theZombie->StopEating();
    int aStep = aUp && aDown ? (Rand(2) == 0 ? -1 : 1) : (aUp ? -1 : 1);
    theZombie->SetRow(theZombie->mRow + aStep);   // UpdateZombiePosition walks him over
}

void Bigfoot_DropGems(Zombie* theZombie, int theX, int theY)
{
    Badges_Give(theZombie->mApp, BADGE_BIG_PAYDAY);   // v4.55
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_SPAWN_SUN);
    for (int i = 1; i <= NUM_BIGFOOT_GEMS; i++)
    {
        // each one is a diamond underneath, so it's worth $1000
        if (Coin* aGem = theZombie->mBoard->AddCoin(theX - 5 - i * 10, theY, CoinType::COIN_DIAMOND, CoinMotion::COIN_MOTION_COIN))
            aGem->mGemKind = i;
    }
}

const char* Bigfoot_GemArt(int theKind)
{
    static const char* kGems[NUM_BIGFOOT_GEMS] = { "gem_ruby", "gem_emerald", "gem_sapphire", "gem_topaz", "gem_amethyst" };
    return theKind >= 1 && theKind <= NUM_BIGFOOT_GEMS ? kGems[theKind - 1] : nullptr;
}

bool Bigfoot_DrawZombie(Zombie* theZombie, Graphics* g)
{
    static const char* kFrames[NUM_FRAMES] = { "bigfoot_0", "bigfoot_1", "bigfoot_2", "bigfoot_3", "bigfoot_4", "bigfoot_5",
        "bigfoot_6", "bigfoot_7", "bigfoot_8", "bigfoot_9", "bigfoot_10", "bigfoot_11" };
    int aFrame = theZombie->IsOnBoard() ? static_cast<int>(std::floor(std::fabs(theZombie->mPosX - 1000.0f) * NUM_FRAMES / LOOP_DISTANCE)) :
        static_cast<int>(theZombie->mApp->mAppCounter / 9);   // the Almanac
    if (theZombie->IsOnBoard() && theZombie->mIsEating && !theZombie->IsImmobilizied())
        aFrame = theZombie->mZombieAge / 5;
    Graphics aBodyG(*g);
    if (theZombie->mZombiePhase == ZombiePhase::PHASE_RISING_FROM_GRAVE)
        aBodyG.ClipRect(-100, -200, 400, 324);   // nothing below his feet while he comes up
    return DeepSea_DrawPictureZombie(theZombie, &aBodyG, kFrames[aFrame % NUM_FRAMES], 1.0f);
}
