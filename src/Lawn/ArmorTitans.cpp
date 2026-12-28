// PvZ 1.5 (v5.58): see ArmorTitans.h
#include "ArmorTitans.h"
#include "ArmorPumpkin.h"
#include "Board.h"
#include "BroodShroom.h"
#include "GatlingTurret.h"
#include "JuggerNut.h"
#include "MelonCannon.h"
#include "CabbageCannon.h"
#include "Plant.h"
#include "PlantFood.h"
#include "Primal.h"
#include "ShovelTools.h"
#include "TitanChomper.h"
#include "TitanRigDraw.h"
#include "CursorObject.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "widget/WidgetManager.h"
#include "System/PlayerInfo.h"
#include "graphics/Font.h"
#include "graphics/Graphics.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>
#include <utility>

using namespace Sexy;

namespace
{
    constexpr int ARMOR_SLOT = 49, ARMOR_FIRST_BIT = 8;   // mPurchases: a bit for each of the five, in seed order

    constexpr int OG_FIRST_BIT = 13, OG_ON_BIT = 18;      // v5.77: OG skin unlocked, and turned on

    // the titan in each of them, in seed order
    constexpr SeedType kOther[] = { SeedType::SEED_GATLING_TURRET, SeedType::SEED_TITAN_CHOMPER, SeedType::SEED_JUGGER_NUT, SeedType::SEED_BROOD_SHROOM, SeedType::SEED_MELON_CANNON, SeedType::SEED_CABBAGE_CANNON };

    // v5.83: other titans had taken the bits after the first five, so the sixth has 3 of his own: made, OG skin, turned on
    uint32_t Bit(int theFirstBit, SeedType theTitan)
    {
        if (theTitan == SeedType::SEED_CABBAGE_PUMPKIN)
            return 1u << (theFirstBit == ARMOR_FIRST_BIT ? 23 : theFirstBit == OG_FIRST_BIT ? 24 : 25);
        return 1u << (theFirstBit + theTitan - SeedType::SEED_GATLING_PUMPKIN);
    }

    bool HasBit(LawnApp* theApp, int theFirstBit, SeedType theTitan)
    {
        return ArmorTitans_IsSeed(theTitan) && theApp && theApp->mPlayerInfo &&
            (theApp->mPlayerInfo->mPurchases[ARMOR_SLOT] & Bit(theFirstBit, theTitan)) != 0;
    }

    const Plant* gMoving = nullptr;
    bool gInMagnet = false;

    // px his two halves are pushed apart by what's going on inside
    float Open(const Plant* thePlant)
    {
        if (thePlant->mBoard == nullptr || !thePlant->mIsOnBoard || thePlant->mIsAsleep)
            return 0.0f;
        if (ChompOLantern_Is(thePlant) && thePlant->mState == PlantState::STATE_CHOMPER_BITING)   // out of the mouth's way, and they clap when it snaps shut
            return 7.0f * std::clamp((TITAN_CHOMPER_WINDUP - thePlant->mStateCountdown) / 40.0f, 0.0f, 1.0f);
        bool aFood = thePlant->mPlantFoodCountdown > 0;
        if (GatlingPumpkin_Is(thePlant) && (aFood || thePlant->mTurretShots > 0))
            return aFood || thePlant->mTurretShots >= TURRET_RAPID_SHOTS ? (thePlant->mBoard->mMainCounter % 6 < 3 ? 2.2f : 1.2f) :
                2.0f * std::clamp((thePlant->mLaunchCounter - TURRET_WAIT + 12) / 12.0f, 0.0f, 1.0f) + 0.6f;
        if (Broodkin_Is(thePlant) && (aFood || thePlant->mTurretShots > 0))
            return 1.6f + 1.6f * std::sin(thePlant->mBoard->mMainCounter * (aFood ? 0.5f : 0.22f));
        if (PumpkinCannon_Is(thePlant) && thePlant->mMelonLeft > 0)
            return thePlant->mBoard->mMainCounter % MELON_GAP < MELON_GAP / 2 ? 3.0f : 1.8f;
        if (CabbagePumpkin_Is(thePlant))
            return 0.35f * CabbageCannon_Kick(thePlant);
        return 0.0f;
    }
}

bool GatlingPumpkin_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_GATLING_PUMPKIN); }
bool ChompOLantern_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_CHOMP_O_LANTERN); }
bool JuggerPumpkin_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_JUGGER_PUMPKIN); }
bool Broodkin_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_BROODKIN); }
bool PumpkinCannon_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_PUMPKIN_CANNON); }
bool CabbagePumpkin_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_CABBAGE_PUMPKIN); }
bool ArmorTitans_Is(const Plant* thePlant) { return thePlant && ArmorTitans_IsSeed(thePlant->mMegaFusion) && Primal_Is(thePlant, thePlant->mMegaFusion); }
bool ArmorPumpkin_Armored(const Plant* thePlant) { return ArmorPumpkin_Is(thePlant) || ArmorTitans_Is(thePlant); }

bool ArmorTitans_Holds(const Plant* thePlant) { return ArmorTitans_Is(thePlant) && !thePlant->mOgSkin; }

SeedType ArmorTitans_Other(SeedType theTitan) { return kOther[theTitan - SeedType::SEED_GATLING_PUMPKIN]; }

bool ArmorTitans_OgUnlocked(LawnApp* theApp, SeedType theTitan) { return HasBit(theApp, OG_FIRST_BIT, theTitan); }
bool ArmorTitans_OgOn(LawnApp* theApp, SeedType theTitan) { return HasBit(theApp, OG_FIRST_BIT, theTitan) && HasBit(theApp, OG_ON_BIT, theTitan); }

void ArmorTitans_ToggleOg(LawnApp* theApp, SeedType theTitan)
{
    if (!ArmorTitans_OgUnlocked(theApp, theTitan))
        return;
    theApp->mPlayerInfo->mPurchases[ARMOR_SLOT] ^= Bit(OG_ON_BIT, theTitan);
    theApp->mPlayerInfo->SaveDetails();
}

void ArmorTitans_SetMoving(const Plant* thePlant) { gMoving = thePlant; }

bool ArmorTitans_PlantsOg(LawnApp* theApp, SeedType theTitan)
{
    return gMoving && gMoving->mMegaFusion == theTitan ? gMoving->mOgSkin : ArmorTitans_OgOn(theApp, theTitan);
}

static void CheckOgSkin(Plant* thePlant)
{
    if (thePlant->mSandboxHypno || ArmorTitans_OgUnlocked(thePlant->mApp, thePlant->mMegaFusion) || thePlant->mApp->mPlayerInfo == nullptr)
        return;
    for (Plant* aPlant : thePlant->mBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->mSandboxHypno || !Primal_Is(aPlant, ArmorTitans_Other(thePlant->mMegaFusion)))
            continue;
        thePlant->mApp->mPlayerInfo->mPurchases[ARMOR_SLOT] |= Bit(OG_FIRST_BIT, thePlant->mMegaFusion) | Bit(ARMOR_FIRST_BIT, thePlant->mMegaFusion);   // and his Almanac page, where it's turned on
        thePlant->mApp->WriteCurrentUserConfig();
        thePlant->mArmorSpark = ARMOR_SPARK_TICKS;
        thePlant->mApp->PlaySample(Sexy::SOUND_ACHIEVEMENT);
        thePlant->mBoard->DisplayAdvice("OG SKIN unlocked for the " + Plant::GetNameString(thePlant->mMegaFusion, SeedType::SEED_NONE) + "!\nTurn it on in the Almanac", MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
        return;
    }
}

static bool HoldsSomebody(Plant* thePlant)
{
    if (thePlant->mBoard == nullptr || !thePlant->mIsOnBoard)
        return false;
    for (Plant* aPlant : thePlant->mBoard->mPlants)
        if (!aPlant->mDead && aPlant != thePlant && aPlant->mRow == thePlant->mRow && (aPlant->mPlantCol == thePlant->mPlantCol || aPlant->mPlantCol == thePlant->mPlantCol + 1) &&
            aPlant->mSeedType != SeedType::SEED_FLOWERPOT && aPlant->mSeedType != SeedType::SEED_LILYPAD)
            return true;
    return false;
}

int ArmorTitans_Lift(const Plant* thePlant)
{
    return !thePlant->mOgSkin ? 0 : GatlingPumpkin_Is(thePlant) || JuggerPumpkin_Is(thePlant) ? 10 : ChompOLantern_Is(thePlant) ? 14 : Broodkin_Is(thePlant) ? 20 : 12;
}

bool ArmorTitans_Unlocked(LawnApp* theApp, SeedType theTitan)
{
    return HasBit(theApp, ARMOR_FIRST_BIT, theTitan);
}

bool ArmorTitans_Unlock(LawnApp* theApp, SeedType theTitan)
{
    if (theApp->mPlayerInfo == nullptr || ArmorTitans_Unlocked(theApp, theTitan))
        return false;
    theApp->mPlayerInfo->mPurchases[ARMOR_SLOT] |= Bit(ARMOR_FIRST_BIT, theTitan);
    theApp->WriteCurrentUserConfig();
    return true;
}

SeedType ArmorTitans_Fusion(const Plant* thePlant, SeedType theSeed)
{
    struct Pair { SeedType mOther, mResult; };
    static const Pair kPairs[] = {
        { SeedType::SEED_GATLING_TURRET, SeedType::SEED_GATLING_PUMPKIN },
        { SeedType::SEED_TITAN_CHOMPER,  SeedType::SEED_CHOMP_O_LANTERN },
        { SeedType::SEED_JUGGER_NUT,     SeedType::SEED_JUGGER_PUMPKIN },
        { SeedType::SEED_BROOD_SHROOM,   SeedType::SEED_BROODKIN },
        { SeedType::SEED_MELON_CANNON,   SeedType::SEED_PUMPKIN_CANNON },
        { SeedType::SEED_CABBAGE_CANNON, SeedType::SEED_CABBAGE_PUMPKIN },
    };
    Board* aBoard = thePlant->mBoard;
    for (const Pair& aPair : kPairs)
    {
        if (ArmorPumpkin_Is(thePlant) && theSeed == aPair.mOther)
            return aPair.mResult;   // v5.67: whoever is inside him stays there
        if (theSeed == SeedType::SEED_ARMOR_PUMPKIN && Primal_Is(thePlant, aPair.mOther))
        {
            for (int aCol = thePlant->mPlantCol; aCol <= thePlant->mPlantCol + 1; aCol++)
                if (aBoard->GetTopPlantAt(aCol, thePlant->mRow, PlantPriority::TOPPLANT_ONLY_PUMPKIN))
                    return SeedType::SEED_NONE;
            return aPair.mResult;
        }
    }
    return SeedType::SEED_NONE;
}

bool ArmorTitans_KeyHeld()
{
#ifdef __ANDROID__
    return true;   // no F key to hold on a phone, so there they always fuse
#else
    return PlantFood_KeyDown();
#endif
}

static SeedType SeedInHand(Board* theBoard)
{
    if (theBoard->mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_BANK || theBoard->mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_USABLE_COIN)
        return theBoard->GetSeedTypeInCursor();
    return ShovelTools_GloveSeed(theBoard);
}

static SeedType FusionWith(Plant* thePlant, SeedType theSeed)
{
    return thePlant->mDead || thePlant->mSandboxHypno || thePlant->NotOnGround() ? SeedType::SEED_NONE : ArmorTitans_Fusion(thePlant, theSeed);
}

SeedType ArmorTitans_Waiting(Board* theBoard, int theCol, int theRow, SeedType theSeed)
{
    for (Plant* aPlant : theBoard->mPlants)
        if (aPlant->mRow == theRow && (aPlant->mPlantCol == theCol || aPlant->mPlantCol + 1 == theCol))
            if (SeedType aTitan = FusionWith(aPlant, theSeed); aTitan != SeedType::SEED_NONE)
                return aTitan;
    return SeedType::SEED_NONE;
}

bool ArmorTitans_WantsKey(Board* theBoard)
{
    SeedType aSeed = SeedInHand(theBoard);
    if (!Titan_IsSeed(aSeed))
        return false;
    for (Plant* aPlant : theBoard->mPlants)
        if (FusionWith(aPlant, aSeed) != SeedType::SEED_NONE)
            return true;
    return false;
}

void ArmorTitans_DrawHint(Board* theBoard, Graphics* g)
{
    LawnApp* aApp = theBoard->mApp;
    SeedType aSeed = SeedInHand(theBoard);
    if (!Titan_IsSeed(aSeed) || aApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    int mx = aApp->mWidgetManager->mLastMouseX - theBoard->mX, my = aApp->mWidgetManager->mLastMouseY - theBoard->mY;
    int aCol = theBoard->PlantingPixelToGridX(mx + LawnCam(), my + LawnCamY(), aSeed), aRow = theBoard->PlantingPixelToGridY(mx + LawnCam(), my + LawnCamY(), aSeed);
    SeedType aTitan = ArmorTitans_Waiting(theBoard, aCol, aRow, aSeed);
    if (aTitan == SeedType::SEED_NONE)
        return;
    std::string aText = (ArmorTitans_KeyHeld() ? "FUSE: " : "Hold F to fuse: ") + Plant::GetNameString(aTitan, SeedType::SEED_NONE);
    int aW = FONT_BRIANNETOD12->StringWidth(aText) + 16;
    int aX = std::min(mx + 14, BOARD_WIDTH - aW - 4), aY = std::min(my + 26, BOARD_HEIGHT - 26);
    g->SetColor(Color(70, 30, 10, 220));
    g->FillRect(aX, aY, aW, 22);
    g->SetColor(Color(255, 170, 70));
    g->DrawRect(aX, aY, aW, 22);
    PvzpDrawString(g, aText, aX + 8, aY + 16, FONT_BRIANNETOD12, Color(255, 225, 160), DS_ALIGN_LEFT);
}

const char* ArmorTitans_FusionText(SeedType theTitan)
{
    switch (theTitan)
    {
    case SeedType::SEED_GATLING_PUMPKIN: return "You unlocked the GATLING PUMPKIN! A Gatling Pea Turret in armor.";
    case SeedType::SEED_CHOMP_O_LANTERN: return "You unlocked the CHOMP-O'-LANTERN! A Titan Chomper Maw in armor.";
    case SeedType::SEED_JUGGER_PUMPKIN:  return "You unlocked the JUGGER-PUMPKIN! The toughest wall there is.";
    case SeedType::SEED_BROODKIN:        return "You unlocked the BROODKIN! A Brood-shroom in armor.";
    case SeedType::SEED_CABBAGE_PUMPKIN: return "You unlocked the CABBAGE PUMPKIN! A Cabbage Cannon in armor.";
    default:                             return "You unlocked the PUMPKIN CANNON! Click him and aim.";
    }
}

void ArmorTitans_Setup(Plant* thePlant)
{
    thePlant->mOgSkin = ArmorTitans_PlantsOg(thePlant->mApp, thePlant->mMegaFusion) && !HoldsSomebody(thePlant);
    if (GatlingPumpkin_Is(thePlant))
        GatlingTurret_Setup(thePlant);
    else if (ChompOLantern_Is(thePlant))
        TitanChomper_Setup(thePlant);
    else if (JuggerPumpkin_Is(thePlant))
        JuggerNut_Setup(thePlant);
    else if (Broodkin_Is(thePlant))
        BroodShroom_Ready(thePlant);
    else if (CabbagePumpkin_Is(thePlant))
        CabbageCannon_Setup(thePlant);
    else
        MelonCannon_Setup(thePlant);
    thePlant->mPlantHealth = thePlant->mPlantMaxHealth = JuggerPumpkin_Is(thePlant) ? ARMOR_JUGGER_HEALTH : ARMOR_HEALTH;
    JuggerNut_SyncHealth(thePlant);
    thePlant->mArmorState = static_cast<int>(PlantState::STATE_READY);
    thePlant->mArmorWait = 0;
    thePlant->mArmorSpark = 0;
    if (thePlant->mBoard != nullptr)
        thePlant->mRenderOrder = thePlant->CalcRenderOrder();   // v5.67: in front of the plants in him, like a Pumpkin
}

void ArmorTitans_Update(Plant* thePlant)
{
    if (thePlant->mBoard->mMainCounter % 50 == 0)
        CheckOgSkin(thePlant);
    if (thePlant->mArmorSpark > 0)
        thePlant->mArmorSpark--;
    if (thePlant->mArmorWait > 0)
        thePlant->mArmorWait--;
    // a Magnet-shroom's code runs on mState and mStateCountdown, so it gets the magnet's for a moment
    int aState = static_cast<int>(thePlant->mState);
    thePlant->mState = static_cast<PlantState>(thePlant->mArmorState);
    std::swap(thePlant->mStateCountdown, thePlant->mArmorWait);
    gInMagnet = true;
    thePlant->UpdateMagnetShroom();
    gInMagnet = false;
    std::swap(thePlant->mStateCountdown, thePlant->mArmorWait);
    thePlant->mArmorState = static_cast<int>(thePlant->mState);
    thePlant->mState = static_cast<PlantState>(aState);
}

bool ArmorTitans_InMagnet()
{
    return gInMagnet;
}

// Plant Food (Claude's pick): the other half's, and like the Armor Pumpkin all his health back and as much again on top
void ArmorTitans_PlantFood(Plant* thePlant)
{
    if (!ArmorTitans_Is(thePlant))
        return;
    JuggerNut_Settle(thePlant);
    thePlant->mPlantHealth = std::max(thePlant->mPlantHealth, thePlant->mPlantMaxHealth * 2);
    JuggerNut_SyncHealth(thePlant);
    thePlant->mArmorSpark = ARMOR_SPARK_TICKS;
}

const char* ArmorTitans_Look(const Plant* thePlant)
{
    return GatlingPumpkin_Is(thePlant) ? "gatling" : ChompOLantern_Is(thePlant) ? "chomp" : JuggerPumpkin_Is(thePlant) ? "jugger" : Broodkin_Is(thePlant) ? "brood" : CabbagePumpkin_Is(thePlant) ? "cabbage" : "cannon";
}

// v5.67 (Bubba): no titan standing in the pumpkin anymore, the pumpkin is the titan, so there's room for plants in him. The
// pieces and their spots are gen_pumpkin_titans.py's: the back is drawn behind the plants, the front before them
static constexpr float CABBAGE_B_X = 134.0f, CABBAGE_B_Y = 39.0f;   // v5.83
static void DrawHalf(Plant* thePlant, Graphics* g, float theX, float theY, bool theFront)
{
    float anOpen = std::max(Open(thePlant), ArmorPumpkin_PullOpen(thePlant));
    int aCounter = thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter;
    float aBob = thePlant->mIsAsleep ? 0.0f : std::sin(aCounter * 0.045f + thePlant->mPlantCol);
    bool aFood = thePlant->mPlantFoodCountdown > 0;
    ArmorPumpkin_DrawShell(thePlant, g, theX, theY, anOpen, theFront);
    if (GatlingPumpkin_Is(thePlant))
    {
        int aWait = thePlant->mTurretShots >= TURRET_RAPID_SHOTS ? TURRET_WAIT_RAPID : TURRET_WAIT;
        bool aKick = thePlant->mBoard && (aFood ? aCounter % 10 < 5 : thePlant->mTurretShots > 0 && thePlant->mLaunchCounter > aWait - 8);
        if (!theFront)
            TitanRig_DrawPiece(thePlant, g, "pt_gatling_a", theX, theY, 14.0f, 2.0f, 3.0f * aBob, 20.0f, 30.0f);
        else
        {
            TitanRig_DrawPiece(thePlant, g, "pt_gatling_b", theX, theY, aKick ? 122.0f : 126.0f, 38.0f + 0.6f * aBob);
            TitanRig_DrawPiece(thePlant, g, "pt_gatling_c", theX, theY, 36.0f, 14.0f + aBob);
        }
    }
    // v5.76 (Bubba: "just like add their heads or their shooters on the front and change their color"): these three have the other
    // titan's head or shooter on the front end, and it goes out and in with that half of the shell
    else if (ChompOLantern_Is(thePlant) && theFront)
    {
        TitanRig_DrawPiece(thePlant, g, "pt2_chomp_b", theX, theY, 148.0f + anOpen, 40.0f);
        TitanRig_DrawPiece(thePlant, g, "pt2_chomp_c", theX, theY, 148.0f + anOpen, 40.0f, TitanChomper_Jaw(thePlant), 116.0f + anOpen, 42.0f);
    }
    else if (JuggerPumpkin_Is(thePlant) && theFront)
    {
        static const char* const kNut[] = { "pt_jugger_b", "pt_jugger_b2", "pt_jugger_b3" };
        TitanRig_DrawPiece(thePlant, g, kNut[JuggerNut_Stage(thePlant->mPlantHealth, thePlant->mPlantMaxHealth) - 1], theX, theY, 80.0f, 54.0f, 0.0f, 80.0f, 84.0f, 1.0f - 0.006f * aBob, 1.0f + 0.006f * aBob);
    }
    else if (Broodkin_Is(thePlant) && theFront)
    {
        float aPuff = thePlant->mBoard && !thePlant->mIsAsleep && (aFood || thePlant->mTurretShots > 0) ? 0.06f * std::sin(aCounter * (aFood ? 0.5f : 0.22f)) : 0.012f * aBob;
        TitanRig_DrawPiece(thePlant, g, "pt2_brood_b", theX, theY, 146.0f + anOpen, 43.0f, 0.0f, 146.0f + anOpen, 74.0f, 1.0f - aPuff, 1.0f + aPuff);
    }
    else if (PumpkinCannon_Is(thePlant) && theFront)
    {
        float aKick = thePlant->mBoard && thePlant->mMelonLeft > 0 ? 2.0f + aCounter % MELON_GAP : 0.0f;
        bool aReloading = thePlant->mBoard && thePlant->mMelonLoad > 0 && thePlant->mMelonLeft == 0;
        TitanRig_DrawPiece(thePlant, g, aReloading ? "pt2_cannon_dark" : "pt2_cannon_b", theX, theY, 158.0f + anOpen - aKick, 44.0f + aKick * 0.5f + 0.4f * aBob);
    }
    else if (CabbagePumpkin_Is(thePlant) && theFront)
    {
        float aKick = CabbageCannon_Kick(thePlant);
        TitanRig_DrawPiece(thePlant, g, "pt_cabbage_b", theX, theY, CABBAGE_B_X + anOpen - aKick, CABBAGE_B_Y + aKick * 0.5f + 0.4f * aBob);
    }
}

void ArmorTitans_DrawBack(Plant* thePlant, Graphics* g)
{
    DrawHalf(thePlant, g, 0.0f, 0.0f, false);
}

// v5.77: the way they were in v5.58
static bool DrawOg(Plant* thePlant, Graphics* g, float theX, float theY)
{
    if (thePlant->mBoard == nullptr)
        theY += 26.0f;   // taller than the others: lower, so they fit in the Almanac's window
    float anOpen = std::max(Open(thePlant), ArmorPumpkin_PullOpen(thePlant));
    if (!ArmorPumpkin_DrawShell(thePlant, g, theX, theY, anOpen, false))
        return false;
    float aY = theY - ArmorTitans_Lift(thePlant);
    if (GatlingPumpkin_Is(thePlant))
        GatlingTurret_Draw(thePlant, g, theX, aY);
    else if (ChompOLantern_Is(thePlant))
        TitanChomper_Draw(thePlant, g, theX, aY);
    else if (JuggerPumpkin_Is(thePlant))
        JuggerNut_Draw(thePlant, g, theX, aY);
    else if (Broodkin_Is(thePlant))
        BroodShroom_Draw(thePlant, g, theX, aY);
    else if (CabbagePumpkin_Is(thePlant))
        CabbageCannon_Draw(thePlant, g, theX, aY);
    else
        MelonCannon_Draw(thePlant, g, theX, aY);
    ArmorPumpkin_DrawShell(thePlant, g, theX, theY, anOpen, true);
    return true;
}

bool ArmorTitans_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    if (thePlant->mOgSkin)
        return DrawOg(thePlant, g, theX, theY);
    if (thePlant->mBoard == nullptr && (ChompOLantern_Is(thePlant) || Broodkin_Is(thePlant) || PumpkinCannon_Is(thePlant) || CabbagePumpkin_Is(thePlant)))
        theX -= 18.0f;   // v5.76: his head sticks out at the front, so he fits in the Almanac's window
    if (!thePlant->IsOnBoard() || thePlant->NotOnGround())
        DrawHalf(thePlant, g, theX, theY, false);   // carried, or in the Almanac: nobody draws his back for him
    DrawHalf(thePlant, g, theX, theY, true);
    return true;
}

Plant* ArmorTitans_CoffeeFor(Plant* theInside, Plant* thePumpkin)
{
    return ArmorTitans_Is(thePumpkin) && thePumpkin->mIsAsleep && thePumpkin->mWakeUpCounter == 0 && (theInside == nullptr || !theInside->mIsAsleep || theInside->mWakeUpCounter > 0) ? thePumpkin : theInside;
}
