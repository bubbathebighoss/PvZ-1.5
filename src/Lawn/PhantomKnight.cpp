// PvZ 1.5 (v4.63): the Phantom Knight and his ghost. See PhantomKnight.h. The healths are Bubba's, the other numbers are Claude's picks.
#include "PhantomKnight.h"
#include "Board.h"
#include "Challenge.h"
#include "Cheats.h"
#include "Coin.h"
#include "Football.h"
#include "Gladiantuar.h"
#include "IZombieDeluxe.h"
#include "ModArt.h"
#include "Plant.h"
#include "Scarecrow.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../Resources.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include <algorithm>
#include <cmath>
#include <format>

using namespace Sexy;

bool DeepSea_DrawPictureZombie(Zombie* theZombie, Graphics* g, const char* theName, float theScale);   // DeepSea.cpp

static const int ARMOR_HEALTH = 3000;         // Bubba: 900 culet, then 1000 helmet, then 1100 cuirass
static const int HEALTH_NO_CULET = 2100;
static const int HEALTH_NO_HELMET = 1100;
static const int KNIGHT_LEVEL = 5;            // Bubba: Moon 5
static const int KNIGHT_FIRST_WAVE = 2;       // from the third wave on
static const int KNIGHT_CHANCE = 12;          // % of the Basic Zombies
static const float KNIGHT_SPEED = 0.18f;      // a Basic Zombie walks at 0.23 to 0.37
static const int PUNCH_TICKS = 100;           // one punch a second
static const int PUNCH_FIRST = 30;            // he draws back his fist first
static const int PUNCH_DAMAGE = 150;          // a Basic Zombie bites for 100 a second
static const int STAND_TICKS = 12;            // he's asked about the plant every 4 ticks (8 when chilled)
static const int LUNGE_TICKS = 10;
static const float LUNGE = 14.0f;
static const int GHOST_HEALTH = 100;          // only a Ghost Pepper can take it
static const int GHOST_WAIT = 150;            // before it can possess anybody, so there's time to stop it
static const int GHOST_TICKS = 1000;          // then it fades away
static const int GHOST_FADE = 100;
static const float GHOST_REACH = 240.0f;      // 3 tiles
static const int NUM_FRAMES = 12;
static const float LOOP_DISTANCE = 23.0f;     // like the Skeleton Zombie's

void PhantomKnight_Make(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mPhantom = PHANTOM_KNIGHT;
    theZombie->mPhantomTimer = PUNCH_FIRST;
    theZombie->mPhantomStand = 0;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = ARMOR_HEALTH;
    theZombie->PickRandomSpeed();
}

void PhantomKnight_OnZombieInit(Zombie* theZombie)
{
    if (Cheats_MoonLevel() < KNIGHT_LEVEL || theZombie->mZombieType != ZombieType::ZOMBIE_NORMAL || theZombie->mVampire ||
        theZombie->mSkeleton || theZombie->mScarecrow || theZombie->mFromWave < KNIGHT_FIRST_WAVE)
        return;
    if (Sexy::Rand(100) < KNIGHT_CHANCE)
        PhantomKnight_Make(theZombie);
}

float PhantomKnight_Speed(const Zombie* theZombie, float theSpeed)
{
    return theZombie->mPhantom ? KNIGHT_SPEED : theSpeed;
}

bool PhantomKnight_IsGhost(const Zombie* theZombie)
{
    return theZombie->mPhantom == PHANTOM_GHOST;
}

bool PhantomKnight_StandsStill(const Zombie* theZombie)
{
    return theZombie->mPhantom == PHANTOM_GHOST || theZombie->mPhantomStand > 0;
}

static void Puff(Zombie* theZombie, float theY)
{
    theZombie->mApp->AddPvzpParticle(theZombie->mPosX + 48.0f, theZombie->mPosY + theY, theZombie->mRenderOrder + 1, ParticleEffect::PARTICLE_DUST_SQUASH);
}

void PhantomKnight_RemoveGhost(Zombie* theZombie)
{
    if (!PhantomKnight_IsGhost(theZombie) || theZombie->mDead)
        return;
    Puff(theZombie, 60.0f);
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_PUFF);
    theZombie->DieWithLoot();
}

static void SetFree(Zombie* theZombie)
{
    theZombie->StopEating();
    if (theZombie->mIceTrapCounter > 0)
        theZombie->RemoveIceTrap();
    theZombie->mChilledCounter = 0;
    if (theZombie->mButteredCounter > 0)
    {
        theZombie->mButteredCounter = 0;
        theZombie->RemoveButter();
    }
    Puff(theZombie, 110.0f);
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_LIMBS_POP);
    if (theZombie->mMindControlled)
    {
        theZombie->mBodyHealth = 0;
        theZombie->DieWithLoot();   // on your side there's no ghost: it would only help the other zombies
        return;
    }
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_LOW_GROAN);
    theZombie->mZombieHeight = ZombieHeight::HEIGHT_ZOMBIE_NORMAL;
    theZombie->mPhantom = PHANTOM_GHOST;
    theZombie->mPhantomTimer = theZombie->mPhantomStand = 0;
    theZombie->mPossessed = false;
    theZombie->mShock = 0;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = GHOST_HEALTH;
    theZombie->UpdateAnimSpeed();
}

// how many pieces he has lost: 0, 1 (culet) or 2 (helmet too)
static int PiecesGone(const Zombie* theZombie)
{
    int aHealth = theZombie->mBodyHealth * 10, aMax = theZombie->mBodyMaxHealth;   // a possessed (or giga) one has more of everything
    if (aHealth > aMax * 7)
        return 0;
    return theZombie->mBodyHealth * 30 > aMax * 11 ? 1 : 2;
}

void PhantomKnight_TakeBodyDamage(Zombie* theZombie, int theDamage)
{
    int aBefore = PiecesGone(theZombie);
    theZombie->mBodyHealth -= theDamage;
    if (theZombie->mBodyHealth <= 0)
    {
        SetFree(theZombie);
        return;
    }
    if (PiecesGone(theZombie) != aBefore)
    {
        Puff(theZombie, 100.0f);
        theZombie->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);
    }
}

void PhantomKnight_HurtGhost(Zombie* theZombie, int theDamage)
{
    if (!PhantomKnight_IsGhost(theZombie) || theZombie->mDead)
        return;
    theZombie->mBodyHealth -= theDamage;
    theZombie->mJustGotShotCounter = 25;
    if (theZombie->mBodyHealth <= 0)
        PhantomKnight_RemoveGhost(theZombie);
}

void PhantomKnight_BlowAway(Board* theBoard)
{
    for (Zombie* aZombie : theBoard->mZombies)
        if (!aZombie->mDead && PhantomKnight_IsGhost(aZombie))
            PhantomKnight_RemoveGhost(aZombie);
}

// ---- Possessing ----------------------------------------------------------------------------

static bool CanPossess(Zombie* theZombie)
{
    if (theZombie->mDead || theZombie->IsDeadOrDying() || !theZombie->IsOnBoard() || theZombie->mMindControlled || !theZombie->mHasHead ||
        theZombie->mPossessed || theZombie->mPhantom || Scarecrow_IsCrow(theZombie) || theZombie->mLumeLit)
        return false;
    // not the bosses, or the ones that keep their health somewhere else
    if (theZombie->mZombieType == ZombieType::ZOMBIE_BOSS || theZombie->mZombieType == ZombieType::ZOMBIE_BUNGEE || theZombie->mSkyDragon || theZombie->mSkyCarrier ||
        theZombie->mGladiantuar != 0 || theZombie->mPoseidon >= 3 || theZombie->mFootball == FB_MECH || theZombie->mFootball == FB_BALL)
        return false;
    return theZombie->mZombiePhase != ZombiePhase::PHASE_RISING_FROM_GRAVE && theZombie->mZombiePhase != ZombiePhase::PHASE_DIGGER_TUNNELING;
}

static void Times(int& theValue, bool theDouble)
{
    if (theDouble)
        theValue *= 2;
    else if (theValue > 0)
        theValue = std::max(1, theValue / 2);
}

static void ChangeHealth(Zombie* theZombie, bool theDouble)
{
    for (int* aValue : { &theZombie->mBodyHealth, &theZombie->mBodyMaxHealth, &theZombie->mHelmHealth, &theZombie->mHelmMaxHealth,
            &theZombie->mShieldHealth, &theZombie->mShieldMaxHealth, &theZombie->mFlyingHealth, &theZombie->mFlyingMaxHealth })
        Times(*aValue, theDouble);
}

void PhantomKnight_FreePossessed(Zombie* theZombie)
{
    if (!theZombie->mPossessed)
        return;
    theZombie->mPossessed = false;
    ChangeHealth(theZombie, false);
    Puff(theZombie, 60.0f);
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_PUFF);
}

static void MiddleOf(Zombie* theZombie, float& theX, float& theY)
{
    Rect aRect = theZombie->GetZombieRect();
    theX = aRect.mX + aRect.mWidth / 2.0f;
    theY = aRect.mY + aRect.mHeight / 2.0f;
}

static void UpdateGhost(Zombie* theZombie)
{
    if (theZombie->mLumeLit)
    {
        PhantomKnight_RemoveGhost(theZombie);
        return;
    }
    int aAge = ++theZombie->mPhantomTimer;
    if (aAge >= GHOST_TICKS)
    {
        PhantomKnight_RemoveGhost(theZombie);
        return;
    }
    if (aAge < GHOST_WAIT || aAge % 10 != 0)
        return;
    float aX, aY, aToX, aToY;
    MiddleOf(theZombie, aX, aY);
    Zombie* aBest = nullptr;
    float aNear = GHOST_REACH;
    for (Zombie* aZombie : theZombie->mBoard->mZombies)
    {
        if (!CanPossess(aZombie))
            continue;
        MiddleOf(aZombie, aToX, aToY);
        float aAway = std::hypot(aToX - aX, aToY - aY);
        if (aToX < BOARD_WIDTH && aAway <= aNear)
        {
            aNear = aAway;
            aBest = aZombie;
        }
    }
    if (aBest == nullptr)
        return;
    aBest->mPossessed = true;
    ChangeHealth(aBest, true);
    Puff(aBest, 60.0f);
    theZombie->mApp->PlaySample(SOUND_MINDCONTROLLED);
    PhantomKnight_RemoveGhost(theZombie);
}

void PhantomKnight_Update(Zombie* theZombie)
{
    if (theZombie->mBoard == nullptr || !theZombie->IsOnBoard() || theZombie->IsDeadOrDying())
        return;
    if (theZombie->mPossessed && theZombie->mLumeLit)
        PhantomKnight_FreePossessed(theZombie);
    if (theZombie->mPhantom == PHANTOM_GHOST)
    {
        UpdateGhost(theZombie);
        return;
    }
    if (theZombie->mPhantom != PHANTOM_KNIGHT || theZombie->IsImmobilizied())
        return;
    if (theZombie->mPhantomStand <= 0)
    {
        theZombie->mPhantomTimer = PUNCH_FIRST;
        return;
    }
    theZombie->mPhantomStand--;
    if (theZombie->mPhantomTimer > 0 && (theZombie->mChilledCounter <= 0 || theZombie->mZombieAge % 2 == 0))
        theZombie->mPhantomTimer--;
}

// ---- Punching ------------------------------------------------------------------------------

// plants that are about to go off by themselves
static bool GoesOff(const Plant* thePlant)
{
    switch (thePlant->mSeedType)
    {
    case SeedType::SEED_CHERRYBOMB:
    case SeedType::SEED_JALAPENO:
    case SeedType::SEED_DOOMSHROOM:
    case SeedType::SEED_ICESHROOM:
        return !thePlant->mIsAsleep;
    case SeedType::SEED_POTATOMINE:
        return thePlant->mState != PlantState::STATE_NOTREADY;
    default:
        return thePlant->mState == PlantState::STATE_FLOWERPOT_INVULNERABLE || thePlant->mState == PlantState::STATE_LILYPAD_INVULNERABLE ||
            thePlant->mState == PlantState::STATE_SQUASH_LOOK || thePlant->mState == PlantState::STATE_SQUASH_PRE_LAUNCH;
    }
}

static void Punch(Zombie* theZombie, Plant* thePlant)
{
    Board* aBoard = theZombie->mBoard;
    LawnApp* aApp = theZombie->mApp;
    int aBefore = thePlant->mPlantHealth;
    thePlant->mPlantHealth -= Gladiantuar_EatDamage(theZombie, PUNCH_DAMAGE);   // harder in a blood moon
    thePlant->mRecentlyEatenCountdown = 50;
    thePlant->mEatenFlashCountdown = std::max(thePlant->mEatenFlashCountdown, 25);
    aApp->PlayFoley(FoleyType::FOLEY_BONK);
    if (aApp->IsIZombieLevel() && thePlant->mSeedType == SeedType::SEED_SUNFLOWER)
        for (int i = std::max(0, thePlant->mPlantHealth) / 40; i < aBefore / 40; i++)   // as much sun as if he had eaten it
            aBoard->AddCoin(thePlant->mX, thePlant->mY, CoinType::COIN_SUN, CoinMotion::COIN_MOTION_FROM_PLANT);
    if (thePlant->mPlantHealth > 0)
        return;
    aBoard->mPlantsEaten++;
    if (thePlant->mSeedType == SeedType::SEED_MOON_BEAN)
        aBoard->AddCoin(thePlant->mX, thePlant->mY, CoinType::COIN_SMALLSUN, CoinMotion::COIN_MOTION_FROM_PLANT);
    IZDeluxe_PlantEaten(thePlant);
    aApp->PlayFoley(FoleyType::FOLEY_SQUISH);
    thePlant->Die();
    aBoard->mChallenge->ZombieAtePlant(thePlant);
}

bool PhantomKnight_EatPlant(Zombie* theZombie, Plant* thePlant)
{
    if (theZombie->mPhantom == PHANTOM_GHOST)
        return true;
    if (theZombie->mPhantom != PHANTOM_KNIGHT || theZombie->mBoard->GetLadderAt(thePlant->mPlantCol, thePlant->mRow))
        return false;   // up a ladder like anybody else
    if (theZombie->mIsEating)
        theZombie->StopEating();
    theZombie->mPhantomStand = STAND_TICKS;
    if (GoesOff(thePlant))
        return true;
    if (thePlant->mSeedType == SeedType::SEED_BLOVER)
    {
        thePlant->DoSpecial();
        return true;
    }
    if (theZombie->mPhantomTimer > 0)
        return true;
    theZombie->mPhantomTimer = PUNCH_TICKS;
    Punch(theZombie, thePlant);
    return true;
}

// ---- The Magnet-shroom ---------------------------------------------------------------------

bool PhantomKnight_MagnetCanSteal(const Zombie* theZombie)
{
    return theZombie->mPhantom == PHANTOM_KNIGHT && !theZombie->mMindControlled;
}

int PhantomKnight_MagnetSteal(Zombie* theZombie)
{
    if (!PhantomKnight_MagnetCanSteal(theZombie))
        return MagnetItemType::MAGNET_ITEM_NONE;
    int aGone = PiecesGone(theZombie);
    if (aGone == 2)
    {
        SetFree(theZombie);
        return MagnetItemType::MAGNET_ITEM_PHANTOM_CUIRASS;
    }
    int aLeft = aGone == 0 ? HEALTH_NO_CULET : HEALTH_NO_HELMET;
    theZombie->mBodyHealth = static_cast<int>(static_cast<int64_t>(theZombie->mBodyMaxHealth) * aLeft / ARMOR_HEALTH);
    return aGone == 0 ? MagnetItemType::MAGNET_ITEM_PHANTOM_CULET : MagnetItemType::MAGNET_ITEM_PHANTOM_HELMET;
}

// ---- Drawing -------------------------------------------------------------------------------

static void DrawGhost(Zombie* theZombie, Graphics* g, float theUp, int theAlpha)
{
    Image* aImage = ModArt_Get("phantom_ghost");
    if (aImage == nullptr || theAlpha <= 0)
        return;
    int aCounter = theZombie->IsOnBoard() ? theZombie->mZombieAge : static_cast<int>(theZombie->mApp->mAppCounter);
    Graphics aG(*g);
    aG.SetColorizeImages(true);
    aG.SetColor(Color(255, 255, 255, std::min(theAlpha, 255)));
    aG.DrawImageF(aImage, 48.0f - aImage->GetWidth() / 2.0f + std::sin(aCounter * 0.03f) * 3.0f,
        124.0f - aImage->GetHeight() - theUp - theZombie->mAltitude + std::sin(aCounter * 0.05f) * 4.0f);
}

bool PhantomKnight_DrawZombie(Zombie* theZombie, Graphics* g)
{
    if (PhantomKnight_IsGhost(theZombie))
    {
        int aAge = theZombie->mPhantomTimer;
        int aAlpha = std::min(110 + aAge * 3, 220);
        if (aAge > GHOST_TICKS - GHOST_FADE)
            aAlpha = aAlpha * (GHOST_TICKS - aAge) / GHOST_FADE;
        if (theZombie->mJustGotShotCounter > 15)
            aAlpha /= 2;   // a Ghost Pepper hit it
        DrawGhost(theZombie, g, 10.0f, aAlpha);
        return true;
    }

    int aFrame;
    if (!theZombie->IsOnBoard())
        aFrame = static_cast<int>(theZombie->mApp->mAppCounter / 9);   // the Almanac
    else if (theZombie->mIsEating && !theZombie->IsImmobilizied())
        aFrame = theZombie->mZombieAge / 6;
    else
        aFrame = static_cast<int>(std::floor(-theZombie->mPosX * NUM_FRAMES / LOOP_DISTANCE));
    aFrame = ((aFrame % NUM_FRAMES) + NUM_FRAMES) % NUM_FRAMES;

    Graphics aG(*g);
    if (theZombie->mZombiePhase == ZombiePhase::PHASE_RISING_FROM_GRAVE)
        aG.ClipRect(-100, -200, 400, 324);   // nothing below his feet while he comes up
    if (theZombie->mPhantomStand > 0)
    {
        // he draws back a little, then throws himself at the plant
        int aLeft = theZombie->mPhantomTimer;
        float aOut = aLeft <= LUNGE_TICKS ? static_cast<float>(LUNGE_TICKS - aLeft) / LUNGE_TICKS :
            aLeft > PUNCH_TICKS - LUNGE_TICKS ? static_cast<float>(aLeft - PUNCH_TICKS + LUNGE_TICKS) / LUNGE_TICKS :
            aLeft <= PUNCH_FIRST ? -0.35f * (PUNCH_FIRST - aLeft) / (PUNCH_FIRST - LUNGE_TICKS) : 0.0f;
        aG.Translate(static_cast<int>(-LUNGE * aOut), 0);
    }
    int aGone = PiecesGone(theZombie);
    if (aGone > 0 && !theZombie->IsDeadOrDying())
        DrawGhost(theZombie, &aG, 14.0f, 90);   // it shows through where the armor is gone
    return DeepSea_DrawPictureZombie(theZombie, &aG, std::format("phantom_knight_{}_{}", aGone, aFrame).c_str(), 1.0f);
}

void PhantomKnight_DrawOver(Zombie* theZombie, Graphics* g)
{
    if (theZombie->mPossessed && !theZombie->IsDeadOrDying())
        DrawGhost(theZombie, g, 14.0f, 100 + static_cast<int>(std::sin(theZombie->mZombieAge * 0.06f) * 30.0f));
}
