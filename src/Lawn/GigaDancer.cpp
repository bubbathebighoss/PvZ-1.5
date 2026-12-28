// PvZ 1.5: the Giga Dancer. See GigaDancer.h. Numbers are guesses.
#include "GigaDancer.h"
#include "Board.h"
#include "ModArt.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpParticle.h"
#include "graphics/Graphics.h"
#include <cmath>
#include <cstdlib>
#include <iterator>

using namespace Sexy;

bool DeepSea_DrawPictureZombie(Zombie* theZombie, Graphics* g, const char* theName, float theScale);   // DeepSea.cpp

static const int GIGA_DANCER_HEALTH = 1000;   // a Dancing Zombie has 500
static const int GIGA_CALL_DELAY = 1000;      // before he calls new dancers; a Dancing Zombie waits 100
static const int DANCE_TICKS = 6;             // each of the 12 pictures of his dance

static bool gCalling = false;

bool GigaDancer_Is(const Zombie* theZombie)
{
    return theZombie->mGigaDancer == GIGA_DANCER_HIMSELF;
}

void GigaDancer_Make(Zombie* theZombie)
{
    if (theZombie == nullptr || theZombie->mZombieType != ZombieType::ZOMBIE_DANCER)
        return;
    theZombie->mGigaDancer = GIGA_DANCER_HIMSELF;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = GIGA_DANCER_HEALTH;
    theZombie->mScaleZombie = 1.0f;   // a Dancing Zombie is 0.8
}

bool GigaDancer_Mirrored(Zombie* theZombie)
{
    if (!GigaDancer_Is(theZombie))
        return false;
    bool aMoonwalk = theZombie->mZombiePhase == ZombiePhase::PHASE_DANCER_DANCING_IN && !theZombie->mIsEating;
    return aMoonwalk != theZombie->IsWalkingBackwards();
}

bool GigaDancer_DrawZombie(Zombie* theZombie, Graphics* g)
{
    static const char* kDance[] = { "giga_dancer_0", "giga_dancer_1", "giga_dancer_2", "giga_dancer_3", "giga_dancer_4", "giga_dancer_5",
        "giga_dancer_6", "giga_dancer_7", "giga_dancer_8", "giga_dancer_9", "giga_dancer_10", "giga_dancer_11" };
    static const char* kBare[] = { "giga_dancer_bare_0", "giga_dancer_bare_1", "giga_dancer_bare_2", "giga_dancer_bare_3", "giga_dancer_bare_4",
        "giga_dancer_bare_5", "giga_dancer_bare_6", "giga_dancer_bare_7", "giga_dancer_bare_8", "giga_dancer_bare_9", "giga_dancer_bare_10", "giga_dancer_bare_11" };
    int aCount = static_cast<int>(std::size(kDance));
    int aFrame = 0;
    if (!theZombie->IsOnBoard())
        aFrame = static_cast<int>(theZombie->mApp->mAppCounter / DANCE_TICKS % aCount);   // the Almanac
    else if (!theZombie->IsImmobilizied())
        aFrame = theZombie->mZombieAge / DANCE_TICKS % aCount;
    const char* aName = theZombie->mHasHead ? kDance[aFrame] : kBare[aFrame];
    if (theZombie->mHasHead && (theZombie->mZombiePhase == ZombiePhase::PHASE_DANCER_SNAPPING_FINGERS ||
        theZombie->mZombiePhase == ZombiePhase::PHASE_DANCER_SNAPPING_FINGERS_WITH_LIGHT || theZombie->mZombiePhase == ZombiePhase::PHASE_DANCER_SNAPPING_FINGERS_HOLD))
        aName = "giga_dancer_call";
    if (ModArt_Get(aName) == nullptr)
        return false;

    // the Dancing Zombie's spotlight
    Color aLight;
    bool aLit = theZombie->IsOnBoard() && theZombie->GetDancerSpotlight(aLight);
    Graphics aG(*g);
    aG.SetColorizeImages(true);
    aG.SetColor(aLight);
    if (aLit)
        PvzpDrawImageScaledF(&aG, IMAGE_SPOTLIGHT2, -30.0f, 60.0f, 4.0f, 4.0f);
    Graphics aBody(*g);
    if (GigaDancer_Mirrored(theZombie))
        aBody.TranslateF(22.0f, 0.0f);   // turned around, the Backup Dancers stand a bit further right: keep him in the middle
    bool aDrawn = DeepSea_DrawPictureZombie(theZombie, &aBody, aName, 1.0f);
    aG.SetColor(Color(aLight.mRed, aLight.mGreen, aLight.mBlue, 110));   // thinner than the Dancing Zombie's: his hair is black and would lose its look
    if (aLit)
        PvzpDrawImageScaledF(&aG, IMAGE_SPOTLIGHT, -30.0f, -480.0f, 4.0f, 4.0f);
    return aDrawn;
}

void GigaDancer_HeadFell(PvzpParticleSystem* theParticle)
{
    if (Image* aHead = ModArt_Get("giga_dancer_head"))
        theParticle->OverrideImage(nullptr, aHead);
}

Zombie* GigaDancer_CallDancer(Zombie* theGiga)
{
    gCalling = true;   // Giga Gathering would make him a Giga Dancer too
    Zombie* aDancer = theGiga->mBoard->AddZombie(ZombieType::ZOMBIE_DANCER, theGiga->mFromWave);
    gCalling = false;
    if (aDancer == nullptr)
        return nullptr;
    aDancer->mGigaDancer = GIGA_DANCER_CALLED;
    aDancer->mZombiePhase = ZombiePhase::PHASE_DANCER_RISING;   // SummonBackupDancer does the rest; he doesn't moonwalk in
    aDancer->PickRandomSpeed();
    aDancer->PlayZombieReanim("anim_armraise", ReanimLoopType::REANIM_LOOP, 0, 18.0f);
    return aDancer;
}

bool GigaDancer_Calling()
{
    return gCalling;
}

int GigaDancer_SummonDelay(Zombie* theDancer)
{
    return GigaDancer_Is(theDancer) ? GIGA_CALL_DELAY : 100;
}

// the Giga Dancer who called him, or nullptr when he's gone or no longer his
static Zombie* CallerOf(Zombie* theDancer)
{
    if (theDancer->mGigaDancer != GIGA_DANCER_CALLED || theDancer->mBoard == nullptr)
        return nullptr;
    Zombie* aGiga = theDancer->mBoard->ZombieTryToGet(theDancer->mRelatedZombieID);
    if (aGiga == nullptr || !GigaDancer_Is(aGiga))
        return nullptr;
    ZombieID anId = theDancer->mBoard->ZombieGetID(theDancer);
    for (int i = 0; i < aGiga->NumBackupDancers(); i++)
        if (aGiga->BackupDancerID(i) == anId)
            return aGiga;
    return nullptr;
}

bool GigaDancer_SpotTaken(Zombie* theDancer, int theIndex)
{
    if (theDancer->mGigaDancer != GIGA_DANCER_CALLED)
        return false;
    int aRow = theDancer->mRow + (theIndex == 0 ? -1 : theIndex == 1 ? 1 : 0);
    float aX = theDancer->mPosX + (theIndex == 2 ? -100.0f : theIndex == 3 ? 100.0f : 0.0f);
    Zombie* aGiga = CallerOf(theDancer);
    if (aGiga && !aGiga->IsDeadOrDying() && abs(aRow - aGiga->mRow) <= 1 && fabsf(aX - aGiga->mPosX) < 150.0f)
        return true;   // the square itself is for Dancing Zombies
    for (Zombie* aZombie : theDancer->mBoard->mZombies)
    {
        if (!aZombie->mDead && !aZombie->IsDeadOrDying() && aZombie != theDancer && aZombie->mRow == aRow && aZombie->mMindControlled == theDancer->mMindControlled &&
            (aZombie->mZombieType == ZombieType::ZOMBIE_DANCER || aZombie->mZombieType == ZombieType::ZOMBIE_BACKUP_DANCER) && fabsf(aZombie->mPosX - aX) < 50.0f)
            return true;
    }
    return false;
}

// the Giga Dancer of the group he dances in: himself, one he called, or a Backup Dancer of one he called
static Zombie* GroupOf(Zombie* theZombie)
{
    if (theZombie->mBoard == nullptr)
        return nullptr;
    if (theZombie->mZombieType == ZombieType::ZOMBIE_DANCER)
        return GigaDancer_Is(theZombie) ? theZombie : CallerOf(theZombie);
    if (theZombie->mZombieType != ZombieType::ZOMBIE_BACKUP_DANCER)
        return nullptr;
    Zombie* aDancer = theZombie->mBoard->ZombieTryToGet(theZombie->mRelatedZombieID);
    return aDancer && aDancer->mMindControlled == theZombie->mMindControlled ? CallerOf(aDancer) : nullptr;
}

template <typename T> static bool AnyInGroup(Zombie* theZombie, T theTest)
{
    Zombie* aGiga = GroupOf(theZombie);
    if (aGiga == nullptr)
        return false;
    if (theTest(aGiga))
        return true;
    for (int i = 0; i < aGiga->NumBackupDancers(); i++)
    {
        Zombie* aDancer = aGiga->mBoard->ZombieTryToGet(aGiga->BackupDancerID(i));
        if (aDancer == nullptr)
            continue;
        if (theTest(aDancer))
            return true;
        for (int j = 0; j < aDancer->NumBackupDancers(); j++)
        {
            Zombie* aBackup = aGiga->mBoard->ZombieTryToGet(aDancer->BackupDancerID(j));
            if (aBackup && theTest(aBackup))
                return true;
        }
    }
    return false;
}

bool GigaDancer_GroupStands(Zombie* theZombie)
{
    return AnyInGroup(theZombie, [](Zombie* z) {
        return z->IsImmobilizied() || z->mIsEating || z->mZombiePhase == ZombiePhase::PHASE_DANCER_SNAPPING_FINGERS ||
            z->mZombiePhase == ZombiePhase::PHASE_DANCER_SNAPPING_FINGERS_WITH_LIGHT || z->mZombiePhase == ZombiePhase::PHASE_DANCER_SNAPPING_FINGERS_HOLD;
    });
}

bool GigaDancer_GroupChilled(Zombie* theZombie)
{
    return AnyInGroup(theZombie, [](Zombie* z) { return z->mChilledCounter > 0; });
}

void GigaDancer_LeaveGroup(Zombie* theZombie)
{
    if (Zombie* aGiga = CallerOf(theZombie))
    {
        ZombieID anId = theZombie->mBoard->ZombieGetID(theZombie);
        for (int i = 0; i < aGiga->NumBackupDancers(); i++)
            if (aGiga->BackupDancerID(i) == anId)
                aGiga->BackupDancerID(i) = ZombieID::ZOMBIEID_NULL;
        theZombie->mRelatedZombieID = ZombieID::ZOMBIEID_NULL;
    }
}
