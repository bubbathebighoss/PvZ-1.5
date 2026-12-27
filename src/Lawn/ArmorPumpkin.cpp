// PvZ 1.5 (v5.45): see ArmorPumpkin.h
#include "ArmorPumpkin.h"
#include "Board.h"
#include "JuggerNut.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include <algorithm>

using namespace Sexy;

namespace
{
    constexpr int   SPARK_TICKS = 100;    // sparks run over him that long after a heal (counted in mNutHealth)
    constexpr float BOTTOM = 84.0f;       // of the pictures, below the top of his tile

    void DrawPart(Plant* thePlant, Graphics* g, const char* theArt, float theX, float theY)
    {
        Image* aArt = ModArt_Get(theArt);
        if (aArt == nullptr)
            return;
        float aLeft = theX + 80.0f - aArt->GetWidth() / 2.0f;
        float aTop = theY + BOTTOM - aArt->GetHeight();
        if (thePlant->mBoard && thePlant->mRecentlyEatenCountdown > 0)
            aLeft += thePlant->mBoard->mMainCounter % 8 < 4 ? 0.7f : -0.7f;   // he shakes a little while he's eaten

        Graphics aG(*g);
        if (thePlant->mSandboxHypno || thePlant->mPlantHealth > thePlant->mPlantMaxHealth)
        {
            aG.SetColorizeImages(true);
            aG.SetColor(thePlant->mSandboxHypno ? Color(235, 120, 255) : Color(200, 215, 240));   // steel while he has more than his own health
        }
        aG.DrawImageF(aArt, aLeft, aTop);

        int aFlash = thePlant->mHighlighted ? 196 : std::clamp(thePlant->mEatenFlashCountdown * 3, 0, 255);
        if (aFlash > 0)
        {
            Graphics aFlashG(*g);
            aFlashG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
            aFlashG.SetColorizeImages(true);
            aFlashG.SetColor(Color(255, 255, 255, aFlash));
            aFlashG.DrawImageF(aArt, aLeft, aTop);
        }
    }
}

bool ArmorPumpkin_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_ARMOR_PUMPKIN);
}

bool ArmorPumpkin_Covers(const Plant* thePlant, int theCol, int theRow)
{
    return ArmorPumpkin_Is(thePlant) && thePlant->mRow == theRow && (thePlant->mPlantCol == theCol || thePlant->mPlantCol + 1 == theCol);
}

int ArmorPumpkin_Col(Board* theBoard, int theCol, int theRow)
{
    Plant* aPlant = theBoard->GetTopPlantAt(theCol, theRow, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
    return aPlant && aPlant->mSeedType == SeedType::SEED_COBCANNON ? aPlant->mPlantCol : theCol;
}

bool ArmorPumpkin_CanStand(Board* theBoard, int theCol, int theRow)
{
    if (theCol < 0 || theCol + 1 >= LawnCols())
        return false;
    theCol = ArmorPumpkin_Col(theBoard, theCol, theRow);
    for (int aCol = theCol; aCol <= theCol + 1; aCol++)
    {
        if (theBoard->GetTopPlantAt(aCol, theRow, PlantPriority::TOPPLANT_ONLY_PUMPKIN))
            return false;
        Plant* aPlant = theBoard->GetTopPlantAt(aCol, theRow, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
        if (aPlant && aPlant->mSeedType == SeedType::SEED_COBCANNON)
        {
            if (aPlant->mPlantCol != theCol)
                return false;   // half of a titan or a Cob Cannon would stick out
        }
        else if (theBoard->CanPlantAt(aCol, theRow, SeedType::SEED_PUMPKINSHELL) != PlantingReason::PLANTING_OK)
            return false;
    }
    return !theBoard->GetFlowerPotAt(theCol, theRow) == !theBoard->GetFlowerPotAt(theCol + 1, theRow);
}

void ArmorPumpkin_Setup(Plant* thePlant)
{
    thePlant->mPlantHealth = thePlant->mPlantMaxHealth = ARMOR_HEALTH;
    thePlant->mWidth = 200;   // a Pumpkin's 120 and a tile more: his rectangle covers both
    thePlant->mNutHealth = 0;
}

void ArmorPumpkin_Update(Plant* thePlant)
{
    if (thePlant->mNutHealth > 0)
        thePlant->mNutHealth--;
    thePlant->UpdateMagnetShroom();
}

void ArmorPumpkin_Heal(Plant* thePlant, int theHealth)
{
    int aMost = std::max(thePlant->mPlantHealth, thePlant->mPlantMaxHealth * 2);
    thePlant->mPlantHealth = std::min(thePlant->mPlantHealth + theHealth, aMost);
    thePlant->mEatenFlashCountdown = std::max(thePlant->mEatenFlashCountdown, 40);
    thePlant->mNutHealth = SPARK_TICKS;
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);
}

void ArmorPumpkin_DrawBack(Plant* thePlant, Graphics* g)
{
    if (!thePlant->NotOnGround())
        DrawPart(thePlant, g, "armor_pumpkin_back", 0.0f, 0.0f);
}

bool ArmorPumpkin_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    static const char* const kFront[] = { "armor_pumpkin_front_1", "armor_pumpkin_front_2", "armor_pumpkin_front_3" };
    static const char* const kSparks[] = { "armor_pumpkin_spark_0", "armor_pumpkin_spark_1", "armor_pumpkin_spark_2", "armor_pumpkin_spark_3" };
    if (ModArt_Get("armor_pumpkin") == nullptr)
        return false;
    if (!thePlant->IsOnBoard())
    {
        DrawPart(thePlant, g, "armor_pumpkin", theX, theY);   // the Almanac
        return true;
    }
    if (thePlant->NotOnGround())
        DrawPart(thePlant, g, "armor_pumpkin_back", theX, theY);   // a Bungee Zombie has him: nobody draws his back for him
    DrawPart(thePlant, g, kFront[JuggerNut_Stage(thePlant->mPlantHealth, thePlant->mPlantMaxHealth) - 1], theX, theY);
    if (thePlant->mNutHealth > 0 || thePlant->mState == PlantState::STATE_MAGNETSHROOM_SUCKING)
        DrawPart(thePlant, g, kSparks[thePlant->mBoard->mMainCounter / 6 % 4], theX, theY);
    return true;
}
