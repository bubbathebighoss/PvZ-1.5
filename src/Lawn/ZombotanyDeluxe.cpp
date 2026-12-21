// PvZ 1.5 (v3.32): Zombotany Deluxe and its plant zombies. See ZombotanyDeluxe.h.
#include "ZombotanyDeluxe.h"
#include "Board.h"
#include "Challenge.h"
#include "Plant.h"
#include "Zombie.h"
#include "Projectile.h"
#include "Blizzard.h"
#include "Cheats.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/Reanimator.h"
#include "../PvzpLib/Attachment.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpParticle.h"
#include "System/ReanimationLawn.h"
#include <algorithm>
#include <cstring>

using namespace Sexy;

static bool gZTDActive = false;
static int gSunflowersSent = 0;     // Sunflower Zombies made this game (a Twin needs 2 first)
static bool gMakingChild = false;   // zombies a Sunflower Zombie makes stay plain

static const int SUN_FIRST_TICKS = 600;      // a Sunflower Zombie's first zombie, 6 s after he's on the lawn
static const int SUN_EVERY_TICKS = 1800;     // then one every 18 s (Twin: the same)
static const int CHEW_TICKS = 2500;          // a Chomper Zombie chews 25 s
static const float CHEW_SPEED = 0.35f;       // and walks at about a third of his speed meanwhile
static const int POTATO_ARM_TICKS = 150;     // a Potato Mine Zombie arms 1.5 s after he's on the lawn
static const int SHROOM_IMPS = 3;            // a Sun-shroom Zombie makes 3 Imps, then grows up and makes Basic Zombies
static const int SNOW_SLOW_TICKS = 1000;     // a Snow Pea Zombie's pea slows a plant 10 s
// (all the numbers are guesses)

struct ZTDKind
{
    const char*     mName;
    ZombieType      mBody;          // what he's built on
    ReanimationType mHead;          // his plant (on the neck, or the Jack's box for the Cherry Bomb)
    const char*     mIdle;          // the plant's idle animation
    float           mX, mY, mScale; // where the plant sits (v3.33: Y moved down from Bubba's screenshot, the heads floated above the neck)
};

static const ZTDKind kKinds[NUM_ZTD_KINDS] = {
    { "",                       ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_NONE,           "",              0, 0, 0 },
    { "Sunflower Zombie",       ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_SUNFLOWER,      "anim_idle",     62.0f, 18.0f, 0.75f },
    { "Twin Sunflower Zombie",  ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_TWIN_SUNFLOWER, "anim_idle",     62.0f, 20.0f, 0.75f },
    { "Cherry Bomb Zombie",     ZombieType::ZOMBIE_JACK_IN_THE_BOX, ReanimationType::REANIM_CHERRYBOMB,     "anim_idle",     0, 0, 0.8f },
    { "Snow Pea Zombie",        ZombieType::ZOMBIE_PEA_HEAD,        ReanimationType::REANIM_SNOWPEA,        "anim_head_idle", 65.0f, -5.0f, 1.0f },
    { "Repeater Zombie",        ZombieType::ZOMBIE_PEA_HEAD,        ReanimationType::REANIM_REPEATER,       "anim_head_idle", 65.0f, -5.0f, 1.0f },
    { "Chomper Zombie",         ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_CHOMPER,        "anim_idle",     66.0f, 24.0f, 0.65f },
    { "Potato Mine Zombie",     ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_POTATOMINE,     "anim_idle",     60.0f, -8.0f, 0.8f },
    { "Sun-shroom Zombie",      ZombieType::ZOMBIE_NORMAL,          ReanimationType::REANIM_SUNSHROOM,      "anim_idle",     62.0f, 12.0f, 0.8f },
};

static LawnApp* App() { return static_cast<LawnApp*>(gSexyAppBase); }

bool ZombotanyDeluxe_Active()
{
    LawnApp* aApp = App();
    return gZTDActive && aApp && aApp->mGameMode == GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_1;
}

bool ZombotanyDeluxe_Open(LawnApp* theApp, bool theCheat)
{
    return theCheat || theApp->HasBeatenChallenge(GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS_2);
}

void ZombotanyDeluxe_Start(LawnApp* theApp)
{
    Cheats_ClearModeVariants();
    gZTDActive = true;
    gSunflowersSent = 0;
    theApp->PreNewGame(GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_1, true);
}

void ZombotanyDeluxe_ClearFlag()
{
    gZTDActive = false;
}

const char* ZombotanyDeluxe_Name(int theKind)
{
    return theKind > ZTD_NONE && theKind < NUM_ZTD_KINDS ? kKinds[theKind].mName : "";
}

static int Round(Board* theBoard)
{
    return theBoard && theBoard->mChallenge ? theBoard->mChallenge->mSurvivalStage : 0;
}

// ---- looks ---------------------------------------------------------------------------------------------------------
static void PlayAnim(Reanimation* theReanim, const char* theAnim, ReanimLoopType theLoop, float theRate)
{
    if (theReanim && theReanim->TrackExists(theAnim))
        theReanim->PlayReanim(theAnim, theLoop, 10, theRate);
}

// the plant on his neck, where a Peashooter Zombie's head goes
static void PlantHead(Zombie* theZombie, const ZTDKind& theKind)
{
    LawnApp* aApp = theZombie->mApp;
    Reanimation* aBodyReanim = aApp->ReanimationTryToGet(theZombie->mBodyReanimID);
    if (aBodyReanim == nullptr || !aBodyReanim->TrackExists("anim_head1"))
        return;
    ReanimatorTrackInstance* aTrack = aBodyReanim->GetTrackInstanceByName("anim_head1");
    Reanimation* aOld = aApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID);
    if (aOld)
    {
        AttachmentReanimTypeDie(aTrack->mAttachmentID, aOld->mReanimationType);
        aOld->ReanimationDie();
    }
    theZombie->ReanimShowPrefix("anim_hair", RENDER_GROUP_HIDDEN);
    theZombie->ReanimShowPrefix("anim_head2", RENDER_GROUP_HIDDEN);
    aTrack->mImageOverride = IMAGE_BLANK;
    aBodyReanim->mFrameBasePose = 0;   // offsets are in the frame-0 pose, like the Peashooter Zombie's
    Reanimation* aHead = aApp->AddReanimation(0.0f, 0.0f, 0, theKind.mHead);
    PlayAnim(aHead, theKind.mIdle, ReanimLoopType::REANIM_LOOP, 15.0f);
    theZombie->mSpecialHeadReanimID = aApp->ReanimationGetID(aHead);
    AttachEffect* aEffect = AttachReanim(aTrack->mAttachmentID, aHead, 0.0f, 0.0f);
    if (aEffect)
        PvzpScaleRotateTransformMatrix(aEffect->mOffset, theKind.mX, theKind.mY, 0.2f, -theKind.mScale, theKind.mScale);
}

// the Cherry Bomb Zombie: the Jack's box and handle are hidden and a Cherry Bomb rides where the box was
static void CherryBox(Zombie* theZombie, const ZTDKind& theKind)
{
    LawnApp* aApp = theZombie->mApp;
    Reanimation* aBodyReanim = aApp->ReanimationTryToGet(theZombie->mBodyReanimID);
    if (aBodyReanim == nullptr || !aBodyReanim->TrackExists("Zombie_jackbox_box"))
        return;
    int aBoxTrack = aBodyReanim->FindTrackIndex("Zombie_jackbox_box");
    theZombie->ReanimShowPrefix("Zombie_jackbox_box", RENDER_GROUP_HIDDEN);
    theZombie->ReanimShowPrefix("Zombie_jackbox_handle", RENDER_GROUP_HIDDEN);
    aBodyReanim->mFrameBasePose = 0;
    SexyTransform2D aBase;
    aBodyReanim->GetTrackBasePoseMatrix(aBoxTrack, aBase);
    SexyVector2 aPoint = aBase * SexyVector2(30.0f, 30.0f);   // about the middle of the box picture (a guess)
    Reanimation* aCherry = aApp->AddReanimation(0.0f, 0.0f, 0, theKind.mHead);
    PlayAnim(aCherry, theKind.mIdle, ReanimLoopType::REANIM_LOOP, 15.0f);
    theZombie->mZombotany3HeldID = aApp->ReanimationGetID(aCherry);   // the held-plant slot: dies with the body
    AttachEffect* aEffect = AttachReanim(aBodyReanim->mTrackInstances[aBoxTrack].mAttachmentID, aCherry, 0.0f, 0.0f);
    if (aEffect)
        PvzpScaleRotateTransformMatrix(aEffect->mOffset, aPoint.x - 40.0f * theKind.mScale, aPoint.y - 50.0f * theKind.mScale, 0.0f,
            theKind.mScale, theKind.mScale);
}

void ZombotanyDeluxe_Make(Zombie* theZombie, int theKind)
{
    if (theZombie == nullptr || theKind <= ZTD_NONE || theKind >= NUM_ZTD_KINDS)
        return;
    const ZTDKind& aKind = kKinds[theKind];
    if (theZombie->mZombieType != aKind.mBody)
        return;
    theZombie->mZTDeluxe = theKind;
    theZombie->mZTDState = 0;
    theZombie->mZTDTimer = 0;
    if (theKind == ZTD_CHERRY)
        CherryBox(theZombie, aKind);
    else
        PlantHead(theZombie, aKind);

    switch (theKind)
    {
    case ZTD_SUNFLOWER:
        if (theZombie->mFromWave >= 0)
            gSunflowersSent++;   // the ones on the street before a round don't count
        theZombie->mZTDTimer = SUN_FIRST_TICKS;
        break;
    case ZTD_TWIN_SUNFLOWER:
    case ZTD_SUNSHROOM:
        theZombie->mZTDTimer = SUN_FIRST_TICKS;
        break;
    case ZTD_POTATO:
        theZombie->mZTDTimer = POTATO_ARM_TICKS;   // counts down once he's on the lawn; armed at 0 (mZTDState 1)
        break;
    case ZTD_SNOWPEA:
    case ZTD_REPEATER:
        theZombie->mPhaseCounter = std::max(theZombie->mPhaseCounter, 150);
        break;
    default:
        break;
    }
}

Zombie* ZombotanyDeluxe_Spawn(Board* theBoard, int theKind, int theRow, int theFromWave)
{
    if (theKind <= ZTD_NONE || theKind >= NUM_ZTD_KINDS)
        return nullptr;
    ZombieType aType = kKinds[theKind].mBody;
    gMakingChild = true;   // no second roll in OnZombieInit
    Zombie* aZombie = theRow < 0 ? theBoard->AddZombie(aType, theFromWave) : theBoard->AddZombieInRow(aType, theRow, theFromWave);
    gMakingChild = false;
    if (aZombie)
        ZombotanyDeluxe_Make(aZombie, theKind);
    return aZombie;
}

// ---- which zombies come ----------------------------------------------------------------------------------------------
void ZombotanyDeluxe_OverrideWaves(Board* theBoard)
{
    if (!ZombotanyDeluxe_Active())
        return;
    // Most wave zombies become plant zombies, a few more each round. Peashooter, Jack and Basic zombies are turned into the
    // new plant zombies as they are made (OnZombieInit); the vanilla Zombotany heads come as they are.
    struct Pick { ZombieType mType; int mWeight; int mFromRound; };
    static const Pick kPicks[] = {
        { ZombieType::ZOMBIE_PEA_HEAD,      30, 0 },   // Peashooter / Snow Pea / Repeater Zombies
        { ZombieType::ZOMBIE_NORMAL,        24, 0 },   // Sunflower / Twin / Chomper / Potato Mine Zombies
        { ZombieType::ZOMBIE_WALLNUT_HEAD,  14, 0 },
        { ZombieType::ZOMBIE_SQUASH_HEAD,    8, 1 },
        { ZombieType::ZOMBIE_JACK_IN_THE_BOX, 8, 1 },  // Cherry Bomb Zombies
        { ZombieType::ZOMBIE_JALAPENO_HEAD,  5, 2 },
        { ZombieType::ZOMBIE_GATLING_HEAD,   7, 2 },
        { ZombieType::ZOMBIE_TALLNUT_HEAD,   6, 3 },
    };
    int aRound = Round(theBoard);
    int aTotal = 0;
    for (const Pick& aPick : kPicks)
        if (aRound >= aPick.mFromRound)
            aTotal += aPick.mWeight;
    for (int w = 0; w < theBoard->mNumWaves && w < MAX_ZOMBIE_WAVES; w++)
    {
        for (int i = 0; i < MAX_ZOMBIES_IN_WAVE && theBoard->mZombiesInWave[w][i] != ZombieType::ZOMBIE_INVALID; i++)
        {
            ZombieType& aType = theBoard->mZombiesInWave[w][i];
            if (aType == ZombieType::ZOMBIE_FLAG || aType == ZombieType::ZOMBIE_BOSS)
                continue;   // v3.34 (Bubba): every other zombie is a plant zombie, no regular ones
            int aRoll = Sexy::Rand(aTotal);
            for (const Pick& aPick : kPicks)
            {
                if (aRound < aPick.mFromRound)
                    continue;
                if (aRoll < aPick.mWeight)
                {
                    aType = aPick.mType;
                    break;
                }
                aRoll -= aPick.mWeight;
            }
            theBoard->mZombieAllowed[aType] = true;   // so they show on the street before the round too
        }
    }
}

void ZombotanyDeluxe_OnZombieInit(Zombie* theZombie)
{
    if (!ZombotanyDeluxe_Active() || gMakingChild || theZombie->mBoard == nullptr || theZombie->mZTDeluxe != ZTD_NONE ||
        theZombie->mZombotany3 != 0 || (theZombie->mFromWave < 0 && theZombie->mFromWave != Zombie::ZOMBIE_WAVE_CUTSCENE))
        return;
    int aRound = Round(theZombie->mBoard);
    int aRoll = Sexy::Rand(100);
    switch (theZombie->mZombieType)
    {
    case ZombieType::ZOMBIE_PEA_HEAD:
        if (aRoll < 30)
            ZombotanyDeluxe_Make(theZombie, ZTD_SNOWPEA);
        else if (aRoll < 60)
            ZombotanyDeluxe_Make(theZombie, ZTD_REPEATER);
        break;   // the rest stay Peashooter Zombies
    case ZombieType::ZOMBIE_JACK_IN_THE_BOX:
        ZombotanyDeluxe_Make(theZombie, ZTD_CHERRY);
        break;
    case ZombieType::ZOMBIE_NORMAL:
    {
        bool aTwin = gSunflowersSent >= 2;
        int aPick = Sexy::Rand(100);
        if (aTwin && aPick < 20)
            ZombotanyDeluxe_Make(theZombie, ZTD_TWIN_SUNFLOWER);
        else if (aPick < 40)
            ZombotanyDeluxe_Make(theZombie, ZTD_SUNFLOWER);
        else if (aPick < 58)
            ZombotanyDeluxe_Make(theZombie, ZTD_SUNSHROOM);
        else if (aPick < 78 || aRound < 1)
            ZombotanyDeluxe_Make(theZombie, ZTD_CHOMPER);
        else
            ZombotanyDeluxe_Make(theZombie, ZTD_POTATO);
        break;
    }
    default:
        break;
    }
}

// ---- what they do ----------------------------------------------------------------------------------------------------
static void MakeChild(Zombie* theZombie, ZombieType theType)
{
    Board* aBoard = theZombie->mBoard;
    int aCol = std::clamp(aBoard->PixelToGridXKeepOnBoard(static_cast<int>(theZombie->mPosX) + 80, static_cast<int>(theZombie->mPosY)) + 1, 1, 8);
    gMakingChild = true;
    Zombie* aNew = aBoard->AddZombieInRow(theType, theZombie->mRow, Zombie::ZOMBIE_WAVE_DEBUG);
    gMakingChild = false;
    if (aNew == nullptr)
        return;
    aNew->RiseFromGrave(aCol, theZombie->mRow);   // climbs out of the lawn just behind him
    if (theZombie->mMindControlled)
        aNew->StartMindControlled();   // a hypnotized Sunflower Zombie makes zombies for you
}

static void Shoot(Zombie* theZombie, bool theSnow)
{
    LawnApp* aApp = theZombie->mApp;
    Board* aBoard = theZombie->mBoard;
    aApp->PlayFoley(FoleyType::FOLEY_THROW);
    Reanimation* aBodyReanim = aApp->ReanimationTryToGet(theZombie->mBodyReanimID);
    if (aBodyReanim == nullptr)
        return;
    int aTrackIndex = aBodyReanim->FindTrackIndex("anim_head1");
    ReanimatorTransform aTransform;
    aBodyReanim->GetCurrentTransform(aTrackIndex, &aTransform);
    float aOriginX = theZombie->mPosX + aTransform.mTransX - 9.0f;
    float aOriginY = theZombie->mPosY + aTransform.mTransY + 6.0f - theZombie->mAltitude;
    if (theZombie->mMindControlled)
    {
        aOriginX += 90.0f * theZombie->mScaleZombie;
        Projectile* aProjectile = aBoard->AddProjectile(aOriginX, aOriginY, theZombie->mRenderOrder, theZombie->mRow,
            theSnow ? ProjectileType::PROJECTILE_SNOWPEA : ProjectileType::PROJECTILE_PEA);
        aProjectile->mDamageRangeFlags = 1;
    }
    else
    {
        Projectile* aProjectile = aBoard->AddProjectile(aOriginX, aOriginY, theZombie->mRenderOrder, theZombie->mRow, ProjectileType::PROJECTILE_ZOMBIE_PEA);
        aProjectile->mMotionType = ProjectileMotion::MOTION_BACKWARDS;
        aProjectile->mZombieSnow = theSnow ? 1 : 0;
    }
}

bool ZombotanyDeluxe_OwnShooter(Zombie* theZombie)
{
    return theZombie->mZTDeluxe == ZTD_SNOWPEA || theZombie->mZTDeluxe == ZTD_REPEATER;
}

static void UpdateShooter(Zombie* theZombie)
{
    // like the Peashooter Zombie (UpdateZombiePeaHead): a shot every 150 ticks; the Repeater's second pea 15 ticks later
    Reanimation* aHead = theZombie->mApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID);
    if (theZombie->mPhaseCounter == 35)
        PlayAnim(aHead, "anim_shooting", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 35.0f);
    else if (theZombie->mPhaseCounter == 0)
    {
        PlayAnim(aHead, "anim_head_idle", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 15.0f);
        Shoot(theZombie, theZombie->mZTDeluxe == ZTD_SNOWPEA);
        theZombie->mPhaseCounter = 150;
    }
    else if (theZombie->mZTDeluxe == ZTD_REPEATER && theZombie->mPhaseCounter == 135)
        Shoot(theZombie, false);
}

static void SetChewing(Zombie* theZombie, bool theOn)
{
    if ((theZombie->mZTDState != 0) == theOn)
        return;
    theZombie->mZTDState = theOn ? 1 : 0;
    theZombie->mVelX = theOn ? theZombie->mVelX * CHEW_SPEED : theZombie->mVelX / CHEW_SPEED;
    theZombie->UpdateAnimSpeed();
    Reanimation* aHead = theZombie->mApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID);
    if (theOn)
        PlayAnim(aHead, "anim_chew", ReanimLoopType::REANIM_LOOP, 15.0f);
    else
        PlayAnim(aHead, "anim_idle", ReanimLoopType::REANIM_LOOP, 15.0f);
}

void ZombotanyDeluxe_Update(Zombie* theZombie)
{
    int aKind = theZombie->mZTDeluxe;
    if (aKind == ZTD_NONE || theZombie->mBoard == nullptr || theZombie->IsDeadOrDying() || !theZombie->mHasHead)
        return;
    LawnApp* aApp = theZombie->mApp;
    if (aApp->mGameScene != GameScenes::SCENE_PLAYING || Cheats_SandboxFrozen() || !theZombie->IsOnBoard())
        return;
    bool aOnLawn = theZombie->mX < 720 && theZombie->mX > -40 && theZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_NORMAL;

    switch (aKind)
    {
    case ZTD_SUNFLOWER:
    case ZTD_TWIN_SUNFLOWER:
        if (!aOnLawn || --theZombie->mZTDTimer > 0)
            break;
        theZombie->mZTDTimer = SUN_EVERY_TICKS;
        if (aKind == ZTD_TWIN_SUNFLOWER && Sexy::Rand(2) == 0)
            MakeChild(theZombie, ZombieType::ZOMBIE_TRAFFIC_CONE);
        else
        {
            MakeChild(theZombie, ZombieType::ZOMBIE_NORMAL);
            if (aKind == ZTD_TWIN_SUNFLOWER)
                MakeChild(theZombie, ZombieType::ZOMBIE_NORMAL);
        }
        aApp->PlayFoley(FoleyType::FOLEY_SUN);
        break;
    case ZTD_SUNSHROOM:
        // mZTDState = how many he has made: Imps while he's small, then he grows and makes Basic Zombies
        if (!aOnLawn || --theZombie->mZTDTimer > 0)
            break;
        theZombie->mZTDTimer = SUN_EVERY_TICKS;
        MakeChild(theZombie, theZombie->mZTDState < SHROOM_IMPS ? ZombieType::ZOMBIE_IMP : ZombieType::ZOMBIE_NORMAL);
        theZombie->mZTDState++;
        if (theZombie->mZTDState == SHROOM_IMPS)
        {
            PlayAnim(aApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID), "anim_bigidle", ReanimLoopType::REANIM_LOOP, 15.0f);
            aApp->PlayFoley(FoleyType::FOLEY_PLANTGROW);
        }
        aApp->PlayFoley(FoleyType::FOLEY_SUN);
        break;
    case ZTD_SNOWPEA:
    case ZTD_REPEATER:
        UpdateShooter(theZombie);
        break;
    case ZTD_CHOMPER:
        if (theZombie->mZTDState != 0 && --theZombie->mZTDTimer <= 0)
        {
            SetChewing(theZombie, false);   // done chewing: back to his speed, and hungry again
            aApp->PlayFoley(FoleyType::FOLEY_CHOMP);
        }
        break;
    case ZTD_POTATO:
        if (theZombie->mZTDState == 0 && aOnLawn && --theZombie->mZTDTimer <= 0)
        {
            theZombie->mZTDState = 1;   // armed: the mine lights up
            Reanimation* aHead = aApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID);
            PlayAnim(aHead, "anim_armed", ReanimLoopType::REANIM_LOOP, 12.0f);
            aApp->PlayFoley(FoleyType::FOLEY_DIRT_RISE);
        }
        break;
    case ZTD_CHERRY:
        if (!theZombie->mHasObject)
        {
            // a Magnet-shroom took the box: the Cherry Bomb goes with it
            if (Reanimation* aCherry = aApp->ReanimationTryToGet(theZombie->mZombotany3HeldID))
                aCherry->ReanimationDie();
            theZombie->mZombotany3HeldID = ReanimationID::REANIMATIONID_NULL;
        }
        break;
    default:
        break;
    }
}

bool ZombotanyDeluxe_EatPlant(Zombie* theZombie, Plant* thePlant)
{
    if (theZombie->mZTDeluxe == ZTD_NONE || !theZombie->mHasHead || thePlant == nullptr || theZombie->mMindControlled)
        return false;
    LawnApp* aApp = theZombie->mApp;
    if (theZombie->mZTDeluxe == ZTD_CHOMPER)
    {
        if (theZombie->mZTDState != 0)
            return true;   // still chewing: he waits in front of it
        // one bite and it's gone
        Reanimation* aHead = aApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID);
        PlayAnim(aHead, "anim_bite", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 24.0f);
        aApp->PlayFoley(FoleyType::FOLEY_BIGCHOMP);
        thePlant->Die();
        theZombie->StopEating();
        theZombie->mZTDTimer = CHEW_TICKS;
        SetChewing(theZombie, true);
        return true;
    }
    if (theZombie->mZTDeluxe == ZTD_POTATO && theZombie->mZTDState == 1)
    {
        // armed: he and the plant go up together
        aApp->PlaySample(Sexy::SOUND_POTATO_MINE);
        aApp->AddPvzpParticle(thePlant->mX + 40.0f, thePlant->mY + 40.0f, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 0),
            ParticleEffect::PARTICLE_POTATO_MINE);
        theZombie->mBoard->ShakeBoard(3, -4);
        thePlant->Die();
        theZombie->StopEating();
        theZombie->DieWithLoot();
        return true;
    }
    return false;
}

bool ZombotanyDeluxe_DropHead(Zombie* theZombie)
{
    int aKind = theZombie->mZTDeluxe;
    if (aKind == ZTD_NONE || aKind == ZTD_CHERRY)
        return false;
    if (theZombie->mZTDeluxe == ZTD_CHOMPER && theZombie->mZTDState != 0)
        SetChewing(theZombie, false);
    if (Zombie::IsZombotany(theZombie->mZombieType))
        return false;   // a Peashooter Zombie body: the game takes care of it
    if (Reanimation* aHead = theZombie->mApp->ReanimationTryToGet(theZombie->mSpecialHeadReanimID))
        aHead->ReanimationDie();
    theZombie->mSpecialHeadReanimID = ReanimationID::REANIMATIONID_NULL;
    theZombie->mApp->AddPvzpParticle(theZombie->mPosX + 60.0f, theZombie->mPosY + 10.0f, theZombie->mRenderOrder + 1, ParticleEffect::PARTICLE_PLANTING);
    return true;
}

void ZombotanyDeluxe_PeaHitPlant(Projectile* theProjectile, Plant* thePlant)
{
    if (theProjectile->mZombieSnow == 0 || thePlant == nullptr)
        return;
    Blizzard_SlowPlant(thePlant, SNOW_SLOW_TICKS);
    theProjectile->mApp->PlayFoley(FoleyType::FOLEY_FROZEN);
}
