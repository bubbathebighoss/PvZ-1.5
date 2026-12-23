// PvZ 1.5 (v5.03): the Copper Reed. See CopperReed.h. The 25 sun, the healths and what the rust does are Bubba's, the other
// numbers are Claude's picks.
#include "CopperReed.h"
#include "Board.h"
#include "Cheats.h"
#include "LightningReed.h"
#include "Plant.h"
#include "Primal.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include <algorithm>
#include <cstdlib>
#include <vector>

using namespace Sexy;

static const int kHealth[3] = { 50, 150, 450 };
static const int kRustAt[3] = { 0, 3000, 9000 };   // level 2 after 30 seconds, level 3 after 90
static const int kSickDamage[3] = { 20, 50, 100000 };
static const int SICK_TICKS = 300;                 // how long a sick zombie is green
static const int SICK_WAIT = 60;                   // the rust hits his stomach this long after he ate it
static const int FIRST_GRAB = 1000;
static const int GRAB_EVERY = 2500;
static const int GRAB_POWER = 1500;                // the Lightning Reeds near him stay powered up this long
static const int GRAB_DAMAGE = 200;
static const int FOOD_BOLT_EVERY = 25;             // Plant Food: 12 bolts in 3 seconds
static const int FOOD_BOLT_DAMAGE = 500;
static const int FOOD_POWER = 3000;
static const int FLASH_TICKS = 24;

bool CopperReed_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_COPPER_REED);
}

int CopperReed_RustLevel(const Plant* thePlant)
{
    return thePlant->mRustTicks >= kRustAt[2] ? 3 : thePlant->mRustTicks >= kRustAt[1] ? 2 : 1;
}

int CopperReed_TicksToRust(const Plant* thePlant)
{
    int aLevel = CopperReed_RustLevel(thePlant);
    return aLevel >= 3 ? 0 : kRustAt[aLevel] - thePlant->mRustTicks;
}

const char* CopperReed_Art(const Plant* thePlant)
{
    static const char* kArt[3] = { "copper_reed_1", "copper_reed_2", "copper_reed_3" };
    return kArt[CopperReed_RustLevel(thePlant) - 1];
}

void CopperReed_Setup(Plant* thePlant)
{
    thePlant->mRustTicks = 0;
    thePlant->mGrabWait = FIRST_GRAB;
    thePlant->mPlantHealth = thePlant->mPlantMaxHealth = kHealth[0];
}

// Thunderstrike, or its weather in Sandbox and custom maps: the lightning comes from there (Thunderstrike.cpp)
static bool InStorm()
{
    return Cheats_SandboxWeather() == WEATHER_LIGHTNING;
}

static void SkyBolt(float theX, float theY)
{
    float aTop = theX + 30.0f - Sexy::Rand(60);
    for (int i = -1; i <= 1; i++)   // three together make a thick one, like in Thunderstrike
        LightningReed_AddBolt(aTop + i * 5.0f, -10.0f, theX + i * 3.0f, theY, false);
}

static bool CanStrike(Plant* thePlant, Zombie* theZombie)
{
    return !theZombie->mDead && !theZombie->IsDeadOrDying() && theZombie->IsOnBoard() &&
        theZombie->EffectedByDamage(thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY));
}

void CopperReed_Grab(Plant* thePlant, int thePowerTicks)
{
    Board* aBoard = thePlant->mBoard;
    if (aBoard == nullptr)
        return;
    SkyBolt(thePlant->mX + 37.0f, thePlant->mY + 2.0f);
    thePlant->mStateCountdown = FLASH_TICKS;
    thePlant->mEatenFlashCountdown = std::max(thePlant->mEatenFlashCountdown, 25);
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_THUNDER);

    for (Plant* aPlant : aBoard->mPlants)
        if (!aPlant->mDead && LightningReed_Is(aPlant) && std::abs(aPlant->mPlantCol - thePlant->mPlantCol) <= 1 && std::abs(aPlant->mRow - thePlant->mRow) <= 1)
        {
            LightningReed_AddBolt(thePlant->mX + 37.0f, thePlant->mY + 2.0f, aPlant->mX + 38.0f, aPlant->mY - 2.0f, false);
            LightningReed_PowerUp(aPlant, thePowerTicks);
        }

    // the list first: a zombie that dies can bring others along
    std::vector<Zombie*> aHits;
    int aLeft = thePlant->mX - 80, aRight = thePlant->mX + 160;
    for (Zombie* aZombie : aBoard->mZombies)
    {
        bool aAnyRow = aZombie->mZombieType == ZombieType::ZOMBIE_BOSS || aZombie->mSkyDragon;
        if ((!aAnyRow && std::abs(aZombie->mRow - thePlant->mRow) > 1) || !CanStrike(thePlant, aZombie))
            continue;
        Rect aRect = aZombie->GetZombieRect();
        if (std::min(aRect.mX + aRect.mWidth, aRight) - std::max(aRect.mX, aLeft) >= 12)
            aHits.push_back(aZombie);
    }
    for (Zombie* aZombie : aHits)
        LightningReed_BoltTo(thePlant->mX + 37.0f, thePlant->mY + 2.0f, aZombie, false);
    for (Zombie* aZombie : aHits)
        if (!aZombie->mDead)
            aZombie->TakeDamage(GRAB_DAMAGE, 1U << DAMAGE_BYPASSES_SHIELD);
}

void CopperReed_Update(Plant* thePlant)
{
    if (!CopperReed_Is(thePlant) || thePlant->mBoard == nullptr || !thePlant->IsInPlay())
        return;
    int aLevel = CopperReed_RustLevel(thePlant);
    if (thePlant->mRustTicks < kRustAt[2])
        thePlant->mRustTicks++;
    int aNow = CopperReed_RustLevel(thePlant);
    if (aNow > aLevel)
    {
        // what he has lost stays lost, the new rust comes on top
        thePlant->mPlantHealth += kHealth[aNow - 1] - kHealth[aLevel - 1];
        thePlant->mPlantMaxHealth = kHealth[aNow - 1];
        thePlant->mEatenFlashCountdown = std::max(thePlant->mEatenFlashCountdown, 25);
    }
    if (thePlant->mStateCountdown > 0 && thePlant->mStateCountdown % 8 == 0)
        SkyBolt(thePlant->mX + 37.0f, thePlant->mY + 2.0f);   // the bolt flickers for a moment
    if (InStorm())
        return;   // the storm sends him its own (Thunderstrike.cpp)
    if (--thePlant->mGrabWait <= 0)
    {
        thePlant->mGrabWait = GRAB_EVERY - Sexy::Rand(200);
        CopperReed_Grab(thePlant, GRAB_POWER);
    }
}

void CopperReed_FoodTick(Plant* thePlant, int theTick)
{
    Board* aBoard = thePlant->mBoard;
    if (aBoard == nullptr || theTick % FOOD_BOLT_EVERY != 0)
        return;
    bool aStruck = false;
    if (theTick == 0)
        for (Plant* aPlant : aBoard->mPlants)
            if (!aPlant->mDead && LightningReed_Is(aPlant))
            {
                SkyBolt(aPlant->mX + 38.0f, aPlant->mY - 2.0f);
                LightningReed_PowerUp(aPlant, InStorm() ? 0 : FOOD_POWER);
                aStruck = true;
            }
    std::vector<Zombie*> aPicks;
    for (Zombie* aZombie : aBoard->mZombies)
        if (CanStrike(thePlant, aZombie) && aZombie->GetZombieRect().mX < LawnRight())
            aPicks.push_back(aZombie);
    if (!aPicks.empty())
    {
        Zombie* aZombie = aPicks[Sexy::Rand(static_cast<int>(aPicks.size()))];
        Rect aRect = aZombie->GetZombieRect();
        SkyBolt(aRect.mX + aRect.mWidth / 2.0f, aRect.mY + aRect.mHeight * 0.6f);
        aZombie->TakeDamage(FOOD_BOLT_DAMAGE, 1U << DAMAGE_BYPASSES_SHIELD);
        aStruck = true;
    }
    if (aStruck)
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_THUNDER);
}

// ---- the rust in a zombie's stomach ----------------------------------------------------------

static void MakeSick(Zombie* theZombie, int theLevel)
{
    if (theZombie->mSickTicks <= SICK_TICKS - SICK_WAIT)
        theZombie->mSickLevel = 0;   // the last one has done its damage already
    theZombie->mSickLevel = std::max(theZombie->mSickLevel, theLevel);
    theZombie->mSickTicks = SICK_TICKS;
}

void CopperReed_Eaten(Plant* thePlant, Zombie* theZombie)
{
    if (!CopperReed_Is(thePlant))
        return;
    int aLevel = CopperReed_RustLevel(thePlant);
    MakeSick(theZombie, aLevel);
    for (Zombie* aZombie : theZombie->mBoard->mZombies)   // and the others at the same plate
        if (aZombie != theZombie && !aZombie->mDead && !aZombie->IsDeadOrDying() && aZombie->mIsEating && aZombie->mRow == thePlant->mRow &&
            aZombie->mMindControlled == theZombie->mMindControlled && aZombie->FindPlantTarget(ZombieAttackType::ATTACKTYPE_CHEW) == thePlant)
            MakeSick(aZombie, aLevel);
}

void CopperReed_UpdateSick(Zombie* theZombie)
{
    if (theZombie->IsDeadOrDying())
    {
        theZombie->mSickTicks = 0;
        return;
    }
    if (--theZombie->mSickTicks == SICK_TICKS - SICK_WAIT)
        theZombie->TakeDamage(kSickDamage[std::clamp(theZombie->mSickLevel, 1, 3) - 1], 1U << DAMAGE_BYPASSES_SHIELD);
}
