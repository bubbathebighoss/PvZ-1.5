// PvZ 1.5 (v4.17, Bubba): Zombie Purgatory. See Purgatory.h.
#include "Purgatory.h"
#include "ZombieLab.h"
#include "Board.h"
#include "Zombie.h"
#include "LawnMower.h"
#include "Challenge.h"
#include "PlantFood.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "System/ReanimationLawn.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include "widget/WidgetManager.h"
#include <algorithm>
#include <cstring>
#include <format>
#include <string>
#include <vector>

using namespace Sexy;

namespace
{
    enum UpgradeId { UP_BATTERY, UP_MALLET, UP_SUN, UP_MOWERS, UP_PLANT_FOOD, UP_CHEAP, UP_HOLY, NUM_UPGRADES };   // v4.18: UP_HOLY
    struct Upgrade
    {
        const char* mName;
        const char* mText;
        int         mCost;   // energy; the Mallet's is per zombie
    };
    const Upgrade kUpgrades[NUM_UPGRADES] = {
        { "BATTERY PACK", "+50 energy at the start of each of the next 4 rounds.", 150 },   // Bubba
        { "MALLET",       "See the zombies coming next round. Smash one kind: none of it come.", 0 },   // Bubba
        { "SUN STASH",    "+150 sun right now.", 100 },
        { "MOWER REPAIR", "Every lost lawn mower comes back.", 120 },
        { "PLANT FOOD",   "+1 Plant Food in your bank.", 100 },
        { "CHEAP POWER",  "Shields and lasers cost 150 energy next round.", 200 },
        { "HOLY POWER",   "Every god can be picked for the rest of this run.", 500 },   // v4.18 (Bubba: "holy power that unlocks gods")
    };
    constexpr int BATTERY_ROUNDS = 4;
    constexpr int BATTERY_ENERGY = 50;
    constexpr int MAX_BATTERIES = 6;
    constexpr int SUN_STASH = 150;

    // the panel (spots are guesses)
    const Rect kPanel(110, 70, 580, 470);
    Rect UpgradeRect(int i) { return Rect(kPanel.mX + 20 + (i % 2) * 275, kPanel.mY + 84 + (i / 2) * 74, 265, 68); }   // v4.18: 4 rows
    const Rect kDone(kPanel.mX + kPanel.mWidth / 2 - 90, kPanel.mY + kPanel.mHeight - 58, 180, 42);
    // the Mallet's zombie list
    constexpr int MALLET_COLS = 5;
    Rect MalletRect(int i) { return Rect(kPanel.mX + 22 + (i % MALLET_COLS) * 108, kPanel.mY + 92 + (i / MALLET_COLS) * 120, 100, 112); }
    const Rect kMalletBack(kPanel.mX + kPanel.mWidth / 2 - 90, kPanel.mY + kPanel.mHeight - 58, 180, 42);

    bool       gOn = false;
    bool       gReopen = false;   // a game saved in the shop
    bool       gShop = false;
    bool       gMallet = false;   // the Mallet's list is showing
    Board*     gShopBoard = nullptr;
    int        gBought = 0;       // bits of kUpgrades bought in this shop
    int        gBatteries[MAX_BATTERIES] = {};   // rounds left on each pack
    bool       gCheapNow = false, gCheapNext = false;
    bool       gHoly = false;   // v4.18: Holy Power bought this run
    ZombieType gBan = ZombieType::ZOMBIE_INVALID;   // the Mallet's pick, for the next round
    int        gLastBan = -1;                       // shown on the status line during that round

    // the next round's waves, picked when the shop opens so the Mallet can show them
    bool       gPreviewing = false;
    bool       gHaveNext = false;
    int        gNextStage = -1;
    int        gNextNumWaves = 0;
    ZombieType gNextWaves[MAX_ZOMBIE_WAVES][MAX_ZOMBIES_IN_WAVE];
    bool       gNextAllowed[100];
    std::vector<std::pair<ZombieType, int>> gNextKinds;   // kind, how many

    struct KindName { ZombieType mType; const char* mName; };
    const KindName kNames[] = {
        { ZombieType::ZOMBIE_NORMAL, "Basic / Chrono" }, { ZombieType::ZOMBIE_TRAFFIC_CONE, "Conehead" },
        { ZombieType::ZOMBIE_PAIL, "Buckethead" }, { ZombieType::ZOMBIE_DOOR, "Screen Door" },
        { ZombieType::ZOMBIE_PEA_HEAD, "Peashooter kinds" }, { ZombieType::ZOMBIE_WALLNUT_HEAD, "Wall-nut" },
        { ZombieType::ZOMBIE_SQUASH_HEAD, "Squash" }, { ZombieType::ZOMBIE_JACK_IN_THE_BOX, "Cherry Bomb" },
        { ZombieType::ZOMBIE_IMP, "Puff-shroom" }, { ZombieType::ZOMBIE_JALAPENO_HEAD, "Jalapeno" },
        { ZombieType::ZOMBIE_GATLING_HEAD, "Gatling Pea" }, { ZombieType::ZOMBIE_TALLNUT_HEAD, "Tall-nut" },
        { ZombieType::ZOMBIE_CATAPULT, "Jack Ball-oon" },
    };
    const char* KindNameOf(ZombieType theType)
    {
        for (const KindName& k : kNames)
            if (k.mType == theType)
                return k.mName;
        return "Zombie";
    }
    int MalletCost(ZombieType theType)
    {
        return 50 + 30 * std::max(1, GetZombieDefinition(theType).mZombieValue);   // a guess
    }

    int Energy() { return static_cast<int>(ZombieLab_GetEnergy()); }
    bool Spend(int theCost)
    {
        if (Energy() < theCost)
            return false;
        ZombieLab_SetEnergy(ZombieLab_GetEnergy() - theCost);
        return true;
    }

    void CountKinds()
    {
        gNextKinds.clear();
        for (int w = 0; w < gNextNumWaves && w < MAX_ZOMBIE_WAVES; w++)
            for (int i = 0; i < MAX_ZOMBIES_IN_WAVE && gNextWaves[w][i] != ZombieType::ZOMBIE_INVALID; i++)
            {
                ZombieType t = gNextWaves[w][i];
                if (t == ZombieType::ZOMBIE_FLAG || t == ZombieType::ZOMBIE_BOSS)
                    continue;
                auto it = std::find_if(gNextKinds.begin(), gNextKinds.end(), [t](const auto& k) { return k.first == t; });
                if (it == gNextKinds.end())
                    gNextKinds.push_back({ t, 1 });
                else
                    it->second++;
            }
    }

    void PickNextWaves(Board* theBoard)
    {
        // the round is over, so its waves aren't needed: pick the next round's now (they are put back the same when it starts)
        gHaveNext = false;
        if (theBoard->mChallenge == nullptr)
            return;
        int aStage = theBoard->mChallenge->mSurvivalStage;
        theBoard->mChallenge->mSurvivalStage = aStage + 1;
        gPreviewing = true;
        theBoard->InitZombieWaves();
        gPreviewing = false;
        theBoard->mChallenge->mSurvivalStage = aStage;
        gNextStage = aStage + 1;
        gNextNumWaves = theBoard->mNumWaves;
        std::memcpy(gNextWaves, theBoard->mZombiesInWave, sizeof(gNextWaves));
        std::memcpy(gNextAllowed, theBoard->mZombieAllowed, sizeof(gNextAllowed));
        gHaveNext = true;
        CountKinds();
    }

    void RepairMowers(Board* theBoard)
    {
        int aRows = theBoard->StageHas6Rows() ? 6 : 5;
        for (int aRow = 0; aRow < aRows; aRow++)
        {
            if (theBoard->mPlantRow[aRow] == PlantRowType::PLANTROW_DIRT)
                continue;
            bool aHas = false;
            for (LawnMower* aMower : theBoard->mLawnMowers)
                if (!aMower->mDead && aMower->mRow == aRow && aMower->mMowerState != LawnMowerState::MOWER_TRIGGERED &&
                    aMower->mMowerState != LawnMowerState::MOWER_SQUISHED)
                    aHas = true;
            if (!aHas)
            {
                LawnMower* aMower = theBoard->mLawnMowers.DataArrayAlloc();
                aMower->LawnMowerInitialize(aRow);
            }
        }
    }

    void Buy(Board* theBoard, int theId)
    {
        LawnApp* aApp = theBoard->mApp;
        if ((gBought & (1 << theId)) || (theId == UP_HOLY && gHoly))
        {
            aApp->PlaySample(SOUND_BUZZER);   // once a shop
            return;
        }
        if (theId == UP_MALLET)
        {
            if (!gHaveNext || gNextKinds.empty())
            {
                aApp->PlaySample(SOUND_BUZZER);
                return;
            }
            gMallet = true;
            aApp->PlaySample(SOUND_TAP);
            return;
        }
        if (theId == UP_BATTERY)
        {
            int aFree = -1;
            for (int i = 0; i < MAX_BATTERIES; i++)
                if (gBatteries[i] <= 0)
                    aFree = i;
            if (aFree < 0)
            {
                aApp->PlaySample(SOUND_BUZZER);
                return;
            }
            if (!Spend(kUpgrades[theId].mCost))
            {
                aApp->PlaySample(SOUND_BUZZER);
                return;
            }
            gBatteries[aFree] = BATTERY_ROUNDS;
        }
        else if (theId == UP_PLANT_FOOD)
        {
            if (!PlantFood_IsActiveOnBoard(theBoard) || theBoard->mPlantFood.mCount >= PlantFood_GetMaxSlots(aApp) ||
                !Spend(kUpgrades[theId].mCost))
            {
                aApp->PlaySample(SOUND_BUZZER);
                return;
            }
            theBoard->mPlantFood.mCount++;
        }
        else
        {
            if (!Spend(kUpgrades[theId].mCost))
            {
                aApp->PlaySample(SOUND_BUZZER);
                return;
            }
            if (theId == UP_SUN)
                theBoard->AddSunMoney(SUN_STASH);
            else if (theId == UP_MOWERS)
                RepairMowers(theBoard);
            else if (theId == UP_CHEAP)
                gCheapNext = true;
            else if (theId == UP_HOLY)
                gHoly = true;   // kept for the whole run
        }
        gBought |= 1 << theId;
        aApp->PlaySample(SOUND_CHIME);
    }

    void CloseShop(Board* theBoard)
    {
        gShop = false;
        gMallet = false;
        gShopBoard = nullptr;
        // the next round starts: the batteries pay out, Cheap Power moves on
        for (int i = 0; i < MAX_BATTERIES; i++)
            if (gBatteries[i] > 0)
            {
                ZombieLab_AddEnergy(BATTERY_ENERGY);
                gBatteries[i]--;
            }
        gCheapNow = gCheapNext;
        gCheapNext = false;
        theBoard->mApp->PlaySample(SOUND_GRAVEBUTTON);
        theBoard->mLevelComplete = true;   // LawnApp::CheckForGameEnd starts the next round and its seed chooser
        theBoard->RemoveZombiesForRepick();
    }

    void DrawButton(Graphics* g, const Rect& theRect, bool theHover, bool theDim)
    {
        g->SetColor(theDim ? Color(70, 60, 60) : theHover ? Color(150, 90, 60) : Color(110, 60, 40));
        g->FillRect(theRect);
        g->SetColor(Color(40, 15, 10));
        g->DrawRect(theRect.mX, theRect.mY, theRect.mWidth - 1, theRect.mHeight - 1);
        g->DrawRect(theRect.mX + 1, theRect.mY + 1, theRect.mWidth - 3, theRect.mHeight - 3);
    }

    // a little picture for each upgrade (drawn shapes)
    void DrawIcon(Graphics* g, int theId, int x, int y)
    {
        switch (theId)
        {
        case UP_BATTERY:
            g->SetColor(Color(40, 40, 40)); g->FillRect(x, y + 6, 34, 50);
            g->SetColor(Color(200, 200, 200)); g->FillRect(x + 10, y, 14, 7);
            g->SetColor(Color(90, 220, 90)); g->FillRect(x + 4, y + 30, 26, 22);
            g->SetColor(Color(60, 190, 255)); g->FillRect(x + 4, y + 12, 26, 16);
            break;
        case UP_MALLET:
            g->SetColor(Color(150, 100, 50)); g->FillRect(x + 15, y + 18, 6, 40);
            g->SetColor(Color(120, 120, 130)); g->FillRect(x, y + 4, 36, 18);
            g->SetColor(Color(170, 170, 180)); g->FillRect(x + 2, y + 6, 32, 5);
            break;
        case UP_SUN:
            g->SetColor(Color(255, 220, 40)); g->FillRect(x + 4, y + 12, 30, 30);
            g->SetColor(Color(255, 245, 140)); g->FillRect(x + 12, y + 20, 14, 14);
            g->SetColor(Color(255, 200, 30)); g->FillRect(x + 16, y + 2, 6, 8); g->FillRect(x + 16, y + 44, 6, 8);
            g->FillRect(x - 4, y + 24, 8, 6); g->FillRect(x + 34, y + 24, 8, 6);
            break;
        case UP_MOWERS:
            g->SetColor(Color(200, 40, 30)); g->FillRect(x, y + 20, 38, 18);
            g->SetColor(Color(30, 30, 30)); g->FillRect(x + 2, y + 36, 10, 10); g->FillRect(x + 26, y + 36, 10, 10);
            g->SetColor(Color(160, 160, 160)); g->FillRect(x + 30, y + 4, 4, 18);
            break;
        case UP_PLANT_FOOD:
            g->SetColor(Color(60, 200, 60)); g->FillRect(x + 4, y + 10, 30, 40);
            g->SetColor(Color(180, 255, 140)); g->FillRect(x + 10, y + 16, 8, 26);
            break;
        case UP_CHEAP:
            g->SetColor(Color(60, 160, 255)); g->FillRect(x + 2, y + 6, 12, 50);
            g->SetColor(Color(255, 80, 60)); g->FillRect(x + 20, y + 26, 18, 8);
            g->SetColor(Color(255, 230, 90)); g->FillRect(x + 22, y + 4, 4, 18);
            break;
        case UP_HOLY:
            g->SetColor(Color(255, 230, 120)); g->FillRect(x + 4, y + 4, 30, 6);   // a halo
            g->SetColor(Color(255, 250, 200)); g->FillRect(x + 14, y + 14, 10, 40);
            g->FillRect(x + 4, y + 24, 30, 10);
            break;
        default:
            break;
        }
    }
}

bool Purgatory_Active()
{
    return gOn && ZombieLab_Endless();
}

void Purgatory_SetMode(bool theOn)
{
    gOn = theOn;
    gShop = false;
    gMallet = false;
    gShopBoard = nullptr;
    gBought = 0;
    std::fill(std::begin(gBatteries), std::end(gBatteries), 0);
    gCheapNow = gCheapNext = false;
    gHoly = false;
    gBan = ZombieType::ZOMBIE_INVALID;
    gLastBan = -1;
    gHaveNext = false;
    gPreviewing = false;
    gReopen = false;
}

bool Purgatory_HolyPower()
{
    return Purgatory_Active() && gHoly;
}

bool Purgatory_CheapPower()
{
    return Purgatory_Active() && gCheapNow;
}

bool Purgatory_ShopOpen(Board* theBoard)
{
    if (gReopen && Purgatory_Active() && theBoard && theBoard->mApp->mGameScene == GameScenes::SCENE_PLAYING)
    {
        gReopen = false;
        Purgatory_OpenShop(theBoard);
    }
    return gShop && Purgatory_Active();
}

bool Purgatory_OpenShop(Board* theBoard)
{
    if (!Purgatory_Active() || theBoard == nullptr)
        return false;
    gShop = true;
    gMallet = false;
    gShopBoard = theBoard;
    gBought = 0;
    gBan = ZombieType::ZOMBIE_INVALID;
    PickNextWaves(theBoard);
    theBoard->ClearCursor();
    theBoard->mApp->PlaySample(SOUND_LIGHTFILL);
    return true;
}

void Purgatory_AfterWaves(Board* theBoard)
{
    if (!Purgatory_Active() || gPreviewing || theBoard->mChallenge == nullptr)
        return;
    if (gHaveNext && gNextStage == theBoard->mChallenge->mSurvivalStage && gNextNumWaves == theBoard->mNumWaves)
    {
        // the waves that were shown in the shop
        std::memcpy(theBoard->mZombiesInWave, gNextWaves, sizeof(gNextWaves));
        std::memcpy(theBoard->mZombieAllowed, gNextAllowed, sizeof(gNextAllowed));
    }
    gHaveNext = false;
    gLastBan = -1;
    if (gBan == ZombieType::ZOMBIE_INVALID)
        return;
    // the Mallet: none of the picked kind this round (a wave left empty gets one Basic Zombie)
    for (int w = 0; w < theBoard->mNumWaves && w < MAX_ZOMBIE_WAVES; w++)
    {
        int n = 0;
        for (int i = 0; i < MAX_ZOMBIES_IN_WAVE && theBoard->mZombiesInWave[w][i] != ZombieType::ZOMBIE_INVALID; i++)
            if (theBoard->mZombiesInWave[w][i] != gBan)
                theBoard->mZombiesInWave[w][n++] = theBoard->mZombiesInWave[w][i];
        if (n == 0 && gBan != ZombieType::ZOMBIE_NORMAL)
            theBoard->mZombiesInWave[w][n++] = ZombieType::ZOMBIE_NORMAL;
        else if (n == 0)
            theBoard->mZombiesInWave[w][n++] = ZombieType::ZOMBIE_TRAFFIC_CONE;
        for (int i = n; i < MAX_ZOMBIES_IN_WAVE; i++)
            theBoard->mZombiesInWave[w][i] = ZombieType::ZOMBIE_INVALID;
    }
    gLastBan = static_cast<int>(gBan);
    gBan = ZombieType::ZOMBIE_INVALID;
}

bool Purgatory_MouseDown(Board* theBoard, int x, int y, int theClickCount)
{
    if (!Purgatory_ShopOpen(theBoard))
        return false;
    LawnApp* aApp = theBoard->mApp;
    if (gMallet)
    {
        if (theClickCount < 0 || kMalletBack.Contains(x, y))
        {
            gMallet = false;
            aApp->PlaySample(SOUND_TAP);
            return true;
        }
        for (int i = 0; i < static_cast<int>(gNextKinds.size()); i++)
        {
            if (!MalletRect(i).Contains(x, y))
                continue;
            ZombieType aType = gNextKinds[i].first;
            if (!Spend(MalletCost(aType)))
            {
                aApp->PlaySample(SOUND_BUZZER);
                return true;
            }
            gBan = aType;
            gBought |= 1 << UP_MALLET;
            gMallet = false;
            aApp->PlaySample(SOUND_BOWLINGIMPACT2);
            return true;
        }
        return true;
    }
    if (kDone.Contains(x, y))
    {
        CloseShop(theBoard);
        return true;
    }
    for (int i = 0; i < NUM_UPGRADES; i++)
        if (UpgradeRect(i).Contains(x, y))
        {
            Buy(theBoard, i);
            return true;
        }
    return true;   // nothing under the shop can be clicked
}

void Purgatory_Draw(Board* theBoard, Graphics* g)
{
    if (!Purgatory_ShopOpen(theBoard) || theBoard != gShopBoard)
        return;
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    int aMouseX = theBoard->mApp->mWidgetManager->mLastMouseX - theBoard->mX;
    int aMouseY = theBoard->mApp->mWidgetManager->mLastMouseY - theBoard->mY;
    aG.SetColor(Color(0, 0, 0, 120));
    aG.FillRect(-BOARD_OFFSET, 0, BOARD_WIDTH + BOARD_OFFSET, BOARD_HEIGHT);
    aG.SetColor(Color(35, 15, 25, 240));
    aG.FillRect(kPanel);
    aG.SetColor(Color(200, 90, 60));
    aG.DrawRect(kPanel.mX, kPanel.mY, kPanel.mWidth - 1, kPanel.mHeight - 1);
    aG.DrawRect(kPanel.mX + 2, kPanel.mY + 2, kPanel.mWidth - 5, kPanel.mHeight - 5);
    int aRound = theBoard->mChallenge ? theBoard->mChallenge->mSurvivalStage + 2 : 2;
    Color aCream(255, 240, 210);
    PvzpDrawString(&aG, gMallet ? "MALLET: PICK A ZOMBIE TO SMASH" : std::format("ZOMBIE PURGATORY - BEFORE ROUND {}", aRound),
        kPanel.mX + kPanel.mWidth / 2, kPanel.mY + 40, FONT_HOUSEOFTERROR20, Color(255, 170, 110), DS_ALIGN_CENTER);
    PvzpDrawString(&aG, std::format("ENERGY: {}   (what you don't spend stays)", Energy()), kPanel.mX + kPanel.mWidth / 2,
        kPanel.mY + 70, FONT_BRIANNETOD12, Color(120, 200, 255), DS_ALIGN_CENTER);

    if (gMallet)
    {
        for (int i = 0; i < static_cast<int>(gNextKinds.size()) && i < 3 * MALLET_COLS; i++)
        {
            Rect r = MalletRect(i);
            ZombieType aType = gNextKinds[i].first;
            int aCost = MalletCost(aType);
            DrawButton(&aG, r, r.Contains(aMouseX, aMouseY), Energy() < aCost);
            if (ReanimatorCache* aCache = theBoard->mApp->mReanimatorCache.get())
            {
                Graphics aZG(aG);
                aZG.mScaleX = aZG.mScaleY = 0.55f;
                aCache->DrawCachedZombie(&aZG, r.mX + 22, r.mY + 4, aType);
            }
            PvzpDrawString(&aG, KindNameOf(aType), r.mX + r.mWidth / 2, r.mY + 84, FONT_BRIANNETOD12, aCream, DS_ALIGN_CENTER);
            PvzpDrawString(&aG, std::format("x{}  -  {}", gNextKinds[i].second, aCost), r.mX + r.mWidth / 2, r.mY + 102,
                FONT_BRIANNETOD12, Energy() < aCost ? Color(255, 120, 100) : Color(120, 200, 255), DS_ALIGN_CENTER);
        }
        DrawButton(&aG, kMalletBack, kMalletBack.Contains(aMouseX, aMouseY), false);
        PvzpDrawString(&aG, "BACK", kMalletBack.mX + kMalletBack.mWidth / 2, kMalletBack.mY + 28, FONT_HOUSEOFTERROR16, aCream, DS_ALIGN_CENTER);
        return;
    }

    for (int i = 0; i < NUM_UPGRADES; i++)
    {
        Rect r = UpgradeRect(i);
        bool aBought = (gBought & (1 << i)) != 0 || (i == UP_HOLY && gHoly);
        bool aCant = !aBought && i != UP_MALLET && Energy() < kUpgrades[i].mCost;
        DrawButton(&aG, r, r.Contains(aMouseX, aMouseY) && !aBought, aBought || aCant);
        DrawIcon(&aG, i, r.mX + 12, r.mY + 6);
        PvzpDrawString(&aG, kUpgrades[i].mName, r.mX + 62, r.mY + 16, FONT_BRIANNETOD12, Color(255, 220, 140), DS_ALIGN_LEFT);
        std::string aCost = aBought ? "BOUGHT" : i == UP_MALLET ? "cost: depends on the zombie" : std::format("cost: {} energy", kUpgrades[i].mCost);
        PvzpDrawString(&aG, aCost, r.mX + 62, r.mY + 31, FONT_BRIANNETOD12, aBought ? Color(140, 255, 140) : aCant ? Color(255, 120, 100) : Color(120, 200, 255), DS_ALIGN_LEFT);
        // the text, wrapped by hand onto two lines
        std::string aText = kUpgrades[i].mText;
        size_t aCut = aText.size() > 34 ? aText.rfind(' ', 34) : std::string::npos;
        PvzpDrawString(&aG, aText.substr(0, aCut), r.mX + 62, r.mY + 46, FONT_BRIANNETOD12, aCream, DS_ALIGN_LEFT);
        if (aCut != std::string::npos)
            PvzpDrawString(&aG, aText.substr(aCut + 1), r.mX + 62, r.mY + 61, FONT_BRIANNETOD12, aCream, DS_ALIGN_LEFT);
    }
    int aPacks = 0;
    for (int b : gBatteries)
        if (b > 0)
            aPacks++;
    std::string aLine = aPacks ? std::format("Battery packs working: {} (+{} energy next round)", aPacks, aPacks * BATTERY_ENERGY) : "";
    if (gBan != ZombieType::ZOMBIE_INVALID)
        aLine += std::format("{}Smashed for next round: {}", aLine.empty() ? "" : "   ", KindNameOf(gBan));
    PvzpDrawString(&aG, aLine, kPanel.mX + kPanel.mWidth / 2, kDone.mY - 12, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
    DrawButton(&aG, kDone, kDone.Contains(aMouseX, aMouseY), false);
    PvzpDrawString(&aG, "DONE - PICK PLANTS", kDone.mX + kDone.mWidth / 2, kDone.mY + 28, FONT_HOUSEOFTERROR16, aCream, DS_ALIGN_CENTER);
}

const char* Purgatory_Status(Board* theBoard)
{
    static std::string sLine;
    (void)theBoard;
    int aPacks = 0;
    for (int b : gBatteries)
        if (b > 0)
            aPacks++;
    sLine = "PURGATORY: upgrades after this huge wave";
    if (aPacks)
        sLine += std::format(" | {} battery pack{}", aPacks, aPacks == 1 ? "" : "s");
    if (gCheapNow)
        sLine += " | cheap power";
    if (gHoly)
        sLine += " | holy power";
    if (gLastBan >= 0)
        sLine += std::format(" | no {}", KindNameOf(static_cast<ZombieType>(gLastBan)));
    return sLine.c_str();
}

void Purgatory_GetSave(int32_t* theInts)
{
    std::fill(theInts, theInts + PURGATORY_SAVE_INTS, 0);
    if (!ZombieLab_Endless())
        return;
    theInts[0] = 1;   // the Lab energy is saved in every Zombie Lab Endless mode (it wasn't before v4.17)
    theInts[1] = Energy();
    if (!Purgatory_Active())
        return;
    for (int i = 0; i < MAX_BATTERIES; i++)
        theInts[2 + i] = gBatteries[i];
    theInts[8] = gCheapNow ? 1 : 0;
    theInts[9] = gLastBan + 1;
    theInts[10] = gShop ? 1 : 0;
    theInts[11] = gHoly ? 1 : 0;   // v4.18   // quit in the shop: it opens again when the game is continued
}

void Purgatory_SetSave(const int32_t* theInts)
{
    if (theInts[0] != 1 || !ZombieLab_Endless())
        return;
    ZombieLab_SetEnergy(static_cast<float>(theInts[1]));
    if (!Purgatory_Active())
        return;
    for (int i = 0; i < MAX_BATTERIES; i++)
        gBatteries[i] = std::clamp(theInts[2 + i], 0, BATTERY_ROUNDS);
    gCheapNow = theInts[8] != 0;
    gLastBan = theInts[9] - 1;
    gReopen = theInts[10] != 0;
    gHoly = theInts[11] != 0;
}
