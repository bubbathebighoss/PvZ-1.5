// PvZ 1.5 (v4.62): the Lightning Reed. See LightningReed.h. The 125 sun is Bubba's, the other numbers are Claude's picks.
#include "LightningReed.h"
#include "Board.h"
#include "Cheats.h"
#include "Forest.h"
#include "Plant.h"
#include "Primal.h"
#include "SandboxTiles.h"
#include "Scarecrow.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <vector>

using namespace Sexy;

static const int ZAP_TICKS = 150;            // as often as a Peashooter
static const int ZAP_DAMAGE = 20;            // a pea's
static const int JUMP_DAMAGE = 10;           // to each zombie it jumps on to
static const int MAX_JUMPS = 4;
static const float JUMP_RANGE = 120.0f;      // a tile and a half
static const int CROW_DAMAGE = 1000;         // "especially Zombie Crows": always enough
static const int FOOD_EVERY = 15;            // Plant Food: 20 rounds in 3 seconds
static const int FOOD_DAMAGE = 40;
static const int ZAP_ART_TICKS = 24;
static const int BOLT_TICKS = 14;

struct Bolt { float mX1, mY1, mX2, mY2; int mTicks; unsigned int mSeed; bool mPurple; };
static std::vector<Bolt> gBolts;

bool LightningReed_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_LIGHTNING_REED);
}

const char* LightningReed_Art(const Plant* thePlant)
{
    static const char* kIdle[13] = { "lightning_reed_0", "lightning_reed_1", "lightning_reed_2", "lightning_reed_3", "lightning_reed_4",
        "lightning_reed_5", "lightning_reed_6", "lightning_reed_7", "lightning_reed_8", "lightning_reed_9", "lightning_reed_10",
        "lightning_reed_11", "lightning_reed_12" };
    static const char* kZap[3] = { "lightning_reed_zap_0", "lightning_reed_zap_1", "lightning_reed_zap_2" };
    if (thePlant->mBoard != nullptr && thePlant->mStateCountdown > 0)
        return kZap[2 - std::clamp(thePlant->mStateCountdown * 3 / (ZAP_ART_TICKS + 1), 0, 2)];
    int aCounter = static_cast<int>(thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41 + 100;
    return kIdle[(aCounter / 14) % 13];
}

static float MiddleX(Zombie* theZombie)
{
    Rect aRect = theZombie->GetZombieRect();
    return aRect.mX + aRect.mWidth / 2.0f;
}

static float MiddleY(Zombie* theZombie)
{
    if (Scarecrow_IsCrow(theZombie))
        return theZombie->mCrowY;
    Rect aRect = theZombie->GetZombieRect();
    return aRect.mY + aRect.mHeight / 2.0f;
}

static bool CanZap(Plant* thePlant, Zombie* theZombie)
{
    return !theZombie->mDead && theZombie->IsOnBoard() && theZombie->EffectedByDamage(thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY));
}

static bool InHisLanes(Plant* thePlant, Zombie* theZombie)
{
    bool aAnyRow = theZombie->mZombieType == ZombieType::ZOMBIE_BOSS || theZombie->mSkyDragon;
    return (aAnyRow || std::abs(theZombie->mRow - thePlant->mRow) <= 1) && CanZap(thePlant, theZombie) && MiddleX(theZombie) < BOARD_WIDTH &&
        !SandboxTiles_ZombieHidden(theZombie) && !Forest_ZombieHidden(thePlant, theZombie) &&
        GetRectOverlap(thePlant->GetPlantAttackRect(PlantWeapon::WEAPON_PRIMARY), theZombie->GetZombieRect()) >= 0;
}

static void AddBolt(float theX1, float theY1, float theX2, float theY2)
{
    gBolts.push_back({ theX1, theY1, theX2, theY2, BOLT_TICKS, static_cast<unsigned int>(Sexy::Rand(30000)), false });
}

static void Hit(Zombie* theZombie, int theDamage)
{
    theZombie->TakeDamage(Scarecrow_IsCrow(theZombie) ? CROW_DAMAGE : theDamage, 0U);
}

static float BallX(const Plant* thePlant) { return thePlant->mX + 38.0f; }   // the ball on his antenna
static float BallY(const Plant* thePlant) { return thePlant->mY - 2.0f; }

static void ShowZap(Plant* thePlant)
{
    thePlant->mStateCountdown = ZAP_ART_TICKS;
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);   // a short, metal tick
}

void LightningReed_Update(Plant* thePlant)
{
    Board* aBoard = thePlant->mBoard;
    if (aBoard == nullptr || thePlant->mPlantFoodCountdown > 0 || --thePlant->mLaunchCounter > 0)
        return;
    thePlant->mLaunchCounter = ZAP_TICKS - Sexy::Rand(15);

    Zombie* aTarget = nullptr;
    float aBest = 0.0f;
    for (Zombie* aZombie : aBoard->mZombies)
    {
        if (!InHisLanes(thePlant, aZombie))
            continue;
        float aAway = std::fabs(MiddleX(aZombie) - thePlant->mX - 40.0f);
        if (aTarget == nullptr || aAway < aBest)
        {
            aTarget = aZombie;
            aBest = aAway;
        }
    }
    if (aTarget == nullptr)
    {
        for (int aRow : { thePlant->mRow, thePlant->mRow - 1, thePlant->mRow + 1 })
            if (Plant* aEnemy = Cheats_ShooterEnemyPlant(thePlant, aRow))   // a hypnotized plant (or he is one)
            {
                AddBolt(BallX(thePlant), BallY(thePlant), aEnemy->mX + 40.0f, aEnemy->mY + 40.0f);
                aEnemy->mPlantHealth -= ZAP_DAMAGE;
                aEnemy->mEatenFlashCountdown = std::max(aEnemy->mEatenFlashCountdown, 25);
                ShowZap(thePlant);
                return;
            }
        return;
    }

    // first the whole chain, then the damage: a zombie that dies can bring others along
    std::vector<Zombie*> aChain = { aTarget };
    while (static_cast<int>(aChain.size()) <= MAX_JUMPS)
    {
        Zombie* aFrom = aChain.back();
        Zombie* aNext = nullptr;
        float aNear = JUMP_RANGE;
        for (Zombie* aZombie : aBoard->mZombies)
        {
            if (!CanZap(thePlant, aZombie) || std::find(aChain.begin(), aChain.end(), aZombie) != aChain.end())
                continue;
            float aAway = std::hypot(MiddleX(aZombie) - MiddleX(aFrom), MiddleY(aZombie) - MiddleY(aFrom));
            if (aAway <= aNear)
            {
                aNear = aAway;
                aNext = aZombie;
            }
        }
        if (aNext == nullptr)
            break;
        aChain.push_back(aNext);
    }
    float aX = BallX(thePlant), aY = BallY(thePlant);
    for (Zombie* aZombie : aChain)
    {
        float aToX = MiddleX(aZombie), aToY = MiddleY(aZombie);
        AddBolt(aX, aY, aToX, aToY);
        aX = aToX;
        aY = aToY;
    }
    ShowZap(thePlant);
    for (size_t i = 0; i < aChain.size(); i++)
        if (!aChain[i]->mDead)
            Hit(aChain[i], i == 0 ? ZAP_DAMAGE : JUMP_DAMAGE);
}

void LightningReed_FoodTick(Plant* thePlant, int theTick)
{
    if (theTick % FOOD_EVERY != 0 || thePlant->mBoard == nullptr)
        return;
    std::vector<Zombie*> aHits;
    for (Zombie* aZombie : thePlant->mBoard->mZombies)
        if (InHisLanes(thePlant, aZombie))
            aHits.push_back(aZombie);
    if (aHits.empty())
        return;
    for (Zombie* aZombie : aHits)
        AddBolt(BallX(thePlant), BallY(thePlant), MiddleX(aZombie), MiddleY(aZombie));
    ShowZap(thePlant);
    for (Zombie* aZombie : aHits)
        if (!aZombie->mDead)
            Hit(aZombie, FOOD_DAMAGE);
}

// ---- The bolts -----------------------------------------------------------------------------

void LightningReed_AddBolt(float theX1, float theY1, float theX2, float theY2, bool thePurple)
{
    AddBolt(theX1, theY1, theX2, theY2);
    gBolts.back().mPurple = thePurple;
}

void LightningReed_BoltTo(float theX, float theY, Zombie* theZombie, bool thePurple)
{
    LightningReed_AddBolt(theX, theY, MiddleX(theZombie), MiddleY(theZombie), thePurple);
}

void LightningReed_Reset() { gBolts.clear(); }

void LightningReed_UpdateBolts(Board* theBoard)
{
    (void)theBoard;
    for (Bolt& aBolt : gBolts)
        aBolt.mTicks--;
    std::erase_if(gBolts, [](const Bolt& b) { return b.mTicks <= 0; });
}

void LightningReed_DrawBolts(Board* theBoard, Graphics* g)
{
    (void)theBoard;
    Graphics aG(*g);
    aG.SetDrawMode(Graphics::DRAWMODE_NORMAL);
    for (const Bolt& aBolt : gBolts)
    {
        // jagged, and a new shape every few ticks
        unsigned int aSeed = aBolt.mSeed + static_cast<unsigned int>(aBolt.mTicks / 4) * 977u;
        float aDX = aBolt.mX2 - aBolt.mX1, aDY = aBolt.mY2 - aBolt.mY1;
        float aLong = std::max(1.0f, std::hypot(aDX, aDY));
        int aParts = std::max(2, static_cast<int>(aLong / 24.0f));
        int aAlpha = std::min(255, aBolt.mTicks * 40);
        float aX = aBolt.mX1, aY = aBolt.mY1;
        for (int i = 1; i <= aParts; i++)
        {
            aSeed = aSeed * 1103515245u + 12345u;
            float aOff = i == aParts ? 0.0f : static_cast<float>((aSeed >> 16) % 21) - 10.0f;
            float aToX = aBolt.mX1 + aDX * i / aParts - aDY / aLong * aOff;
            float aToY = aBolt.mY1 + aDY * i / aParts + aDX / aLong * aOff;
            int aSteps = std::max(1, static_cast<int>(std::hypot(aToX - aX, aToY - aY) / 2.0f));
            for (int k = 0; k < aSteps; k++)
            {
                int px = static_cast<int>(aX + (aToX - aX) * k / aSteps), py = static_cast<int>(aY + (aToY - aY) * k / aSteps);
                aG.SetColor(aBolt.mPurple ? Color(190, 90, 255, aAlpha / 3) : Color(90, 200, 255, aAlpha / 3));
                aG.FillRect(px - 3, py - 3, 6, 6);
                aG.SetColor(Color(240, 252, 255, aAlpha));
                aG.FillRect(px - 1, py - 1, 2, 2);
            }
            aX = aToX;
            aY = aToY;
        }
    }
}
