#include "Forest.h"
#include "Board.h"
#include "Cheats.h"
#include "GridItem.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "Projectile.h"
#include "Zombie.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpParticle.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include <algorithm>
#include <cmath>
#include <format>

using namespace Sexy;

static const int kBushes[5] = { 3, 5, 6, 8, 10 };    // per level (a guess)
static const int BUSH_FIRST_COL = 4;                  // bushes grow in columns 5-8, so there's room to plant (a guess)
static const int BUSH_LAST_COL = 7;
static const int CHARRED_TICKS = 100;                 // Bubba: "make the charred one show up for a sec then dissaper"
static const int RUSTLE_TICKS = 20;
static const int BEE_FLOWER_BONUS = 5;
static const int BEE_TWIN_BONUS = 10;

static bool gHintShown = false;

// ---- Bushes -----------------------------------------------------------------------------

static bool IsBush(const GridItem* theItem) { return !theItem->mDead && theItem->mGridItemType == GridItemType::GRIDITEM_BUSH; }
static bool IsCharred(const GridItem* theItem) { return theItem->mGridItemState == GridItemState::GRIDITEM_STATE_BUSH_CHARRED; }
bool Forest_IsCharred(const GridItem* theBush) { return IsCharred(theBush); }
static int BushCenterX(Board* theBoard, const GridItem* theBush) { return theBoard->GridToPixelX(theBush->mGridX, theBush->mGridY) + 40; }

GridItem* Forest_AddBush(Board* theBoard, int theGridX, int theGridY)
{
    GridItem* aBush = theBoard->mGridItems.DataArrayAlloc();
    aBush->mGridItemType = GridItemType::GRIDITEM_BUSH;
    aBush->mGridX = theGridX;
    aBush->mGridY = theGridY;
    aBush->mRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_ZOMBIE, theGridY, 900);   // in front of its lane's zombies
    return aBush;
}

GridItem* Forest_BushAt(Board* theBoard, int theGridX, int theGridY)
{
    return theBoard->GetGridItemAt(GridItemType::GRIDITEM_BUSH, theGridX, theGridY);
}

void Forest_OnInitLevel(Board* theBoard)
{
    gHintShown = false;
    int aLevel = Cheats_ForestLevel();
    if (aLevel <= 0)
        return;
    // go around the lanes in a random order, so the bushes are spread out
    int aRows[5] = { 0, 1, 2, 3, 4 };
    for (int i = 4; i > 0; i--)
        std::swap(aRows[i], aRows[Rand(i + 1)]);
    for (int i = 0; i < kBushes[aLevel - 1]; i++)
    {
        int aRow = aRows[i % 5];
        int aCol = BUSH_FIRST_COL + Rand(BUSH_LAST_COL - BUSH_FIRST_COL + 1);
        while (Forest_BushAt(theBoard, aCol, aRow) != nullptr)
            aCol = aCol >= BUSH_LAST_COL ? BUSH_FIRST_COL : aCol + 1;
        Forest_AddBush(theBoard, aCol, aRow);
    }
}

void Forest_UpdateBoard(Board* theBoard)
{
    if (gHintShown || Cheats_ForestLevel() <= 0 || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    gHintShown = true;
    if (theBoard->mMainCounter < 1000)   // not again when a saved game is continued
        theBoard->DisplayAdvice("Plants can't see through bushes. Blow them up!", MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
}

static int ZombieCenterX(Zombie* theZombie)
{
    Rect aRect = theZombie->GetZombieRect();
    return aRect.mX + aRect.mWidth / 2;
}

// Something on the ground, that a bush can hide
static bool CanHide(Zombie* theZombie)
{
    return theZombie->mZombieType != ZombieType::ZOMBIE_BOSS && theZombie->mZombieType != ZombieType::ZOMBIE_BUNGEE &&
        !theZombie->mSkyDragon && !theZombie->IsFlying();
}

void Forest_UpdateBush(GridItem* theBush)
{
    if (IsCharred(theBush))
    {
        if (--theBush->mGridItemCounter <= 0)
            theBush->GridItemDie();   // a normal empty tile again
        return;
    }
    if (theBush->mTransparentCounter > 0)
        theBush->mTransparentCounter--;
    if (theBush->mTransparentCounter > 0)
        return;
    // it rustles while a zombie pushes through, so you can tell somebody is in there
    int aCenter = BushCenterX(theBush->mBoard, theBush);
    for (Zombie* aZombie : theBush->mBoard->mZombies)
    {
        if (aZombie->mDead || aZombie->mRow != theBush->mGridY || !CanHide(aZombie) || aZombie->IsDeadOrDying())
            continue;
        if (std::abs(ZombieCenterX(aZombie) - aCenter) < 45)
        {
            theBush->mTransparentCounter = RUSTLE_TICKS;
            return;
        }
    }
}

void Forest_DrawBush(GridItem* theBush, Graphics* g)
{
    Board* aBoard = theBush->mBoard;
    Image* aImage = ModArt_Get(IsCharred(theBush) ? "forest_bush_charred" : "forest_bush");
    float aCenter = static_cast<float>(BushCenterX(aBoard, theBush));
    float aBottom = static_cast<float>(aBoard->GridToPixelY(theBush->mGridX, theBush->mGridY) + 96);
    if (aImage == nullptr)
    {
        g->SetColor(IsCharred(theBush) ? Color(40, 35, 30) : Color(30, 90, 45));
        g->FillRect(static_cast<int>(aCenter) - 40, static_cast<int>(aBottom) - 70, 80, 70);
        return;
    }
    float aShake = theBush->mTransparentCounter > 0 ? sinf(theBush->mTransparentCounter * 0.9f) * 2.0f : 0.0f;
    g->DrawImageF(aImage, aCenter - aImage->GetWidth() / 2.0f + aShake, aBottom - aImage->GetHeight());
}

// The plants that only reach what touches them don't need to see it from far away
static bool OnlyTouches(const Plant* thePlant)
{
    switch (thePlant->mSeedType)
    {
    case SeedType::SEED_POTATOMINE:
    case SeedType::SEED_SQUASH:
    case SeedType::SEED_CHOMPER:
    case SeedType::SEED_TANGLEKELP:
    case SeedType::SEED_SPIKEWEED:
    case SeedType::SEED_SPIKEROCK:
    case SeedType::SEED_WALLNUT:
    case SeedType::SEED_EXPLODE_O_NUT:
    case SeedType::SEED_GIANT_WALLNUT:
        return true;
    default:
        return false;
    }
}

bool Forest_ZombieHidden(const Plant* thePlant, Zombie* theZombie)
{
    Board* aBoard = thePlant->mBoard;
    if (aBoard == nullptr || aBoard->mGridItems.mSize == 0 || !CanHide(theZombie) || Primal_Is(thePlant, SeedType::SEED_BEESHOOTER) || OnlyTouches(thePlant))
        return false;
    int aPlantX = thePlant->mX + 40;
    int aZombieX = 0;
    bool aGotX = false;
    for (GridItem* aItem : aBoard->mGridItems)
    {
        if (!IsBush(aItem) || IsCharred(aItem) || aItem->mGridY != theZombie->mRow)
            continue;
        if (!aGotX)
        {
            aZombieX = ZombieCenterX(theZombie);
            aGotX = true;
        }
        int aBushX = BushCenterX(aBoard, aItem);
        bool aInside = std::abs(aZombieX - aBushX) <= 40;
        if (aInside && theZombie->mIsEating)
            continue;   // leaning out of the bush to eat the plant in front of it
        if (aBushX > aPlantX ? aZombieX > aBushX - 40 : aZombieX < aBushX + 40)
            return true;
    }
    return false;
}

bool Forest_StopShot(Projectile* theProjectile)
{
    if (theProjectile->mDead || theProjectile->mBee > 0 || theProjectile->mCheatReversed || theProjectile->mImpShot ||
        theProjectile->mProjectileType == ProjectileType::PROJECTILE_ZOMBIE_PEA || (theProjectile->mDamageRangeFlags & 1) == 0)
        return false;   // (no ground flag = a Cactus's high spike, over the bush)
    ProjectileMotion aMotion = theProjectile->mMotionType;
    if (aMotion != ProjectileMotion::MOTION_STRAIGHT && aMotion != ProjectileMotion::MOTION_BACKWARDS && aMotion != ProjectileMotion::MOTION_PUFF &&
        aMotion != ProjectileMotion::MOTION_THREEPEATER && aMotion != ProjectileMotion::MOTION_STAR)
        return false;
    Board* aBoard = theProjectile->mBoard;
    int aX = static_cast<int>(theProjectile->mPosX) + 14;
    int aRow = theProjectile->mRow;
    if (aMotion == ProjectileMotion::MOTION_STAR)
        aRow = aBoard->PixelToGridY(aX, static_cast<int>(theProjectile->mPosY) + 14);
    for (GridItem* aItem : aBoard->mGridItems)
    {
        if (!IsBush(aItem) || IsCharred(aItem) || aItem->mGridY != aRow || std::abs(BushCenterX(aBoard, aItem) - aX) > 12)
            continue;
        aItem->mTransparentCounter = RUSTLE_TICKS;   // the bush shakes and swallows it
        theProjectile->Die();
        return true;
    }
    return false;
}

static void BurnBush(GridItem* theBush)
{
    if (IsCharred(theBush))
        return;
    theBush->mGridItemState = GridItemState::GRIDITEM_STATE_BUSH_CHARRED;
    theBush->mGridItemCounter = CHARRED_TICKS;
    theBush->mTransparentCounter = 0;
}

void Forest_Explosion(Board* theBoard, int theX, int theY, int theRadius, int theRow, int theRowRange)
{
    for (GridItem* aItem : theBoard->mGridItems)
    {
        if (!IsBush(aItem) || std::abs(aItem->mGridY - theRow) > theRowRange)
            continue;
        // the middle of the tile (60 x 60), so a blast has to really reach the bush
        int aLeft = theBoard->GridToPixelX(aItem->mGridX, aItem->mGridY) + 10;
        int aTop = theBoard->GridToPixelY(aItem->mGridX, aItem->mGridY) + 20;
        int aDX = theX - std::clamp(theX, aLeft, aLeft + 60);
        int aDY = theY - std::clamp(theY, aTop, aTop + 60);
        if (aDX * aDX + aDY * aDY <= theRadius * theRadius)
            BurnBush(aItem);
    }
}

void Forest_BurnRow(Board* theBoard, int theRow)
{
    for (GridItem* aItem : theBoard->mGridItems)
        if (IsBush(aItem) && aItem->mGridY == theRow)
            BurnBush(aItem);
}

// ---- The Beeshooter's bees --------------------------------------------------------------

void Forest_BeeShot(const Plant* thePlant, Projectile* theProjectile)
{
    if (theProjectile->mProjectileType != ProjectileType::PROJECTILE_PEA)
        return;
    theProjectile->mBee = 1;
    theProjectile->mBeeBonus = 0;
    theProjectile->mBeeCol = thePlant->mPlantCol;
}

static int FlowerBonus(const Plant* thePlant)
{
    switch (thePlant->mSeedType)
    {
    case SeedType::SEED_SUNFLOWER:       // (a Primal Sunflower is one underneath)
    case SeedType::SEED_MARIGOLD:
    case SeedType::SEED_CACTUS:          return BEE_FLOWER_BONUS;
    case SeedType::SEED_TWINSUNFLOWER:   return BEE_TWIN_BONUS;
    default:                             return 0;
    }
}

void Forest_UpdateBee(Projectile* theProjectile)
{
    if (theProjectile->mDead || theProjectile->mBee <= 0 || theProjectile->mBee > FOREST_BEE_MAX_POLLEN)
        return;
    Board* aBoard = theProjectile->mBoard;
    int aCol = aBoard->PixelToGridX(static_cast<int>(theProjectile->mPosX) + 14, theProjectile->mY);
    if (aCol < 0 || aCol == theProjectile->mBeeCol)
        return;
    theProjectile->mBeeCol = aCol;   // each tile counts once
    for (Plant* aPlant : aBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->mRow != theProjectile->mRow || aPlant->mPlantCol != aCol)
            continue;
        if (int aBonus = FlowerBonus(aPlant))
        {
            theProjectile->mBee++;
            theProjectile->mBeeBonus += aBonus;
            return;
        }
    }
}

void Forest_DrawBee(const Projectile* theProjectile, Graphics* g)
{
    int aLook = std::clamp(theProjectile->mBee - 1, 0, FOREST_BEE_MAX_POLLEN);
    // the builds made for Bubba's computers have their own bee pictures (ModArtLocal.h); the ones in mod-art are drawn by code
    std::string aName = std::format("forest_bee_b_{}", aLook);
    if (!ModArt_Known(aName.c_str()))
        aName = std::format("forest_bee_{}", aLook);
    Image* aImage = ModArt_Get(aName.c_str());
    if (aImage == nullptr)
    {
        g->DrawImage(IMAGE_PROJECTILEPEA, 14 - IMAGE_PROJECTILEPEA->GetWidth() / 2, 14 - IMAGE_PROJECTILEPEA->GetHeight() / 2);
        return;
    }
    bool aBack = (theProjectile->mMotionType == ProjectileMotion::MOTION_BACKWARDS) != theProjectile->mCheatReversed;
    int aBob = static_cast<int>(lroundf(sinf(theProjectile->mProjectileAge * 0.25f) * 2.0f));
    bool aColorize = g->GetColorizeImages();
    g->SetColorizeImages(false);
    g->DrawImageMirror(aImage, 14 - (aBack ? 33 : 31), 14 - 25 + aBob, aBack);   // the bee's middle is at (31, 25) in its picture
    g->SetColorizeImages(aColorize);
}

bool Forest_ZombieBehind(Plant* thePlant)
{
    return thePlant->FindTargetZombie(thePlant->mRow, PlantWeapon::WEAPON_SECONDARY) != nullptr;
}
