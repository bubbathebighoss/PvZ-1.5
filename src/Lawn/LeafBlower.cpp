#include "LeafBlower.h"
#include "Board.h"
#include "Cheats.h"
#include "GridItem.h"
#include "ModArt.h"
#include "Plant.h"
#include "Zombie.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpParticle.h"
#include "graphics/Graphics.h"
#include <algorithm>
#include <cmath>
#include <vector>

using namespace Sexy;

bool DeepSea_DrawPictureZombie(Zombie* theZombie, Graphics* g, const char* theName, float theScale);   // DeepSea.cpp

static const int BLOWER_HEALTH = 500;       // a Basic Zombie has 270 (a guess)
static const int BLOWER_FIRST_WAVE = 2;     // Forest: from the third wave on (a guess)
static const int BLOW_TICKS = 60;           // between two blasts; the leaves fly for this long
static const int SLIDE_SPEED = 8;           // px a tick for a pushed plant
static const int NUM_FRAMES = 9;
static const float LOOP_DISTANCE = 23.0f;   // his picture loops once in this many px, so he stops moving when he's stopped

void LeafBlower_Make(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mLeafBlower = 1;
    theZombie->mLeafTimer = 0;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = BLOWER_HEALTH;
}

void LeafBlower_OnZombieInit(Zombie* theZombie)
{
    int aLevel = Cheats_ForestLevel();
    if (aLevel <= 0 || theZombie->mZombieType != ZombieType::ZOMBIE_NORMAL || theZombie->mFromWave < BLOWER_FIRST_WAVE)
        return;
    if (Sexy::Rand(100) < 10 + 2 * aLevel)   // 12% of Basic Zombies in level 1, 20% in level 5 (guesses)
        LeafBlower_Make(theZombie);
}

void LeafBlower_Update(Zombie* theZombie)
{
    if (theZombie->mLeafTimer > 0)
        theZombie->mLeafTimer--;
}

// Nothing can be pushed onto these; plants hop over them
static bool TileBlocked(Board* theBoard, int theCol, int theRow)
{
    for (GridItem* aItem : theBoard->mGridItems)
    {
        if (aItem->mDead || aItem->mGridX != theCol || aItem->mGridY != theRow)
            continue;
        if (aItem->mGridItemType == GridItemType::GRIDITEM_GRAVESTONE || aItem->mGridItemType == GridItemType::GRIDITEM_CRATER ||
            aItem->mGridItemType == GridItemType::GRIDITEM_BUSH || aItem->mGridItemType == GridItemType::GRIDITEM_SCARY_POT ||
            aItem->mGridItemType == GridItemType::GRIDITEM_LOG || aItem->mGridItemType == GridItemType::GRIDITEM_SCARECROW ||
            aItem->mGridItemType == GridItemType::GRIDITEM_VINE)   // v5.10
            return true;
    }
    return false;
}

// v4.41 (Bubba: "make tall nut protect from leaf blower"): a Tall-nut can't be pushed
static bool HasTallnut(Board* theBoard, int theCol, int theRow)
{
    for (Plant* aPlant : theBoard->mPlants)
        if (!aPlant->mDead && aPlant->mRow == theRow && aPlant->mPlantCol == theCol && aPlant->mSeedType == SeedType::SEED_TALLNUT)
            return true;
    return false;
}

static bool HasPlant(Board* theBoard, int theCol, int theRow)
{
    for (Plant* aPlant : theBoard->mPlants)
        if (!aPlant->mDead && aPlant->mRow == theRow && aPlant->mPlantCol == theCol)
            return true;
    return false;
}

// Every plant in the lane goes to the next tile on the left it could stand on (water plants stay in water, land plants on
// land), so no two ever land on the same tile. With none left, it's flung off the lawn. A Tall-nut stays, so does everything
// behind one he's in front of (theCol = the plant he ran into), and plants pushed up against one stop there.
static void BlowLane(Board* theBoard, int theRow, int theCol)
{
    int aTo[MAX_LAWN_COLS];
    bool aTallnut[MAX_LAWN_COLS];
    int aWall = -1;
    for (int aCol = 0; aCol < LawnCols(); aCol++)
    {
        aTallnut[aCol] = HasTallnut(theBoard, aCol, theRow);
        if (aTallnut[aCol] && aCol <= theCol)
            aWall = aCol;
    }
    for (int aCol = 0; aCol < LawnCols(); aCol++)
    {
        aTo[aCol] = aCol;
        if (aCol <= aWall || aTallnut[aCol])
            continue;
        int aNew = aCol - 1;
        while (aNew >= 0 && !aTallnut[aNew] &&
            (TileBlocked(theBoard, aNew, theRow) || theBoard->IsPoolSquare(aNew, theRow) != theBoard->IsPoolSquare(aCol, theRow)))
            aNew--;
        if (aNew >= 0 && (aTallnut[aNew] || (aTo[aNew] == aNew && HasPlant(theBoard, aNew, theRow))))
            continue;   // up against a Tall-nut, or a plant that is
        aTo[aCol] = aNew;
    }

    auto Moves = [theRow](const Plant* thePlant)
    {
        return !thePlant->mDead && thePlant->mRow == theRow && thePlant->mPlantCol >= 0 && thePlant->mPlantCol < LawnCols() &&
            thePlant->mOnBungeeState != PlantOnBungeeState::RISING_WITH_BUNGEE;
    };

    // The flung ones go first: a dying plant takes the ladder on its tile with it, and that must still be its own
    std::vector<Plant*> aFlung;
    for (Plant* aPlant : theBoard->mPlants)
        if (Moves(aPlant) && aTo[aPlant->mPlantCol] < 0)
            aFlung.push_back(aPlant);
    for (Plant* aPlant : aFlung)
    {
        if (aPlant->mDead)
            continue;
        theBoard->mApp->AddPvzpParticle(aPlant->mX + 40, aPlant->mY + 60, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_PLANTING);
        aPlant->Die();
    }
    if (!aFlung.empty())
        theBoard->mApp->PlaySample(SOUND_SWING);

    for (GridItem* aItem : theBoard->mGridItems)   // ladders go along with their plant
        if (!aItem->mDead && aItem->mGridItemType == GridItemType::GRIDITEM_LADDER && aItem->mGridY == theRow &&
            aItem->mGridX >= 0 && aItem->mGridX < LawnCols() && aTo[aItem->mGridX] >= 0)
            aItem->mGridX = aTo[aItem->mGridX];

    for (Plant* aPlant : theBoard->mPlants)
    {
        if (!Moves(aPlant) || aTo[aPlant->mPlantCol] < 0 || aTo[aPlant->mPlantCol] == aPlant->mPlantCol)
            continue;
        int aNew = aTo[aPlant->mPlantCol];
        aPlant->mLeafSlide += (aPlant->mPlantCol - aNew) * 80;
        aPlant->mPlantCol = aNew;
        aPlant->mRenderOrder = aPlant->CalcRenderOrder();
    }
}

void LeafBlower_SlidePlant(Plant* thePlant)
{
    int aStep = std::min(thePlant->mLeafSlide, SLIDE_SPEED);
    int aOldY = thePlant->mBoard->GridToPixelY(thePlant->mBoard->PixelToGridXKeepOnBoard(thePlant->mX + 40, thePlant->mY), thePlant->mRow);
    thePlant->mX -= aStep;
    thePlant->mLeafSlide -= aStep;
    int aNewY = thePlant->mBoard->GridToPixelY(thePlant->mBoard->PixelToGridXKeepOnBoard(thePlant->mX + 40, thePlant->mY), thePlant->mRow);
    thePlant->mY += aNewY - aOldY;   // down the roof's slope
}

bool LeafBlower_EatPlant(Zombie* theZombie, Plant* thePlant)
{
    if (!theZombie->mLeafBlower)
        return false;
    if (theZombie->mBoard != nullptr && HasTallnut(theZombie->mBoard, thePlant->mPlantCol, thePlant->mRow))
        return false;   // v4.41: he can't blow a Tall-nut away or walk past it, so he has to eat it like any zombie
    if (theZombie->mIsEating)
        theZombie->StopEating();
    if (theZombie->mLeafTimer > 0 || !theZombie->mHasHead || theZombie->mBoard == nullptr)
        return true;   // still blowing, or on his last legs
    theZombie->mLeafTimer = BLOW_TICKS;
    theZombie->mApp->PlaySample(SOUND_BLOVER);
    BlowLane(theZombie->mBoard, thePlant->mRow, thePlant->mPlantCol);
    return true;
}

bool LeafBlower_DrawZombie(Zombie* theZombie, Graphics* g)
{
    static const char* kFrames[NUM_FRAMES] = { "leaf_blower_0", "leaf_blower_1", "leaf_blower_2", "leaf_blower_3", "leaf_blower_4",
        "leaf_blower_5", "leaf_blower_6", "leaf_blower_7", "leaf_blower_8" };
    int aFrame = theZombie->IsOnBoard() ? static_cast<int>(std::floor(-theZombie->mPosX * NUM_FRAMES / LOOP_DISTANCE)) :
        static_cast<int>(theZombie->mApp->mAppCounter / 11);   // the Almanac
    if (theZombie->IsOnBoard() && theZombie->mIsEating && !theZombie->IsImmobilizied())
        aFrame = theZombie->mZombieAge / 8;   // v4.41: at a Tall-nut
    aFrame = ((aFrame % NUM_FRAMES) + NUM_FRAMES) % NUM_FRAMES;
    Graphics aBodyG(*g);
    if (theZombie->mZombiePhase == ZombiePhase::PHASE_RISING_FROM_GRAVE)
        aBodyG.ClipRect(-100, -200, 400, 324);   // v4.41: nothing below his feet while he comes out of a bush or the ground
    if (!DeepSea_DrawPictureZombie(theZombie, &aBodyG, kFrames[aFrame], 1.0f))
        return false;
    if (theZombie->mLeafTimer > 0 && !theZombie->IsDeadOrDying())
    {
        // wind and leaves out of the blower's end (a guess where that is)
        float aAge = static_cast<float>(BLOW_TICKS - theZombie->mLeafTimer);
        float aNozzleX = -30.0f, aNozzleY = 96.0f - theZombie->mAltitude;
        Graphics aG(*g);
        int aAlpha = std::min(220, theZombie->mLeafTimer * 6);
        for (int i = 0; i < 9; i++)
        {
            float aDist = std::fmod(aAge * (4.0f + (i % 3)) + i * 31.0f, 260.0f);
            int x = static_cast<int>(aNozzleX - aDist);
            int y = static_cast<int>(aNozzleY + (i % 5 - 2) * (6.0f + aDist * 0.06f) + std::sin(aAge * 0.2f + i) * 5.0f);
            if (i % 3 == 0)
            {
                aG.SetColor(Color(235, 245, 255, aAlpha / 2));
                aG.FillRect(x, y, 34, 2);
            }
            else
            {
                aG.SetColor(i % 2 ? Color(90, 160, 50, aAlpha) : Color(205, 140, 45, aAlpha));
                aG.FillRect(x, y + 1, 9, 3);
                aG.FillRect(x + 2, y, 5, 5);
            }
        }
    }
    return true;
}
