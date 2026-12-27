// PvZ 1.5 (v4.62): the Lightning Reed. See LightningReed.h. The 125 sun is Bubba's, the other numbers are Claude's picks.
#include "LightningReed.h"
#include "Board.h"
#include "Cheats.h"
#include "ElectricCurrant.h"
#include "Forest.h"
#include "ModArt.h"
#include "MortarZapper.h"
#include "Plant.h"
#include "Primal.h"
#include "PuffPack.h"
#include "SandboxTiles.h"
#include "Scarecrow.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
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
// v4.65: one Zaptail's (Bubba: "mini lightning reed"; 5 of them cost 375 sun, three Lightning Reeds)
static const int MINI_DAMAGE = 15;
static const int MINI_JUMP_DAMAGE = 7;
static const int MINI_JUMPS = 2;
// 5 of them with Plant Food: a storm cloud that goes around the lawn (Bubba)
static const int CLOUD_TICKS = 1200;         // 12 seconds
static const int CLOUD_EVERY = 30;
static const int CLOUD_DAMAGE = 40;          // to every zombie near it, each time
static const float CLOUD_RANGE = 130.0f;     // about the 3x3 under it
static const float CLOUD_SPEED = 2.5f;
static const float CLOUD_HIGH = 70.0f;       // how far over the zombies it floats
static const int ZAP_ART_TICKS = 24;
static const int BOLT_TICKS = 14;

struct Bolt { float mX1, mY1, mX2, mY2; int mTicks; unsigned int mSeed; BoltColor mColor; };
static std::vector<Bolt> gBolts;

struct StormCloud { float mX, mY, mToX, mToY; int mTicks; int mDamageFlags; };   // over the spot mX, mY on the lawn
static std::vector<StormCloud> gClouds;

bool LightningReed_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_LIGHTNING_REED);
}

bool Zaptail_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_ZAPTAIL);
}

const char* Zaptail_Art(const Plant* thePlant)
{
    static const char* kArt[ZAPTAIL_MAX] = { "zaptail_1", "zaptail_2", "zaptail_3", "zaptail_4", "zaptail_5" };
    return kArt[std::clamp(thePlant->mZaptails, 1, ZAPTAIL_MAX) - 1];
}

static Plant* ZaptailAt(Board* theBoard, int theCol, int theRow, const Plant* theNotThis)
{
    for (Plant* aPlant : theBoard->mPlants)
        if (!aPlant->mDead && aPlant != theNotThis && aPlant->mPlantCol == theCol && aPlant->mRow == theRow && Zaptail_Is(aPlant) &&
            aPlant->mOnBungeeState != PlantOnBungeeState::GETTING_GRABBED_BY_BUNGEE)
            return aPlant;
    return nullptr;
}

Plant* Zaptail_StackTarget(Board* theBoard, int theCol, int theRow, SeedType theSeedType)
{
    if (theSeedType != SeedType::SEED_ZAPTAIL)
        return nullptr;
    Plant* aPlant = ZaptailAt(theBoard, theCol, theRow, nullptr);
    int aTiny = TinyShroom_Count(theBoard, theCol, theRow);
    if (aPlant != nullptr && aTiny > 0 && aTiny + aPlant->mZaptails >= PUFF_PACK_MAX)
        return nullptr;   // v4.91 (Bubba): with tiny shrooms only 3 in all, so 2 Zaptails and 1 of them
    return aPlant != nullptr && aPlant->mZaptails < ZAPTAIL_MAX ? aPlant : nullptr;
}

void Zaptail_Join(Plant* theStack, int theCount)
{
    theStack->mZaptails = std::min(theStack->mZaptails + theCount, ZAPTAIL_MAX);
    theStack->mPlantHealth = theStack->mPlantMaxHealth;
}

const char* LightningReed_Art(const Plant* thePlant)
{
    static const char* kIdle[13] = { "lightning_reed_0", "lightning_reed_1", "lightning_reed_2", "lightning_reed_3", "lightning_reed_4",
        "lightning_reed_5", "lightning_reed_6", "lightning_reed_7", "lightning_reed_8", "lightning_reed_9", "lightning_reed_10",
        "lightning_reed_11", "lightning_reed_12" };
    static const char* kZap[3] = { "lightning_reed_zap_0", "lightning_reed_zap_1", "lightning_reed_zap_2" };
    if (thePlant->mPowered)
        return "lightning_reed_powered";   // v4.92 (Bubba)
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

static bool CanZapWith(int theDamageFlags, Zombie* theZombie)
{
    return !theZombie->mDead && theZombie->IsOnBoard() && theZombie->EffectedByDamage(theDamageFlags);
}

static bool CanZap(Plant* thePlant, Zombie* theZombie)
{
    return CanZapWith(thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY), theZombie);
}

static bool InHisLanes(Plant* thePlant, Zombie* theZombie)
{
    bool aAnyRow = theZombie->CoversRow(thePlant->mRow);
    return (aAnyRow || std::abs(theZombie->mRow - thePlant->mRow) <= 1) && CanZap(thePlant, theZombie) && MiddleX(theZombie) < LawnRight() &&
        !SandboxTiles_ZombieHidden(theZombie) && !Forest_ZombieHidden(thePlant, theZombie) &&
        GetRectOverlap(thePlant->GetPlantAttackRect(PlantWeapon::WEAPON_PRIMARY), theZombie->GetZombieRect()) >= 0;
}

static void AddBolt(float theX1, float theY1, float theX2, float theY2)
{
    gBolts.push_back({ theX1, theY1, theX2, theY2, BOLT_TICKS, static_cast<unsigned int>(Sexy::Rand(30000)), BOLT_BLUE });
}

static void Hit(Zombie* theZombie, int theDamage)
{
    theZombie->TakeDamage(Scarecrow_IsCrow(theZombie) ? CROW_DAMAGE : theDamage, 0U);
}

// v4.65: where each Zaptail's tip is in the picture of 1..5 of them (gen_zaptail.py prints these)
static const float kTips[ZAPTAIL_MAX][ZAPTAIL_MAX][2] = {
    { { 40.6f, 27.0f } },
    { { 23.6f, 25.0f }, { 57.6f, 27.0f } },
    { { 40.6f, 13.0f }, { 22.6f, 27.0f }, { 58.6f, 27.0f } },
    { { 28.1f, 13.0f }, { 56.1f, 13.0f }, { 19.1f, 27.0f }, { 62.1f, 27.0f } },
    { { 26.6f, 11.0f }, { 56.6f, 11.0f }, { 15.6f, 25.0f }, { 40.6f, 27.0f }, { 65.6f, 25.0f } } };
static int WhoseTurn(const Plant* thePlant) { return std::max(thePlant->mElecShots, 0) % std::clamp(thePlant->mZaptails, 1, ZAPTAIL_MAX); }

static float Squeezed(const Plant* thePlant, float theSpot, float theFixed)   // v4.88: his picture is smaller next to tiny shrooms
{
    return theFixed + (theSpot - theFixed) * PuffPack_ArtScale(thePlant);
}
static float BallX(const Plant* thePlant)   // the ball on his antenna, or the tip of the Zaptail whose turn it is
{
    if (MortarZapper_Is(thePlant))
        return thePlant->mX + MORTAR_ZAPPER_TIP_X;   // v4.93
    return thePlant->mX + (Zaptail_Is(thePlant) ? Squeezed(thePlant, kTips[std::clamp(thePlant->mZaptails, 1, ZAPTAIL_MAX) - 1][WhoseTurn(thePlant)][0], 44.0f) : 38.0f);
}
static float BallY(const Plant* thePlant)
{
    if (MortarZapper_Is(thePlant))
        return thePlant->mY + MORTAR_ZAPPER_TIP_Y;
    return thePlant->mY + (Zaptail_Is(thePlant) ? Squeezed(thePlant, kTips[std::clamp(thePlant->mZaptails, 1, ZAPTAIL_MAX) - 1][WhoseTurn(thePlant)][1], 84.0f) : -2.0f);
}

static void ShowZap(Plant* thePlant)
{
    if (!MortarZapper_Is(thePlant))   // (v4.93: his is for the picture after a shot)
        thePlant->mStateCountdown = ZAP_ART_TICKS;
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);   // a short, metal tick
}

// a zap's way: the first zombie, then up to theJumps more, each the closest one to the last
static std::vector<Zombie*> Chain(Board* theBoard, Zombie* theFirst, int theDamageFlags, int theJumps)
{
    std::vector<Zombie*> aChain = { theFirst };
    while (static_cast<int>(aChain.size()) <= theJumps)
    {
        Zombie* aFrom = aChain.back();
        Zombie* aNext = nullptr;
        float aNear = JUMP_RANGE;
        for (Zombie* aZombie : theBoard->mZombies)
        {
            if (!CanZapWith(theDamageFlags, aZombie) || std::find(aChain.begin(), aChain.end(), aZombie) != aChain.end())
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
    return aChain;
}

void LightningReed_JumpFrom(Board* theBoard, Zombie* theZombie, int theDamageFlags, int theJumps, int theDamage)
{
    std::vector<Zombie*> aChain = Chain(theBoard, theZombie, theDamageFlags, theJumps);
    if (aChain.size() < 2)
        return;
    for (size_t i = 1; i < aChain.size(); i++)
        AddBolt(MiddleX(aChain[i - 1]), MiddleY(aChain[i - 1]), MiddleX(aChain[i]), MiddleY(aChain[i]));
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);
    for (size_t i = 1; i < aChain.size(); i++)
        if (!aChain[i]->mDead)
            Hit(aChain[i], theDamage);
}

void LightningReed_Update(Plant* thePlant)
{
    Board* aBoard = thePlant->mBoard;
    if (aBoard == nullptr || thePlant->mPlantFoodCountdown > 0)
        return;
    bool aMortar = MortarZapper_Is(thePlant);   // v4.93: he zaps like 5 Zaptails, with a clock of his own (mLaunchCounter is his melons')
    bool aMini = Zaptail_Is(thePlant) || aMortar;
    if (aMini && !aMortar)
    {
        // v4.65: two stacks on one tile (the Glove, a Fisherman Zombie) become one; the older plant keeps it
        Plant* aOther = ZaptailAt(aBoard, thePlant->mPlantCol, thePlant->mRow, thePlant);
        if (aOther != nullptr)
        {
            Zaptail_Join(thePlant, aOther->mZaptails);
            aOther->Die();
        }
    }
    if (aMortar)
    {
        if (--thePlant->mElecShots > 0)
            return;
        thePlant->mElecShots = (ZAP_TICKS - Sexy::Rand(15)) / MORTAR_ZAPPER_TAILS;
    }
    else
    {
        thePlant->mLaunchCounter -= thePlant->mPowered ? 2 : 1;   // v4.92: twice as fast once lightning hit him
        if (thePlant->mLaunchCounter > 0)
            return;
        thePlant->mLaunchCounter = ZAP_TICKS - Sexy::Rand(15);
    }
    if (aMini && !aMortar)
    {
        thePlant->mLaunchCounter /= std::clamp(thePlant->mZaptails, 1, ZAPTAIL_MAX);   // they take turns, each as often as a Lightning Reed
        thePlant->mElecShots = (thePlant->mElecShots + 1) % 60;
    }
    const int aTimes = Electric_Times(thePlant);   // v5.56: a Fila-mint
    const int aDamage = (aMini ? MINI_DAMAGE : ZAP_DAMAGE) * aTimes, aJumpDamage = (aMini ? MINI_JUMP_DAMAGE : JUMP_DAMAGE) * aTimes, aJumps = aMini ? MINI_JUMPS : MAX_JUMPS;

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
                aEnemy->mPlantHealth -= aDamage;
                aEnemy->mEatenFlashCountdown = std::max(aEnemy->mEatenFlashCountdown, 25);
                ShowZap(thePlant);
                return;
            }
        return;
    }

    // first the whole chain, then the damage: a zombie that dies can bring others along
    std::vector<Zombie*> aChain = Chain(aBoard, aTarget, thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY), aJumps);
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
            Hit(aChain[i], i == 0 ? aDamage : aJumpDamage);
}

void LightningReed_PowerUp(Plant* thePlant, int theTicks)
{
    if (thePlant->mPowered && thePlant->mPowerTicks == 0)
        return;   // for good already
    thePlant->mPowered = true;
    thePlant->mPowerTicks = theTicks == 0 ? 0 : std::max(thePlant->mPowerTicks, theTicks);
    thePlant->mEatenFlashCountdown = std::max(thePlant->mEatenFlashCountdown, 25);
}

void LightningReed_UpdatePower(Plant* thePlant)
{
    if (thePlant->mPowerTicks > 0 && --thePlant->mPowerTicks == 0)
        thePlant->mPowered = false;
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
    if (Zaptail_Is(thePlant))
        thePlant->mElecShots = (thePlant->mElecShots + 1) % 60;   // v4.65: another one's turn
    for (Zombie* aZombie : aHits)
        AddBolt(BallX(thePlant), BallY(thePlant), MiddleX(aZombie), MiddleY(aZombie));
    ShowZap(thePlant);
    for (Zombie* aZombie : aHits)
        if (!aZombie->mDead)
            Hit(aZombie, FOOD_DAMAGE * Electric_Times(thePlant));
}

// ---- The Zaptails' storm cloud ----------------------------------------------------------------

void Zaptail_StormCloud(Plant* thePlant)
{
    float aX = thePlant->mX + 40.0f, aY = thePlant->mY + 40.0f;
    gClouds.push_back({ aX, aY, aX, aY, CLOUD_TICKS, thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY) });
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_THUNDER);
}

static bool CloudCanZap(const StormCloud& theCloud, Zombie* theZombie)
{
    return !theZombie->mDead && theZombie->IsOnBoard() && theZombie->EffectedByDamage(theCloud.mDamageFlags) && MiddleX(theZombie) < LawnRight();
}

static void UpdateCloud(Board* theBoard, StormCloud& theCloud)
{
    theCloud.mTicks--;
    float aDX = theCloud.mToX - theCloud.mX, aDY = theCloud.mToY - theCloud.mY;
    float aAway = std::hypot(aDX, aDY);
    if (aAway <= CLOUD_SPEED)
    {
        // on to some zombie that isn't under it already, or just somewhere on the lawn
        std::vector<Zombie*> aPicks;
        for (Zombie* aZombie : theBoard->mZombies)
            if (CloudCanZap(theCloud, aZombie) && std::hypot(MiddleX(aZombie) - theCloud.mX, MiddleY(aZombie) - theCloud.mY) > CLOUD_RANGE)
                aPicks.push_back(aZombie);
        if (!aPicks.empty())
        {
            Zombie* aNext = aPicks[Sexy::Rand(static_cast<int>(aPicks.size()))];
            theCloud.mToX = std::clamp(MiddleX(aNext), 40.0f, LawnRight() - 60.0f);
            theCloud.mToY = MiddleY(aNext);
        }
        else
        {
            int aCol = Sexy::Rand(LawnCols()), aRow = Sexy::Rand(LawnLanes(theBoard->StageHas6Rows()));
            theCloud.mToX = theBoard->GridToPixelX(aCol, aRow) + 40.0f;
            theCloud.mToY = theBoard->GridToPixelY(aCol, aRow) + 40.0f;
        }
    }
    else
    {
        theCloud.mX += aDX / aAway * CLOUD_SPEED;
        theCloud.mY += aDY / aAway * CLOUD_SPEED;
    }
    if (theCloud.mTicks % CLOUD_EVERY != 0)
        return;
    std::vector<Zombie*> aHits;
    for (Zombie* aZombie : theBoard->mZombies)
        if (CloudCanZap(theCloud, aZombie) && std::hypot(MiddleX(aZombie) - theCloud.mX, MiddleY(aZombie) - theCloud.mY) <= CLOUD_RANGE)
            aHits.push_back(aZombie);
    if (aHits.empty())
        return;
    for (Zombie* aZombie : aHits)
        AddBolt(theCloud.mX, theCloud.mY - CLOUD_HIGH, MiddleX(aZombie), MiddleY(aZombie));
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);
    for (Zombie* aZombie : aHits)
        if (!aZombie->mDead)
            Hit(aZombie, CLOUD_DAMAGE);
}

static void DrawClouds(Graphics* g)
{
    Image* aImage = gClouds.empty() ? nullptr : ModArt_Get("zaptail_cloud");
    for (const StormCloud& aCloud : gClouds)
    {
        float aIn = std::min({ (CLOUD_TICKS - aCloud.mTicks) / 40.0f, aCloud.mTicks / 60.0f, 1.0f });
        Graphics aG(*g);
        int aX = static_cast<int>(aCloud.mX), aY = static_cast<int>(aCloud.mY - CLOUD_HIGH - 20.0f + 3.0f * std::sin(aCloud.mTicks * 0.05f));
        aG.SetColor(Color(0, 0, 20, static_cast<int>(45 * aIn)));   // its shadow
        aG.FillRect(aX - 44, static_cast<int>(aCloud.mY) + 26, 88, 14);
        aG.FillRect(aX - 32, static_cast<int>(aCloud.mY) + 21, 64, 24);
        if (aImage == nullptr)
            continue;
        aG.SetColorizeImages(true);
        aG.SetColor(Color(255, 255, 255, static_cast<int>(235 * aIn)));
        aG.DrawImage(aImage, aX - aImage->GetWidth() / 2, aY - aImage->GetHeight() / 2);
    }
}

// ---- The bolts -----------------------------------------------------------------------------

void LightningReed_AddBolt(float theX1, float theY1, float theX2, float theY2, BoltColor theColor)
{
    AddBolt(theX1, theY1, theX2, theY2);
    gBolts.back().mColor = theColor;
}

void LightningReed_BoltTo(float theX, float theY, Zombie* theZombie, BoltColor theColor)
{
    LightningReed_AddBolt(theX, theY, MiddleX(theZombie), MiddleY(theZombie), theColor);
}

void LightningReed_Reset() { gBolts.clear(); gClouds.clear(); }

void LightningReed_UpdateBolts(Board* theBoard)
{
    for (size_t i = 0; i < gClouds.size(); i++)
        UpdateCloud(theBoard, gClouds[i]);
    std::erase_if(gClouds, [](const StormCloud& c) { return c.mTicks <= 0; });
    for (Bolt& aBolt : gBolts)
        aBolt.mTicks--;
    std::erase_if(gBolts, [](const Bolt& b) { return b.mTicks <= 0; });
}

// one jagged line; the seed says how it bends
void LightningReed_DrawJagged(Graphics* g, float theX1, float theY1, float theX2, float theY2, unsigned int theSeed, int theAlpha, BoltColor theColor)
{
    static const Color kGlow[3] = { Color(90, 200, 255), Color(190, 90, 255), Color(255, 30, 70) };
    Graphics aG(*g);
    aG.SetDrawMode(Graphics::DRAWMODE_NORMAL);
    const Color& aGlow = kGlow[theColor];
    float aDX = theX2 - theX1, aDY = theY2 - theY1;
    float aLong = std::max(1.0f, std::hypot(aDX, aDY));
    int aParts = std::max(2, static_cast<int>(aLong / 24.0f));
    float aX = theX1, aY = theY1;
    for (int i = 1; i <= aParts; i++)
    {
        theSeed = theSeed * 1103515245u + 12345u;
        float aOff = i == aParts ? 0.0f : static_cast<float>((theSeed >> 16) % 21) - 10.0f;
        float aToX = theX1 + aDX * i / aParts - aDY / aLong * aOff;
        float aToY = theY1 + aDY * i / aParts + aDX / aLong * aOff;
        int aSteps = std::max(1, static_cast<int>(std::hypot(aToX - aX, aToY - aY) / 2.0f));
        for (int k = 0; k < aSteps; k++)
        {
            int px = static_cast<int>(aX + (aToX - aX) * k / aSteps), py = static_cast<int>(aY + (aToY - aY) * k / aSteps);
            aG.SetColor(Color(aGlow.mRed, aGlow.mGreen, aGlow.mBlue, theAlpha / 3));
            aG.FillRect(px - 3, py - 3, 6, 6);
            aG.SetColor(theColor == BOLT_RED ? Color(255, 215, 225, theAlpha) : Color(240, 252, 255, theAlpha));
            aG.FillRect(px - 1, py - 1, 2, 2);
        }
        aX = aToX;
        aY = aToY;
    }
}

void LightningReed_DrawBolts(Board* theBoard, Graphics* g)
{
    (void)theBoard;
    DrawClouds(g);
    for (const Bolt& aBolt : gBolts)   // a new shape every few ticks
        LightningReed_DrawJagged(g, aBolt.mX1, aBolt.mY1, aBolt.mX2, aBolt.mY2, aBolt.mSeed + static_cast<unsigned int>(aBolt.mTicks / 4) * 977u,
            std::min(255, aBolt.mTicks * 40), aBolt.mColor);
}
