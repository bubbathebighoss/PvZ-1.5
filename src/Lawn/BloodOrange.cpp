// PvZ 1.5 (v4.60): the Blood Orange. See BloodOrange.h.
#include "BloodOrange.h"
#include "Board.h"
#include "Gladiantuar.h"
#include "MegaGatling.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include <algorithm>

using namespace Sexy;

static const int FUSE_TICKS = 100;       // a Cherry Bomb's
static const float FLOAT_HEIGHT = 10.0f; // how far off the ground he floats (a guess)

bool BloodOrange_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_BLOOD_ORANGE);
}

// These keep their health somewhere else, so they always take the damage as a number
static bool OwnHealth(const Zombie* theZombie)
{
    return theZombie->mZombieType == ZombieType::ZOMBIE_BOSS || theZombie->mGladiantuar != GLAD_NONE || theZombie->mSkyDragon || theZombie->mSkyCarrier;
}

void BloodOrange_Hit(const Plant* thePlant, Zombie* theZombie)
{
    // like a Cherry Bomb's blast it goes past shields; what it beats burns to a crisp. With Plant Food it's a whole Cherry Bomb's.
    int aHealth = theZombie->mBodyHealth + theZombie->mHelmHealth + (theZombie->mSwan == 1 ? theZombie->mSwanHP : 0);
    if (thePlant->mPlantFoodPowered || (!OwnHealth(theZombie) && aHealth <= BLOOD_ORANGE_DAMAGE))
        theZombie->ApplyBurn();
    else
        theZombie->TakeDamage(BLOOD_ORANGE_DAMAGE, 18U);

    if (theZombie->mDead || theZombie->IsDeadOrDying() || theZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_BURNED ||
        theZombie->mZombieType == ZombieType::ZOMBIE_BOSS || theZombie->mMindControlled)
        return;
    theZombie->mBloodRage = BLOOD_ORANGE_RAGE_TICKS;   // Gladiantuar_SpeedScale: fast, strong bites, red
    theZombie->UpdateAnimSpeed();
}

void BloodOrange_UpdateZombie(Zombie* theZombie)
{
    if (theZombie->mBloodRage > 0 && --theZombie->mBloodRage == 0)
        theZombie->UpdateAnimSpeed();
}

bool BloodOrange_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    static const char* kFrames[10] = { "blood_orange_0", "blood_orange_1", "blood_orange_2", "blood_orange_3", "blood_orange_4",
        "blood_orange_5", "blood_orange_6", "blood_orange_7", "blood_orange_8", "blood_orange_9" };
    static const char* kBig[3] = { "blood_orange_big_0", "blood_orange_big_1", "blood_orange_big_2" };
    int aCounter = static_cast<int>(thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41 + 100;
    const char* aArt = kFrames[(aCounter / 10) % 10];
    int aFuse = thePlant->mDoSpecialCountdown;
    if (aFuse > 0 && aFuse <= FUSE_TICKS * 45 / 100)   // he swells up right before he blows
        aArt = kBig[std::clamp(2 - aFuse / 15, 0, 2)];
    Image* aImage = ModArt_Get(aArt);
    Image* aNormal = ModArt_Get(kFrames[0]);
    if (aImage == nullptr || aNormal == nullptr)
        return false;
    float aGrown = (aImage->GetHeight() - aNormal->GetHeight()) / 2.0f;   // from his middle, not from the ground
    return MegaGatling_DrawPlantPicture(thePlant, g, theX, theY - FLOAT_HEIGHT + aGrown, aArt);
}
