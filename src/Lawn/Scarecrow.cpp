// PvZ 1.5 (v4.61): the Scarecrow Zombie, his crows and the scarecrow tile. See Scarecrow.h. The six crows are Bubba's, the
// other numbers are Claude's picks.
#include "Scarecrow.h"
#include "BirdFeeder.h"
#include "Board.h"
#include "Challenge.h"
#include "Cheats.h"
#include "CustomMaps.h"
#include "GridItem.h"
#include "ModArt.h"
#include "Plant.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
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

enum CrowState
{
    CROW_ARRIVE,     // flying in, too high to hit
    CROW_FLOCK,      // around its Scarecrow Zombie
    CROW_ATTACK,     // off to a plant, or pecking it
    CROW_LEAVE       // flying off
};

static const int NUM_CROWS = 6;               // Bubba
static const int SCARECROW_HEALTH = 500;
static const int CROW_HEALTH = 40;            // two peas
static const int FIRST_WAVE = 2;              // from the third wave on
static const int SCARECROW_CHANCE = 15;       // % of the Basic Zombies
static const int MOON_LEVEL = 4;              // Bubba
static const int CROW_GAP = 18;               // ticks between two crows of a flock
static const int NEW_CROW_WAIT = 150;         // before the next one comes for a crow that died in the flock
static const float SEND_RANGE = 200.0f;       // "near a plant": two and a half tiles
static const int PECK_TICKS = 50;
static const int PECK_DAMAGE = 5;             // all six: about two thirds of a zombie's bite
static const float ARRIVE_SPEED = 5.5f, FLOCK_SPEED = 3.0f, ATTACK_SPEED = 4.0f, LEAVE_SPEED = 6.0f;
static const float MIDDLE_X = 57.0f;          // the middle of a zombie's hit box, from mPosX
static const int NUM_FRAMES = 12;
static const float LOOP_DISTANCE = 23.0f;     // like the Vampire Zombie's
static const int PLANTOWEEN_TILES = 2;
static const int TILE_FIRST = 1000;           // the tile's first crows after 10 seconds
static const int TILE_WAIT = 2000;            // then every 20
static const int TILE_CROWS = 2;
static const int TILE_SHAKE = 60;             // it shakes before they come
static const int MAX_LONE_CROWS = 8;          // no more from tiles and waves while this many are about
static const int WAVE_CROW_CHANCE = 35;       // % of Plant-o-ween's waves that bring two crows of their own

static bool Alive(const Zombie* theZombie) { return !theZombie->mDead && !const_cast<Zombie*>(theZombie)->IsDeadOrDying(); }
bool Scarecrow_IsCrow(const Zombie* theZombie) { return theZombie->mScarecrow == SCARECROW_CROW; }

bool Scarecrow_CrowUntouchable(const Zombie* theZombie)
{
    return Scarecrow_IsCrow(theZombie) && (theZombie->mCrowState == CROW_ARRIVE || theZombie->mCrowState == CROW_LEAVE);
}

// ---- The Scarecrow Zombie ----------------------------------------------------------------

void Scarecrow_Make(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mScarecrow = SCARECROW_ZOMBIE;
    theZombie->mCrowCount = NUM_CROWS;   // still to come
    theZombie->mCrowTimer = CROW_GAP;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = SCARECROW_HEALTH;
}

void Scarecrow_OnZombieInit(Zombie* theZombie)
{
    if ((Cheats_MoonLevel() < MOON_LEVEL && !Cheats_IsPlantoween()) || theZombie->mZombieType != ZombieType::ZOMBIE_NORMAL ||
        theZombie->mVampire || theZombie->mSkeleton || theZombie->mFromWave < FIRST_WAVE)
        return;
    if (Sexy::Rand(100) < SCARECROW_CHANCE)
        Scarecrow_Make(theZombie);
}

static void PlaceCrow(Zombie* theCrow, float theX, float theY)
{
    theCrow->mPosX = theX - MIDDLE_X;
    theCrow->mX = static_cast<int>(theCrow->mPosX);
    theCrow->mCrowY = theY;
}

static float CrowX(const Zombie* theCrow) { return theCrow->mPosX + MIDDLE_X; }

static void SetCrowRow(Zombie* theCrow, int theRow)
{
    theCrow->mRow = theRow;
    theCrow->mRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_ZOMBIE, theRow, 901);   // in front of its lane's zombies
}

void Scarecrow_MakeCrow(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mScarecrow = SCARECROW_CROW;
    theZombie->mCrowState = CROW_ARRIVE;
    theZombie->mCrowTimer = PECK_TICKS;
    theZombie->mCrowCount = Sexy::Rand(NUM_CROWS);   // its place in the flock
    theZombie->mCrowLeaderID = ZombieID::ZOMBIEID_NULL;
    theZombie->mTargetCol = -1;
    theZombie->mHasPlantFood = false;
    theZombie->mSandboxJetpack = false;
    theZombie->mHelmHealth = theZombie->mShieldHealth = 0;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = CROW_HEALTH;
    theZombie->mCrowY = theZombie->mPosY + 60.0f;
    if (theZombie->IsOnBoard())
        SetCrowRow(theZombie, theZombie->mRow);
}

static Zombie* AddCrow(Board* theBoard, int theRow, float theX, float theY)
{
    Zombie* aCrow = theBoard->AddZombieInRow(ZombieType::ZOMBIE_NORMAL, theRow, Zombie::ZOMBIE_WAVE_DEBUG);   // no wave waits for it
    if (aCrow == nullptr)
        return nullptr;
    Scarecrow_MakeCrow(aCrow);
    PlaceCrow(aCrow, theX, theY);
    return aCrow;
}

void Scarecrow_Update(Zombie* theZombie)
{
    if (theZombie->mScarecrow != SCARECROW_ZOMBIE || theZombie->mBoard == nullptr || !theZombie->IsOnBoard() || !Alive(theZombie) ||
        !theZombie->mHasHead || theZombie->mMindControlled || theZombie->mCrowCount <= 0 || --theZombie->mCrowTimer > 0)
        return;

    Board* aBoard = theZombie->mBoard;
    ZombieID aMyID = aBoard->ZombieGetID(theZombie);
    bool aTaken[NUM_CROWS] = {};
    for (Zombie* aCrow : aBoard->mZombies)
        if (Scarecrow_IsCrow(aCrow) && !aCrow->mDead && aCrow->mCrowLeaderID == aMyID)
            aTaken[aCrow->mCrowCount % NUM_CROWS] = true;
    int aPlace = 0;
    while (aPlace < NUM_CROWS - 1 && aTaken[aPlace])
        aPlace++;
    theZombie->mCrowTimer = CROW_GAP;
    Zombie* aCrow = AddCrow(aBoard, theZombie->mRow, -40.0f, theZombie->mPosY - 10.0f - Sexy::Rand(50));
    if (aCrow == nullptr)
        return;
    aCrow->mCrowLeaderID = aMyID;
    aCrow->mCrowCount = aPlace;
    if (theZombie->mCrowCount % 3 == 0)
        theZombie->mApp->PlayFoley(FoleyType::FOLEY_PAPER);   // wings
    theZombie->mCrowCount--;
}

// ---- Crows -------------------------------------------------------------------------------

static bool Peckable(Zombie* theCrow, Plant* thePlant)
{
    if (thePlant == nullptr || thePlant->mDead || thePlant->mSquished || thePlant->mSandboxHypno || thePlant->mState == PlantState::STATE_DOINGSPECIAL)
        return false;
    bool aWasInPool = theCrow->mInPool;
    theCrow->mInPool = theCrow->mBoard->IsPoolSquare(thePlant->mPlantCol, thePlant->mRow);   // it flies: water plants are fine
    bool aCan = theCrow->CanTargetPlant(thePlant, ZombieAttackType::ATTACKTYPE_CHEW);
    theCrow->mInPool = aWasInPool;
    return aCan;
}

static Plant* PlantAt(Zombie* theCrow, int theCol, int theRow)
{
    if (theCol < 0 || theCol >= MAX_GRID_SIZE_X || theRow < 0 || theRow >= MAX_GRID_SIZE_Y)
        return nullptr;
    Plant* aPlant = theCrow->mBoard->GetTopPlantAt(theCol, theRow, PlantPriority::TOPPLANT_EATING_ORDER);
    return Peckable(theCrow, aPlant) ? aPlant : nullptr;
}

// The plant closest to the zombies in a lane; with theFromX only one in front of a zombie there and near it
static Plant* FrontPlant(Zombie* theCrow, int theRow, float theFromX = 10000.0f)
{
    for (int aCol = MAX_GRID_SIZE_X - 1; aCol >= 0; aCol--)
        if (Plant* aPlant = PlantAt(theCrow, aCol, theRow))
        {
            if (theFromX >= 10000.0f)
                return aPlant;
            float aAhead = theFromX - aPlant->mX;
            if (aAhead > -40.0f)
                return aAhead <= SEND_RANGE ? aPlant : nullptr;
        }
    return nullptr;
}

static Zombie* Leader(Zombie* theCrow)
{
    Zombie* aLeader = theCrow->mCrowLeaderID == ZombieID::ZOMBIEID_NULL ? nullptr : theCrow->mBoard->ZombieTryToGet(theCrow->mCrowLeaderID);
    return aLeader && Alive(aLeader) && aLeader->mHasHead && !aLeader->mMindControlled ? aLeader : nullptr;
}

static bool FlyTo(Zombie* theCrow, float theX, float theY, float theSpeed)
{
    float aDX = theX - CrowX(theCrow), aDY = theY - theCrow->mCrowY;
    float aDist = std::sqrt(aDX * aDX + aDY * aDY);
    if (std::fabs(aDX) > 2.0f)
        theCrow->mCrowRight = aDX > 0.0f ? 1 : 0;
    if (aDist <= theSpeed)
    {
        PlaceCrow(theCrow, theX, theY);
        return true;
    }
    PlaceCrow(theCrow, CrowX(theCrow) + aDX * theSpeed / aDist, theCrow->mCrowY + aDY * theSpeed / aDist);
    return aDist < 12.0f;
}

// Off to this plant: it lands just in front of it, so the plant itself can hit it too. True once it's there
static bool FlyToPlant(Zombie* theCrow, Plant* thePlant, float theSpeed)
{
    if (theCrow->mRow != thePlant->mRow)
        SetCrowRow(theCrow, thePlant->mRow);
    int aPlace = theCrow->mCrowCount % NUM_CROWS;
    bool aThere = FlyTo(theCrow, thePlant->mX + 62.0f + aPlace % 3 * 12.0f, thePlant->mY + 62.0f - aPlace / 3 * 30.0f + aPlace % 3 * 4.0f, theSpeed);
    if (aThere)
        theCrow->mCrowRight = 0;   // beak at the plant
    return aThere;
}

static void Peck(Zombie* theCrow, Plant* thePlant)
{
    if (--theCrow->mCrowTimer > 0)
        return;
    theCrow->mCrowTimer = PECK_TICKS;
    if (BirdFeeder_Is(thePlant))
    {
        if (Sexy::Rand(6) == 0)
            theCrow->mApp->PlayFoley(FoleyType::FOLEY_CHOMP_SOFT);
        return;   // v4.62 (Bubba): it "is immune to them, they just keep peckin"
    }
    thePlant->mPlantHealth -= PECK_DAMAGE;
    thePlant->mRecentlyEatenCountdown = 50;
    if (Sexy::Rand(3) == 0)
        theCrow->mApp->PlayFoley(FoleyType::FOLEY_CHOMP_SOFT);
    if (thePlant->mPlantHealth > 0)
        return;
    Board* aBoard = theCrow->mBoard;
    aBoard->mPlantsEaten++;
    thePlant->Die();
    aBoard->mChallenge->ZombieAtePlant(thePlant);
}

static void UpdateFlock(Zombie* theCrow, Zombie* theLeader)
{
    // it only pecks while he isn't eating himself (Bubba)
    Plant* aPlant = theCrow->mCrowState == CROW_ARRIVE || theLeader->mIsEating || theLeader->IsImmobilizied() ? nullptr :
        FrontPlant(theCrow, theLeader->mRow, theLeader->mPosX);
    if (aPlant)
    {
        theCrow->mCrowState = CROW_ATTACK;
        if (FlyToPlant(theCrow, aPlant, ATTACK_SPEED))
            Peck(theCrow, aPlant);
        return;
    }
    if (theCrow->mRow != theLeader->mRow)
        SetCrowRow(theCrow, theLeader->mRow);
    if (theCrow->mCrowState == CROW_ATTACK)
        theCrow->mCrowState = CROW_FLOCK;
    float aTurn = theCrow->mBoard->mMainCounter * 0.035f + theCrow->mCrowCount * 6.2832f / NUM_CROWS;
    float aX = theLeader->mPosX + 48.0f + std::cos(aTurn) * 46.0f;
    float aY = theLeader->mPosY + 48.0f + std::sin(aTurn * 2.0f + theCrow->mCrowCount) * 26.0f;
    if (FlyTo(theCrow, aX, aY, theCrow->mCrowState == CROW_ARRIVE ? ARRIVE_SPEED : FLOCK_SPEED))
        theCrow->mCrowState = CROW_FLOCK;
}

static void UpdateLone(Zombie* theCrow)
{
    Plant* aPlant = PlantAt(theCrow, theCrow->mTargetCol, theCrow->mRow);
    if (aPlant == nullptr)
    {
        // the front plant of a random lane
        std::vector<Plant*> aPlants;
        for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
            if (Plant* aFront = FrontPlant(theCrow, aRow))
                aPlants.push_back(aFront);
        if (!aPlants.empty())
        {
            aPlant = aPlants[Sexy::Rand(static_cast<int>(aPlants.size()))];
            theCrow->mTargetCol = aPlant->mPlantCol;
            SetCrowRow(theCrow, aPlant->mRow);
        }
    }
    if (aPlant)
    {
        if (FlyToPlant(theCrow, aPlant, theCrow->mCrowState == CROW_ARRIVE ? ARRIVE_SPEED : ATTACK_SPEED))
        {
            theCrow->mCrowState = CROW_ATTACK;
            Peck(theCrow, aPlant);
        }
        return;
    }
    // no plants: around over the zombie side until there is one
    theCrow->mTargetCol = -1;
    float aTurn = theCrow->mBoard->mMainCounter * 0.02f + theCrow->mCrowCount;
    if (FlyTo(theCrow, 560.0f + std::cos(aTurn) * 90.0f, theCrow->mPosY + 40.0f + std::sin(aTurn * 2.0f) * 20.0f, FLOCK_SPEED))
        theCrow->mCrowState = CROW_FLOCK;
}

void Scarecrow_UpdateCrow(Zombie* theCrow)
{
    if (!theCrow->IsOnBoard() || theCrow->mBoard == nullptr)
        return;
    if (theCrow->mJustGotShotCounter > 0)
        theCrow->mJustGotShotCounter--;
    if (theCrow->mBoard->HasLevelAwardDropped() || (theCrow->mCrowLeaderID != ZombieID::ZOMBIEID_NULL && Leader(theCrow) == nullptr))
        theCrow->mCrowState = CROW_LEAVE;   // its Scarecrow Zombie is gone (or on your side now)

    if (theCrow->mCrowState == CROW_LEAVE)
    {
        theCrow->mCrowRight = 1;
        PlaceCrow(theCrow, CrowX(theCrow) + LEAVE_SPEED, theCrow->mCrowY - LEAVE_SPEED * 0.4f);
        if (CrowX(theCrow) > 860.0f || theCrow->mCrowY < -60.0f)
        {
            theCrow->DieNoLoot();
            return;
        }
    }
    else if (Plant* aFeeder = BirdFeeder_For(theCrow))
    {
        theCrow->mCrowState = CROW_ATTACK;   // v4.62: no crow can resist it, whatever it was up to
        if (FlyToPlant(theCrow, aFeeder, ATTACK_SPEED))
            Peck(theCrow, aFeeder);
    }
    else if (Zombie* aLeader = Leader(theCrow))
        UpdateFlock(theCrow, aLeader);
    else
        UpdateLone(theCrow);

    theCrow->mPosY = theCrow->GetPosYBasedOnRow(theCrow->mRow);   // its hit box is a zombie's in that lane, wherever it's drawn
    theCrow->mY = static_cast<int>(theCrow->mPosY);
}

void Scarecrow_KillCrow(Zombie* theCrow)
{
    if (theCrow->mDead)
        return;
    if (Zombie* aLeader = Leader(theCrow); aLeader && theCrow->mCrowState == CROW_FLOCK)
    {
        if (aLeader->mCrowCount == 0)
            aLeader->mCrowTimer = NEW_CROW_WAIT;
        aLeader->mCrowCount++;   // Bubba: "If a crow dies while in the flock, another one will fly in from offscreen"
    }
    theCrow->mApp->PlayFoley(FoleyType::FOLEY_LIMBS_POP);
    theCrow->mApp->AddPvzpParticle(CrowX(theCrow), theCrow->mCrowY, theCrow->mRenderOrder + 1, ParticleEffect::PARTICLE_DUST_SQUASH);
    theCrow->mBodyHealth = 0;
    theCrow->DieNoLoot();
}

void Scarecrow_BlowAway(Board* theBoard)
{
    for (Zombie* aCrow : theBoard->mZombies)
        if (!aCrow->mDead && Scarecrow_IsCrow(aCrow))
            aCrow->mCrowState = CROW_LEAVE;
}

static void DrawCentered(Graphics* g, Image* theImage, float theX, float theY, float theScale, bool theMirror)
{
    int aW = static_cast<int>(theImage->GetWidth() * theScale), aH = static_cast<int>(theImage->GetHeight() * theScale);
    Rect aDest(static_cast<int>(theX) - aW / 2, static_cast<int>(theY) - aH / 2, aW, aH);
    Rect aSrc(0, 0, theImage->GetWidth(), theImage->GetHeight());
    if (theMirror)
        g->DrawImageMirror(theImage, aDest, aSrc);
    else
        g->DrawImage(theImage, aDest, aSrc);
}

void Scarecrow_DrawCrow(Zombie* theCrow, Graphics* g)
{
    static const char* kFly[4] = { "crow_fly_0", "crow_fly_1", "crow_fly_2", "crow_fly_3" };
    Graphics aG(*g);
    if (!theCrow->IsOnBoard())
    {
        // the Almanac: standing, a peck now and then
        int aTime = theCrow->mApp->mAppCounter % 260;
        Image* aImage = ModArt_Get(aTime > 200 && aTime / 10 % 2 ? "crow_peck" : "crow_stand");
        aG.SetColorizeImages(false);
        if (aImage)
            DrawCentered(&aG, aImage, 48.0f, 86.0f, 1.3f, false);
        return;
    }
    bool aPerched = false;
    if (theCrow->mCrowState == CROW_ATTACK)
    {
        Zombie* aLeader = Leader(theCrow);
        Plant* aFeeder = BirdFeeder_For(theCrow);
        Plant* aPlant = aFeeder ? aFeeder : aLeader ? FrontPlant(theCrow, aLeader->mRow, aLeader->mPosX) : PlantAt(theCrow, theCrow->mTargetCol, theCrow->mRow);
        aPerched = aPlant && std::fabs(CrowX(theCrow) - aPlant->mX - 74.0f) < 14.0f && theCrow->mCrowTimer < PECK_TICKS;
    }
    Image* aImage = ModArt_Get(aPerched ? (theCrow->mCrowTimer < 14 ? "crow_peck" : "crow_stand") : kFly[(theCrow->mZombieAge / 6 + theCrow->mCrowCount) % 4]);
    float aX = MIDDLE_X, aY = theCrow->mCrowY - theCrow->mPosY;
    if (aImage == nullptr)
    {
        aG.SetColor(Color(40, 30, 55));
        aG.FillRect(static_cast<int>(aX) - 14, static_cast<int>(aY) - 7, 28, 14);
        return;
    }
    aG.SetColorizeImages(false);
    DrawCentered(&aG, aImage, aX, aY, 1.0f, theCrow->mCrowRight != 0);
    if (theCrow->mJustGotShotCounter > 0)
    {
        aG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
        aG.SetColorizeImages(true);
        int aGlow = std::min(theCrow->mJustGotShotCounter * 10, 255);
        aG.SetColor(Color(aGlow, aGlow, aGlow));
        DrawCentered(&aG, aImage, aX, aY, 1.0f, theCrow->mCrowRight != 0);
    }
}

bool Scarecrow_DrawZombie(Zombie* theZombie, Graphics* g)
{
    static const char* kFrames[NUM_FRAMES] = { "scarecrow_zombie_0", "scarecrow_zombie_1", "scarecrow_zombie_2", "scarecrow_zombie_3",
        "scarecrow_zombie_4", "scarecrow_zombie_5", "scarecrow_zombie_6", "scarecrow_zombie_7", "scarecrow_zombie_8", "scarecrow_zombie_9",
        "scarecrow_zombie_10", "scarecrow_zombie_11" };
    int aFrame;
    if (!theZombie->IsOnBoard())
        aFrame = static_cast<int>(theZombie->mApp->mAppCounter / 8);   // the Almanac
    else if (theZombie->mIsEating && !theZombie->IsImmobilizied())
        aFrame = theZombie->mZombieAge / 5;
    else
        aFrame = static_cast<int>(std::floor(-theZombie->mPosX * NUM_FRAMES / LOOP_DISTANCE));
    aFrame = ((aFrame % NUM_FRAMES) + NUM_FRAMES) % NUM_FRAMES;
    Graphics aG(*g);
    if (theZombie->mZombiePhase == ZombiePhase::PHASE_RISING_FROM_GRAVE)
        aG.ClipRect(-100, -200, 400, 324);   // nothing below his feet while he comes up
    return DeepSea_DrawPictureZombie(theZombie, &aG, kFrames[aFrame], 1.0f);
}

// ---- The scarecrow tile --------------------------------------------------------------------

GridItem* Scarecrow_TileAt(Board* theBoard, int theGridX, int theGridY)
{
    return theBoard->GetGridItemAt(GridItemType::GRIDITEM_SCARECROW, theGridX, theGridY);
}

GridItem* Scarecrow_AddTile(Board* theBoard, int theGridX, int theGridY)
{
    GridItem* aTile = theBoard->mGridItems.DataArrayAlloc();
    aTile->mGridItemType = GridItemType::GRIDITEM_SCARECROW;
    aTile->mGridX = theGridX;
    aTile->mGridY = theGridY;
    aTile->mGridItemCounter = TILE_FIRST;
    aTile->mRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_GRAVE_STONE, theGridY, 4);   // zombies walk past in front of it
    return aTile;
}

int Scarecrow_CountTiles(Board* theBoard)
{
    int aCount = 0;
    for (GridItem* aItem : theBoard->mGridItems)
        if (!aItem->mDead && aItem->mGridItemType == GridItemType::GRIDITEM_SCARECROW)
            aCount++;
    return aCount;
}

static bool RoomForCrows(Board* theBoard)
{
    int aCount = 0;
    for (Zombie* aCrow : theBoard->mZombies)
        if (!aCrow->mDead && Scarecrow_IsCrow(aCrow) && aCrow->mCrowLeaderID == ZombieID::ZOMBIEID_NULL)
            aCount++;
    return aCount < MAX_LONE_CROWS;
}

void Scarecrow_UpdateTile(GridItem* theTile)
{
    Board* aBoard = theTile->mBoard;
    if (theTile->mApp->mGameScene != GameScenes::SCENE_PLAYING || CustomMaps_LawnStill() || aBoard->HasLevelAwardDropped())
        return;
    Plant* aBuster = aBoard->GetTopPlantAt(theTile->mGridX, theTile->mGridY, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
    if (aBuster && aBuster->mSeedType == SeedType::SEED_GRAVEBUSTER)
        return;   // being eaten: no more crows
    if (--theTile->mGridItemCounter > 0)
        return;
    theTile->mGridItemCounter = TILE_WAIT;
    if (!RoomForCrows(aBoard))
        return;
    float aX = static_cast<float>(aBoard->GridToPixelX(theTile->mGridX, theTile->mGridY) + 40);
    float aY = static_cast<float>(aBoard->GridToPixelY(theTile->mGridX, theTile->mGridY));
    for (int i = 0; i < TILE_CROWS; i++)
        AddCrow(aBoard, theTile->mGridY, aX + (i ? 26.0f : -26.0f), aY + 20.0f);   // off its arms
    theTile->mApp->PlayFoley(FoleyType::FOLEY_PAPER);
}

void Scarecrow_DrawTile(GridItem* theTile, Graphics* g)
{
    Board* aBoard = theTile->mBoard;
    int aX = aBoard->GridToPixelX(theTile->mGridX, theTile->mGridY) + 40;
    int aBottom = aBoard->GridToPixelY(theTile->mGridX, theTile->mGridY) + 92;
    if (theTile->mGridItemCounter < TILE_SHAKE && !CustomMaps_LawnStill())
        aX += theTile->mGridItemCounter / 4 % 2 ? 1 : -1;
    Graphics aG(*g);
    Image* aImage = ModArt_Get("scarecrow_tile");
    if (aImage == nullptr)
    {
        aG.SetColor(Color(110, 75, 40));
        aG.FillRect(aX - 4, aBottom - 100, 8, 100);
        aG.FillRect(aX - 32, aBottom - 70, 64, 8);
        return;
    }
    int aW = aImage->GetWidth(), aH = aImage->GetHeight(), aGone = 0;
    Plant* aBuster = aBoard->GetTopPlantAt(theTile->mGridX, theTile->mGridY, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
    if (aBuster && aBuster->mState == PlantState::STATE_GRAVEBUSTER_EATING)
        aGone = static_cast<int>(PvzpAnimateCurveFloat(400, 0, aBuster->mStateCountdown, aH * 0.2f, aH * 0.75f, PvzpCurves::CURVE_LINEAR));   // eaten from the top
    aG.SetColorizeImages(false);
    aG.DrawImage(aImage, aX - aW / 2, aBottom - aH + aGone, Rect(0, aGone, aW, aH - aGone));
}

// ---- Plant-o-ween ---------------------------------------------------------------------------

void Scarecrow_OnInitLevel(Board* theBoard)
{
    if (!Cheats_IsPlantoween())
        return;
    int aLastRow = -1;
    for (int i = 0, aTries = 0; i < PLANTOWEEN_TILES && aTries < 200; aTries++)
    {
        int aCol = 5 + Sexy::Rand(3), aRow = Sexy::Rand(5);   // columns 6 to 8, two different lanes, never on a grave
        if (aRow == aLastRow || theBoard->GetGraveStoneAt(aCol, aRow) || Scarecrow_TileAt(theBoard, aCol, aRow))
            continue;
        Scarecrow_AddTile(theBoard, aCol, aRow)->mGridItemCounter += i * TILE_WAIT / 2;   // they take turns
        aLastRow = aRow;
        i++;
    }
}

void Scarecrow_OnWave(Board* theBoard, int theWave)
{
    if (!Cheats_IsPlantoween() || theWave < FIRST_WAVE || Sexy::Rand(100) >= WAVE_CROW_CHANCE || !RoomForCrows(theBoard))
        return;
    for (int i = 0; i < 2; i++)
        AddCrow(theBoard, Sexy::Rand(5), -40.0f - i * 50.0f, 80.0f + Sexy::Rand(200));
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_PAPER);
}
