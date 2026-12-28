// PvZ 1.5 (v2.99): Bubba's football zombies and the Football Match challenge. See Football.h.
#include "Football.h"
#include "JuggerNut.h"
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "Cheats.h"
#include "NewLooks.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/Reanimator.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpCommon.h"
#include "graphics/Graphics.h"
#include <algorithm>

using namespace Sexy;

static const float FB_THROWN_GRAVITY = 0.05f;   // Zombie.cpp's THOWN_ZOMBIE_GRAVITY
static const float FB_CHARGE_SPEED = 1.8f;      // a Football Zombie walks at about 0.67
static const float FB_GARG_SPEED = 0.5f;        // a Gargantuar walks at 0.23 to 0.37
static const int   FB_BLITZ_DAMAGE = 1334;      // a third of a Wall-nut (4000): one of its damage stages
static const int   FB_KNOCKOUT_TIME = 350;      // ticks a Blitzer lies on the ground
static const int   FB_KICK_DISTANCE = 160;
static bool gNoRandom = false;

enum { FB_STATE_CHARGING = 0, FB_STATE_WALKING = 1, FB_STATE_KNOCKED_OUT = 2 };

ZombieType Football_BaseType(int theKind)
{
    switch (theKind)
    {
    case FB_ALLSTAR_IMP:
    case FB_BLITZER_IMP: return ZombieType::ZOMBIE_IMP;
    case FB_GARG:        return ZombieType::ZOMBIE_GARGANTUAR;
    default:             return ZombieType::ZOMBIE_FOOTBALL;
    }
}

const char* Football_Name(int theKind)
{
    switch (theKind)
    {
    case FB_ALLSTAR_IMP: return "All-Star Imp";
    case FB_ALLSTAR:     return "All-Star Zombie";
    case FB_GIGA:        return "Giga Football Zombie";
    case FB_BLITZER:     return "Blitzer";
    case FB_BLITZER_IMP: return "Blitzer Imp";
    case FB_GARG:        return "Football Gargantuar";
    default:             return "Football Zombie";
    }
}

const char* Football_ShortName(int theKind)
{
    switch (theKind)
    {
    case FB_ALLSTAR_IMP: return "STAR IMP";
    case FB_ALLSTAR:     return "ALL-STAR";
    case FB_GIGA:        return "GIGA FB";
    case FB_BLITZER:     return "BLITZER";
    case FB_BLITZER_IMP: return "BLITZ IMP";
    case FB_GARG:        return "FB GARG";
    default:             return "FOOTBALL";
    }
}

int Football_Cost(int theKind)
{
    switch (theKind)
    {
    case FB_ALLSTAR_IMP: return 75;
    case FB_ALLSTAR:     return 225;
    case FB_GIGA:        return 275;
    case FB_BLITZER:     return 350;
    case FB_BLITZER_IMP: return 125;
    case FB_GARG:        return 400;
    default:             return 175;
    }
}

bool Football_Tint(int theKind, Color& theColor)
{
    switch (theKind)
    {
    case FB_ALLSTAR_IMP: theColor = Color(255, 220, 120); return true;   // gold
    case FB_ALLSTAR:     theColor = Color(255, 215, 110); return true;
    case FB_GIGA:        theColor = Color(120, 120, 140); return true;   // dark steel
    case FB_BLITZER:     theColor = Color(200, 80, 80);   return true;   // dark red
    case FB_BLITZER_IMP: theColor = Color(205, 90, 90);   return true;
    case FB_GARG:        theColor = Color(255, 160, 150); return true;   // football red
    case FB_MECH:        theColor = Color(160, 175, 205); return true;   // v3.46: the Football Mech, steel
    default:             return false;
    }
}

void Football_Make(Zombie* theZombie, int theKind)
{
    if (theZombie == nullptr || theKind <= FB_NONE || theKind >= NUM_FB_KINDS)
        return;
    if (theKind == FB_ALLSTAR && Cheats_IsGigaGathering() && theZombie->mBoard)
        theKind = FB_BLITZER;   // v5.00 (Bubba): Giga Gathering's All-Stars are Blitzers
    theZombie->mFootball = theKind;
    theZombie->mFootballState = FB_STATE_WALKING;
    theZombie->mFootballTimer = 0;
    switch (theKind)
    {
    case FB_ALLSTAR_IMP:
        theZombie->mBodyHealth = theZombie->mBodyMaxHealth = 500;
        break;
    case FB_BLITZER_IMP:
        theZombie->mBodyHealth = theZombie->mBodyMaxHealth = 900;
        theZombie->mFootballState = FB_STATE_CHARGING;   // v3.00 (Bubba): the charge / knock-out loop is his
        break;
    case FB_ALLSTAR:
        theZombie->mFootballState = FB_STATE_CHARGING;
        break;
    case FB_GIGA:
        theZombie->mHelmHealth = theZombie->mHelmMaxHealth = theZombie->mHelmMaxHealth * 2;
        theZombie->mBodyHealth = theZombie->mBodyMaxHealth = theZombie->mBodyMaxHealth * 2;
        break;
    case FB_BLITZER:   // a giga All-Star: charges and tackles the first plant away, with twice the helmet and health
        theZombie->mHelmHealth = theZombie->mHelmMaxHealth = theZombie->mHelmMaxHealth * 2;
        theZombie->mBodyHealth = theZombie->mBodyMaxHealth = theZombie->mBodyMaxHealth * 2;
        theZombie->mFootballState = FB_STATE_CHARGING;
        break;
    case FB_GARG:
        theZombie->mFootballState = 0;   // the Gargantuar counts his throws here
        break;
    }
    if (theZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_NORMAL)
        theZombie->PickRandomSpeed();
}

Zombie* Football_Spawn(Board* theBoard, int theKind, int theRow, int theFromWave)
{
    if (theBoard == nullptr)
        return nullptr;
    gNoRandom = true;
    Zombie* aZombie = theBoard->AddZombieInRow(Football_BaseType(theKind), theRow, theFromWave);
    gNoRandom = false;
    Football_Make(aZombie, theKind);
    return aZombie;
}

bool Football_RandomSuppressed()
{
    return gNoRandom;
}

void Football_SuppressRandom(bool theOn)
{
    gNoRandom = theOn;
}

// ---- Football Match ----------------------------------------------------------------------------------------------
void Football_OverrideWaves(Board* theBoard)
{
    if (!Cheats_IsFootballMatch() && !Cheats_IsFourthOfJuly())
        return;
    // v3.02 4th of July: the first third of the waves keep the level's regular zombies (no long wait to set up)
    int aFirstWave = Cheats_IsFourthOfJuly() ? theBoard->mNumWaves / 3 : 0;
    for (int w = aFirstWave; w < theBoard->mNumWaves && w < MAX_ZOMBIE_WAVES; w++)
    {
        for (int i = 0; i < MAX_ZOMBIES_IN_WAVE && theBoard->mZombiesInWave[w][i] != ZombieType::ZOMBIE_INVALID; i++)
        {
            ZombieType& aType = theBoard->mZombiesInWave[w][i];
            if (aType == ZombieType::ZOMBIE_FLAG)
                continue;   // the flag still marks the huge waves
            int aRoll = Sexy::Rand(100);
            bool aLate = w >= theBoard->mNumWaves / 2;
            if (aLate && aRoll < 6)
                aType = ZombieType::ZOMBIE_GARGANTUAR;   // a Football Gargantuar
            else if (aRoll < 30)
                aType = ZombieType::ZOMBIE_IMP;          // All-Star / Blitzer Imps
            else
                aType = ZombieType::ZOMBIE_FOOTBALL;
        }
    }
}

void Football_OnZombieInit(Zombie* theZombie)
{
    if (gNoRandom || (!Cheats_IsFootballMatch() && !Cheats_IsFourthOfJuly()) || theZombie->mFootball != FB_NONE || theZombie->mBoard == nullptr)
        return;
    int aRoll = Sexy::Rand(100);
    switch (theZombie->mZombieType)
    {
    case ZombieType::ZOMBIE_IMP:
        Football_Make(theZombie, aRoll < 70 ? FB_ALLSTAR_IMP : FB_BLITZER_IMP);
        break;
    case ZombieType::ZOMBIE_GARGANTUAR:
        Football_Make(theZombie, FB_GARG);
        break;
    case ZombieType::ZOMBIE_FOOTBALL:
        if (aRoll < 30)
            Football_Make(theZombie, FB_ALLSTAR);
        else if (aRoll < 45)
            Football_Make(theZombie, FB_GIGA);
        else if (aRoll < 58)
            Football_Make(theZombie, FB_BLITZER);
        break;
    default:
        break;
    }
}

// ---- behavior ----------------------------------------------------------------------------------------------------
static bool Kicker(Zombie* theZombie)
{
    return theZombie->mZombieType == ZombieType::ZOMBIE_FOOTBALL;   // Football Zombies, All-Stars, Gigas and Blitzers
}

static bool Kickable(Zombie* theZombie)
{
    return theZombie->mFootball == FB_ALLSTAR_IMP || theZombie->mFootball == FB_BLITZER_IMP;
}

static void KickImps(Zombie* theKicker)
{
    Board* aBoard = theKicker->mBoard;
    for (Zombie* aImp : aBoard->mZombies)
    {
        if (aImp->mDead || aImp == theKicker || !Kickable(aImp) || aImp->IsDeadOrDying() || aImp->mRow != theKicker->mRow ||
            aImp->mMindControlled != theKicker->mMindControlled || aImp->mZombiePhase != ZombiePhase::PHASE_ZOMBIE_NORMAL ||
            aImp->mFootballTimer > 0 || aImp->IsImmobilizied())
            continue;
        // the imp just ahead of the kicker (zombies walk left; hypnotized ones walk right)
        float aAhead = theKicker->mMindControlled ? aImp->mPosX - theKicker->mPosX : theKicker->mPosX - aImp->mPosX;
        if (aAhead < -10.0f || aAhead > 50.0f)
            continue;
        aImp->mZombiePhase = ZombiePhase::PHASE_IMP_GETTING_THROWN;
        aImp->mVelX = theKicker->mMindControlled ? -3.0f : 3.0f;
        aImp->mAltitude = 20.0f;
        aImp->mVelZ = 0.5f * (FB_KICK_DISTANCE / 3.0f) * FB_THROWN_GRAVITY;
        aImp->mFootballTimer = 300;   // no second kick until it has run a while
        aImp->PlayZombieReanim("anim_thrown", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 0, 18.0f);
        aImp->UpdateReanim();
        theKicker->mApp->PlayFoley(FoleyType::FOLEY_SWING);
        theKicker->mApp->PlayFoley(FoleyType::FOLEY_IMP);
    }
}

static void Charge(Zombie* theZombie)
{
    if (theZombie->mMindControlled)
    {
        theZombie->mFootballState = FB_STATE_WALKING;   // a hypnotized one just walks
        theZombie->PickRandomSpeed();
        return;
    }
    if (theZombie->mZombiePhase != ZombiePhase::PHASE_ZOMBIE_NORMAL || theZombie->IsImmobilizied())
        return;
    if (!theZombie->mIsEating && theZombie->mPosX < 800.0f)
        theZombie->mPosX -= 0.8f;   // run in fast (the walk animation speeds up as well, see Football_PickSpeed)
    Plant* aPlant = theZombie->FindPlantTarget(ZombieAttackType::ATTACKTYPE_CHEW);
    if (aPlant == nullptr)
        return;
    Board* aBoard = theZombie->mBoard;
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_THUMP);
    aBoard->ShakeBoard(1, 2);
    if (theZombie->mFootball == FB_ALLSTAR || theZombie->mFootball == FB_BLITZER)
    {
        // Bubba: the All-Star (and the Blitzer) tackles the first plant clean off the lawn, then walks on like a Football Zombie
        if (JuggerNut_Shields(aPlant))
            JuggerNut_Clank(aPlant);   // v5.70: too big to tackle away
        else
            aPlant->Die();
        theZombie->StopEating();
        theZombie->mFootballState = FB_STATE_WALKING;
        theZombie->PickRandomSpeed();
        return;
    }
    // the Blitzer Imp: one Wall-nut stage of damage, then down he goes
    aPlant->mPlantHealth -= FB_BLITZ_DAMAGE;
    if (aPlant->mPlantHealth <= 0)
        aPlant->Die();
    theZombie->StopEating();
    theZombie->mPosX += 30.0f;   // bounced back off it
    theZombie->mFootballState = FB_STATE_KNOCKED_OUT;
    theZombie->mFootballTimer = FB_KNOCKOUT_TIME;
    if (Reanimation* aBody = theZombie->mApp->ReanimationTryToGet(theZombie->mBodyReanimID))
        aBody->mAnimRate = 0.0f;
}

void Football_Update(Zombie* theZombie)
{
    if (theZombie->mFootball == FB_NONE && theZombie->mZombieType != ZombieType::ZOMBIE_FOOTBALL)
        return;
    if (theZombie->mFootball == FB_MECH || theZombie->mFootball == FB_BALL)
        return;   // v3.46: they run their own update (FootballMech.cpp)
    if (theZombie->mDead || theZombie->IsDeadOrDying() || theZombie->mBoard == nullptr || theZombie->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    if (Kickable(theZombie) && theZombie->mFootballTimer > 0 && theZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_NORMAL)
        theZombie->mFootballTimer--;
    if (Kicker(theZombie) && theZombie->mFootballState != FB_STATE_KNOCKED_OUT)
        KickImps(theZombie);
    if (theZombie->mFootball != FB_ALLSTAR && theZombie->mFootball != FB_BLITZER && theZombie->mFootball != FB_BLITZER_IMP)
        return;
    if (theZombie->mFootballState == FB_STATE_CHARGING)
        Charge(theZombie);
    else if (theZombie->mFootballState == FB_STATE_KNOCKED_OUT)
    {
        if (--theZombie->mFootballTimer <= 0)
        {
            theZombie->mFootballState = theZombie->mMindControlled ? FB_STATE_WALKING : FB_STATE_CHARGING;   // up again, and charge
            theZombie->PickRandomSpeed();
        }
        else if (Reanimation* aBody = theZombie->mApp->ReanimationTryToGet(theZombie->mBodyReanimID))
            aBody->mAnimRate = 0.0f;
    }
}

bool Football_KnockedOut(Zombie* theZombie)
{
    return theZombie->mFootball == FB_BLITZER_IMP && theZombie->mFootballState == FB_STATE_KNOCKED_OUT && !theZombie->IsDeadOrDying();   // v3.29: not once dying, or he froze in place
}

bool Football_PickSpeed(Zombie* theZombie)
{
    if (theZombie->mZombiePhase != ZombiePhase::PHASE_ZOMBIE_NORMAL)
        return false;
    if ((theZombie->mFootball == FB_ALLSTAR || theZombie->mFootball == FB_BLITZER || theZombie->mFootball == FB_BLITZER_IMP) &&
        theZombie->mFootballState == FB_STATE_CHARGING)
    {
        theZombie->mVelX = FB_CHARGE_SPEED;
        return true;
    }
    if (theZombie->mFootball == FB_GARG)
    {
        theZombie->mVelX = FB_GARG_SPEED;
        return true;
    }
    return false;
}

void Football_DrawTint(Zombie* theZombie, Color& theColorOverride)
{
    Color aTint;
    if (!Football_Tint(theZombie->mFootball, aTint))
        return;
    if (NewLooks_ShadesImp(theZombie))
        aTint = Color(255, 255, 255);   // v5.00: his black jacket and sunglasses instead of the red
    if (theColorOverride.mRed == 255 && theColorOverride.mGreen == 255 && theColorOverride.mBlue == 255)
        theColorOverride = Color(aTint.mRed, aTint.mGreen, aTint.mBlue, theColorOverride.mAlpha);
    if (Football_KnockedOut(theZombie))
        theColorOverride = Color(theColorOverride.mRed * 3 / 4, theColorOverride.mGreen * 3 / 4, theColorOverride.mBlue * 3 / 4, theColorOverride.mAlpha);
}

bool Football_GargThrowNow(Zombie* theZombie)
{
    int aThrows = theZombie->mFootballState;
    return aThrows < 3 && theZombie->mBodyHealth < theZombie->mBodyMaxHealth * (3 - aThrows) / 4;
}

void Football_GargThrew(Zombie* theGarg, Zombie* theImp)
{
    int aThrow = theGarg->mFootballState++;
    if (theImp)
    {
        if (aThrow == 1)
            Football_Make(theImp, FB_ALLSTAR_IMP);
        else if (aThrow == 2)
            Football_Make(theImp, FB_BLITZER_IMP);
    }
    if (theGarg->mFootballState < 3)
    {
        theGarg->mHasObject = true;   // he still has more Imps on his back
        theGarg->ReanimShowPrefix("Zombie_imp", RENDER_GROUP_NORMAL);
        theGarg->ReanimShowTrack("Zombie_gargantuar_whiterope", RENDER_GROUP_NORMAL);
    }
}
