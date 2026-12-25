// PvZ 1.5 (v3.46): Bubba's Football Mech boss fight (BOSS FIGHTS page, CHALLENGE_FOOTBALL_MECH, the 1-9 day lawn).
// No waves. You get FMECH_PREP ticks and FMECH_START_SUN to get ready, then the mech walks in to the middle lane and
// fights from FMECH_STAND_X. He is a big steel-tinted Football Zombie with Football::mFootball = FB_MECH; his normal
// update is skipped (FootballMech_UpdateZombie). Every few seconds he picks one of his three moves (Bubba's):
//   charge:   moves to the lane with the most plants, runs at the first plant there, hits it for FMECH_CHARGE_DAMAGE and
//             is knocked out (stars, can't move) for FMECH_KO_TICKS, then walks back.
//   football: throws a football at a plant for FMECH_BALL_DAMAGE. The ball (a ZOMBIE_NORMAL with FB_BALL, 100 health, drawn
//             as a ball) lies there, and 1 All-Star and 2 Football Zombies come in that lane to go for it. A football zombie
//             that reaches it picks it up and throws it at the next plant ahead every FMECH_CARRY_THROW ticks, over and
//             over, until the ball is killed. Only one ball at a time.
//   spawn:    calls 1 Football Zombie (2 below half health) at the right edge.
// Beating him knocks out every other zombie and wins (like Giga Poseidon). The ball's / mech's numbers are guesses.
// The ball's fields: mFootballState = BALL_*, mGladCount = the carrier's ZombieID, mGladTimer = throw / flight ticks,
// mGladFromY = where a flight started (Y), mVelX = flight speed, mFootballTimer = the PlantID it's flying at.
// The mech's: mGladPhase 1/2, mGladAction = MECH_*, mGladTimer, mGladCount = ticks until he can charge again, mGladFromY.
#include "Football.h"
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "Cheats.h"
#include "ModArt.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/Reanimator.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpParticle.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include "graphics/Font.h"
#include <algorithm>
#include <vector>
#include <cmath>
#include <string>
#include <format>

using namespace Sexy;

static constexpr int   FMECH_PREP = 4000;            // 40 seconds to get ready
static constexpr int   FMECH_START_SUN = 600;
static constexpr int   FMECH_HP = 8000;              // plus his 1400 helmet (a guess)
static constexpr float FMECH_SCALE = 1.5f;
static constexpr float FMECH_STAND_X = 640.0f;
static constexpr float FMECH_WALK_SPEED = 1.2f;
static constexpr float FMECH_CHARGE_SPEED = 4.0f;
static constexpr int   FMECH_CHARGE_DAMAGE = 1800;
static constexpr int   FMECH_KO_TICKS = 500;
static constexpr int   FMECH_CHARGE_WAIT = 1500;     // at most one charge every 15 s
static constexpr int   FMECH_BALL_DAMAGE = 300;
static constexpr int   FMECH_BALL_HP = 100;
static constexpr int   FMECH_BALL_FLY = 55;
static constexpr int   FMECH_CARRY_FIRST = 250;
static constexpr int   FMECH_CARRY_THROW = 400;

enum { MECH_ENTER = 0, MECH_IDLE, MECH_LANE, MECH_CHARGE, MECH_KO, MECH_BACK, MECH_THROW, MECH_SPAWN };
enum { BALL_LYING = 0, BALL_CARRIED, BALL_FLYING };

static Board* gMechBoard = nullptr;
static int    gMechClock = 0;
static bool   gMechCame = false;
static bool   gMechDown = false;

static bool MechLevel()
{
    return Cheats_IsFootballMech();
}

void FootballMech_OnInitLevel(Board* theBoard)
{
    gMechBoard = theBoard;
    gMechClock = 0;
    gMechCame = false;
    gMechDown = false;
}

bool FootballMech_IsMech(Zombie* theZombie)
{
    return theZombie != nullptr && theZombie->mFootball == FB_MECH;
}

bool FootballMech_IsBall(Zombie* theZombie)
{
    return theZombie != nullptr && theZombie->mFootball == FB_BALL;
}

bool FootballMech_Untouchable(Zombie* theZombie)
{
    return FootballMech_IsBall(theZombie) && theZombie->mFootballState == BALL_FLYING;
}

static Zombie* FindMech(Board* theBoard)
{
    for (Zombie* aZombie : theBoard->mZombies)
        if (!aZombie->mDead && aZombie->mFootball == FB_MECH)
            return aZombie;
    return nullptr;
}

static Zombie* FindBall(Board* theBoard)
{
    for (Zombie* aZombie : theBoard->mZombies)
        if (!aZombie->mDead && aZombie->mFootball == FB_BALL && !aZombie->IsDeadOrDying())
            return aZombie;
    return nullptr;
}

static bool TargetPlant(Plant* thePlant)
{
    return thePlant != nullptr && !thePlant->mDead && !thePlant->NotOnGround() && !thePlant->mSandboxHypno;
}

// ---- the mech's animations ----------------------------------------------------------------------------------------
static void PlayIdle(Zombie* theMech)
{
    Reanimation* aBody = theMech->mApp->ReanimationTryToGet(theMech->mBodyReanimID);
    if (aBody == nullptr)
        return;
    if (aBody->TrackExists("anim_idle"))
        theMech->PlayZombieReanim("anim_idle", ReanimLoopType::REANIM_LOOP, 20, 10.0f);
    else
        theMech->PlayZombieReanim("anim_walk", ReanimLoopType::REANIM_LOOP, 20, 3.0f);
}

static void PlayWalk(Zombie* theMech, float theRate)
{
    theMech->PlayZombieReanim("anim_walk", ReanimLoopType::REANIM_LOOP, 20, theRate);
}

static void StartIdle(Zombie* theMech)
{
    theMech->mGladAction = MECH_IDLE;
    theMech->mGladTimer = theMech->mGladPhase >= 2 ? 450 + Sexy::Rand(150) : 600 + Sexy::Rand(200);
    PlayIdle(theMech);
}

static void MakeMech(Zombie* theZombie)
{
    theZombie->mFootball = FB_MECH;
    theZombie->mGladPhase = 1;
    theZombie->mGladAction = MECH_ENTER;
    theZombie->mGladTimer = 0;
    theZombie->mGladCount = FMECH_CHARGE_WAIT / 2;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = FMECH_HP;
    theZombie->mScaleZombie = FMECH_SCALE;
    theZombie->mPosX = 820.0f;
    theZombie->mX = static_cast<int>(theZombie->mPosX);
    PlayWalk(theZombie, 10.0f);
}

// ---- the football ---------------------------------------------------------------------------------------------------
static void BallFlyTo(Zombie* theBall, Plant* theTarget, float theFromX, float theFromY)
{
    theBall->mFootballState = BALL_FLYING;
    theBall->mGladTimer = 0;
    theBall->mGladCount = 0;
    theBall->mPosX = theFromX;
    theBall->mGladFromY = theFromY;
    float aToX = static_cast<float>(theTarget->mX) - 25.0f;
    theBall->mVelX = (aToX - theFromX) / FMECH_BALL_FLY;
    theBall->mFootballTimer = static_cast<int>(theBall->mBoard->mPlants.DataArrayGetID(theTarget));
    theBall->SetRow(theTarget->mRow);
    theBall->mApp->PlayFoley(FoleyType::FOLEY_SWING);
}

static Zombie* MakeBall(Board* theBoard, int theRow)
{
    Football_SuppressRandom(true);
    Zombie* aBall = theBoard->AddZombieInRow(ZombieType::ZOMBIE_NORMAL, theRow, Zombie::ZOMBIE_WAVE_DEBUG);
    Football_SuppressRandom(false);
    if (aBall == nullptr)
        return nullptr;
    aBall->mFootball = FB_BALL;
    aBall->mBodyHealth = aBall->mBodyMaxHealth = FMECH_BALL_HP;
    aBall->mHelmType = HelmType::HELMTYPE_NONE;
    aBall->mHelmHealth = 0;
    aBall->mShieldType = ShieldType::SHIELDTYPE_NONE;
    aBall->mShieldHealth = 0;
    aBall->mHasObject = false;
    return aBall;
}

// the nearest plant ahead (to the left) of theX in theRow, at least theGap away
static Plant* PlantAhead(Board* theBoard, int theRow, float theX, float theGap)
{
    Plant* aBest = nullptr;
    for (Plant* aPlant : theBoard->mPlants)
    {
        if (!TargetPlant(aPlant) || aPlant->mRow != theRow || aPlant->mX > theX - theGap)
            continue;
        if (aBest == nullptr || aPlant->mX > aBest->mX)
            aBest = aPlant;
    }
    return aBest;
}

static bool CanCarry(Zombie* theZombie, Zombie* theBall)
{
    return !theZombie->mDead && !theZombie->IsDeadOrDying() && theZombie->mZombieType == ZombieType::ZOMBIE_FOOTBALL &&
        theZombie->mFootball != FB_MECH && !theZombie->mMindControlled && theZombie->mRow == theBall->mRow &&
        theZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_NORMAL && std::abs(theZombie->mPosX - theBall->mPosX) < 30.0f;
}

// v3.48 (Bubba): a football on (or carried over) a Spikeweed or Spikerock pops
static bool OnSpikes(Zombie* theBall)
{
    float aCX = theBall->mPosX + 62.0f;   // the ball's middle (see FootballMech_Draw)
    for (Plant* aPlant : theBall->mBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->mRow != theBall->mRow || aPlant->mSandboxHypno ||
            (aPlant->mSeedType != SeedType::SEED_SPIKEWEED && aPlant->mSeedType != SeedType::SEED_SPIKEROCK))
            continue;
        if (aCX >= aPlant->mX && aCX < aPlant->mX + 80)
            return true;
    }
    return false;
}

static void UpdateBall(Zombie* theBall)
{
    Board* aBoard = theBall->mBoard;
    if (theBall->mFootballState != BALL_FLYING && OnSpikes(theBall))
    {
        theBall->mApp->PlaySample(SOUND_BALLOON_POP);   // pop!
        theBall->DieNoLoot();
        return;
    }
    if (theBall->mJustGotShotCounter > 0)
        theBall->mJustGotShotCounter--;
    theBall->mChilledCounter = theBall->mButteredCounter = theBall->mIceTrapCounter = 0;
    switch (theBall->mFootballState)
    {
    case BALL_FLYING:
    {
        theBall->mGladTimer++;
        float t = std::min(1.0f, theBall->mGladTimer / static_cast<float>(FMECH_BALL_FLY));
        float aToY = theBall->GetPosYBasedOnRow(theBall->mRow);
        theBall->mPosX += theBall->mVelX;
        theBall->mPosY = theBall->mGladFromY + (aToY - theBall->mGladFromY) * t;
        theBall->mAltitude = sinf(t * 3.14159f) * 120.0f;
        if (theBall->mGladTimer >= FMECH_BALL_FLY)
        {
            theBall->mAltitude = 0.0f;
            theBall->mPosY = aToY;
            theBall->mFootballState = BALL_LYING;
            Plant* aPlant = aBoard->mPlants.DataArrayTryToGet(static_cast<unsigned int>(theBall->mFootballTimer));
            if (TargetPlant(aPlant))
            {
                aPlant->mPlantHealth -= FMECH_BALL_DAMAGE;
                aPlant->mEatenFlashCountdown = std::max(aPlant->mEatenFlashCountdown, 25);
                if (aPlant->mPlantHealth <= 0)
                    aPlant->Die();
            }
            theBall->mApp->PlayFoley(FoleyType::FOLEY_THUMP);
        }
        break;
    }
    case BALL_CARRIED:
    {
        Zombie* aCarrier = aBoard->ZombieTryToGet(static_cast<ZombieID>(theBall->mGladCount));
        if (aCarrier == nullptr || aCarrier->mDead || aCarrier->IsDeadOrDying() || aCarrier->mMindControlled)
        {
            theBall->mFootballState = BALL_LYING;   // dropped where he fell
            theBall->mGladCount = 0;
            break;
        }
        theBall->mPosX = aCarrier->mPosX - 12.0f;   // held out in front of him
        if (theBall->mRow != aCarrier->mRow)
            theBall->SetRow(aCarrier->mRow);
        theBall->mPosY = aCarrier->mPosY;
        if (aCarrier->IsImmobilizied())
            break;
        if (--theBall->mGladTimer > 0)
            break;
        theBall->mGladTimer = 60;   // nothing to throw at: look again soon
        if (Plant* aTarget = PlantAhead(aBoard, aCarrier->mRow, aCarrier->mPosX + 40.0f, 50.0f))
            BallFlyTo(theBall, aTarget, aCarrier->mPosX, aCarrier->mPosY);
        break;
    }
    default:   // lying on the lawn: the first football zombie to reach it picks it up
        theBall->mAltitude = 0.0f;
        for (Zombie* aZombie : aBoard->mZombies)
        {
            if (!CanCarry(aZombie, theBall))
                continue;
            theBall->mFootballState = BALL_CARRIED;
            theBall->mGladCount = static_cast<int>(aBoard->mZombies.DataArrayGetID(aZombie));
            theBall->mGladTimer = FMECH_CARRY_FIRST;
            theBall->mApp->PlayFoley(FoleyType::FOLEY_SWING);
            break;
        }
        break;
    }
    theBall->mX = static_cast<int>(theBall->mPosX);
    theBall->mY = static_cast<int>(theBall->mPosY);
}

// ---- the mech's moves -----------------------------------------------------------------------------------------------
static int BestChargeRow(Board* theBoard)
{
    int aCount[6] = {};
    for (Plant* aPlant : theBoard->mPlants)
        if (TargetPlant(aPlant) && aPlant->mRow >= 0 && aPlant->mRow < 6)
            aCount[aPlant->mRow]++;
    int aBest = -1, aTies = 0;
    for (int r = 0; r < 6; r++)
    {
        if (!theBoard->RowCanHaveZombies(r) || aCount[r] == 0)
            continue;
        if (aBest < 0 || aCount[r] > aCount[aBest])
        {
            aBest = r;
            aTies = 1;
        }
        else if (aCount[r] == aCount[aBest] && Sexy::Rand(++aTies) == 0)
            aBest = r;
    }
    return aBest;
}

static Plant* PickThrowTarget(Board* theBoard)
{
    // the front plant (right-most) of a random lane that has plants
    std::vector<Plant*> aFronts;
    for (int r = 0; r < 6; r++)
        if (Plant* aPlant = PlantAhead(theBoard, r, 2000.0f, 0.0f))
            aFronts.push_back(aPlant);
    if (aFronts.empty())
        return nullptr;
    return aFronts[Sexy::Rand(static_cast<int>(aFronts.size()))];
}

static void SpawnFootball(Board* theBoard, int theKind, int theRow)
{
    Zombie* aZombie = theKind == FB_NONE ? nullptr : Football_Spawn(theBoard, theKind, theRow, Zombie::ZOMBIE_WAVE_DEBUG);
    if (theKind == FB_NONE)
    {
        Football_SuppressRandom(true);
        aZombie = theBoard->AddZombieInRow(ZombieType::ZOMBIE_FOOTBALL, theRow, Zombie::ZOMBIE_WAVE_DEBUG);
        Football_SuppressRandom(false);
    }
    if (aZombie)
    {
        aZombie->mPosX = 780.0f + Sexy::Rand(40);
        aZombie->mX = static_cast<int>(aZombie->mPosX);
    }
}

static int RandZombieRow(Board* theBoard)
{
    std::vector<int> aRows;
    for (int r = 0; r < 6; r++)
        if (theBoard->RowCanHaveZombies(r) && theBoard->mPlantRow[r] != PlantRowType::PLANTROW_POOL)
            aRows.push_back(r);
    return aRows.empty() ? 2 : aRows[Sexy::Rand(static_cast<int>(aRows.size()))];
}

static void PickMove(Zombie* theMech)
{
    Board* aBoard = theMech->mBoard;
    std::vector<int> aMoves;
    if (theMech->mGladCount <= 0 && BestChargeRow(aBoard) >= 0)
        aMoves.insert(aMoves.end(), 2, MECH_LANE);   // (a charge starts by moving to its lane)
    if (FindBall(aBoard) == nullptr && PickThrowTarget(aBoard) != nullptr)
        aMoves.insert(aMoves.end(), 2, MECH_THROW);
    aMoves.insert(aMoves.end(), 2, MECH_SPAWN);
    int aMove = aMoves[Sexy::Rand(static_cast<int>(aMoves.size()))];
    theMech->mGladAction = aMove;
    theMech->mGladTimer = 0;
    if (aMove == MECH_LANE)
    {
        theMech->mGladFromY = theMech->mPosY;
        theMech->mFootballTimer = BestChargeRow(aBoard);   // the lane he's heading for
        PlayWalk(theMech, 14.0f);
    }
    else
        PlayIdle(theMech);
}

static void UpdateMech(Zombie* theMech)
{
    Board* aBoard = theMech->mBoard;
    if (theMech->mJustGotShotCounter > 0)
        theMech->mJustGotShotCounter--;
    if (theMech->mButteredCounter > 0)
        theMech->mButteredCounter--;
    if (theMech->mIceTrapCounter > 0)
        theMech->mIceTrapCounter--;
    bool aChilled = theMech->mChilledCounter > 0;
    if (aChilled)
        theMech->mChilledCounter--;
    if (theMech->mButteredCounter > 0 || theMech->mIceTrapCounter > 0)
        return;   // stuck in butter or ice: nothing happens until it wears off
    if (aChilled && (theMech->mZombieAge % 2) == 0)
        return;   // slowed: half speed
    if (theMech->mGladPhase < 2 && theMech->mBodyHealth < theMech->mBodyMaxHealth / 2)
    {
        theMech->mGladPhase = 2;
        aBoard->DisplayAdvice("The Football Mech is overheating! He's faster now!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        theMech->mApp->PlaySample(SOUND_LOWGROAN);
    }
    if (theMech->mGladCount > 0)
        theMech->mGladCount--;
    theMech->mGladTimer++;
    switch (theMech->mGladAction)
    {
    case MECH_ENTER:
        theMech->mPosX -= FMECH_WALK_SPEED;
        if (theMech->mPosX <= FMECH_STAND_X)
        {
            theMech->mPosX = FMECH_STAND_X;
            StartIdle(theMech);
        }
        break;
    case MECH_IDLE:
        theMech->mPosX = FMECH_STAND_X;
        theMech->mGladTimer -= 2;   // (counts down)
        if (theMech->mGladTimer <= 0)
            PickMove(theMech);
        break;
    case MECH_LANE:
    {
        const int kMove = 50;
        int aRow = theMech->mFootballTimer;
        if (aRow < 0 || aRow > 5)
            aRow = theMech->mRow;
        float t = std::min(1.0f, theMech->mGladTimer / static_cast<float>(kMove));
        float aToY = theMech->GetPosYBasedOnRow(aRow);
        theMech->mPosY = theMech->mGladFromY + (aToY - theMech->mGladFromY) * t;
        if (theMech->mGladTimer >= kMove / 2 && theMech->mRow != aRow)
            theMech->SetRow(aRow);
        if (theMech->mGladTimer >= kMove)
        {
            theMech->mPosY = aToY;
            theMech->mGladAction = MECH_CHARGE;
            theMech->mGladTimer = 0;
            theMech->mGladCount = FMECH_CHARGE_WAIT;
            PlayWalk(theMech, 30.0f);
            theMech->mApp->PlaySample(SOUND_HUGE_WAVE);
            aBoard->DisplayAdvice("The Football Mech is charging!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        }
        break;
    }
    case MECH_CHARGE:
    {
        if (theMech->mGladTimer < 40)
            break;   // winds up first, so you can see him coming
        theMech->mPosX -= FMECH_CHARGE_SPEED;
        Plant* aPlant = theMech->FindPlantTarget(ZombieAttackType::ATTACKTYPE_CHEW);
        if (aPlant == nullptr && theMech->mPosX > 60.0f)
            break;
        if (aPlant)
        {
            aPlant->mPlantHealth -= FMECH_CHARGE_DAMAGE;
            aPlant->mEatenFlashCountdown = std::max(aPlant->mEatenFlashCountdown, 25);
            if (aPlant->mPlantHealth <= 0)
                aPlant->Die();
        }
        theMech->mApp->PlayFoley(FoleyType::FOLEY_THUMP);
        aBoard->ShakeBoard(2, 5);
        theMech->mPosX += 30.0f;   // bounced back off it
        theMech->mGladAction = MECH_KO;
        theMech->mGladTimer = 0;
        PlayIdle(theMech);
        if (Reanimation* aBody = theMech->mApp->ReanimationTryToGet(theMech->mBodyReanimID))
            aBody->mAnimRate = 0.0f;
        break;
    }
    case MECH_KO:
        if (Reanimation* aBody = theMech->mApp->ReanimationTryToGet(theMech->mBodyReanimID))
            aBody->mAnimRate = 0.0f;
        if (theMech->mGladTimer >= FMECH_KO_TICKS)
        {
            theMech->mGladAction = MECH_BACK;
            theMech->mGladTimer = 0;
            PlayWalk(theMech, 10.0f);
        }
        break;
    case MECH_BACK:
        theMech->mPosX += theMech->mGladPhase >= 2 ? 2.0f : 1.5f;   // walks back to his spot (backwards, he's a mech)
        if (theMech->mPosX >= FMECH_STAND_X)
        {
            theMech->mPosX = FMECH_STAND_X;
            StartIdle(theMech);
        }
        break;
    case MECH_THROW:
        if (theMech->mGladTimer == 25)
        {
            Plant* aTarget = PickThrowTarget(aBoard);
            if (aTarget && FindBall(aBoard) == nullptr)
            {
                if (Zombie* aBall = MakeBall(aBoard, aTarget->mRow))
                {
                    BallFlyTo(aBall, aTarget, theMech->mPosX + 10.0f, theMech->mPosY - 40.0f);
                    SpawnFootball(aBoard, FB_ALLSTAR, aTarget->mRow);
                    SpawnFootball(aBoard, FB_NONE, aTarget->mRow);
                    SpawnFootball(aBoard, FB_NONE, aTarget->mRow);
                    aBoard->DisplayAdvice("Football! Kill the ball (100) before his team picks it up!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
                }
            }
        }
        if (theMech->mGladTimer >= 60)
            StartIdle(theMech);
        break;
    case MECH_SPAWN:
        if (theMech->mGladTimer == 20)
        {
            int aCount = theMech->mGladPhase >= 2 ? 2 : 1;
            for (int k = 0; k < aCount; k++)
            {
                int aRoll = Sexy::Rand(10);
                SpawnFootball(aBoard, aRoll < 6 ? FB_NONE : aRoll < 9 ? FB_ALLSTAR : FB_GIGA, RandZombieRow(aBoard));
            }
            theMech->mApp->PlayFoley(FoleyType::FOLEY_SWING);
        }
        if (theMech->mGladTimer >= 50)
            StartIdle(theMech);
        break;
    default:
        StartIdle(theMech);
        break;
    }
    theMech->mX = static_cast<int>(theMech->mPosX);
    theMech->mY = static_cast<int>(theMech->mPosY);
}

bool FootballMech_UpdateZombie(Zombie* theZombie)
{
    if ((theZombie->mFootball != FB_MECH && theZombie->mFootball != FB_BALL) || theZombie->mBoard == nullptr)
        return false;
    if (theZombie->mFootball == FB_BALL && theZombie->IsDeadOrDying())
    {
        theZombie->DieNoLoot();   // (it has no death animation of its own)
        return true;
    }
    if (theZombie->IsDeadOrDying())
        return false;   // the mech falls like a Football Zombie
    if (theZombie->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return true;
    if (theZombie->mFootball == FB_BALL)
        UpdateBall(theZombie);
    else
        UpdateMech(theZombie);
    return true;
}

// ---- the fight --------------------------------------------------------------------------------------------------------
void FootballMech_UpdateBoard(Board* theBoard)
{
    if (theBoard == nullptr || !MechLevel() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING || gMechDown)
        return;
    if (gMechBoard != theBoard)
        FootballMech_OnInitLevel(theBoard);
    Zombie* aMech = FindMech(theBoard);
    if (!gMechCame)
    {
        if (aMech)
        {
            gMechCame = true;   // already here (a saved game)
            return;
        }
        if (gMechClock == 0)
        {
            theBoard->mSunMoney = std::max(theBoard->mSunMoney, FMECH_START_SUN);
            theBoard->DisplayAdvice("The Football Mech is coming! Get ready, he's here in 40 seconds!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        }
        if (++gMechClock < FMECH_PREP)
            return;
        gMechCame = true;
        int aRows = LawnLanes(theBoard->StageHas6Rows());
        Football_SuppressRandom(true);
        aMech = theBoard->AddZombieInRow(ZombieType::ZOMBIE_FOOTBALL, aRows / 2, Zombie::ZOMBIE_WAVE_DEBUG);
        Football_SuppressRandom(false);
        if (aMech == nullptr)
            return;
        MakeMech(aMech);
        theBoard->DisplayAdvice("The Football Mech takes the field!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        theBoard->mApp->PlaySample(SOUND_HUGE_WAVE);
        return;
    }
    if (aMech && !aMech->IsDeadOrDying())
        return;
    // he's down: every other zombie goes, and the level ends with him
    gMechDown = true;
    Cheats_SetDragonDefeated();
    theBoard->mCurrentWave = theBoard->mNumWaves;
    for (Zombie* aZombie : theBoard->mZombies)
        if (aZombie != aMech && !aZombie->mDead && !aZombie->IsDeadOrDying() && !aZombie->mMindControlled)
            aZombie->DieNoLoot();
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_GARGANTUDEATH);
    Cheats_BossFightAward(theBoard, aMech);   // v3.82: same fix as Giga Poseidon's
}

// ---- drawing -----------------------------------------------------------------------------------------------------------
static void FillOval(Graphics* g, float theCX, float theCY, float theRX, float theRY, const Color& theColor)
{
    g->SetColor(theColor);
    int aTop = static_cast<int>(theCY - theRY), aBottom = static_cast<int>(theCY + theRY);
    for (int y = aTop; y <= aBottom; y++)
    {
        float t = (y - theCY) / theRY;
        float aHalf = theRX * sqrtf(std::max(0.0f, 1.0f - t * t));
        g->FillRect(static_cast<int>(theCX - aHalf), y, static_cast<int>(aHalf * 2.0f) + 1, 1);
    }
}

static void DrawFootball(Graphics* g, float theCX, float theCY, bool theFlash)
{
    FillOval(g, theCX, theCY, 15.0f, 9.0f, theFlash ? Color(190, 120, 80) : Color(130, 70, 35));
    g->SetColor(Color(245, 245, 245));
    g->FillRect(static_cast<int>(theCX - 7), static_cast<int>(theCY - 1), 14, 2);   // the laces
    for (int k = -6; k <= 6; k += 3)
        g->FillRect(static_cast<int>(theCX + k), static_cast<int>(theCY - 3), 1, 6);
    g->FillRect(static_cast<int>(theCX - 13), static_cast<int>(theCY - 4), 2, 8);    // the stripes at the ends
    g->FillRect(static_cast<int>(theCX + 11), static_cast<int>(theCY - 4), 2, 8);
}

// v3.47: Bubba's picture of the mech (mod-art/football_mech.png) in place of the Football Zombie reanim.
// g is at the zombie's position. The spot (middle 65, wheels at 125) is a guess until a screenshot.
static bool DrawMech(Zombie* theMech, Graphics* g)
{
    Image* aImage = ModArt_Get("football_mech");
    if (aImage == nullptr)
        return false;   // falls back to the steel Football Zombie
    float aW = static_cast<float>(aImage->GetWidth()), aH = static_cast<float>(aImage->GetHeight());
    float x = 65.0f - aW / 2.0f;
    float y = 125.0f - aH - theMech->mAltitude;
    int t = theMech->mGladTimer;
    int aAlpha = 255;
    bool aDark = false;
    switch (theMech->mGladAction)
    {
    case MECH_IDLE:
        y += sinf(theMech->mZombieAge * 0.05f) * 2.0f;   // engine idling
        break;
    case MECH_LANE:
    case MECH_BACK:
    case MECH_ENTER:
        y += (theMech->mZombieAge / 4) % 2 ? 1.0f : 0.0f;   // rolling
        break;
    case MECH_CHARGE:
        if (t < 40)
            x += ((t / 2) % 2 ? 2.0f : -2.0f);   // revving up
        else
            x -= 6.0f;                            // leaning into the run
        break;
    case MECH_KO:
        y += 6.0f;
        aDark = true;
        break;
    case MECH_THROW:
        x += t < 25 ? 0.3f * t : std::max(0.0f, 7.5f - 0.5f * (t - 25));   // winds up, then throws
        break;
    case MECH_SPAWN:
        y -= t < 20 ? 0.4f * t : std::max(0.0f, 8.0f - 0.3f * (t - 20));
        break;
    default:
        break;
    }
    if (theMech->IsDeadOrDying())
    {
        // he breaks down: sinks and fades
        Reanimation* aBody = theMech->mApp->ReanimationTryToGet(theMech->mBodyReanimID);
        float aDone = aBody ? std::clamp(aBody->mAnimTime, 0.0f, 1.0f) : 1.0f;
        y += aDone * 25.0f;
        aAlpha = static_cast<int>(255 * (1.0f - aDone));
    }
    Rect aDest(static_cast<int>(x), static_cast<int>(y), static_cast<int>(aW), static_cast<int>(aH));
    Rect aSrc(0, 0, aImage->GetWidth(), aImage->GetHeight());
    Graphics aG(*g);
    bool aChilled = theMech->mChilledCounter > 0 || theMech->mIceTrapCounter > 0;
    Color aColor = aChilled ? Color(140, 140, 255, aAlpha) : aDark ? Color(170, 170, 170, aAlpha) : Color(255, 255, 255, aAlpha);
    aG.SetColorizeImages(aChilled || aDark || aAlpha < 255);
    aG.SetColor(aColor);
    aG.DrawImage(aImage, aDest, aSrc);
    if (aAlpha < 255)
        return true;
    aG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
    aG.SetColorizeImages(true);
    if (theMech->mJustGotShotCounter > 0)
    {
        aG.SetColor(Color(255, 255, 255, theMech->mJustGotShotCounter * 4));
        aG.DrawImage(aImage, aDest, aSrc);
    }
    if (theMech->mGladPhase >= 2)
    {
        int aPulse = std::abs(static_cast<int>(theMech->mZombieAge % 60) - 30);
        aG.SetColor(Color(255, 90, 20, 20 + aPulse));   // overheating
        aG.DrawImage(aImage, aDest, aSrc);
    }
    return true;
}

// g is at the zombie's position: the ball, and (v3.47) the mech's picture.
bool FootballMech_Draw(Zombie* theZombie, Graphics* g)
{
    if (FootballMech_IsMech(theZombie))
        return DrawMech(theZombie, g);
    if (!FootballMech_IsBall(theZombie))
        return false;
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    float aGround = 112.0f;
    float aCX = 62.0f;
    if (theZombie->mFootballState == BALL_CARRIED)
        aGround = 70.0f;   // held at chest height (a guess)
    else if (theZombie->mFootballState != BALL_FLYING)
        FillOval(&aG, aCX, aGround + 6.0f, 14.0f, 4.0f, Color(0, 0, 0, 70));   // its own little shadow
    DrawFootball(&aG, aCX, aGround - theZombie->mAltitude, theZombie->mJustGotShotCounter > 0);
    if (theZombie->mFootballState != BALL_FLYING)
    {
        // its health, so you can see it go
        aG.SetColor(Color(0, 0, 0, 150));
        aG.FillRect(static_cast<int>(aCX - 16), static_cast<int>(aGround - 20), 32, 5);
        aG.SetColor(Color(240, 200, 60));
        aG.FillRect(static_cast<int>(aCX - 15), static_cast<int>(aGround - 19), 30 * std::max(0, theZombie->mBodyHealth) / FMECH_BALL_HP, 3);
    }
    return true;
}

void FootballMech_DrawOverlay(Board* theBoard, Graphics* g)
{
    if (theBoard == nullptr || !MechLevel() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    Zombie* aMech = FindMech(theBoard);
    if (!gMechCame && gMechBoard == theBoard)
    {
        std::string aText = std::format("Get ready! The Football Mech comes in {}", (FMECH_PREP - gMechClock + 99) / 100);
        PvzpDrawString(&aG, aText, 401, 581, FONT_HOUSEOFTERROR16, Color(0, 0, 0, 180), DS_ALIGN_CENTER);
        PvzpDrawString(&aG, aText, 400, 580, FONT_HOUSEOFTERROR16, Color(255, 225, 120), DS_ALIGN_CENTER);
        return;
    }
    if (aMech == nullptr || aMech->IsDeadOrDying())
        return;
    // knocked out: stars going round over his head (the spot is a guess)
    if (aMech->mGladAction == MECH_KO)
    {
        float aCX = aMech->mPosX + 70.0f, aCY = aMech->mPosY - 62.0f;
        for (int k = 0; k < 3; k++)
        {
            float a = aMech->mZombieAge * 0.08f + k * 2.094f;
            FillOval(&aG, aCX + cosf(a) * 28.0f, aCY + sinf(a) * 8.0f, 5.0f, 5.0f, Color(255, 235, 80));
        }
    }
    // the health bar (body and helmet together)
    int aMax = std::max(1, aMech->mBodyMaxHealth + aMech->mHelmMaxHealth);
    int aNow = std::max(0, aMech->mBodyHealth) + std::max(0, aMech->mHelmHealth);
    aG.mTransX += LawnCam();   // v4.80: the bar stays at the top of the screen
    aG.mTransY += LawnCamY();
    int aBarX = 250, aBarY = 8, aBarW = 300;
    aG.SetColor(Color(0, 0, 0, 200));
    aG.FillRect(aBarX - 2, aBarY - 2, aBarW + 4, 18);
    aG.SetColor(Color(40, 40, 50));
    aG.FillRect(aBarX, aBarY, aBarW, 14);
    aG.SetColor(aMech->mGladPhase >= 2 ? Color(255, 120, 40) : Color(170, 185, 210));
    aG.FillRect(aBarX, aBarY, aBarW * aNow / aMax, 14);
    const char* aName = aMech->mGladAction == MECH_KO ? "FOOTBALL MECH (knocked out!)" : "FOOTBALL MECH";
    PvzpDrawString(&aG, aName, 400, aBarY + 30, FONT_BRIANNETOD16, Color(220, 230, 255), DS_ALIGN_CENTER);
}

void FootballMech_DrawIcon(Graphics* g, int x, int y)
{
    // a grass field with a white yard line, a steel helmet and a football
    g->SetColor(Color(80, 160, 60));
    g->FillRect(x + 2, y + 2, 52, 54);
    g->SetColor(Color(240, 240, 240));
    g->FillRect(x + 26, y + 2, 2, 54);
    FillOval(g, x + 24.0f, y + 24.0f, 16.0f, 14.0f, Color(150, 165, 190));   // the helmet
    g->SetColor(Color(90, 100, 120));
    g->FillRect(x + 8, y + 28, 32, 3);                                         // its face guard
    g->SetColor(Color(255, 60, 40));
    g->FillRect(x + 18, y + 21, 3, 3);
    g->FillRect(x + 27, y + 21, 3, 3);
    DrawFootball(g, x + 40.0f, y + 46.0f, false);
}
