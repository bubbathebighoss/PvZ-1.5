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
#include <iterator>

using namespace Sexy;

bool DeepSea_DrawPictureZombie(Zombie* theZombie, Graphics* g, const char* theName, float theScale);   // DeepSea.cpp

static const int GIGA_DANCER_HEALTH = 1000;   // a Dancing Zombie has 500
static const int DANCE_TICKS = 6;             // each of the 12 pictures of his dance

void GigaDancer_Make(Zombie* theZombie)
{
    if (theZombie == nullptr || theZombie->mZombieType != ZombieType::ZOMBIE_DANCER)
        return;
    theZombie->mGigaDancer = 1;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = GIGA_DANCER_HEALTH;
    theZombie->mScaleZombie = 1.0f;   // a Dancing Zombie is 0.8
}

bool GigaDancer_Mirrored(Zombie* theZombie)
{
    if (!theZombie->mGigaDancer)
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
