// PvZ 1.5 (v4.63): the Volt-shroom. See VoltShroom.h. Cost, health, range and the 40 a second are Bubba's.
#include "VoltShroom.h"
#include "Board.h"
#include "Cheats.h"
#include "ElectricCurrant.h"
#include "Forest.h"
#include "LightningReed.h"
#include "Plant.h"
#include "Primal.h"
#include "SandboxTiles.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpFoley.h"
#include <algorithm>
#include <cstdlib>
#include <vector>

using namespace Sexy;

static const int SHOCK_TICKS = 50;            // twice a second
static const int SHOCK_DAMAGE = 20;           // shared between everybody he shocks: 40 a second
static const int FOOD_EVERY = 15;             // Plant Food: 20 rounds in 3 seconds
static const int FOOD_DAMAGE = 40;            // to each
static const int NUM_FRAMES = 12;

bool VoltShroom_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_VOLT_SHROOM);
}

const char* VoltShroom_Art(const Plant* thePlant)
{
    static const char* kFrames[NUM_FRAMES] = { "volt_shroom_0", "volt_shroom_1", "volt_shroom_2", "volt_shroom_3", "volt_shroom_4", "volt_shroom_5",
        "volt_shroom_6", "volt_shroom_7", "volt_shroom_8", "volt_shroom_9", "volt_shroom_10", "volt_shroom_11" };
    if (thePlant->mIsAsleep)
        return kFrames[0];
    int aCounter = static_cast<int>(thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41 + 100;
    return kFrames[(aCounter / (thePlant->mStateCountdown > 0 ? 4 : 9)) % NUM_FRAMES];   // faster while he shocks somebody
}

static std::vector<Zombie*> InReach(Plant* thePlant, int theRows, int theTiles)
{
    std::vector<Zombie*> aHits;
    Rect aArea(thePlant->mX - theTiles * 80, 0, (theTiles * 2 + 1) * 80, LawnBottom());
    for (Zombie* aZombie : thePlant->mBoard->mZombies)
    {
        bool aAnyRow = aZombie->CoversRow(thePlant->mRow);
        if (aZombie->mDead || !aZombie->IsOnBoard() || (!aAnyRow && std::abs(aZombie->mRow - thePlant->mRow) > theRows) ||
            !aZombie->EffectedByDamage(thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY)) ||
            SandboxTiles_ZombieHidden(aZombie) || Forest_ZombieHidden(thePlant, aZombie))
            continue;
        Rect aRect = aZombie->GetZombieRect();
        if (aRect.mX < LawnRight() && GetRectOverlap(aArea, aRect) > 0)
            aHits.push_back(aZombie);
    }
    return aHits;
}

static float CapX(const Plant* thePlant) { return thePlant->mX + 42.0f; }
static float CapY(const Plant* thePlant) { return thePlant->mY + 22.0f; }

static void Shock(Plant* thePlant, const std::vector<Zombie*>& theHits, int theDamage, bool theShare)
{
    int aCount = static_cast<int>(theHits.size());
    theDamage *= Electric_Times(thePlant);   // v5.56: a Fila-mint
    for (Zombie* aZombie : theHits)
        LightningReed_BoltTo(CapX(thePlant), CapY(thePlant), aZombie, BOLT_PURPLE);
    for (int i = 0; i < aCount; i++)
    {
        int aDamage = theShare ? std::max(1, theDamage / aCount + (i < theDamage % aCount ? 1 : 0)) : theDamage;
        if (!theHits[i]->mDead)
            theHits[i]->TakeDamage(aDamage, 0U);
    }
    thePlant->mStateCountdown = SHOCK_TICKS + 10;
}

void VoltShroom_Update(Plant* thePlant)
{
    if (thePlant->mBoard == nullptr || thePlant->mIsAsleep || thePlant->mPlantFoodCountdown > 0 || --thePlant->mLaunchCounter > 0)
        return;
    thePlant->mLaunchCounter = SHOCK_TICKS;
    std::vector<Zombie*> aHits = InReach(thePlant, 1, 2);
    if (!aHits.empty())
    {
        if (thePlant->mStateCountdown <= 0)
            thePlant->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);   // only when he starts: he does this all the time
        Shock(thePlant, aHits, SHOCK_DAMAGE, true);
        return;
    }
    for (int aRow : { thePlant->mRow, thePlant->mRow - 1, thePlant->mRow + 1 })
        if (Plant* aEnemy = Cheats_ShooterEnemyPlant(thePlant, aRow))   // a hypnotized plant (or he is one)
        {
            if (std::abs(aEnemy->mPlantCol - thePlant->mPlantCol) > 2)
                continue;
            LightningReed_AddBolt(CapX(thePlant), CapY(thePlant), aEnemy->mX + 40.0f, aEnemy->mY + 40.0f, BOLT_PURPLE);
            aEnemy->mPlantHealth -= SHOCK_DAMAGE;
            aEnemy->mEatenFlashCountdown = std::max(aEnemy->mEatenFlashCountdown, 25);
            thePlant->mStateCountdown = SHOCK_TICKS + 10;
            return;
        }
}

void VoltShroom_FoodTick(Plant* thePlant, int theTick)
{
    if (theTick % FOOD_EVERY != 0 || thePlant->mBoard == nullptr)
        return;
    std::vector<Zombie*> aHits = InReach(thePlant, 2, 3);
    if (aHits.empty())
        return;
    if (theTick % (FOOD_EVERY * 4) == 0)
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);
    Shock(thePlant, aHits, FOOD_DAMAGE, false);
}
