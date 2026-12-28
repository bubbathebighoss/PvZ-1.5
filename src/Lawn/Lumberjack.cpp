#include "Lumberjack.h"
#include "Board.h"
#include "Challenge.h"
#include "Cheats.h"
#include "GridItem.h"
#include "ModArt.h"
#include "Plant.h"
#include "Projectile.h"
#include "Zombie.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpParticle.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include <algorithm>
#include <cmath>
#include <vector>

using namespace Sexy;

bool DeepSea_DrawPictureZombie(Zombie* theZombie, Graphics* g, const char* theName, float theScale);   // DeepSea.cpp

enum LumberState
{
    LUMBER_NONE,
    LUMBER_LOG,      // walking in with his log
    LUMBER_AXE,      // the log is down, the axe is out
    LUMBER_SWING,    // winding up
    LUMBER_HIT,      // it landed
    LUMBER_DONE      // a normal zombie from here on
};

static const int LUMBER_HEALTH = 900;        // a Basic Zombie has 270 (a guess)
static const int LUMBER_DROP_HEALTH = 600;   // he puts the log down at this much (a guess)
static const int LUMBER_FIRST_LEVEL = 2;     // Bubba: Forest 2
static const int LUMBER_FIRST_WAVE = 2;      // from the third wave on (a guess)
static const int LUMBER_CHANCE = 12;         // % of the Forest's Basic Zombies (a guess)
static const int LOG_HEALTH = 600;           // 30 peas (a guess)
static const int EXPLOSION_DAMAGE = 1800;
static const int AXE_DAMAGE = 3000;          // ten times a normal plant's health; a Wall-nut just lives through it (a guess)
static const int PLACE_TICKS = 50;
static const int SWING_TICKS = 45;           // the axe goes up
static const int HIT_TICKS = 30;             // and stays in the plant for a moment
static const int NUM_FRAMES = 9;
static const float LOOP_DISTANCE = 23.0f;    // his picture loops once in this many px, like the Leaf Blower's

void Lumberjack_Make(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mLumberjack = LUMBER_LOG;
    theZombie->mLumberTimer = 0;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = LUMBER_HEALTH;
}

void Lumberjack_OnZombieInit(Zombie* theZombie)
{
    if (Cheats_ForestLevel() < LUMBER_FIRST_LEVEL || theZombie->mZombieType != ZombieType::ZOMBIE_NORMAL ||
        theZombie->mFromWave < LUMBER_FIRST_WAVE || theZombie->mLeafBlower)
        return;
    if (Sexy::Rand(100) < LUMBER_CHANCE)
        Lumberjack_Make(theZombie);
}

bool Lumberjack_Busy(const Zombie* theZombie)
{
    return theZombie->mLumberjack != LUMBER_NONE && theZombie->mLumberTimer > 0;
}

// ---- The log ----------------------------------------------------------------------------

GridItem* Lumberjack_LogAt(Board* theBoard, int theGridX, int theGridY)
{
    return theBoard->GetGridItemAt(GridItemType::GRIDITEM_LOG, theGridX, theGridY);
}

static bool IsLog(const GridItem* theItem) { return !theItem->mDead && theItem->mGridItemType == GridItemType::GRIDITEM_LOG; }

static bool CanPutLog(Board* theBoard, int theCol, int theRow)
{
    if (theCol < 0 || theCol >= LawnCols())
        return false;
    for (GridItem* aItem : theBoard->mGridItems)
        if (!aItem->mDead && aItem->mGridX == theCol && aItem->mGridY == theRow &&
            aItem->mGridItemType != GridItemType::GRIDITEM_LADDER && aItem->mGridItemType != GridItemType::GRIDITEM_RAKE)
            return false;   // a bush, gravestone, crater, vase or another log is in the way
    return true;
}

static void DamageLog(GridItem* theLog, int theDamage)
{
    Board* aBoard = theLog->mBoard;
    theLog->mGridItemCounter -= theDamage;
    theLog->mTransparentCounter = 10;   // shakes
    if (theLog->mGridItemCounter > 0)
        return;
    float aX = static_cast<float>(aBoard->GridToPixelX(theLog->mGridX, theLog->mGridY) + 40);
    float aY = static_cast<float>(aBoard->GridToPixelY(theLog->mGridX, theLog->mGridY) + 70);
    aBoard->mApp->AddPvzpParticle(aX, aY, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, theLog->mGridY, 0), ParticleEffect::PARTICLE_PLANTING);
    aBoard->mApp->PlaySample(SOUND_BONK);
    theLog->GridItemDie();
}

void Lumberjack_UpdateLog(GridItem* theLog)
{
    if (theLog->mTransparentCounter > 0)
        theLog->mTransparentCounter--;
}

void Lumberjack_DrawLog(GridItem* theLog, Graphics* g)
{
    Board* aBoard = theLog->mBoard;
    float aCenter = static_cast<float>(aBoard->GridToPixelX(theLog->mGridX, theLog->mGridY) + 40);
    float aBottom = static_cast<float>(aBoard->GridToPixelY(theLog->mGridX, theLog->mGridY) + 92);
    if (theLog->mTransparentCounter > 0)
        aCenter += std::sin(theLog->mTransparentCounter * 1.5f) * 2.0f;
    Graphics aG(*g);
    Image* aImage = ModArt_Get("lumberjack_log");
    if (aImage != nullptr)
    {
        aG.SetColorizeImages(false);
        aG.DrawImageF(aImage, aCenter - aImage->GetWidth() / 2.0f, aBottom - aImage->GetHeight());
    }
    else
    {
        aG.SetColor(Color(110, 72, 36));
        aG.FillRect(static_cast<int>(aCenter) - 36, static_cast<int>(aBottom) - 50, 72, 50);
    }
    // cracks as it wears down (drawn shapes, spots are guesses)
    int aCracks = theLog->mGridItemCounter * 3 <= LOG_HEALTH ? 2 : theLog->mGridItemCounter * 3 <= LOG_HEALTH * 2 ? 1 : 0;
    aG.SetColor(Color(40, 22, 10));
    for (int i = 0; i < aCracks; i++)
    {
        int x = static_cast<int>(aCenter) - 18 + i * 24;
        int y = static_cast<int>(aBottom) - 40 + i * 4;
        for (int w = 0; w < 2; w++)
        {
            aG.DrawLine(x + w, y, x + 6 + w, y + 9);
            aG.DrawLine(x + 6 + w, y + 9, x + 1 + w, y + 16);
            aG.DrawLine(x + 1 + w, y + 16, x + 8 + w, y + 25);
        }
    }
}

bool Lumberjack_StopShot(Projectile* theProjectile)
{
    if (theProjectile->mDead || theProjectile->mCheatReversed || theProjectile->mImpShot ||
        theProjectile->mProjectileType == ProjectileType::PROJECTILE_ZOMBIE_PEA || (theProjectile->mDamageRangeFlags & 1) == 0)
        return false;   // (no ground flag = a Cactus's high spike, over the log)
    ProjectileMotion aMotion = theProjectile->mMotionType;
    if (aMotion != ProjectileMotion::MOTION_STRAIGHT && aMotion != ProjectileMotion::MOTION_BACKWARDS && aMotion != ProjectileMotion::MOTION_PUFF &&
        aMotion != ProjectileMotion::MOTION_THREEPEATER && aMotion != ProjectileMotion::MOTION_STAR)
        return false;   // lobbed and homing shots go over it
    Board* aBoard = theProjectile->mBoard;
    int aX = static_cast<int>(theProjectile->mPosX) + 14;
    int aRow = theProjectile->mRow;
    if (aMotion == ProjectileMotion::MOTION_STAR)
        aRow = aBoard->PixelToGridY(aX, static_cast<int>(theProjectile->mPosY) + 14);
    for (GridItem* aItem : aBoard->mGridItems)
    {
        if (!IsLog(aItem) || aItem->mGridY != aRow || std::abs(aBoard->GridToPixelX(aItem->mGridX, aItem->mGridY) + 40 - aX) > 20)
            continue;
        aBoard->mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
        DamageLog(aItem, theProjectile->GetDamage());
        theProjectile->Die();
        return true;
    }
    return false;
}

void Lumberjack_Explosion(Board* theBoard, int theX, int theY, int theRadius, int theRow, int theRowRange)
{
    for (GridItem* aItem : theBoard->mGridItems)
    {
        if (!IsLog(aItem) || std::abs(aItem->mGridY - theRow) > theRowRange)
            continue;
        int aLeft = theBoard->GridToPixelX(aItem->mGridX, aItem->mGridY) + 10;
        int aTop = theBoard->GridToPixelY(aItem->mGridX, aItem->mGridY) + 20;
        int aDX = theX - std::clamp(theX, aLeft, aLeft + 60);
        int aDY = theY - std::clamp(theY, aTop, aTop + 60);
        if (aDX * aDX + aDY * aDY <= theRadius * theRadius)
            DamageLog(aItem, EXPLOSION_DAMAGE);
    }
}

void Lumberjack_BurnRow(Board* theBoard, int theRow, int theCol)
{
    for (GridItem* aItem : theBoard->mGridItems)
        if (IsLog(aItem) && aItem->mGridY == theRow && (theCol < 0 || aItem->mGridX == theCol))
            DamageLog(aItem, EXPLOSION_DAMAGE);
}

// ---- The zombie -------------------------------------------------------------------------

static Plant* PlantAhead(Zombie* theZombie)
{
    Plant* aPlant = theZombie->FindPlantTarget(ZombieAttackType::ATTACKTYPE_CHEW);
    if (aPlant == nullptr)
        return nullptr;
    Plant* aTop = theZombie->mBoard->GetTopPlantAt(aPlant->mPlantCol, aPlant->mRow, PlantPriority::TOPPLANT_EATING_ORDER);
    return aTop != nullptr ? aTop : aPlant;
}

// These do their own thing when a zombie touches them, and a ladder is climbed
static bool AxeSkips(Board* theBoard, const Plant* thePlant)
{
    if (theBoard->GetLadderAt(thePlant->mPlantCol, thePlant->mRow))
        return true;
    switch (thePlant->mSeedType)
    {
    case SeedType::SEED_CHERRYBOMB:
    case SeedType::SEED_JALAPENO:
    case SeedType::SEED_DOOMSHROOM:
    case SeedType::SEED_ICESHROOM:
    case SeedType::SEED_HYPNOSHROOM:
        return !thePlant->mIsAsleep;
    case SeedType::SEED_POTATOMINE:
        return thePlant->mState != PlantState::STATE_NOTREADY;
    case SeedType::SEED_BLOVER:
    case SeedType::SEED_SQUASH:
        return true;
    default:
        return thePlant->mState == PlantState::STATE_FLOWERPOT_INVULNERABLE || thePlant->mState == PlantState::STATE_LILYPAD_INVULNERABLE;
    }
}

static void PlaceLog(Zombie* theZombie)
{
    Board* aBoard = theZombie->mBoard;
    int aRow = theZombie->mRow;
    Plant* aAhead = PlantAhead(theZombie);
    int aCol = aAhead != nullptr ? aAhead->mPlantCol :
        aBoard->PixelToGridXKeepOnBoard(static_cast<int>(theZombie->mPosX) + 17, static_cast<int>(theZombie->mPosY) + 80);
    theZombie->mLumberjack = LUMBER_AXE;
    theZombie->mLumberTimer = PLACE_TICKS;
    theZombie->StopEating();
    if (!CanPutLog(aBoard, aCol, aRow))
        aCol++;   // the tile he's standing on
    if (!CanPutLog(aBoard, aCol, aRow))
        return;   // no room for it: he just throws it away

    GridItem* aLog = aBoard->mGridItems.DataArrayAlloc();
    aLog->mGridItemType = GridItemType::GRIDITEM_LOG;
    aLog->mGridX = aCol;
    aLog->mGridY = aRow;
    aLog->mGridItemCounter = LOG_HEALTH;
    aLog->mRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PLANT, aRow, 900);   // zombies walk in front of it
    aLog->mTransparentCounter = 10;
    aBoard->mApp->PlayFoley(FoleyType::FOLEY_THUMP);
    aBoard->ShakeBoard(1, 2);

    // the list first: a squished Cherry Bomb goes off
    std::vector<Plant*> aCrushed;
    for (Plant* aPlant : aBoard->mPlants)
        if (!aPlant->mDead && !aPlant->mSquished && aPlant->mPlantCol == aCol && aPlant->mRow == aRow)
            aCrushed.push_back(aPlant);
    for (Plant* aPlant : aCrushed)
        if (!aPlant->mDead)
            aPlant->Squish();
}

static void AxeHit(Zombie* theZombie, Plant* thePlant)
{
    Board* aBoard = theZombie->mBoard;
    aBoard->mApp->PlayFoley(FoleyType::FOLEY_THUMP);
    aBoard->ShakeBoard(1, 3);
    aBoard->mApp->AddPvzpParticle(thePlant->mX + 40, thePlant->mY + 50, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_PLANTING);
    thePlant->mPlantHealth -= AXE_DAMAGE;
    thePlant->mRecentlyEatenCountdown = 50;
    if (thePlant->mPlantHealth <= 0)
    {
        aBoard->mPlantsEaten++;
        thePlant->Die();
        aBoard->mChallenge->ZombieAtePlant(thePlant);
    }
}

void Lumberjack_Update(Zombie* theZombie)
{
    if (theZombie->mBoard == nullptr || theZombie->mDead || theZombie->IsDeadOrDying() || theZombie->IsImmobilizied())
        return;
    if (!theZombie->mHasHead || theZombie->mMindControlled)
    {
        theZombie->mLumberTimer = 0;   // (hypnotized, he keeps his log: it would only be in your way)
        if (theZombie->mLumberjack == LUMBER_SWING)
            theZombie->mLumberjack = LUMBER_AXE;
        return;
    }
    if (theZombie->mLumberTimer > 0)
    {
        if (--theZombie->mLumberTimer > 0)
            return;
        if (theZombie->mLumberjack == LUMBER_SWING)
        {
            Plant* aPlant = PlantAhead(theZombie);
            if (aPlant != nullptr && !AxeSkips(theZombie->mBoard, aPlant))
            {
                theZombie->mLumberjack = LUMBER_HIT;
                theZombie->mLumberTimer = HIT_TICKS;
                AxeHit(theZombie, aPlant);
            }
            else
                theZombie->mLumberjack = LUMBER_AXE;   // it's gone: he saves it for the next one
        }
        else if (theZombie->mLumberjack == LUMBER_HIT)
            theZombie->mLumberjack = LUMBER_DONE;
        return;
    }
    if (theZombie->mLumberjack == LUMBER_LOG && theZombie->mBodyHealth <= LUMBER_DROP_HEALTH &&
        theZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_NORMAL && theZombie->mZombieHeight == ZombieHeight::HEIGHT_ZOMBIE_NORMAL &&
        theZombie->mPosX < 740.0f + LawnExtra())
        PlaceLog(theZombie);
}

bool Lumberjack_EatPlant(Zombie* theZombie, Plant* thePlant)
{
    if (theZombie->mLumberjack == LUMBER_NONE)
        return false;
    if (theZombie->mLumberTimer > 0)
    {
        if (theZombie->mIsEating)
            theZombie->StopEating();
        return true;   // busy
    }
    if (theZombie->mLumberjack != LUMBER_AXE || !theZombie->mHasHead || theZombie->mMindControlled || AxeSkips(theZombie->mBoard, thePlant))
        return false;   // bites like a normal zombie
    if (theZombie->mIsEating)
        theZombie->StopEating();
    theZombie->mLumberjack = LUMBER_SWING;
    theZombie->mLumberTimer = SWING_TICKS;
    theZombie->mApp->PlaySample(SOUND_SWING);
    return true;
}

bool Lumberjack_DrawZombie(Zombie* theZombie, Graphics* g)
{
    static const char* kLog[NUM_FRAMES] = { "lumberjack_0", "lumberjack_1", "lumberjack_2", "lumberjack_3", "lumberjack_4",
        "lumberjack_5", "lumberjack_6", "lumberjack_7", "lumberjack_8" };
    static const char* kAxe[NUM_FRAMES] = { "lumberjack_axe_0", "lumberjack_axe_1", "lumberjack_axe_2", "lumberjack_axe_3", "lumberjack_axe_4",
        "lumberjack_axe_5", "lumberjack_axe_6", "lumberjack_axe_7", "lumberjack_axe_8" };
    static const char* kSwing[6] = { "lumberjack_swing_0", "lumberjack_swing_1", "lumberjack_swing_2", "lumberjack_swing_3", "lumberjack_swing_4", "lumberjack_swing_5" };
    int aFrame;
    if (!theZombie->IsOnBoard())
        aFrame = static_cast<int>(theZombie->mApp->mAppCounter / 11);   // the Almanac
    else if (theZombie->mIsEating && !theZombie->IsImmobilizied())
        aFrame = theZombie->mZombieAge / 8;
    else
        aFrame = static_cast<int>(std::floor(-theZombie->mPosX * NUM_FRAMES / LOOP_DISTANCE));
    aFrame = ((aFrame % NUM_FRAMES) + NUM_FRAMES) % NUM_FRAMES;

    const char* aName = theZombie->mLumberjack == LUMBER_LOG ? kLog[aFrame] : kAxe[aFrame];
    if (theZombie->mLumberjack == LUMBER_SWING)
    {
        int aLeft = theZombie->mLumberTimer;   // back over his shoulder, then down in the last few ticks
        aName = kSwing[aLeft > 35 ? 0 : aLeft > 25 ? 1 : aLeft > 8 ? 2 : aLeft > 4 ? 3 : 4];
    }
    else if (theZombie->mLumberjack == LUMBER_HIT)
        aName = kSwing[5];

    Graphics aBodyG(*g);
    if (theZombie->mZombiePhase == ZombiePhase::PHASE_RISING_FROM_GRAVE)
        aBodyG.ClipRect(-100, -200, 400, 324);   // nothing below his feet while he comes out of a bush or the ground
    return DeepSea_DrawPictureZombie(theZombie, &aBodyG, aName, 1.0f);
}
