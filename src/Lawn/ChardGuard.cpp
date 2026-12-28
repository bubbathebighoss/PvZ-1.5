#include "ChardGuard.h"
#include "Board.h"
#include "Football.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "Zombie.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpParticle.h"
#include <algorithm>
#include <cmath>

using namespace Sexy;

static const int SWING_TICKS = 50;             // between two throws
static const int NOTICE_RANGE = 35;            // a zombie this close in front of him sets him off (before it can bite)
static const int THROW_RANGE = 90;             // and he throws everyone this close
static const float FLING_DISTANCE = 240.0f;    // three tiles (Bubba)
static const float FLING_MAX_X = 840.0f;       // not much past the edge of the screen
static const float FLING_MAX_SWIM_X = 620.0f;  // Snorkel and Dolphin Rider Zombies stay in the pool
static const int FLING_TICKS = 120;            // long enough in the air to answer with a Blover
static const float FLING_HEIGHT = 110.0f;
static const float BLOWN_SPEED = 10.0f;        // like a Balloon Zombie

bool ChardGuard_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_CHARD_GUARD);
}

const char* ChardGuard_Art(const Plant* thePlant)
{
    static const char* kArt[CHARD_LEAVES + 1] = { "chard_guard_0", "chard_guard_1", "chard_guard_2", "chard_guard_3" };
    // v4.43: Bubba's animation, 12 frames for each number of leaves
#define CHARD_MOVE(n) { "chard_guard_move_" #n "_0", "chard_guard_move_" #n "_1", "chard_guard_move_" #n "_2", "chard_guard_move_" #n "_3", \
        "chard_guard_move_" #n "_4", "chard_guard_move_" #n "_5", "chard_guard_move_" #n "_6", "chard_guard_move_" #n "_7", \
        "chard_guard_move_" #n "_8", "chard_guard_move_" #n "_9", "chard_guard_move_" #n "_10", "chard_guard_move_" #n "_11" }
    static const char* kMove[CHARD_LEAVES + 1][12] = { CHARD_MOVE(0), CHARD_MOVE(1), CHARD_MOVE(2), CHARD_MOVE(3) };
#undef CHARD_MOVE
    int aLeaves = std::clamp(thePlant->mChardLeaves, 0, CHARD_LEAVES);
    int aCounter = static_cast<int>(thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41 + 100;
    const char* aName = kMove[aLeaves][(aCounter / 13) % 12];
    return ModArt_Get(aName) != nullptr ? aName : kArt[aLeaves];
}

float ChardGuard_Lean(const Plant* thePlant)
{
    if (!ChardGuard_Is(thePlant) || thePlant->mStateCountdown <= 0)
        return 0.0f;
    return sinf(3.14159f * std::min(thePlant->mStateCountdown, SWING_TICKS) / SWING_TICKS) * 9.0f;
}

bool ChardGuard_NeedsAid(const Plant* thePlant)
{
    return ChardGuard_Is(thePlant) && (thePlant->mChardLeaves < CHARD_LEAVES || thePlant->mPlantHealth < thePlant->mPlantMaxHealth * 2 / 3);
}

// Gargantuars, machines and bosses are too heavy; flying, digging and jumping zombies can't be reached
bool ChardGuard_CanThrow(const Plant* thePlant, Zombie* theZombie, bool theHeavyToo)
{
    return theZombie->mRow == thePlant->mRow && ChardGuard_CanBeMoved(thePlant, theZombie, theHeavyToo);
}

bool ChardGuard_CanBeMoved(const Plant* thePlant, Zombie* theZombie, bool theHeavyToo)
{
    if (theZombie->mDead || theZombie->IsDeadOrDying() || !theZombie->IsOnBoard())
        return false;
    if (theZombie->mMindControlled != thePlant->mSandboxHypno)   // his own side is left alone
        return false;
    if (theZombie->mChardFling > 0 || theZombie->mBlowPush != 0 || theZombie->mBlowingAway || theZombie->mKelpPull > 0 || theZombie->mSurfJump > 0 || theZombie->IsFlying() ||
        theZombie->mZombieHeight != ZombieHeight::HEIGHT_ZOMBIE_NORMAL)
        return false;
    switch (theZombie->mZombieType)
    {
    case ZombieType::ZOMBIE_GARGANTUAR:
    case ZombieType::ZOMBIE_REDEYE_GARGANTUAR:
    case ZombieType::ZOMBIE_ZAMBONI:
        if (theHeavyToo && theZombie->mZombiePhase != ZombiePhase::PHASE_GARGANTUAR_SMASHING && theZombie->mZombiePhase != ZombiePhase::PHASE_GARGANTUAR_THROWING)
            break;   // v4.94: a Blovepeater's wind
        return false;
    case ZombieType::ZOMBIE_CATAPULT:
    case ZombieType::ZOMBIE_BOBSLED:
    case ZombieType::ZOMBIE_BUNGEE:
    case ZombieType::ZOMBIE_BOSS:
        return false;
    default:
        break;
    }
    if (theZombie->mScarecrow == 2 || theZombie->mPhantom == 2)
        return false;   // v4.61: a crow; v4.63: a ghost
    if (theZombie->mGladiantuar != 0 || theZombie->mPoseidon != 0 || theZombie->mFootball == FB_MECH || theZombie->mFootball == FB_BALL ||
        theZombie->mSkyDragon || theZombie->mSkyCarrier || theZombie->mSkyAttacker || theZombie->mSkyFall > 0 || theZombie->mSkyParachute ||
        theZombie->mSandboxJetpack)
        return false;
    switch (theZombie->mZombiePhase)
    {
    case ZombiePhase::PHASE_RISING_FROM_GRAVE:
    case ZombiePhase::PHASE_POLEVAULTER_IN_VAULT:
    case ZombiePhase::PHASE_JACK_IN_THE_BOX_POPPING:
    case ZombiePhase::PHASE_DIGGER_TUNNELING:
    case ZombiePhase::PHASE_DIGGER_RISING:
    case ZombiePhase::PHASE_DIGGER_TUNNELING_PAUSE_WITHOUT_AXE:
    case ZombiePhase::PHASE_DIGGER_RISE_WITHOUT_AXE:
    case ZombiePhase::PHASE_DANCER_RISING:
    case ZombiePhase::PHASE_DOLPHIN_INTO_POOL:
    case ZombiePhase::PHASE_DOLPHIN_IN_JUMP:
    case ZombiePhase::PHASE_SNORKEL_INTO_POOL:
    case ZombiePhase::PHASE_IMP_GETTING_THROWN:
    case ZombiePhase::PHASE_IMP_LANDING:
    case ZombiePhase::PHASE_LADDER_PLACING:
    case ZombiePhase::PHASE_SQUASH_PRE_LAUNCH:
    case ZombiePhase::PHASE_SQUASH_RISING:
    case ZombiePhase::PHASE_SQUASH_FALLING:
    case ZombiePhase::PHASE_SQUASH_DONE_FALLING:
        return false;
    default:
        return true;
    }
}

static bool InReach(const Plant* thePlant, Zombie* theZombie, int theRange)
{
    Rect aRect = theZombie->GetZombieRect();
    if (thePlant->mSandboxHypno)   // the zombies' own Chard Guard: hypnotized zombies come from the left
        return aRect.mX + aRect.mWidth >= thePlant->mX - theRange && aRect.mX <= thePlant->mX + 70;
    return aRect.mX <= thePlant->mX + 80 + theRange && aRect.mX + aRect.mWidth >= thePlant->mX + 10;
}

static void Throw(const Plant* thePlant, Zombie* theZombie)
{
    if (theZombie->mIsEating)
        theZombie->StopEating();
    bool aSwimmer = theZombie->mInPool &&
        (theZombie->mZombieType == ZombieType::ZOMBIE_SNORKEL || theZombie->mZombieType == ZombieType::ZOMBIE_DOLPHIN_RIDER);
    float aToX = thePlant->mSandboxHypno ? theZombie->mPosX - FLING_DISTANCE :
        std::max(theZombie->mPosX, std::min(theZombie->mPosX + FLING_DISTANCE, (aSwimmer ? FLING_MAX_SWIM_X : FLING_MAX_X) + LawnExtra()));
    theZombie->mChardFling = FLING_TICKS;
    theZombie->mChardSpeed = (aToX - theZombie->mPosX) / FLING_TICKS;
    theZombie->mChardLift = 0.0f;
}

// Throws every zombie in range; false = there was nobody he could throw
static bool Swing(Plant* thePlant, int theRange)
{
    bool aAny = false;
    for (Zombie* aZombie : thePlant->mBoard->mZombies)
    {
        if (!ChardGuard_CanThrow(thePlant, aZombie) || !InReach(thePlant, aZombie, theRange))
            continue;
        Throw(thePlant, aZombie);
        aAny = true;
    }
    if (aAny)
    {
        thePlant->mStateCountdown = SWING_TICKS;
        thePlant->mApp->PlaySample(SOUND_SWING);
        thePlant->mApp->PlaySample(SOUND_BONK);
    }
    return aAny;
}

void ChardGuard_Update(Plant* thePlant)
{
    if (!ChardGuard_Is(thePlant) || thePlant->mChardLeaves <= 0 || thePlant->mStateCountdown > 0)
        return;
    bool aNear = false;
    for (Zombie* aZombie : thePlant->mBoard->mZombies)
        if (ChardGuard_CanThrow(thePlant, aZombie) && InReach(thePlant, aZombie, NOTICE_RANGE))
            aNear = true;
    if (aNear && Swing(thePlant, THROW_RANGE))
        thePlant->mChardLeaves--;
}

void ChardGuard_PlantFood(Plant* thePlant)
{
    thePlant->mChardLeaves = CHARD_LEAVES;
    thePlant->mPlantHealth = thePlant->mPlantMaxHealth * 2;   // armor, like a Wall-nut
    Swing(thePlant, 1000);
}

static bool BloverBlowing(Board* theBoard)
{
    for (Plant* aPlant : theBoard->mPlants)
        if (!aPlant->mDead && aPlant->mSeedType == SeedType::SEED_BLOVER && aPlant->mState == PlantState::STATE_DOINGSPECIAL)
            return true;
    return false;
}

// The arc is added on top of the zombie's own height and given back as it lands (even if it dies in the air)
void ChardGuard_UpdateFling(Zombie* theZombie)
{
    if (!theZombie->mBlowingAway && !theZombie->mMindControlled && !theZombie->IsDeadOrDying() && BloverBlowing(theZombie->mBoard))
        theZombie->mBlowingAway = true;
    if (theZombie->mBlowingAway && !theZombie->IsDeadOrDying())
    {
        theZombie->mPosX += BLOWN_SPEED;   // stays up, all the way off the lawn
        if (theZombie->mPosX > 850.0f + LawnExtra())
            theZombie->DieWithLoot();
        return;
    }

    theZombie->mChardFling--;
    float aLift = sinf(3.14159f * theZombie->mChardFling / FLING_TICKS) * FLING_HEIGHT;
    if (theZombie->mChardFling <= 0)
        aLift = 0.0f;
    theZombie->mAltitude += aLift - theZombie->mChardLift;
    theZombie->mChardLift = aLift;
    theZombie->mPosX += theZombie->mChardSpeed;
    if (theZombie->mZombieHeight == ZombieHeight::HEIGHT_ZOMBIE_NORMAL)
        theZombie->mPosY = theZombie->GetPosYBasedOnRow(theZombie->mRow);   // up or down the roof's slope
    if (theZombie->mChardFling == 0 && !theZombie->IsDeadOrDying())
    {
        if (theZombie->mInPool)
            theZombie->PoolSplash(false);
        else
            theZombie->mApp->PlayFoley(FoleyType::FOLEY_THUMP);
    }
}
