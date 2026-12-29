// PvZ 1.5 (v5.45): see ArmorPumpkin.h
#include "ArmorPumpkin.h"
#include "ArmorTitans.h"
#include "Board.h"
#include "JuggerNut.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "TitanRigDraw.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "System/PlayerInfo.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include <algorithm>
#include <cmath>

using namespace Sexy;

namespace
{
    constexpr int CROWN_SLOT = 48;        // of mPurchases (v5.96); its other 31 bits are free
    constexpr int CROWN_BIT = 1;
    constexpr float BOTTOM = 84.0f;       // of the pictures, below the top of his tile

    constexpr float CROWN_Y = 16.0f;      // the crown's middle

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
    return Primal_Is(thePlant, SeedType::SEED_ARMOR_PUMPKIN) || CrownPumpkin_Is(thePlant);
}

bool CrownPumpkin_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_CROWN_PUMPKIN); }

bool CrownPumpkin_Unlocked(LawnApp* theApp)
{
    return theApp->mPlayerInfo && (theApp->mPlayerInfo->mPurchases[CROWN_SLOT] & CROWN_BIT) != 0;
}

bool CrownPumpkin_Unlock(LawnApp* theApp)
{
    if (theApp->mPlayerInfo == nullptr || CrownPumpkin_Unlocked(theApp))
        return false;
    theApp->mPlayerInfo->mPurchases[CROWN_SLOT] |= CROWN_BIT;
    theApp->WriteCurrentUserConfig();
    return true;
}

Plant* CrownPumpkin_Under(const Plant* thePlant)
{
    if (thePlant->mBoard == nullptr || !thePlant->mIsOnBoard || thePlant->mSquished || thePlant->mSeedType == SeedType::SEED_PUMPKINSHELL ||
        thePlant->mSeedType == SeedType::SEED_FLOWERPOT || thePlant->mSeedType == SeedType::SEED_LILYPAD || ArmorPumpkin_Armored(thePlant))
        return nullptr;
    Plant* aCrown = thePlant->mBoard->GetPumpkinAt(thePlant->mPlantCol, thePlant->mRow);
    return CrownPumpkin_Is(aCrown) && !aCrown->mSquished && aCrown->mSandboxHypno == thePlant->mSandboxHypno ? aCrown : nullptr;
}

bool ArmorPumpkin_Covers(const Plant* thePlant, int theCol, int theRow)
{
    return ArmorPumpkin_Armored(thePlant) && !thePlant->mOgSkin && thePlant->mRow == theRow && (thePlant->mPlantCol == theCol || thePlant->mPlantCol + 1 == theCol);
}

int ArmorPumpkin_Col(Board* theBoard, int theCol, int theRow)
{
    Plant* aPlant = theBoard->GetTopPlantAt(theCol, theRow, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
    return aPlant && aPlant->mSeedType == SeedType::SEED_COBCANNON ? aPlant->mPlantCol : theCol;
}

int ArmorPumpkin_TitanCol(Board* theBoard, int theCol, int theRow)
{
    Plant* anArmor = theBoard->GetPumpkinAt(theCol, theRow);
    return ArmorPumpkin_Armored(anArmor) ? anArmor->mPlantCol : theCol;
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
            if (aPlant->mPlantCol != theCol || ArmorTitans_Is(aPlant))
                return false;   // half of a titan or a Cob Cannon would stick out; v5.77: or he has armor already
        }
        else if (theBoard->CanPlantAt(aCol, theRow, SeedType::SEED_PUMPKINSHELL) != PlantingReason::PLANTING_OK)
            return false;
    }
    return !theBoard->GetFlowerPotAt(theCol, theRow) == !theBoard->GetFlowerPotAt(theCol + 1, theRow);
}

void ArmorPumpkin_Setup(Plant* thePlant)
{
    thePlant->mPlantHealth = thePlant->mPlantMaxHealth = CrownPumpkin_Is(thePlant) ? CROWN_HEALTH : ARMOR_HEALTH;
    thePlant->mWidth = 200;   // a Pumpkin's 120 and a tile more: his rectangle covers both
    thePlant->mArmorSpark = 0;
}

void ArmorPumpkin_Update(Plant* thePlant)
{
    if (thePlant->mArmorSpark > 0)
        thePlant->mArmorSpark--;
    thePlant->UpdateMagnetShroom();
}

void ArmorPumpkin_Heal(Plant* thePlant, int theHealth)
{
    JuggerNut_Settle(thePlant);   // v5.58: the Jugger-pumpkin
    int aMost = std::max(thePlant->mPlantHealth, thePlant->mPlantMaxHealth * 2);
    thePlant->mPlantHealth = std::min(thePlant->mPlantHealth + theHealth, aMost);
    JuggerNut_SyncHealth(thePlant);
    thePlant->mEatenFlashCountdown = std::max(thePlant->mEatenFlashCountdown, 40);
    thePlant->mArmorSpark = ARMOR_SPARK_TICKS;
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);
}

void ArmorPumpkin_DrawBack(Plant* thePlant, Graphics* g)
{
    if (ArmorTitans_Is(thePlant))
    {
        if (!thePlant->NotOnGround() && !thePlant->mOgSkin)
            ArmorTitans_DrawBack(thePlant, g);   // v5.67
        return;
    }
    if (!thePlant->NotOnGround() && !ArmorPumpkin_DrawShell(thePlant, g, 0.0f, 0.0f, ArmorPumpkin_PullOpen(thePlant), false))
        DrawPart(thePlant, g, "armor_pumpkin_back", 0.0f, 0.0f);
}

float ArmorPumpkin_PullOpen(const Plant* thePlant)
{
    bool aFused = ArmorTitans_Is(thePlant);
    if (thePlant->mBoard == nullptr || (aFused ? thePlant->mArmorState : static_cast<int>(thePlant->mState)) != static_cast<int>(PlantState::STATE_MAGNETSHROOM_SUCKING))
        return 0.0f;
    float t = 1500.0f - (aFused ? thePlant->mArmorWait : thePlant->mStateCountdown);   // he pulls for 100 ticks
    return 6.0f * std::clamp(t / 12.0f, 0.0f, 1.0f) * std::clamp((101.0f - t) / 5.0f, 0.0f, 1.0f);
}

bool ArmorPumpkin_DrawShell(Plant* thePlant, Graphics* g, float theX, float theY, float theOpen, bool theFront)
{
    float aSpark = thePlant->mBoard == nullptr ? 0.0f : ArmorPumpkin_PullOpen(thePlant) > 0.0f ? 1.0f : std::min(thePlant->mArmorSpark / 30.0f, 1.0f);
    return TitanRig_DrawArmor(thePlant, g, theX, theY, theOpen, aSpark, JuggerNut_Stage(thePlant->mPlantHealth, thePlant->mPlantMaxHealth), theFront);
}

bool ArmorPumpkin_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    static const char* const kFront[] = { "armor_pumpkin_front_1", "armor_pumpkin_front_2", "armor_pumpkin_front_3" };
    static const char* const kSparks[] = { "armor_pumpkin_spark_0", "armor_pumpkin_spark_1", "armor_pumpkin_spark_2", "armor_pumpkin_spark_3" };
    float anOpen = ArmorPumpkin_PullOpen(thePlant);
    // somebody carries him, or he's in the Almanac: nobody draws his back for him
    if (!thePlant->IsOnBoard() || thePlant->NotOnGround())
        ArmorPumpkin_DrawShell(thePlant, g, theX, theY, anOpen, false);
    if (ArmorPumpkin_DrawShell(thePlant, g, theX, theY, anOpen, true))
    {
        if (CrownPumpkin_Is(thePlant))   // v5.96: between the two plants in him, up and down a little
        {
            int aCounter = thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter;
            TitanRig_DrawPiece(thePlant, g, "pt_crown_b", theX, theY, 80.0f, CROWN_Y + std::sin(aCounter * 0.05f) * 1.2f - anOpen * 0.5f);
        }
        return true;
    }

    // v5.58: the still pictures are only for when those are missing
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
    if (thePlant->mArmorSpark > 0 || thePlant->mState == PlantState::STATE_MAGNETSHROOM_SUCKING)
        DrawPart(thePlant, g, kSparks[thePlant->mBoard->mMainCounter / 6 % 4], theX, theY);
    return true;
}
