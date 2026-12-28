// PvZ 1.5 (v3.88, Bubba): the Fusion Lab mini-game. See FusionLab.h.
// Bubba picked "Fusion lab!": you only get basic plants, and fusing them is the only way to get strong ones.
// A recipe is "this seed planted on that plant". The fused plant replaces the old one and costs the seed's sun.
#include "FusionLab.h"
#include "Board.h"
#include "Plant.h"
#include "SeedPacket.h"
#include "CursorObject.h"
#include "Cheats.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "System/ReanimationLawn.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include "widget/WidgetManager.h"
#include <algorithm>
#include <format>

using namespace Sexy;

namespace
{
    struct Recipe
    {
        SeedType mSeed;     // the basic seed you plant
        SeedType mOn;       // on this plant
        SeedType mMakes;    // what comes out
    };

    // The basic plants (the whole seed bank)
    const SeedType kBasics[FUSION_LAB_SEEDS] = {
        SeedType::SEED_PEASHOOTER, SeedType::SEED_SUNFLOWER, SeedType::SEED_WALLNUT,
        SeedType::SEED_POTATOMINE, SeedType::SEED_PUFFSHROOM, SeedType::SEED_CABBAGEPULT,
    };

    // The recipes. Mostly the game's own upgrade lines (Repeater -> Gatling, Sunflower -> Twin, Fume -> Gloom,
    // Melon -> Winter Melon) and the Mega Gatling Pea at the top of the pea line.
    const Recipe kRecipes[] = {
        { SeedType::SEED_PEASHOOTER,  SeedType::SEED_PEASHOOTER,  SeedType::SEED_REPEATER },
        { SeedType::SEED_PEASHOOTER,  SeedType::SEED_REPEATER,    SeedType::SEED_GATLINGPEA },
        { SeedType::SEED_PEASHOOTER,  SeedType::SEED_GATLINGPEA,  SeedType::SEED_MEGA_GATLING },
        { SeedType::SEED_WALLNUT,     SeedType::SEED_REPEATER,    SeedType::SEED_THREEPEATER },
        { SeedType::SEED_PUFFSHROOM,  SeedType::SEED_PEASHOOTER,  SeedType::SEED_SNOWPEA },
        { SeedType::SEED_SUNFLOWER,   SeedType::SEED_PEASHOOTER,  SeedType::SEED_STARFRUIT },
        { SeedType::SEED_POTATOMINE,  SeedType::SEED_SNOWPEA,     SeedType::SEED_TORCHWOOD },
        { SeedType::SEED_SUNFLOWER,   SeedType::SEED_SUNFLOWER,   SeedType::SEED_TWINSUNFLOWER },
        { SeedType::SEED_PUFFSHROOM,  SeedType::SEED_SUNFLOWER,   SeedType::SEED_SUNSHROOM },
        { SeedType::SEED_WALLNUT,     SeedType::SEED_WALLNUT,     SeedType::SEED_TALLNUT },
        { SeedType::SEED_POTATOMINE,  SeedType::SEED_WALLNUT,     SeedType::SEED_SQUASH },
        { SeedType::SEED_CABBAGEPULT, SeedType::SEED_WALLNUT,     SeedType::SEED_CHOMPER },
        { SeedType::SEED_POTATOMINE,  SeedType::SEED_POTATOMINE,  SeedType::SEED_CHERRYBOMB },
        { SeedType::SEED_SUNFLOWER,   SeedType::SEED_POTATOMINE,  SeedType::SEED_JALAPENO },
        { SeedType::SEED_PUFFSHROOM,  SeedType::SEED_POTATOMINE,  SeedType::SEED_DOOMSHROOM },
        { SeedType::SEED_PUFFSHROOM,  SeedType::SEED_PUFFSHROOM,  SeedType::SEED_FUMESHROOM },
        { SeedType::SEED_PUFFSHROOM,  SeedType::SEED_FUMESHROOM,  SeedType::SEED_GLOOMSHROOM },
        { SeedType::SEED_CABBAGEPULT, SeedType::SEED_CABBAGEPULT, SeedType::SEED_KERNELPULT },
        { SeedType::SEED_CABBAGEPULT, SeedType::SEED_KERNELPULT,  SeedType::SEED_MELONPULT },
        { SeedType::SEED_PUFFSHROOM,  SeedType::SEED_MELONPULT,   SeedType::SEED_WINTERMELON },
    };
    constexpr int kNumRecipes = sizeof(kRecipes) / sizeof(kRecipes[0]);

    bool gShowRecipes = false;

    const Rect kRecipeButton(10, 556, 110, 32);   // bottom-left of the lawn (a guess)
    const Rect kRecipePanel(70, 90, 660, 430);

    // The plant on a tile that a recipe can use: the normal plant, plain (no Mega or mod fusion), not dying
    Plant* PlantFor(Board* theBoard, int theGridX, int theGridY)
    {
        if (theGridX < 0 || theGridX >= MAX_GRID_SIZE_X || theGridY < 0 || theGridY >= MAX_GRID_SIZE_Y)
            return nullptr;
        PlantsOnLawn aOn;
        theBoard->GetPlantsOnLawn(theGridX, theGridY, &aOn);
        Plant* aPlant = aOn.mNormalPlant;
        if (aPlant == nullptr || aPlant->mDead || aPlant->mMegaGatling || aPlant->mMegaFusion != SeedType::SEED_NONE)
            return nullptr;
        return aPlant;
    }

    std::string ShortName(SeedType theSeed)
    {
        if (theSeed == SeedType::SEED_MEGA_GATLING)
            return "Mega Gatling Pea";
        return Plant::GetNameString(theSeed, SeedType::SEED_NONE);
    }
}

int FusionLab_SunSpent(SeedType theSeed)
{
    for (const Recipe& r : kRecipes)
        if (r.mMakes == theSeed)
            return FusionLab_SunSpent(r.mSeed) + FusionLab_SunSpent(r.mOn);
    return Plant::GetCost(theSeed, SeedType::SEED_NONE);
}

void FusionLab_SeedsSpent(SeedType theSeed, std::vector<SeedType>& theSeeds)
{
    for (const Recipe& r : kRecipes)
        if (r.mMakes == theSeed)
        {
            FusionLab_SeedsSpent(r.mSeed, theSeeds);
            FusionLab_SeedsSpent(r.mOn, theSeeds);
            return;
        }
    theSeeds.push_back(theSeed);
}

bool FusionLab_Active()
{
    return Cheats_IsFusionLab();
}

void FusionLab_SetPackets(Board* theBoard)
{
    if (!FusionLab_Active())
        return;
    theBoard->mSeedBank->mNumPackets = FUSION_LAB_SEEDS;
    for (int i = 0; i < FUSION_LAB_SEEDS; i++)
        theBoard->mSeedBank->mSeedPackets[i].SetPacketType(kBasics[i]);
    theBoard->mSeedBank->UpdateWidth();
}

void FusionLab_OnInitLevel(Board* theBoard)
{
    (void)theBoard;
    gShowRecipes = false;
}

SeedType FusionLab_Result(SeedType theCursorSeed, Board* theBoard, int theGridX, int theGridY)
{
    if (!FusionLab_Active())
        return SeedType::SEED_NONE;
    Plant* aPlant = PlantFor(theBoard, theGridX, theGridY);
    if (aPlant == nullptr)
        return SeedType::SEED_NONE;
    for (const Recipe& r : kRecipes)
        if (r.mSeed == theCursorSeed && r.mOn == aPlant->mSeedType)
            return r.mMakes;
    return SeedType::SEED_NONE;
}

bool FusionLab_MouseDownWithPlant(Board* theBoard, int theGridX, int theGridY, SeedType theSeed)
{
    SeedType aMakes = FusionLab_Result(theSeed, theBoard, theGridX, theGridY);
    if (aMakes == SeedType::SEED_NONE)
        return false;
    CursorObject* aCursor = theBoard->mCursorObject.get();
    if (aCursor->mCursorType != CursorType::CURSOR_TYPE_PLANT_FROM_BANK)
        return false;
    LawnApp* aApp = theBoard->mApp;
    if (!aApp->mEasyPlantingCheat && !theBoard->TakeSunMoney(theBoard->GetCurrentPlantCost(theSeed, SeedType::SEED_NONE)))
        return true;   // not enough sun: the game flashes the sun counter

    Plant* aOld = PlantFor(theBoard, theGridX, theGridY);
    if (aOld)
        aOld->Die();
    Plant* aNew = theBoard->AddPlant(theGridX, theGridY, aMakes, SeedType::SEED_NONE);
    if (aNew && aNew->mIsAsleep)
        aNew->SetSleeping(false);   // mushrooms are awake in the lab
    theBoard->mSeedBank->mSeedPackets[aCursor->mSeedBankIndex].WasPlanted();
    theBoard->ClearCursor();
    aApp->PlaySample(Sexy::SOUND_PLANTGROW);
    theBoard->DisplayAdvice(std::format("FUSION! {} + {} = {}!", ShortName(theSeed),
        aOld ? ShortName(aOld->mSeedType) : std::string("?"), ShortName(aMakes)),
        MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    return true;
}

bool FusionLab_MouseDown(Board* theBoard, int x, int y)
{
    if (!FusionLab_Active() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return false;
    if (gShowRecipes)
    {
        gShowRecipes = false;   // any click closes the book
        theBoard->mApp->PlaySample(Sexy::SOUND_TAP);
        return true;
    }
    if (kRecipeButton.Contains(x, y))
    {
        gShowRecipes = true;
        theBoard->mApp->PlaySample(Sexy::SOUND_TAP);
        return true;
    }
    return false;
}

void FusionLab_Draw(Board* theBoard, Graphics* g)
{
    if (!FusionLab_Active() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    LawnApp* aApp = theBoard->mApp;
    int mx = aApp->mWidgetManager->mLastMouseX - theBoard->mX, my = aApp->mWidgetManager->mLastMouseY - theBoard->mY;

    // the RECIPES button
    bool aOver = kRecipeButton.Contains(mx, my);
    g->SetColor(aOver ? Color(90, 40, 140, 235) : Color(55, 25, 90, 220));
    g->FillRect(kRecipeButton);
    g->SetColor(Color(200, 255, 140));
    g->DrawRect(kRecipeButton);
    PvzpDrawString(g, "RECIPES", kRecipeButton.mX + kRecipeButton.mWidth / 2, kRecipeButton.mY + 22, FONT_BRIANNETOD12,
        aOver ? Color(255, 255, 255) : Color(200, 255, 140), DS_ALIGN_CENTER);

    // holding a seed over a plant it fuses with: say what it makes
    if (!gShowRecipes && theBoard->mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_BANK)
    {
        SeedType aSeed = theBoard->GetSeedTypeInCursor();
        int aGridX = theBoard->PlantingPixelToGridX(mx, my, aSeed), aGridY = theBoard->PlantingPixelToGridY(mx, my, aSeed);
        SeedType aMakes = FusionLab_Result(aSeed, theBoard, aGridX, aGridY);
        if (aMakes != SeedType::SEED_NONE)
        {
            std::string aText = "FUSE: " + ShortName(aMakes);
            int aW = FONT_BRIANNETOD12->StringWidth(aText) + 16;
            int aX = std::min(mx + 14, BOARD_WIDTH - aW - 4), aY = my + 26;
            g->SetColor(Color(40, 15, 70, 220));
            g->FillRect(aX, aY, aW, 22);
            g->SetColor(Color(200, 255, 140));
            g->DrawRect(aX, aY, aW, 22);
            PvzpDrawString(g, aText, aX + 8, aY + 16, FONT_BRIANNETOD12, Color(220, 255, 160), DS_ALIGN_LEFT);
        }
    }

    if (!gShowRecipes)
        return;
    g->SetColor(Color(0, 0, 0, 120));
    g->FillRect(0, 0, BOARD_WIDTH, BOARD_HEIGHT);
    g->SetColor(Color(40, 20, 65, 240));
    g->FillRect(kRecipePanel);
    g->SetColor(Color(200, 255, 140));
    g->DrawRect(kRecipePanel);
    PvzpDrawString(g, "FUSION RECIPES", kRecipePanel.mX + kRecipePanel.mWidth / 2, kRecipePanel.mY + 32, FONT_HOUSEOFTERROR16,
        Color(200, 255, 140), DS_ALIGN_CENTER);
    PvzpDrawString(g, "Plant the first seed on the second plant to fuse them.", kRecipePanel.mX + kRecipePanel.mWidth / 2,
        kRecipePanel.mY + 54, FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
    int aPerColumn = (kNumRecipes + 1) / 2;
    for (int i = 0; i < kNumRecipes; i++)
    {
        int aCol = i / aPerColumn, aRow = i % aPerColumn;
        int x = kRecipePanel.mX + 20 + aCol * 325, y = kRecipePanel.mY + 84 + aRow * 33;
        const Recipe& r = kRecipes[i];
        Graphics aIcon(*g);
        aIcon.mScaleX = aIcon.mScaleY = 0.3f;
        aApp->mReanimatorCache->DrawCachedPlant(&aIcon, x, y - 18, r.mSeed, DrawVariation::VARIATION_NORMAL);
        aApp->mReanimatorCache->DrawCachedPlant(&aIcon, x + 30, y - 18, r.mOn, DrawVariation::VARIATION_NORMAL);
        std::string aLine = std::format("{} + {} = {}", ShortName(r.mSeed), ShortName(r.mOn), ShortName(r.mMakes));
        PvzpDrawString(g, aLine, x + 62, y + 2, FONT_BRIANNETOD12, Color(255, 245, 200), DS_ALIGN_LEFT);
    }
    PvzpDrawString(g, "Click anywhere to close", kRecipePanel.mX + kRecipePanel.mWidth / 2, kRecipePanel.mY + kRecipePanel.mHeight - 14,
        FONT_BRIANNETOD12, Color(180, 180, 200), DS_ALIGN_CENTER);
}
