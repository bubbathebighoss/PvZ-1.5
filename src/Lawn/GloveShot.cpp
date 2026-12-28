// PvZ 1.5 (v5.90, Bubba): the Shoot glove. See GloveShot.h.
#include "GloveShot.h"
#include "ShovelTools.h"
#include "Gloves.h"
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "CursorObject.h"
#include "Cheats.h"
#include "CustomMaps.h"
#include "ModArt.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include "widget/WidgetManager.h"
#include <algorithm>
#include <cmath>
#include <vector>

using namespace Sexy;

static const int SHOT_DAMAGE = 1800;        // a Cherry Bomb's
static const float SHOT_SPEED = 11.0f;      // px a tick
static const float SHOT_HALF = 22.0f;       // half its width, for hitting
static const float MUZZLE = 34.0f;          // from the mouse to the fingertip
static const int FLASH_TICKS = 16;

namespace
{
    struct Shot
    {
        float mX;
        int mRow, mDir;
        std::vector<ZombieID> mZombies;     // each one is only hit once
        std::vector<PlantID> mPlants;
    };
    struct Flash { float mX, mY; int mTicks; };
    std::vector<Shot> gShots;
    std::vector<Flash> gFlashes;
    bool gLeft = false;
}

void GloveShot_Reset()
{
    gShots.clear();
    gFlashes.clear();
    gLeft = false;
}

bool GloveShot_Holding(Board* theBoard)
{
    return theBoard && theBoard->mCursorObject->mCursorType == CursorType::CURSOR_TYPE_SHOVEL &&
        theBoard->mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN && theBoard->mApp->mGameMode != GameMode::GAMEMODE_TREE_OF_WISDOM &&
        ShovelTools_Selected(theBoard->mApp) == SHOVEL_TOOL_SHOOT;
}

bool GloveShot_Left() { return gLeft; }

void GloveShot_Turn(Board* theBoard, bool theLeft)
{
    if (gLeft != theLeft)
        theBoard->mApp->PlayFoley(FoleyType::FOLEY_FLOOP);
    gLeft = theLeft;
}

bool GloveShot_RightClick(Board* theBoard)
{
#ifdef __ANDROID__
    if (GloveShot_Holding(theBoard))
    {
        GloveShot_Turn(theBoard, !gLeft);
        return true;
    }
#else
    (void)theBoard;
#endif
    return false;
}

static float ShotY(Board* theBoard, float theX, int theRow)   // the middle of the lane there, along a roof's slope
{
    return theBoard->GetPosYBasedOnRow(theX - 40.0f, theRow) + 62.0f;
}

bool GloveShot_MouseDown(Board* theBoard, int x, int y)
{
    int aRow = theBoard->PixelToGridY(x, y);
    if (aRow < 0 || theBoard->PixelToGridX(x, y) < 0)
        return ShovelTools_Drop(theBoard);
    Shot aShot;
    aShot.mRow = aRow;
    aShot.mDir = gLeft ? -1 : 1;
    aShot.mX = x + MUZZLE * aShot.mDir;
    gFlashes.push_back({ aShot.mX, ShotY(theBoard, aShot.mX, aRow), FLASH_TICKS });
    gShots.push_back(aShot);
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_COB_LAUNCH);
    theBoard->ShakeBoard(-2 * aShot.mDir, 0);
    ShovelTools_Used(theBoard, SHOVEL_TOOL_SHOOT);
    return true;
}

static void HitWhatsThere(Board* theBoard, Shot& theShot, float theFrom, float theTo)
{
    static const int DAMAGE_RANGE = (1 << static_cast<int>(DamageRangeFlags::DAMAGES_GROUND)) | (1 << static_cast<int>(DamageRangeFlags::DAMAGES_FLYING)) |
        (1 << static_cast<int>(DamageRangeFlags::DAMAGES_SUBMERGED)) | (1 << static_cast<int>(DamageRangeFlags::DAMAGES_DOG)) |
        (1 << static_cast<int>(DamageRangeFlags::DAMAGES_OFF_GROUND));
    std::vector<Zombie*> aHit;   // listed first: a zombie that falls can bring in or take away others
    for (Zombie* aZombie : theBoard->mZombies)
    {
        if (aZombie->mDead || (aZombie->mRow != theShot.mRow && !aZombie->CoversRow(theShot.mRow)) || !aZombie->IsOnBoard() || !aZombie->EffectedByDamage(DAMAGE_RANGE))
            continue;
        Rect aRect = aZombie->GetZombieRect();
        if (aRect.mX > theTo || aRect.mX + aRect.mWidth < theFrom)
            continue;
        ZombieID anID = theBoard->ZombieGetID(aZombie);
        if (std::find(theShot.mZombies.begin(), theShot.mZombies.end(), anID) == theShot.mZombies.end())
        {
            theShot.mZombies.push_back(anID);
            aHit.push_back(aZombie);
        }
    }
    for (Zombie* aZombie : aHit)
        if (!aZombie->mDead)
        {
            Rect aRect = aZombie->GetZombieRect();
            aZombie->TakeDamage(SHOT_DAMAGE, 0U);
            float aX = std::clamp(aRect.mX + aRect.mWidth / 2.0f, theFrom, theTo);
            gFlashes.push_back({ aX, ShotY(theBoard, aX, theShot.mRow), FLASH_TICKS });
        }
    // the other side's plants (Sandbox, Rebellion...): one on each tile, whoever zombies would eat first
    for (int aCol = 0; aCol < LawnCols(); aCol++)
    {
        float aLeft = static_cast<float>(theBoard->GridToPixelX(aCol, theShot.mRow));
        if (aLeft + 10.0f > theTo || aLeft + 70.0f < theFrom)
            continue;
        Plant* aPlant = theBoard->GetTopPlantAt(aCol, theShot.mRow, PlantPriority::TOPPLANT_EATING_ORDER);
        if (aPlant == nullptr || !Cheats_IsEnemyPlant(aPlant, false))
            continue;
        PlantID anID = static_cast<PlantID>(theBoard->mPlants.DataArrayGetID(aPlant));
        if (std::find(theShot.mPlants.begin(), theShot.mPlants.end(), anID) != theShot.mPlants.end())
            continue;
        theShot.mPlants.push_back(anID);
        aPlant->mPlantHealth -= SHOT_DAMAGE;
        aPlant->mEatenFlashCountdown = std::max(aPlant->mEatenFlashCountdown, 25);
        theBoard->mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
    }
}

void GloveShot_Update(Board* theBoard)
{
    for (Flash& aFlash : gFlashes)
        aFlash.mTicks--;
    std::erase_if(gFlashes, [](const Flash& f) { return f.mTicks <= 0; });
    if (CustomMaps_LawnStill())
        return;
    for (Shot& aShot : gShots)
    {
        float aOld = aShot.mX;
        aShot.mX += SHOT_SPEED * aShot.mDir;
        HitWhatsThere(theBoard, aShot, std::min(aOld, aShot.mX) - SHOT_HALF, std::max(aOld, aShot.mX) + SHOT_HALF);
    }
    std::erase_if(gShots, [](const Shot& s) { return s.mX < -120.0f || s.mX > LawnRight() + 160.0f; });
}

void GloveShot_Draw(Board* theBoard, Graphics* g)
{
    Graphics aG(*g);
    aG.SetDrawMode(Graphics::DRAWMODE_NORMAL);
    if (GloveShot_Holding(theBoard) && theBoard->mCursorObject->mVisible)
    {
        // arrows along the lane, running the way it points
        int aMX = theBoard->mApp->mWidgetManager->mLastMouseX - theBoard->mX + LawnCam();
        int aMY = theBoard->mApp->mWidgetManager->mLastMouseY - theBoard->mY + LawnCamY();
        int aRow = theBoard->PixelToGridY(aMX, aMY);
        if (aRow >= 0 && theBoard->PixelToGridX(aMX, aMY) >= 0)
        {
            int aDir = gLeft ? -1 : 1;
            float aStart = aMX + (MUZZLE + 14.0f) * aDir;
            float aRun = static_cast<float>(theBoard->mMainCounter % 40);
            for (float aFar = aRun; aFar < 2400.0f; aFar += 40.0f)
            {
                float aX = aStart + aFar * aDir;
                if (aX < 0.0f || aX > LawnRight())
                    break;
                int aCY = static_cast<int>(ShotY(theBoard, aX, aRow));
                int anAlpha = static_cast<int>(std::min(1.0f, aFar / 40.0f) * 170.0f);
                for (int i = 0; i < 9; i++)
                {
                    int px = static_cast<int>(aX) - i * aDir;
                    aG.SetColor(Color(90, 0, 50, anAlpha));
                    aG.FillRect(px - 1, aCY - i - 2, 5, 5);
                    aG.FillRect(px - 1, aCY + i - 2, 5, 5);
                }
                for (int i = 0; i < 9; i++)
                {
                    int px = static_cast<int>(aX) - i * aDir;
                    aG.SetColor(Color(255, 130, 200, anAlpha));
                    aG.FillRect(px, aCY - i - 1, 3, 3);
                    aG.FillRect(px, aCY + i - 1, 3, 3);
                }
            }
        }
    }
    Image* aBall = ModArt_Get("glove_shoot_ball");   // the ball is 34 px from the right end
    for (const Shot& aShot : gShots)
    {
        int aY = static_cast<int>(ShotY(theBoard, aShot.mX, aShot.mRow));
        int aX = static_cast<int>(aShot.mX);
        if (aBall)
        {
            int aLeft = aShot.mDir > 0 ? aX - (aBall->mWidth - 34) : aX - 34;
            aG.DrawImageMirror(aBall, aLeft, aY - aBall->mHeight / 2, aShot.mDir < 0);
        }
        else
        {
            aG.SetColor(Color(255, 40, 150));
            aG.FillRect(aX - 20, aY - 12, 40, 24);
        }
    }
    // a ring of sparks where it was fired and where it hit
    for (const Flash& aFlash : gFlashes)
    {
        float aOut = 10.0f + (FLASH_TICKS - aFlash.mTicks) * 2.4f;
        int anAlpha = 255 * aFlash.mTicks / FLASH_TICKS;
        for (int i = 0; i < 10; i++)
        {
            float anAngle = i * 0.6283f;
            int px = static_cast<int>(aFlash.mX + std::cos(anAngle) * aOut), py = static_cast<int>(aFlash.mY + std::sin(anAngle) * aOut);
            aG.SetColor(Color(255, 60, 160, anAlpha));
            aG.FillRect(px - 4, py - 4, 8, 8);
            aG.SetColor(Color(255, 235, 248, anAlpha));
            aG.FillRect(px - 2, py - 2, 4, 4);
        }
    }
}
