// PvZ 1.5 (v5.09): the Acid-shroom. See AcidShroom.h. The 3x3, the 6 seconds and 20 -> 30 are Bubba's.
#include "AcidShroom.h"
#include "Board.h"
#include "Families.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

using namespace Sexy;

static const int ACID_TICKS = 600;             // 6 seconds (Bubba)
static const int FOOD_TICKS = 800;             // Plant Food: 8 seconds on the whole lawn, like the Lume-shroom's
static const int FADE_TICKS = 40;

bool AcidShroom_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_ACID_SHROOM);
}

const char* AcidShroom_Art()
{
    return ModArt_Known("acid_shroom") ? "acid_shroom" : nullptr;
}

int AcidShroom_TicksLeft(const Plant* thePlant)
{
    return thePlant->mLumeTicks < 0 ? -thePlant->mLumeTicks : ACID_TICKS - thePlant->mLumeTicks;
}

float AcidShroom_Power(const Plant* thePlant)
{
    if (thePlant->mDead || thePlant->mIsAsleep || thePlant->mBoard == nullptr || !AcidShroom_Is(thePlant))
        return 0.0f;
    return std::clamp(static_cast<float>(AcidShroom_TicksLeft(thePlant)) / FADE_TICKS, 0.0f, 1.0f);
}

void AcidShroom_Update(Plant* thePlant)
{
    Board* aBoard = thePlant->mBoard;
    if (aBoard == nullptr || thePlant->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    if (Family_IsBoosted(thePlant) && aBoard->mMainCounter % 2 == 0)
        return;   // with an Ail-mint he lasts twice as long
    if (thePlant->mLumeTicks == 0)
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_FUME);
    thePlant->mLumeTicks++;
    if (thePlant->mLumeTicks == 0 || thePlant->mLumeTicks >= ACID_TICKS)   // 0 = the end of his Plant Food
        thePlant->Die();
}

void AcidShroom_PlantFood(Plant* thePlant)
{
    thePlant->mLumeTicks = -FOOD_TICKS;
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_FUME);
}

void AcidShroom_UpdateZombie(Zombie* theZombie)
{
    theZombie->mAcid = false;
    if (theZombie->mBoard == nullptr || !theZombie->IsOnBoard() || theZombie->IsDeadOrDying())
        return;
    bool aAnyRow = theZombie->mZombieType == ZombieType::ZOMBIE_BOSS || theZombie->mSkyDragon;
    Rect aRect = theZombie->GetZombieRect();
    for (Plant* aPlant : theZombie->mBoard->mPlants)
    {
        // a hypnotized Acid-shroom (Sandbox, Rebellion) works against hypnotized zombies instead
        if (AcidShroom_Power(aPlant) <= 0.0f || aPlant->mSandboxHypno != theZombie->mMindControlled)
            continue;
        if (aPlant->mLumeTicks >= 0 && !(aAnyRow || std::abs(theZombie->mRow - aPlant->mRow) <= 1))
            continue;
        if (aPlant->mLumeTicks < 0 || GetRectOverlap(Rect(aPlant->mX - 80, 0, 240, LawnBottom()), aRect) > 0)
        {
            theZombie->mAcid = true;
            return;
        }
    }
}

int AcidShroom_Damage(const Zombie* theZombie, int theDamage)
{
    return theZombie->mAcid && theDamage > 0 ? theDamage + (theDamage + 1) / 2 : theDamage;   // 20 -> 30
}

void AcidShroom_Tint(const Zombie* theZombie, Color& theColor)
{
    if (theZombie->mAcid && theColor.mRed == 255 && theColor.mGreen == 255 && theColor.mBlue == 255)
        theColor = Color(200, 255, 90, theColor.mAlpha);
}

// green puddles with bubbles coming up on every tile of the 3x3 (drawn shapes, no art)
static void DrawPuddle(Graphics* g, Board* theBoard, int theCol, int theRow, int theHeight, float thePower)
{
    int aX = theBoard->GridToPixelX(theCol, theRow), aY = theBoard->GridToPixelY(theCol, theRow);
    int aSeed = theCol * 37 + theRow * 61, aTime = theBoard->mMainCounter;
    float aPulse = 0.85f + 0.15f * std::sin((aTime + aSeed * 7) * 0.05f);
    float aCenterX = aX + 40.0f, aCenterY = aY + theHeight * 0.6f;
    float aWide = 39.0f, aHigh = theHeight * 0.36f;
    g->SetColor(Color(120, 230, 30, static_cast<int>(95 * thePower * aPulse)));
    for (int y = static_cast<int>(-aHigh); y <= static_cast<int>(aHigh); y += 2)
    {
        float aHalf = aWide * std::sqrt(std::max(0.0f, 1.0f - y * y / (aHigh * aHigh))) + std::sin(y * 0.4f + aSeed) * 2.0f;
        if (aHalf > 1.0f)
            g->FillRect(static_cast<int>(aCenterX - aHalf), static_cast<int>(aCenterY + y), static_cast<int>(aHalf * 2), 2);
    }
    for (int i = 0; i < 4; i++)
    {
        int aAge = (aTime + aSeed * 13 + i * 23) % 90;
        int aSize = 3 + (aSeed + i) % 3 + aAge / 45;
        int aBubbleX = static_cast<int>(aCenterX) - 28 + (aSeed * 11 + i * 19) % 56;
        int aBubbleY = static_cast<int>(aCenterY) - 8 + (aSeed * 5 + i * 13) % 20 - aAge / 5;
        int aAlpha = static_cast<int>(210 * thePower * (1.0f - aAge / 90.0f));
        g->SetColor(Color(200, 255, 90, aAlpha));
        g->FillRect(aBubbleX + 1, aBubbleY, aSize - 2, aSize);   // a square without its corners
        g->FillRect(aBubbleX, aBubbleY + 1, aSize, aSize - 2);
    }
}

void AcidShroom_DrawGround(Board* theBoard, Graphics* g)
{
    if (theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    int aHeight = theBoard->StageHas6Rows() ? 85 : 100;
    for (Plant* aPlant : theBoard->mPlants)
    {
        float aPower = AcidShroom_Power(aPlant);
        if (aPower <= 0.0f)
            continue;
        bool aAll = aPlant->mLumeTicks < 0;
        Graphics aG(*g);
        for (int y = aAll ? 0 : std::max(0, aPlant->mRow - 1); y < LawnLanes(theBoard->StageHas6Rows()) && (aAll || y <= aPlant->mRow + 1); y++)
        {
            if (theBoard->mPlantRow[y] == PlantRowType::PLANTROW_DIRT)
                continue;
            for (int x = aAll ? 0 : std::max(0, aPlant->mPlantCol - 1); x < LawnCols() && (aAll || x <= aPlant->mPlantCol + 1); x++)
                DrawPuddle(&aG, theBoard, x, y, aHeight, aPower);
        }
    }
}
