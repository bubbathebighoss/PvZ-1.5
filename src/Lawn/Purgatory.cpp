// PvZ 1.5 (v4.17, Bubba): Zombie Purgatory. See Purgatory.h.
#include "Purgatory.h"
#include "ZombieLab.h"
#include "Board.h"
#include "Zombie.h"
#include "Plant.h"   // v4.24: the fly trap eats plants
#include "LawnMower.h"
#include "Challenge.h"
#include "PlantFood.h"
#include "Chrono.h"   // v4.21
#include "ModArt.h"
#include "Cheats.h"   // v4.21: Cheats_IsSandbox
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "System/ReanimationLawn.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include "widget/WidgetManager.h"
#include <SDL3/SDL.h>   // v4.22: SDL_GetTicks for Whack a Zombie
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <format>
#include <string>
#include <vector>

using namespace Sexy;

namespace
{
    enum UpgradeId { UP_BATTERY, UP_MALLET, UP_SUN, UP_MOWERS, UP_PLANT_FOOD, UP_CHEAP, UP_HOLY, UP_CAR_KEYS, UP_MINES, UP_LUMOS, UP_HEAD_START, UP_WHACK, UP_PIGGY, UP_FLY_TRAP, UP_PACKET, UP_SELECTED, UP_CHERRY, NUM_UPGRADES };   // v5.07: UP_CHERRY   // v4.27: UP_SELECTED   // v4.25: UP_PACKET   // v4.24: UP_PIGGY, UP_FLY_TRAP   // v4.22: UP_HEAD_START, UP_WHACK   // v4.21: UP_LUMOS   // v4.20: UP_MINES
      // v4.18: UP_HOLY, v4.19: UP_CAR_KEYS
    struct Upgrade
    {
        const char* mName;
        const char* mText;
        int         mCost;   // energy; the Mallet's is per zombie
    };
    const Upgrade kUpgrades[NUM_UPGRADES] = {
        { "BATTERY PACK", "+50 energy at the start of each of the next 4 rounds.", 150 },   // Bubba
        { "MALLET",       "See next round's zombies. Smash one kind: none of it comes.", 0 },   // Bubba
        { "SUN STASH",    "+150 sun right now.", 100 },
        { "MOWER REPAIR", "Every lost lawn mower comes back.", 120 },
        { "PLANT FOOD",   "+1 Plant Food in your bank.", 100 },
        { "CHEAP POWER",  "Shields and lasers cost 150 energy next round.", 200 },
        { "HOLY POWER",   "Every god can be picked for the rest of this run.", 500 },   // v4.18 (Bubba: "holy power that unlocks gods")
        { "CAR KEYS",     "Crazy Dave's shop opens, any time, for the rest of this run.", 300 },   // v4.19 (Bubba)
        { "MINESWEEPER",  "Play it at Crazy Dave's for sun and energy. Needs Car Keys.", 150 },   // v4.20 (Bubba)
        { "LUMOS PEA",    "A Lumos Pea packet next round. Plant it on a Chrono Pea.", 400 },   // v4.21 (Bubba)
        { "HEAD START",   "+15 s to get ready before each round's zombies.", 150 },   // v4.22 (Bubba); level 2 costs HEAD_START_2_COST
        { "WHACK A ZOMBIE", "Whack one at Crazy Dave's for sun and energy. Needs Car Keys.", 150 },   // v4.22 (Bubba)
        { "PIGGY BANK",   "Energy you don't spend grows 10% each round (up to +100).", 200 },   // v4.24 (Bubba)
        { "VENUS FLY TRAP", "When you'd lose, he eats every zombie and that lane's plants.", 250 },   // v4.24 (Bubba)
        { "ZOMBIE SEED PACKET", "Add zombies to the next round. Tougher ones pay more energy.", 0 },   // v4.25 (Bubba)
        { "SELECTED ENERGY", "No more 50/50: you pick a column (shield) or a row (laser).", 250 },   // v4.27 (Bubba)
        { "ULTRA CHERRY BOMBER", "Once a round, 425 sun calls him: 6 cherries, 900 damage each.", 400 },   // v5.07 (Bubba); the price is a guess
    };
    // v4.25 (Bubba: "a zombie seed packet where you can pick a zombie for more energy"): the opposite of the Mallet. Once a
    // shop, pick a kind: that many more come next round, spread over its waves, and the energy is paid at once. The
    // Mallet can't smash the kind you sold (and you can't sell the kind you smashed). Numbers are guesses.
    struct PacketKind { ZombieType mType; int mCount; int mEnergy; };
    const PacketKind kPacketKinds[] = {
        { ZombieType::ZOMBIE_TRAFFIC_CONE, 6, 60 },  { ZombieType::ZOMBIE_POLEVAULTER, 5, 80 },
        { ZombieType::ZOMBIE_PAIL, 5, 120 },         { ZombieType::ZOMBIE_DOOR, 5, 110 },
        { ZombieType::ZOMBIE_NEWSPAPER, 5, 70 },     { ZombieType::ZOMBIE_JACK_IN_THE_BOX, 3, 120 },
        { ZombieType::ZOMBIE_FOOTBALL, 4, 160 },     { ZombieType::ZOMBIE_DANCER, 3, 150 },
        { ZombieType::ZOMBIE_GARGANTUAR, 2, 250 },   { ZombieType::ZOMBIE_REDEYE_GARGANTUAR, 1, 300 },
    };
    constexpr int NUM_PACKET_KINDS = sizeof(kPacketKinds) / sizeof(kPacketKinds[0]);
    // v4.24 (Bubba): the Piggy Bank, once a run: when a shop closes, the energy left grows 10%, up to +100 a round
    constexpr int PIGGY_PERCENT = 10;
    constexpr int PIGGY_MAX = 100;
    // v4.24 (Bubba: "make him attack when you would normally lose"): the Venus Fly Trap waits until a zombie gets into
    // the house (lawn mowers still go first). Then he eats every zombie on the lawn and every plant in that zombie's
    // lane, takes FLY_TRAP_ENERGY (never below 0, Bubba: "not put you in debt") and no zombies come for 10 s.
    // Each one works once; up to MAX_FLY_TRAPS kept. Numbers are guesses.
    constexpr int MAX_FLY_TRAPS = 3;
    constexpr int FLY_TRAP_ENERGY = 200;
    constexpr int FLY_TRAP_QUIET = 1000;   // Bubba: "you get 10 seconds to chill"
    constexpr int FLY_TRAP_ANIM = 90;
    constexpr int HEAD_START_TICKS = 1500;   // v4.22: 15 s a level, 2 levels (Bubba: "+15 seconds, upgrade it for 30")
    constexpr int HEAD_START_2_COST = 250;   // a guess
    constexpr int BATTERY_ROUNDS = 4;
    constexpr int BATTERY_ENERGY = 50;
    constexpr int MAX_BATTERIES = 6;
    constexpr int SUN_STASH = 150;

    // the panel (spots are guesses)
    const Rect kPanel(110, 6, 580, 588);   // v4.20: taller, 5 rows of upgrades   // v4.24: 7 rows, nearly the whole screen
    Rect UpgradeRect(int i) { return Rect(kPanel.mX + 20 + (i % 2) * 275, kPanel.mY + 72 + (i / 2) * 49, 265, 47); }   // v5.07: 9 rows   // v4.24: 7 rows, v4.25: 8   // v4.22: 6 rows   // v4.18: 4 rows, v4.20: 5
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
    ZombieType gBan2 = ZombieType::ZOMBIE_INVALID;  // v4.19: a free Mallet's pick in the upgrade shop, for the next round

    // v4.19 (Bubba): Car Keys and Crazy Dave's shop (Golden Sunflowers and Gift Boxes). The game keeps going while it's
    // open (Bubba: "make it not pause"); only the upgrade shop between rounds stands still.
    constexpr int MAX_GOLD = 5;
    constexpr int GOLD_COST = 200;          // energy (a guess)
    constexpr int GOLD_START = 120;         // what a new one sells for
    constexpr int GOLD_TICKS_PER = 100;     // +1 energy every second it is kept (while the lawn is playing)
    constexpr int GOLD_MAX_VALUE = 1000;
    constexpr int GIFT_COST = 150;          // energy (a guess)
    bool       gCarKeys = false;            // bought this run
    bool       gMinesOwned = false;         // v4.20: the Minesweeper cartridge, bought this run
    bool       gWhackOwned = false;         // v4.22: the Whack a Zombie cartridge, bought this run
    int        gHeadStart = 0;              // v4.22: Head Start levels bought this run (0-2)
    bool       gPiggy = false;              // v4.24: the Piggy Bank, bought this run
    bool       gSelected = false;           // v4.27: Selected Energy, bought this run
    bool       gCherryOwned = false;        // v5.07: the Ultra Cherry Bomber, bought this run
    bool       gCherryUsed = false;         // v5.07: called this round already
    int        gFlyTraps = 0;               // v4.24: Venus Fly Traps waiting
    int        gTrapQuiet = 0;              // v4.24: ticks with no new zombies after a fly trap
    int        gTrapAnim = 0;               // v4.24: the chomp, counting down
    int        gTrapRow = -1;
    int        gTrapPendingRow = -1;        // v4.28: a fly trap that went off, chomps after the zombies' update
    bool       gPacketList = false;         // v4.25: the Mallet's list is showing the Zombie Seed Packet's kinds
    int        gAddKind = -1;               // v4.25: kPacketKinds index sold for the next round, -1 = none
    ZombieType gSoldNow = ZombieType::ZOMBIE_INVALID;   // v4.25: the kind sold for this round (a free Mallet can't smash it)
    bool       gDave = false;               // Crazy Dave's shop is showing
    int        gGold[MAX_GOLD] = { -1, -1, -1, -1, -1 };   // ticks each Golden Sunflower has been kept, -1 = none
    int        gFreeMallet = -1;            // a free Mallet's budget, -1 = none
    bool       gMalletFree = false;         // the Mallet list is for the free Mallet
    int        gPendingZombies = 0;         // gift zombies won in the upgrade shop: they come with the next round
    std::string gGiftText;
    constexpr int ORB_COST = 100;           // v4.21: a Chrono Orb at Dave's (a guess)
    int        gPendingOrbs = 0;            // v4.21: bought in the upgrade shop, dropped when the next round starts
    int        gPendingLumos = 0;
    std::vector<std::pair<ZombieType, int>> gMalletKinds;   // what the Mallet list shows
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
    bool gSandboxShop = false;   // v4.21 (Bubba): Crazy Dave's shop for free in the Sandbox (the ITEMS tab's DAVE)
    bool Free() { return !Purgatory_Active(); }   // v4.21: only the Sandbox gets here without Purgatory
    bool Cant(int theCost) { return !Free() && Energy() < theCost; }
    bool Spend(int theCost)
    {
        if (Free())
            return true;
        if (Energy() < theCost)
            return false;
        ZombieLab_SetEnergy(ZombieLab_GetEnergy() - theCost);
        return true;
    }

    // the kinds in waves theFirst..theEnd-1 (v4.19: also the rest of the round on the lawn, for a free Mallet)
    void CountKindsIn(ZombieType theWaves[MAX_ZOMBIE_WAVES][MAX_ZOMBIES_IN_WAVE], int theFirst, int theEnd,
        std::vector<std::pair<ZombieType, int>>& theKinds)
    {
        theKinds.clear();
        for (int w = std::max(0, theFirst); w < theEnd && w < MAX_ZOMBIE_WAVES; w++)
            for (int i = 0; i < MAX_ZOMBIES_IN_WAVE && theWaves[w][i] != ZombieType::ZOMBIE_INVALID; i++)
            {
                ZombieType t = theWaves[w][i];
                if (t == ZombieType::ZOMBIE_FLAG || t == ZombieType::ZOMBIE_BOSS)
                    continue;
                auto it = std::find_if(theKinds.begin(), theKinds.end(), [t](const auto& k) { return k.first == t; });
                if (it == theKinds.end())
                    theKinds.push_back({ t, 1 });
                else
                    it->second++;
            }
    }
    void CountKinds() { CountKindsIn(gNextWaves, 0, gNextNumWaves, gNextKinds); }

    // takes theBan out of waves theFirst..theEnd-1 (a wave left empty gets one Basic Zombie, or a Conehead)
    void BanFromWaves(Board* theBoard, ZombieType theBan, int theFirst)
    {
        for (int w = std::max(0, theFirst); w < theBoard->mNumWaves && w < MAX_ZOMBIE_WAVES; w++)
        {
            int n = 0;
            for (int i = 0; i < MAX_ZOMBIES_IN_WAVE && theBoard->mZombiesInWave[w][i] != ZombieType::ZOMBIE_INVALID; i++)
                if (theBoard->mZombiesInWave[w][i] != theBan)
                    theBoard->mZombiesInWave[w][n++] = theBoard->mZombiesInWave[w][i];
            if (n == 0 && theBan != ZombieType::ZOMBIE_NORMAL)
                theBoard->mZombiesInWave[w][n++] = ZombieType::ZOMBIE_NORMAL;
            else if (n == 0)
                theBoard->mZombiesInWave[w][n++] = ZombieType::ZOMBIE_TRAFFIC_CONE;
            for (int i = n; i < MAX_ZOMBIES_IN_WAVE; i++)
                theBoard->mZombiesInWave[w][i] = ZombieType::ZOMBIE_INVALID;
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
        int aRows = LawnLanes(theBoard->StageHas6Rows());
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

    // v4.22: bought for good (this run), or in this shop
    bool UpgradeDone(int theId)
    {
        return (gBought & (1 << theId)) || (theId == UP_HOLY && gHoly) || (theId == UP_CAR_KEYS && gCarKeys) ||
            (theId == UP_MINES && gMinesOwned) || (theId == UP_WHACK && gWhackOwned) || (theId == UP_HEAD_START && gHeadStart >= 2) ||
            (theId == UP_PIGGY && gPiggy) || (theId == UP_SELECTED && gSelected) || (theId == UP_CHERRY && gCherryOwned) || (theId == UP_FLY_TRAP && gFlyTraps >= MAX_FLY_TRAPS);   // v4.24
    }
    int UpgradeCost(int theId)
    {
        return theId == UP_HEAD_START && gHeadStart >= 1 ? HEAD_START_2_COST : kUpgrades[theId].mCost;
    }

    void Buy(Board* theBoard, int theId)
    {
        LawnApp* aApp = theBoard->mApp;
        if (UpgradeDone(theId))
        {
            aApp->PlaySample(SOUND_BUZZER);   // once a shop
            return;
        }
        if (theId == UP_PACKET)   // v4.25: pick from the list, paid in energy
        {
            gMallet = true;
            gMalletFree = false;
            gPacketList = true;
            gMalletKinds.clear();
            for (const PacketKind& k : kPacketKinds)
                gMalletKinds.push_back({ k.mType, k.mCount });
            aApp->PlaySample(SOUND_TAP);
            return;
        }
        if (theId == UP_MALLET)
        {
            gPacketList = false;
            if (!gHaveNext || gNextKinds.empty())
            {
                aApp->PlaySample(SOUND_BUZZER);
                return;
            }
            gMallet = true;
            gMalletFree = false;
            gMalletKinds = gNextKinds;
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
            if (!Spend(UpgradeCost(theId)))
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
            else if (theId == UP_CAR_KEYS)
                gCarKeys = true;   // v4.19: kept for the whole run
            else if (theId == UP_MINES)
                gMinesOwned = true;   // v4.20
            else if (theId == UP_LUMOS)
                gPendingLumos++;      // v4.21: its packet drops when the next round starts
            else if (theId == UP_HEAD_START)
                gHeadStart++;         // v4.22: kept for the whole run
            else if (theId == UP_WHACK)
                gWhackOwned = true;   // v4.22
            else if (theId == UP_PIGGY)
                gPiggy = true;        // v4.24: kept for the whole run
            else if (theId == UP_SELECTED)
                gSelected = true;     // v4.27: kept for the whole run
            else if (theId == UP_CHERRY)
                gCherryOwned = true;  // v5.07: kept for the whole run
            else if (theId == UP_FLY_TRAP)
                gFlyTraps++;          // v4.24: waits until a zombie gets in
        }
        gBought |= 1 << theId;
        aApp->PlaySample(SOUND_CHIME);
    }

    void CloseShop(Board* theBoard)
    {
        gShop = false;
        gMallet = false;
        gPacketList = false;   // v4.25
        gShopBoard = nullptr;
        // the next round starts: the batteries pay out, Cheap Power moves on
        for (int i = 0; i < MAX_BATTERIES; i++)
            if (gBatteries[i] > 0)
            {
                ZombieLab_AddEnergy(BATTERY_ENERGY);
                gBatteries[i]--;
            }
        gCherryUsed = false;   // v5.07: the Ultra Cherry Bomber can be called again
        gCheapNow = gCheapNext;
        gCheapNext = false;
        if (gPiggy)   // v4.24: the energy you didn't spend grows
            ZombieLab_AddEnergy(static_cast<float>(std::min(PIGGY_MAX, Energy() * PIGGY_PERCENT / 100)));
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
        case UP_CAR_KEYS:   // v4.19: car keys on a ring
            g->SetColor(Color(200, 200, 210)); g->FillRect(x + 2, y + 4, 16, 16);
            g->SetColor(Color(35, 15, 25)); g->FillRect(x + 6, y + 8, 8, 8);
            g->SetColor(Color(230, 190, 70)); g->FillRect(x + 14, y + 18, 6, 34); g->FillRect(x + 20, y + 40, 8, 5); g->FillRect(x + 20, y + 48, 6, 4);
            g->SetColor(Color(70, 70, 80)); g->FillRect(x + 24, y + 8, 12, 20);
            break;
        case UP_MINES:      // v4.20: a game cartridge with a mine on it
            g->SetColor(Color(90, 90, 100)); g->FillRect(x + 2, y + 4, 34, 48);
            g->SetColor(Color(200, 200, 205)); g->FillRect(x + 6, y + 12, 26, 26);
            g->SetColor(Color(20, 20, 20)); g->FillRect(x + 13, y + 19, 12, 12); g->FillRect(x + 18, y + 15, 2, 20); g->FillRect(x + 9, y + 24, 20, 2);
            g->SetColor(Color(220, 190, 80)); g->FillRect(x + 6, y + 44, 26, 6);
            break;
        case UP_LUMOS:      // v4.21: two gold pea heads
            g->SetColor(Color(240, 200, 40)); g->FillRect(x, y + 16, 18, 18); g->FillRect(x + 20, y + 16, 18, 18);
            g->SetColor(Color(255, 245, 160)); g->FillRect(x + 4, y + 19, 6, 6); g->FillRect(x + 28, y + 19, 6, 6);
            g->SetColor(Color(90, 150, 60)); g->FillRect(x + 17, y + 30, 4, 24);
            break;
        case UP_HEAD_START:   // v4.22: a stopwatch
            g->SetColor(Color(200, 200, 210)); g->FillRect(x + 15, y + 2, 8, 6);
            g->SetColor(Color(230, 230, 235)); g->FillRect(x + 3, y + 8, 32, 32);
            g->SetColor(Color(60, 60, 70)); g->FillRect(x + 18, y + 13, 2, 12); g->FillRect(x + 18, y + 23, 10, 2);
            g->SetColor(Color(90, 220, 90)); g->FillRect(x + 6, y + 44, 26, 6);
            break;
        case UP_WHACK:        // v4.22: a game cartridge with a pixel zombie face
            g->SetColor(Color(90, 90, 100)); g->FillRect(x + 2, y + 4, 34, 48);
            g->SetColor(Color(140, 165, 130)); g->FillRect(x + 8, y + 12, 22, 24);
            g->SetColor(Color(255, 255, 255)); g->FillRect(x + 18, y + 16, 9, 8);
            g->SetColor(Color(20, 20, 20)); g->FillRect(x + 21, y + 19, 4, 4); g->FillRect(x + 11, y + 29, 14, 3);
            g->SetColor(Color(220, 190, 80)); g->FillRect(x + 6, y + 44, 26, 6);
            break;
        case UP_PIGGY:        // v4.24: a pink pig with a coin slot
            g->SetColor(Color(240, 150, 170)); g->FillRect(x + 2, y + 14, 34, 26); g->FillRect(x + 30, y + 20, 8, 10);
            g->FillRect(x + 6, y + 38, 6, 10); g->FillRect(x + 24, y + 38, 6, 10); g->FillRect(x + 8, y + 8, 6, 8);
            g->SetColor(Color(60, 30, 40)); g->FillRect(x + 12, y + 16, 12, 3); g->FillRect(x + 26, y + 20, 3, 3);
            g->SetColor(Color(255, 220, 60)); g->FillRect(x + 14, y + 2, 8, 12);
            break;
        case UP_FLY_TRAP:     // v4.24: green jaws with teeth
            g->SetColor(Color(60, 170, 60)); g->FillRect(x + 2, y + 4, 34, 18); g->FillRect(x + 2, y + 30, 34, 18);
            g->SetColor(Color(230, 80, 110)); g->FillRect(x + 6, y + 18, 26, 4); g->FillRect(x + 6, y + 30, 26, 4);
            g->SetColor(Color(255, 255, 240));
            for (int t = 0; t < 4; t++) { g->FillRect(x + 6 + t * 8, y + 22, 3, 4); g->FillRect(x + 9 + t * 8, y + 26, 3, 4); }
            g->SetColor(Color(40, 110, 40)); g->FillRect(x + 17, y + 48, 4, 10);
            break;
        case UP_PACKET:       // v4.25: a seed packet with a zombie's green face
            g->SetColor(Color(200, 170, 110)); g->FillRect(x + 4, y + 2, 30, 50);
            g->SetColor(Color(120, 90, 50)); g->FillRect(x + 4, y + 2, 30, 4); g->FillRect(x + 4, y + 48, 30, 4);
            g->SetColor(Color(140, 170, 120)); g->FillRect(x + 9, y + 12, 20, 22);
            g->SetColor(Color(255, 255, 255)); g->FillRect(x + 18, y + 16, 7, 6);
            g->SetColor(Color(20, 20, 20)); g->FillRect(x + 20, y + 18, 3, 3); g->FillRect(x + 12, y + 28, 12, 2);
            g->SetColor(Color(90, 220, 90)); g->FillRect(x + 10, y + 38, 18, 6);
            break;
        case UP_SELECTED:     // v4.27: a crosshair over a blue column and a red row
            g->SetColor(Color(60, 160, 255)); g->FillRect(x + 14, y + 2, 10, 52);
            g->SetColor(Color(255, 70, 60)); g->FillRect(x, y + 23, 38, 10);
            g->SetColor(Color(255, 255, 255)); g->FillRect(x + 17, y + 26, 4, 4);
            break;
        case UP_CHERRY:       // v5.07: two cherries and a red gun barrel
            g->SetColor(Color(70, 150, 50)); g->FillRect(x + 10, y + 4, 3, 14); g->FillRect(x + 26, y + 4, 3, 14); g->FillRect(x + 10, y + 4, 19, 3);
            g->SetColor(Color(215, 35, 45)); g->FillRect(x + 2, y + 16, 17, 17); g->FillRect(x + 20, y + 16, 17, 17);
            g->SetColor(Color(255, 170, 165)); g->FillRect(x + 5, y + 19, 5, 4); g->FillRect(x + 23, y + 19, 5, 4);
            g->SetColor(Color(150, 25, 30)); g->FillRect(x + 2, y + 38, 35, 14);
            g->SetColor(Color(30, 30, 35)); g->FillRect(x + 31, y + 40, 5, 4); g->FillRect(x + 31, y + 46, 5, 4);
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

namespace
{
    // v4.24: the Venus Fly Trap eats every enemy zombie on the lawn and every plant in theRow
    void FlyTrapChomp(Board* theBoard, int theRow)
    {
        // v4.28 (Bubba's crash): pick them all first, then kill them, so nothing is added to or taken out of the
        // lists while they are being walked through
        std::vector<Zombie*> aZombies;
        for (Zombie* aZombie : theBoard->mZombies)
            if (!aZombie->mDead && !aZombie->mMindControlled && aZombie->mZombieType != ZombieType::ZOMBIE_BOSS)
                aZombies.push_back(aZombie);
        std::vector<Plant*> aPlants;
        for (Plant* aPlant : theBoard->mPlants)
            if (!aPlant->mDead && aPlant->mRow == theRow)
                aPlants.push_back(aPlant);
        for (Zombie* aZombie : aZombies)
            if (!aZombie->mDead)
                aZombie->DieNoLoot();
        for (Plant* aPlant : aPlants)
            if (!aPlant->mDead)
                aPlant->Die();
        gTrapQuiet = FLY_TRAP_QUIET;
        gTrapAnim = FLY_TRAP_ANIM;
        gTrapRow = theRow;
        theBoard->mApp->PlaySample(SOUND_BIGCHOMP);
        theBoard->ShakeBoard(4, -6);
    }

    // ---- v5.07 (Bubba): the Ultra Cherry Bomber -------------------------------------------------------------------
    // "when your in game you can spend 425 sun once a round to summon the ultra cherry bomber, he shoots 6 cherrys (each
    // 900 dmg) and leaves". He drops in at the house end of the middle lane, over the plants (he takes no tile and can't be
    // eaten). Each cherry goes where it hurts the most zombies and blows up like a Cherry Bomb (3x3), but for 900.
    // With nobody to shoot he waits a while, then leaves. Everything here but the 425, 6 and 900 is a guess.
    constexpr int   CHERRY_SUN = 425;
    constexpr int   CHERRY_SHOTS = 6;
    constexpr int   CHERRY_DAMAGE = 900;
    constexpr int   CHERRY_RADIUS = 115;     // a Cherry Bomb's
    constexpr int   CHERRY_IN = 45;          // ticks to drop in
    constexpr int   CHERRY_READY = 30;       // before the first shot
    constexpr int   CHERRY_EVERY = 45;       // between shots
    constexpr int   CHERRY_FLY = 45;         // a cherry in the air
    constexpr int   CHERRY_OUT = 45;         // ticks to jump away
    constexpr int   CHERRY_PATIENCE = 1000;  // waits this long for a zombie
    constexpr int   CHERRY_X = 10;           // his picture's left edge
    enum { CB_NONE, CB_IN, CB_SHOOT, CB_OUT };
    struct FlyingCherry { ZombieID mTarget; int mFromX, mFromY, mToX, mToY, mRow, mTime; };
    int        gCherryState = CB_NONE;
    int        gCherryTime = 0;
    int        gCherryShots = 0;             // left to shoot
    int        gCherryWait = 0;
    int        gCherryKick = 0;
    std::vector<FlyingCherry> gCherries;
    const Rect kLawnCherry(416, 562, 190, 30);   // on the lawn, right of CRAZY DAVE

    void CherryReset()
    {
        gCherryState = CB_NONE;
        gCherryTime = gCherryShots = gCherryWait = gCherryKick = 0;
        gCherries.clear();
    }
    int CherryRow(Board* theBoard) { return LawnLanes(theBoard->StageHas6Rows()) / 2; }
    int CherryY(Board* theBoard) { return theBoard->GridToPixelY(1, CherryRow(theBoard)) - 65; }

    bool CherryCanHit(Zombie* theZombie)
    {
        if (theZombie->mDead || theZombie->IsDeadOrDying() || theZombie->mMindControlled || !theZombie->EffectedByDamage(127U))
            return false;
        Rect r = theZombie->GetZombieRect();
        int aMid = r.mX + r.mWidth / 2;
        return aMid > 0 && aMid < BOARD_WIDTH;   // only zombies you can see
    }
    bool CherryReaches(Zombie* theZombie, int theX, int theY, int theRow)
    {
        return std::abs(theZombie->mRow - theRow) <= 1 && GetCircleRectOverlap(theX, theY, CHERRY_RADIUS, theZombie->GetZombieRect());
    }

    // the zombie to aim at: where 900 to everyone around takes the most health, counting the cherries already flying
    Zombie* CherryPick(Board* theBoard)
    {
        std::vector<std::pair<Zombie*, int>> aZombies;   // health left once the flying cherries have landed
        for (Zombie* z : theBoard->mZombies)
            if (CherryCanHit(z))
            {
                int aHealth = std::max(0, z->mBodyHealth) + std::max(0, z->mHelmHealth) + std::max(0, z->mFlyingHealth);
                for (const FlyingCherry& c : gCherries)
                    if (CherryReaches(z, c.mToX, c.mToY, c.mRow))
                        aHealth -= CHERRY_DAMAGE;
                aZombies.push_back({ z, std::max(0, aHealth) });
            }
        Zombie* aBest = nullptr;
        int aBestScore = 0;
        for (auto& [z, aHealth] : aZombies)
        {
            Rect r = z->GetZombieRect();
            int aScore = 0;
            for (auto& [o, aOther] : aZombies)
                if (CherryReaches(o, r.mX + r.mWidth / 2, r.mY + r.mHeight / 2, z->mRow))
                    aScore += std::min(CHERRY_DAMAGE, aOther);
            if (aScore > aBestScore || (aScore == aBestScore && aBest && z->mPosX < aBest->mPosX))   // a tie: nearest the house
            {
                aBest = z;
                aBestScore = aScore;
            }
        }
        return aBestScore > 0 ? aBest : nullptr;
    }

    void CherryStart(Board* theBoard, int theShots)
    {
        CherryReset();
        gCherryState = CB_IN;
        gCherryShots = theShots;
        theBoard->mApp->PlaySample(SOUND_SIREN);
    }

    // the button on the lawn (and, free, the Sandbox's CHERRY)
    void CherryCall(Board* theBoard, bool theFree)
    {
        if (gCherryState != CB_NONE || !gCherries.empty() || (!theFree && gCherryUsed))
        {
            theBoard->mApp->PlaySample(SOUND_BUZZER);
            return;
        }
        if (CherryPick(theBoard) == nullptr)
        {
            theBoard->mApp->PlaySample(SOUND_BUZZER);   // don't waste him
            theBoard->DisplayAdvice("The Ultra Cherry Bomber needs zombies to shoot!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
            return;
        }
        if (!theFree)
        {
            if (!theBoard->TakeSunMoney(CHERRY_SUN))
                return;   // it buzzes and flashes the sun by itself
            gCherryUsed = true;
        }
        CherryStart(theBoard, CHERRY_SHOTS);
    }

    void CherryLand(Board* theBoard, const FlyingCherry& c)
    {
        std::vector<Zombie*> aHit;   // pick them first, then hurt them (see FlyTrapChomp)
        for (Zombie* z : theBoard->mZombies)
            if (!z->mDead && !z->IsDeadOrDying() && !z->mMindControlled && z->EffectedByDamage(127U) && CherryReaches(z, c.mToX, c.mToY, c.mRow))
                aHit.push_back(z);
        for (Zombie* z : aHit)
            if (!z->mDead)
                z->TakeDamage(CHERRY_DAMAGE, 1U << static_cast<int>(DamageFlags::DAMAGE_HITS_SHIELD_AND_BODY));
        LawnApp* aApp = theBoard->mApp;
        aApp->PlayFoley(FoleyType::FOLEY_CHERRYBOMB);
        aApp->PlayFoley(FoleyType::FOLEY_JUICY);
        aApp->AddPvzpParticle(static_cast<float>(c.mToX), static_cast<float>(c.mToY), static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_POWIE);
        theBoard->ShakeBoard(3, -4);
    }

    void CherryUpdate(Board* theBoard)
    {
        if (gCherryKick > 0)
            gCherryKick--;
        for (size_t i = 0; i < gCherries.size();)
        {
            FlyingCherry& c = gCherries[i];
            Zombie* z = theBoard->ZombieTryToGet(c.mTarget);
            if (z && !z->mDead && !z->IsDeadOrDying())   // follow him; once he is gone it lands where he was
            {
                Rect r = z->GetZombieRect();
                c.mToX = r.mX + r.mWidth / 2;
                c.mToY = r.mY + r.mHeight / 2;
                c.mRow = z->mRow;
            }
            if (++c.mTime < CHERRY_FLY)
            {
                i++;
                continue;
            }
            FlyingCherry aLanded = c;
            gCherries.erase(gCherries.begin() + i);
            CherryLand(theBoard, aLanded);
        }
        if (gCherryState == CB_NONE)
            return;
        gCherryTime++;
        if (gCherryState == CB_IN && gCherryTime >= CHERRY_IN)
        {
            gCherryState = CB_SHOOT;
            gCherryTime = CHERRY_EVERY - CHERRY_READY;
            theBoard->ShakeBoard(1, -2);
            theBoard->mApp->PlaySample(SOUND_GARGANTUAR_THUMP);
        }
        else if (gCherryState == CB_SHOOT && gCherryShots > 0 && gCherryTime >= CHERRY_EVERY)
        {
            Zombie* z = CherryPick(theBoard);
            if (z == nullptr)
            {
                if (gCherries.empty() && ++gCherryWait > CHERRY_PATIENCE)
                    gCherryShots = 0;
                return;
            }
            Rect r = z->GetZombieRect();
            gCherries.push_back({ theBoard->ZombieGetID(z), CHERRY_X + 150, CherryY(theBoard) + 83, r.mX + r.mWidth / 2, r.mY + r.mHeight / 2, z->mRow, 0 });
            gCherryShots--;
            gCherryWait = 0;
            gCherryTime = 0;
            gCherryKick = 12;
            theBoard->mApp->PlayFoley(FoleyType::FOLEY_THROW);
        }
        else if (gCherryState == CB_SHOOT && gCherryShots <= 0 && gCherries.empty() && gCherryTime >= CHERRY_EVERY)
        {
            gCherryState = CB_OUT;
            gCherryTime = 0;
            theBoard->mApp->PlayFoley(FoleyType::FOLEY_SWING);
        }
        else if (gCherryState == CB_OUT && gCherryTime >= CHERRY_OUT)
            gCherryState = CB_NONE;
    }

    void DrawCherryBomber(Board* theBoard, Graphics& theG)
    {
        ReanimatorCache* aCache = theBoard->mApp->mReanimatorCache.get();
        if (gCherryState != CB_NONE)
        {
            float aUp = 0.0f;   // off the top of the screen while he drops in and jumps away
            if (gCherryState == CB_IN)
                aUp = 1.0f - gCherryTime / static_cast<float>(CHERRY_IN);
            else if (gCherryState == CB_OUT)
                aUp = gCherryTime / static_cast<float>(CHERRY_OUT);
            float x = static_cast<float>(CHERRY_X - gCherryKick);
            float y = CherryY(theBoard) - aUp * aUp * (CherryY(theBoard) + 180.0f);
            if (gCherryState == CB_SHOOT)
                y += std::sin(gCherryTime * 0.14f) * 1.5f;
            // the picture is only in the builds for Bubba's computers until Bubba says who drew it (build-setup/local-art)
            if (!ModArt_Known("ultra_cherry_bomber") || !ModArt_Draw(&theG, "ultra_cherry_bomber", x, y))
                if (aCache)
                {
                    Graphics aPG(theG);
                    aPG.mScaleX = aPG.mScaleY = 1.7f;
                    aPG.SetColorizeImages(true);
                    aPG.SetColor(Color(255, 110, 100));
                    aCache->DrawCachedPlant(&aPG, x + 5, y + 20, SeedType::SEED_GATLINGPEA, DrawVariation::VARIATION_NORMAL);
                }
        }
        for (const FlyingCherry& c : gCherries)
        {
            float t = c.mTime / static_cast<float>(CHERRY_FLY);
            float x = c.mFromX + (c.mToX - c.mFromX) * t;
            float y = c.mFromY + (c.mToY - c.mFromY) * t - 4.0f * 90.0f * t * (1.0f - t);   // an arc
            if (aCache)
            {
                Graphics aPG(theG);
                aPG.mScaleX = aPG.mScaleY = 0.6f;
                aCache->DrawCachedPlant(&aPG, x - 24, y - 24, SeedType::SEED_CHERRYBOMB, DrawVariation::VARIATION_NORMAL);
            }
        }
    }

    // giant green jaws close over the lawn and open again, the lane he ate is red (drawn shapes)
    void DrawFlyTrap(Graphics& g)
    {
        float t = 1.0f - gTrapAnim / static_cast<float>(FLY_TRAP_ANIM);          // 0..1
        float aClose = t < 0.35f ? t / 0.35f : t < 0.6f ? 1.0f : 1.0f - (t - 0.6f) / 0.4f;   // shut, hold, open
        int aAlpha = t < 0.8f ? 255 : static_cast<int>(255 * (1.0f - t) / 0.2f);
        int aLeft = -BOARD_OFFSET, aWide = BOARD_WIDTH + BOARD_OFFSET, aHalf = BOARD_HEIGHT / 2;
        int aJaw = static_cast<int>(aHalf * aClose);
        if (gTrapRow >= 0)
        {
            g.SetColor(Color(255, 40, 40, aAlpha / 3));
            g.FillRect(aLeft, LAWN_YMIN + gTrapRow * 100 - 10, aWide, 100);   // a guess at the lane's height on 6-lane lawns
        }
        g.SetColor(Color(50, 150, 50, aAlpha));
        g.FillRect(aLeft, aJaw - aHalf, aWide, aHalf);
        g.FillRect(aLeft, BOARD_HEIGHT - aJaw, aWide, aHalf);
        g.SetColor(Color(220, 70, 100, aAlpha));
        g.FillRect(aLeft, aJaw - 24, aWide, 24);
        g.FillRect(aLeft, BOARD_HEIGHT - aJaw, aWide, 24);
        g.SetColor(Color(255, 255, 235, aAlpha));
        for (int x = aLeft; x < BOARD_WIDTH; x += 40)
        {
            g.FillRect(x + 6, aJaw, 14, 22);
            g.FillRect(x + 26, BOARD_HEIGHT - aJaw - 22, 14, 22);
        }
        if (aClose > 0.9f)
            PvzpDrawString(&g, "CHOMP!", BOARD_WIDTH / 2 - BOARD_OFFSET / 2, BOARD_HEIGHT / 2 + 12, FONT_HOUSEOFTERROR28, Color(255, 240, 120, aAlpha), DS_ALIGN_CENTER);
    }
}

// v4.24 (Bubba): Board::ZombiesWon asks first: a Venus Fly Trap saves the run
bool Purgatory_FlyTrapSaves(Board* theBoard, Zombie* theZombie)
{
    if (!Purgatory_Active() || gShop || theBoard == nullptr || theZombie == nullptr)
        return false;
    if (gTrapPendingRow >= 0)
        return true;   // v4.28: one is already about to chomp this tick
    if (gFlyTraps <= 0)
        return false;
    gFlyTraps--;
    ZombieLab_SetEnergy(std::max(0.0f, ZombieLab_GetEnergy() - FLY_TRAP_ENERGY));   // Bubba: "not put you in debt"
    // v4.28 (Bubba: the game crashed when the fly trap went off): this runs in the middle of that zombie's own
    // update, and killing him and every other zombie there left the rest of his update working on a dead zombie.
    // The chomp now waits for Purgatory_Update, right after all the zombies have moved this tick.
    gTrapPendingRow = std::max(0, theZombie->mRow);
    theBoard->DisplayAdvice(std::format("The Venus Fly Trap ate them all! 10 seconds to chill. ({} left)", gFlyTraps),
        MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    return true;
}

bool Purgatory_BlocksSpawning()
{
    return gTrapQuiet > 0 && (Purgatory_Active() || gSandboxShop);
}

namespace { void MinesResetAll(); void WhackResetAll(); }   // v4.20, v4.22: below

bool Purgatory_Active()
{
    return gOn && ZombieLab_Endless();
}

void Purgatory_SetMode(bool theOn)
{
    gOn = theOn;
    Purgatory_NewRun();
}

// v4.26 (Bubba: "Your updgrades shouldnt carry through other runs"): everything bought in a run is cleared at every
// Board::InitLevel (a new run, Restart, trying again after losing). A continued run gets its own back from its save,
// which is loaded without InitLevel.
void Purgatory_NewRun()
{
    gShop = false;
    gSoldNow = ZombieType::ZOMBIE_INVALID;
    gMallet = false;
    gShopBoard = nullptr;
    gBought = 0;
    std::fill(std::begin(gBatteries), std::end(gBatteries), 0);
    gCheapNow = gCheapNext = false;
    gHoly = false;
    gBan = ZombieType::ZOMBIE_INVALID;
    gBan2 = ZombieType::ZOMBIE_INVALID;
    gLastBan = -1;
    gHaveNext = false;
    gPreviewing = false;
    gReopen = false;
    gCarKeys = false;   // v4.19
    gMinesOwned = false;   // v4.20
    gWhackOwned = false;   // v4.22
    gHeadStart = 0;
    gPiggy = false;   // v4.24
    gSelected = false;   // v4.27
    gCherryOwned = gCherryUsed = false;   // v5.07
    CherryReset();
    gFlyTraps = 0;
    gTrapQuiet = gTrapAnim = 0;
    gTrapRow = -1;
    gTrapPendingRow = -1;
    gPacketList = false;   // v4.25
    gAddKind = -1;
    MinesResetAll();
    WhackResetAll();
    gDave = false;
    std::fill(std::begin(gGold), std::end(gGold), -1);
    gFreeMallet = -1;
    gMalletFree = false;
    gPendingZombies = 0;
    gGiftText.clear();
    gPendingOrbs = gPendingLumos = 0;   // v4.21
}

// v4.22: extra ticks before a round's first wave (Board::InitZombieWaves)
int Purgatory_HeadStart()
{
    return Purgatory_Active() && !gPreviewing ? gHeadStart * HEAD_START_TICKS : 0;
}

bool Purgatory_LawnButtons()
{
    return Purgatory_Active() && (gCarKeys || gCherryOwned);
}

bool Purgatory_HolyPower()
{
    return Purgatory_Active() && gHoly;
}

bool Purgatory_SelectedEnergy()
{
    return Purgatory_Active() && gSelected;   // v4.27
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
    gBan2 = ZombieType::ZOMBIE_INVALID;
    gDave = false;   // v4.19: it opens from the shop's CRAZY DAVE button
    CherryReset();   // v5.07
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
    // the Mallet: none of the picked kind this round (v4.19: and a free Mallet's pick)
    if (gBan2 != ZombieType::ZOMBIE_INVALID)
    {
        BanFromWaves(theBoard, gBan2, 0);
        gLastBan = static_cast<int>(gBan2);
        gBan2 = ZombieType::ZOMBIE_INVALID;
    }
    if (gBan != ZombieType::ZOMBIE_INVALID)
    {
        BanFromWaves(theBoard, gBan, 0);
        gLastBan = static_cast<int>(gBan);
        gBan = ZombieType::ZOMBIE_INVALID;
    }
    // v4.25: the Zombie Seed Packet's zombies, spread over the round's waves from the 3rd on
    if (gAddKind >= 0 && gAddKind < NUM_PACKET_KINDS)
    {
        const PacketKind& k = kPacketKinds[gAddKind];
        int aFirst = std::min(2, std::max(0, theBoard->mNumWaves - 1));
        int aSpan = std::max(1, std::min(theBoard->mNumWaves, MAX_ZOMBIE_WAVES) - aFirst);
        for (int n = 0; n < k.mCount; n++)
        {
            int w = aFirst + n * aSpan / k.mCount;
            for (int i = 0; i < MAX_ZOMBIES_IN_WAVE - 1; i++)
                if (theBoard->mZombiesInWave[w][i] == ZombieType::ZOMBIE_INVALID)
                {
                    theBoard->mZombiesInWave[w][i] = k.mType;
                    theBoard->mZombiesInWave[w][i + 1] = ZombieType::ZOMBIE_INVALID;
                    break;
                }
        }
        theBoard->mZombieAllowed[static_cast<int>(k.mType)] = true;
        gSoldNow = k.mType;
    }
    else
        gSoldNow = ZombieType::ZOMBIE_INVALID;
    gAddKind = -1;
}

namespace
{
    // ---- v4.19 (Bubba): Crazy Dave's shop -------------------------------------------------------------------------
    // spots are guesses
    const Rect kShopDave(kPanel.mX + 20, kPanel.mY + kPanel.mHeight - 58, 130, 42);   // in the upgrade shop, left of DONE
    const Rect kLawnDave(290, 562, 120, 30);                                          // on the lawn, right of the energy bar
    const Rect kDave(220, 60, 360, 480);   // v4.20: taller for the MINESWEEPER button, v4.22: and WHACK A ZOMBIE
    const Rect kGoldBuy(kDave.mX + 20, kDave.mY + 72, 155, 80);
    const Rect kGiftBuy(kDave.mX + 185, kDave.mY + 72, 155, 80);
    const Rect kOrbBuy(kDave.mX + 20, kDave.mY + 160, 320, 30);       // v4.21
    const Rect kFreeMallet(kDave.mX + 20, kDave.mY + 196, 320, 28);
    Rect GoldRect(int i) { return Rect(kDave.mX + 20 + i * 65, kDave.mY + 252, 60, 82); }
    const Rect kDaveClose(kDave.mX + kDave.mWidth / 2 - 60, kDave.mY + kDave.mHeight - 40, 120, 30);
    const Rect kMinesButton(kDave.mX + 20, kDave.mY + 362, 320, 30);
    const Rect kWhackButton(kDave.mX + 20, kDave.mY + 398, 320, 30);   // v4.22

    // ---- v4.20 (Bubba): the Minesweeper cartridge, played in Crazy Dave's shop for sun and energy -----------------
    constexpr int MINES_W = 9, MINES_H = 9, MINES_COUNT = 10;
    constexpr int MINES_CELL = 30;
    constexpr int MINES_SUN = 150, MINES_ENERGY = 100;   // a win (guesses)
    constexpr int MINES_WAIT = 2000;                     // 20 s of lawn time before the next game (a guess)
    const int kMinesX = kDave.mX + (kDave.mWidth - MINES_W * MINES_CELL) / 2, kMinesY = kDave.mY + 66;
    const Rect kMinesNew(kDave.mX + 20, kDave.mY + kDave.mHeight - 40, 150, 30);
    const Rect kMinesBack(kDave.mX + 190, kDave.mY + kDave.mHeight - 40, 150, 30);
    enum { MS_FRESH, MS_PLAYING, MS_WON, MS_LOST };
    bool gMinesView = false;
    int  gMinesState = MS_FRESH;
    int  gMinesWait = 0;
    bool gMine[MINES_W][MINES_H], gMineOpen[MINES_W][MINES_H], gMineFlag[MINES_W][MINES_H];

    void MinesReset()
    {
        gMinesState = MS_FRESH;
        std::memset(gMine, 0, sizeof(gMine));
        std::memset(gMineOpen, 0, sizeof(gMineOpen));
        std::memset(gMineFlag, 0, sizeof(gMineFlag));
    }
    int MinesAround(int x, int y)
    {
        int n = 0;
        for (int dx = -1; dx <= 1; dx++)
            for (int dy = -1; dy <= 1; dy++)
            {
                int ax = x + dx, ay = y + dy;
                if ((dx || dy) && ax >= 0 && ay >= 0 && ax < MINES_W && ay < MINES_H && gMine[ax][ay])
                    n++;
            }
        return n;
    }
    void MinesPlace(int theSafeX, int theSafeY)
    {
        int aPlaced = 0;
        while (aPlaced < MINES_COUNT)
        {
            int x = Sexy::Rand(MINES_W), y = Sexy::Rand(MINES_H);
            if (gMine[x][y] || (std::abs(x - theSafeX) <= 1 && std::abs(y - theSafeY) <= 1))
                continue;   // the first click and the squares around it are always safe
            gMine[x][y] = true;
            aPlaced++;
        }
        gMinesState = MS_PLAYING;
    }
    void MinesOpen(int x, int y)
    {
        std::vector<std::pair<int, int>> aTodo = { { x, y } };
        while (!aTodo.empty())
        {
            auto [ax, ay] = aTodo.back();
            aTodo.pop_back();
            if (ax < 0 || ay < 0 || ax >= MINES_W || ay >= MINES_H || gMineOpen[ax][ay] || gMineFlag[ax][ay] || gMine[ax][ay])
                continue;
            gMineOpen[ax][ay] = true;
            if (MinesAround(ax, ay) == 0)
                for (int dx = -1; dx <= 1; dx++)
                    for (int dy = -1; dy <= 1; dy++)
                        if (dx || dy)
                            aTodo.push_back({ ax + dx, ay + dy });
        }
    }
    void MinesResetAll()
    {
        gMinesView = false;
        gMinesWait = 0;
        MinesReset();
    }
    // ---- v4.22 (Bubba): the Whack a Zombie cartridge. An 8-bit zombie covers the screen; click it WHACK_CLICKS times
    // within WHACK_MS (real time, from the first click). Same prize and wait as Minesweeper. The lawn keeps going.
    constexpr int WHACK_CLICKS = 30;     // Bubba: 30 clicks
    constexpr int WHACK_MS = 5000;       // Bubba: 5 seconds (v4.23; it was 1 in v4.22)
    constexpr int WHACK_PIXEL = 16;      // one sprite pixel on screen
    enum { WS_READY, WS_GOING, WS_WON, WS_LOST };
    bool     gWhackView = false;
    int      gWhackState = WS_READY;
    int      gWhackHits = 0;
    int      gWhackWait = 0;             // board ticks before the next game
    uint64_t gWhackStart = 0, gWhackEnd = 0;
    int      gWhackShake = 0;
    const Rect kWhackBack(310, 548, 180, 36);
    // drawn by Claude: a pixel zombie (gray-green head, brown coat, red tie, blue trousers)
    const char* const kWhackSprite[] = {
        "......KKKKKKK.......",
        "....KKGGGGGGGKK.....",
        "...KGGGGGGGGGGGK....",
        "..KGGGgGGGGKKKKGK...",
        "..KGGGGGGGKWWWWKGK..",
        "..KGGGGGGKWWWWWWKK..",
        "..KGgGGGGKWWPPWWK...",
        "..KGGGGGGKWWPPWWK...",
        "..KGGGGGGGKWWWWK....",
        "..KGGGGKKKKKKKKGK...",
        "...KGGKRRRRRRRKGK...",
        "...KGGKRRWRWRRKK....",
        "....KGGKKKKKKKK.....",
        ".....KKGGGGK........",
        "....KBBKGGKBBK......",
        "...KBBBBKSTKBBBK....",
        "..KBBBBBKSTTKBBK....",
        "..KBBgBBKSTTKBBBK...",
        "..KBGGBBKSTKBBBBK...",
        "..KBGGBBBKTKBBBBK...",
        "..KKGGKBBBKBBBBBK...",
        "...KKKKBBBBBBBBK....",
        ".....KLLLLLLLLK.....",
        ".....KLLLKLLLLK.....",
        ".....KLLLKKLLLLK....",
        ".....KGGGK.KLLLK....",
        ".....KGGK..KGGK.....",
        "....KFFFK..KGGK.....",
        "....KFFFFK.KFFFK....",
        "....KKKKKK.KFFFFK...",
    };
    constexpr int WHACK_W = 20, WHACK_H = static_cast<int>(sizeof(kWhackSprite) / sizeof(kWhackSprite[0]));
    Color WhackColor(char c)
    {
        switch (c)
        {
        case 'K': return Color(25, 25, 30);
        case 'G': return Color(140, 160, 130);
        case 'g': return Color(105, 125, 100);
        case 'W': return Color(250, 250, 240);
        case 'P': return Color(10, 10, 10);
        case 'R': return Color(170, 40, 60);
        case 'B': return Color(115, 75, 45);
        case 'S': return Color(235, 235, 235);
        case 'T': return Color(200, 30, 40);
        case 'L': return Color(60, 75, 150);
        case 'F': return Color(80, 50, 30);
        default:  return Color(0, 0, 0, 0);
        }
    }
    uint64_t NowMs() { return static_cast<uint64_t>(SDL_GetTicks()); }
    void WhackResetAll()
    {
        gWhackView = false;
        gWhackState = WS_READY;
        gWhackHits = 0;
        gWhackWait = 0;
    }
    void WhackCheckTime()
    {
        if (gWhackState == WS_GOING && NowMs() - gWhackStart > static_cast<uint64_t>(WHACK_MS))
        {
            gWhackState = WS_LOST;
            gWhackEnd = NowMs();
            gWhackWait = MINES_WAIT;
        }
    }

    bool MinesAllOpen()
    {
        int n = 0;
        for (int x = 0; x < MINES_W; x++)
            for (int y = 0; y < MINES_H; y++)
                if (gMineOpen[x][y])
                    n++;
        return n == MINES_W * MINES_H - MINES_COUNT;
    }

    int GoldValue(int theTicks) { return std::min(GOLD_MAX_VALUE, GOLD_START + theTicks / GOLD_TICKS_PER); }
    int GoldCount()
    {
        int n = 0;
        for (int g : gGold)
            if (g >= 0)
                n++;
        return n;
    }
    bool AddGold()
    {
        for (int& g : gGold)
            if (g < 0)
            {
                g = 0;
                return true;
            }
        return false;
    }

    bool OnLawn(Board* theBoard)
    {
        return (Purgatory_Active() || (gSandboxShop && Cheats_IsSandbox())) && theBoard && theBoard->mApp->mGameScene == GameScenes::SCENE_PLAYING;
    }

    void SpawnGiftZombies(Board* theBoard, int theCount)
    {
        static const ZombieType kTypes[] = { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_TRAFFIC_CONE,
            ZombieType::ZOMBIE_TRAFFIC_CONE, ZombieType::ZOMBIE_PAIL, ZombieType::ZOMBIE_DOOR };
        for (int i = 0; i < theCount; i++)
        {
            ZombieType aType = kTypes[Sexy::Rand(static_cast<int>(std::size(kTypes)))];
            int aRow = theBoard->PickRowForNewZombie(aType);
            if (aRow >= 0)
                theBoard->AddZombieInRow(aType, aRow, theBoard->mCurrentWave);
        }
    }

    int GiftPlants(Board* theBoard)
    {
        static const SeedType kSeeds[] = { SeedType::SEED_PEASHOOTER, SeedType::SEED_SUNFLOWER, SeedType::SEED_WALLNUT,
            SeedType::SEED_REPEATER, SeedType::SEED_SNOWPEA, SeedType::SEED_CABBAGEPULT, SeedType::SEED_KERNELPULT,
            SeedType::SEED_THREEPEATER, SeedType::SEED_MELONPULT, SeedType::SEED_TALLNUT, SeedType::SEED_TORCHWOOD };
        int aRows = LawnLanes(theBoard->StageHas6Rows());
        int aMade = 0;
        for (int n = 0; n < 2; n++)
        {
            SeedType aSeed = kSeeds[Sexy::Rand(static_cast<int>(std::size(kSeeds)))];
            for (int aTry = 0; aTry < 80; aTry++)
            {
                int aCol = Sexy::Rand(9), aRow = Sexy::Rand(aRows);
                if (theBoard->CanPlantAt(aCol, aRow, aSeed) != PlantingReason::PLANTING_OK)
                    continue;
                if (Plant* aPlant = theBoard->AddPlant(aCol, aRow, aSeed, SeedType::SEED_NONE))
                {
                    theBoard->DoPlantingEffects(aCol, aRow, aPlant);
                    aMade++;
                }
                break;
            }
        }
        return aMade;
    }

    // v4.21: energy in Zombie Purgatory, sun in the Sandbox (it has no energy)
    void GiveEnergy(Board* theBoard, int theAmount)
    {
        if (Free())
            theBoard->AddSunMoney(theAmount);
        else
            ZombieLab_AddEnergy(static_cast<float>(theAmount));
    }

    void OpenGift(Board* theBoard)
    {
        LawnApp* aApp = theBoard->mApp;
        int aRoll = Sexy::Rand(100);
        if (Free() && aRoll >= 55 && aRoll < 80)
            aRoll = Sexy::Rand(30);   // v4.21: no waves to Mallet in the Sandbox, so plants instead
        if (aRoll < 30)
        {
            int aMade = GiftPlants(theBoard);
            if (aMade > 0)
                gGiftText = aMade == 1 ? "Gift: a free plant on your lawn!" : "Gift: 2 free plants on your lawn!";
            else
            {
                theBoard->AddSunMoney(100);
                gGiftText = "Gift: plants, but no room for them. +100 sun instead.";
            }
            aApp->PlaySample(SOUND_PLANT);
        }
        else if (aRoll < 55)
        {
            int aCount = 3 + Sexy::Rand(3);
            if (gShop)
            {
                gPendingZombies += aCount;   // the lawn is cleared for the next round, so they wait for it
                gGiftText = std::format("Gift: {} zombies! They come with the next round.", aCount);
            }
            else
            {
                SpawnGiftZombies(theBoard, aCount);
                gGiftText = std::format("Gift: {} zombies! Uh oh.", aCount);
            }
            aApp->PlaySample(SOUND_GROAN);
        }
        else if (aRoll < 80)
        {
            int aBudget = 30 + Sexy::Rand(371);   // Bubba: "a random budget", so it may not afford anything
            gFreeMallet = std::max(gFreeMallet, aBudget);
            gGiftText = std::format("Gift: a free Mallet! Budget: {}. It never costs energy.", gFreeMallet);
            aApp->PlaySample(SOUND_CHIME);
        }
        else
        {
            if (AddGold())
                gGiftText = "Gift: a Golden Sunflower!";
            else
            {
                GiveEnergy(theBoard, GOLD_START);
                gGiftText = std::format("Gift: a Golden Sunflower, but you have {}. +{} {}.", MAX_GOLD, GOLD_START, Free() ? "sun" : "energy");
            }
            aApp->PlaySample(SOUND_CHIME);
        }
    }

    void OpenFreeMallet(Board* theBoard)
    {
        if (gShop)
            gMalletKinds = gHaveNext ? gNextKinds : std::vector<std::pair<ZombieType, int>>();
        else
            CountKindsIn(theBoard->mZombiesInWave, theBoard->mCurrentWave, theBoard->mNumWaves, gMalletKinds);   // the rest of this round
        if (gMalletKinds.empty())
        {
            theBoard->mApp->PlaySample(SOUND_BUZZER);
            gGiftText = "No more waves this round to smash. Keep the Mallet for later.";
            return;
        }
        gMallet = true;
        gMalletFree = true;
        theBoard->mApp->PlaySample(SOUND_TAP);
    }

    int MalletLimit() { return gMalletFree ? gFreeMallet : Energy(); }

    // the Mallet's list (paid in the upgrade shop, or free from a Gift Box anywhere)
    bool MalletClick(Board* theBoard, int x, int y, int theClickCount)
    {
        LawnApp* aApp = theBoard->mApp;
        if (theClickCount < 0 || kMalletBack.Contains(x, y))
        {
            gMallet = false;
            gPacketList = false;   // v4.25
            aApp->PlaySample(SOUND_TAP);
            return true;
        }
        for (int i = 0; i < static_cast<int>(gMalletKinds.size()); i++)
        {
            if (!MalletRect(i).Contains(x, y))
                continue;
            ZombieType aType = gMalletKinds[i].first;
            if (gPacketList)   // v4.25: the Zombie Seed Packet
            {
                if (aType == gBan || aType == gBan2 || i >= NUM_PACKET_KINDS)
                {
                    aApp->PlaySample(SOUND_BUZZER);   // you smashed that kind: no selling it back
                    return true;
                }
                gAddKind = i;
                ZombieLab_AddEnergy(static_cast<float>(kPacketKinds[i].mEnergy));
                gBought |= 1 << UP_PACKET;
                gMallet = false;
                gPacketList = false;
                aApp->PlaySample(SOUND_CHIME);
                return true;
            }
            if ((gAddKind >= 0 && aType == kPacketKinds[gAddKind].mType) || (!gShop && aType == gSoldNow))
            {
                aApp->PlaySample(SOUND_BUZZER);   // v4.25: the kind you sold with the Zombie Seed Packet can't be smashed
                return true;
            }
            int aCost = MalletCost(aType);
            if (gMalletFree)
            {
                if (aCost > gFreeMallet)
                {
                    aApp->PlaySample(SOUND_BUZZER);   // over the budget (and never charged)
                    return true;
                }
                gFreeMallet = -1;
                if (gShop)
                    gBan2 = aType;
                else
                {
                    BanFromWaves(theBoard, aType, theBoard->mCurrentWave);
                    gLastBan = static_cast<int>(aType);
                }
                gGiftText = std::format("Smashed: no more {} this round{}.", KindNameOf(aType), gShop ? " (the next one)" : "");
            }
            else
            {
                if (!Spend(aCost))
                {
                    aApp->PlaySample(SOUND_BUZZER);
                    return true;
                }
                gBan = aType;
                gBought |= 1 << UP_MALLET;
            }
            gMallet = false;
            gMalletFree = false;
            aApp->PlaySample(SOUND_BOWLINGIMPACT2);
            return true;
        }
        return true;
    }

    bool MinesClick(Board* theBoard, int x, int y, int theClickCount)
    {
        LawnApp* aApp = theBoard->mApp;
        if (kMinesBack.Contains(x, y) && theClickCount > 0)
        {
            gMinesView = false;
            aApp->PlaySample(SOUND_TAP);
            return true;
        }
        if (kMinesNew.Contains(x, y) && theClickCount > 0)
        {
            if (gMinesState == MS_PLAYING || gMinesWait > 0)
                aApp->PlaySample(SOUND_BUZZER);
            else
            {
                MinesReset();
                aApp->PlaySample(SOUND_TAP);
            }
            return true;
        }
        int cx = (x - kMinesX) / MINES_CELL, cy = (y - kMinesY) / MINES_CELL;
        if (x < kMinesX || y < kMinesY || cx >= MINES_W || cy >= MINES_H)
            return true;
        if (gMinesState == MS_WON || gMinesState == MS_LOST || gMineOpen[cx][cy])
            return true;
        if (theClickCount < 0)
        {
            if (gMinesState == MS_PLAYING)
            {
                gMineFlag[cx][cy] = !gMineFlag[cx][cy];   // right click: a flag
                aApp->PlaySample(SOUND_TAP);
            }
            return true;
        }
        if (gMineFlag[cx][cy])
            return true;
        if (gMinesState == MS_FRESH)
            MinesPlace(cx, cy);
        if (gMine[cx][cy])
        {
            gMinesState = MS_LOST;
            gMinesWait = MINES_WAIT;
            gMineOpen[cx][cy] = true;
            aApp->PlaySample(SOUND_EXPLOSION);
            return true;
        }
        MinesOpen(cx, cy);
        aApp->PlaySample(SOUND_TAP);
        if (MinesAllOpen())
        {
            gMinesState = MS_WON;
            gMinesWait = MINES_WAIT;
            theBoard->AddSunMoney(MINES_SUN);
            if (!Free())
                ZombieLab_AddEnergy(static_cast<float>(MINES_ENERGY));   // v4.21: the Sandbox has only sun
            aApp->PlaySample(SOUND_CHIME);
        }
        return true;
    }

    // v4.22: every click on the screen is a whack (it covers the screen)
    bool WhackClick(Board* theBoard, int x, int y, int theClickCount)
    {
        LawnApp* aApp = theBoard->mApp;
        WhackCheckTime();
        bool aOver = gWhackState == WS_WON || gWhackState == WS_LOST;
        if (aOver && NowMs() - gWhackEnd < 700)
            return true;   // a moment so fast clicking doesn't press BACK by mistake
        if ((gWhackState == WS_READY || aOver) && theClickCount > 0 && kWhackBack.Contains(x, y))
        {
            gWhackView = false;
            aApp->PlaySample(SOUND_TAP);
            return true;
        }
        if (aOver || theClickCount == 0)
            return true;
        if (gWhackState == WS_READY)
        {
            if (gWhackWait > 0)
            {
                aApp->PlaySample(SOUND_BUZZER);
                return true;
            }
            gWhackState = WS_GOING;
            gWhackStart = NowMs();
            gWhackHits = 0;
        }
        gWhackHits++;
        gWhackShake = 6;
        aApp->PlaySample(SOUND_BONK);
        if (gWhackHits >= WHACK_CLICKS)
        {
            gWhackState = WS_WON;
            gWhackEnd = NowMs();
            gWhackWait = MINES_WAIT;
            theBoard->AddSunMoney(MINES_SUN);
            if (!Free())
                ZombieLab_AddEnergy(static_cast<float>(MINES_ENERGY));
            aApp->PlaySample(SOUND_CHIME);
        }
        return true;
    }

    bool DaveClick(Board* theBoard, int x, int y, int theClickCount)
    {
        LawnApp* aApp = theBoard->mApp;
        if (gWhackView)
            return WhackClick(theBoard, x, y, theClickCount);   // v4.22
        if (!kDave.Contains(x, y))
            return false;
        if (gMinesView)
            return MinesClick(theBoard, x, y, theClickCount);   // v4.20
        if ((gMinesOwned || Free()) && theClickCount > 0 && kMinesButton.Contains(x, y))
        {
            gMinesView = true;
            aApp->PlaySample(SOUND_TAP);
            return true;
        }
        if ((gWhackOwned || Free()) && theClickCount > 0 && kWhackButton.Contains(x, y))
        {
            gWhackView = true;   // v4.22
            gWhackState = WS_READY;
            gWhackHits = 0;
            aApp->PlaySample(SOUND_TAP);
            return true;
        }
        if (theClickCount < 0 || kDaveClose.Contains(x, y))
        {
            gDave = false;
            aApp->PlaySample(SOUND_TAP);
            return true;
        }
        if (kGoldBuy.Contains(x, y))
        {
            if (GoldCount() >= MAX_GOLD || !Spend(GOLD_COST))
                aApp->PlaySample(SOUND_BUZZER);
            else
            {
                AddGold();
                aApp->PlaySample(SOUND_CHIME);
            }
            return true;
        }
        if (kGiftBuy.Contains(x, y))
        {
            if (!Spend(GIFT_COST))
                aApp->PlaySample(SOUND_BUZZER);
            else
                OpenGift(theBoard);
            return true;
        }
        if (kOrbBuy.Contains(x, y))
        {
            // v4.21: a Chrono Orb packet falls on the lawn (in the upgrade shop it waits for the next round)
            if (!Spend(ORB_COST))
                aApp->PlaySample(SOUND_BUZZER);
            else
            {
                if (gShop)
                    gPendingOrbs++;
                else
                    Chrono_DropPacket(theBoard, SeedType::SEED_CHRONO_ORB);
                gGiftText = gShop ? "A Chrono Orb! It falls when the next round starts." : "A Chrono Orb! Grab it from the lawn.";
                aApp->PlaySample(SOUND_CHIME);
            }
            return true;
        }
        if (gFreeMallet >= 0 && kFreeMallet.Contains(x, y))
        {
            OpenFreeMallet(theBoard);
            return true;
        }
        for (int i = 0; i < MAX_GOLD; i++)
            if (gGold[i] >= 0 && GoldRect(i).Contains(x, y))
            {
                int aValue = GoldValue(gGold[i]);
                GiveEnergy(theBoard, aValue);
                gGold[i] = -1;
                gGiftText = std::format("Sold a Golden Sunflower for {} {}.", aValue, Free() ? "sun" : "energy");
                aApp->PlaySample(SOUND_COIN);
                return true;
            }
        return true;
    }

    void DrawGoldenSunflower(Board* theBoard, Graphics* g, int x, int y, float theScale)
    {
        if (ReanimatorCache* aCache = theBoard->mApp->mReanimatorCache.get())
        {
            Graphics aPG(*g);
            aPG.mScaleX = aPG.mScaleY = theScale;
            aPG.SetColorizeImages(true);
            aPG.SetColor(Color(255, 205, 40));
            aCache->DrawCachedPlant(&aPG, static_cast<float>(x), static_cast<float>(y), SeedType::SEED_SUNFLOWER, DrawVariation::VARIATION_NORMAL);
        }
    }

    void DrawGiftBox(Graphics* g, int x, int y)
    {
        g->SetColor(Color(200, 40, 50)); g->FillRect(x, y + 14, 44, 34);
        g->SetColor(Color(230, 60, 70)); g->FillRect(x - 3, y + 8, 50, 10);
        g->SetColor(Color(255, 220, 60)); g->FillRect(x + 19, y + 8, 6, 40);
        g->FillRect(x + 10, y, 10, 8); g->FillRect(x + 24, y, 10, 8);
    }

    const char* PacketName(ZombieType theType)   // v4.25
    {
        switch (theType)
        {
        case ZombieType::ZOMBIE_POLEVAULTER: return "Pole Vaulter";
        case ZombieType::ZOMBIE_NEWSPAPER: return "Newspaper";
        case ZombieType::ZOMBIE_FOOTBALL: return "Football";
        case ZombieType::ZOMBIE_DANCER: return "Dancing";
        case ZombieType::ZOMBIE_GARGANTUAR: return "Gargantuar";
        case ZombieType::ZOMBIE_REDEYE_GARGANTUAR: return "Giga-garg";
        case ZombieType::ZOMBIE_JACK_IN_THE_BOX: return "Jack-in-the-Box";
        default: return KindNameOf(theType);
        }
    }

    void DrawMallet(Board* theBoard, Graphics& aG, int aMouseX, int aMouseY)
    {
        Color aCream(255, 240, 210);
        aG.SetColor(Color(35, 15, 25, 240));
        aG.FillRect(kPanel);
        aG.SetColor(Color(200, 90, 60));
        aG.DrawRect(kPanel.mX, kPanel.mY, kPanel.mWidth - 1, kPanel.mHeight - 1);
        aG.DrawRect(kPanel.mX + 2, kPanel.mY + 2, kPanel.mWidth - 5, kPanel.mHeight - 5);
        PvzpDrawString(&aG, gPacketList ? "ZOMBIE SEED PACKET: PICK ZOMBIES TO ADD" : gMalletFree ? "FREE MALLET: PICK A ZOMBIE TO SMASH" : "MALLET: PICK A ZOMBIE TO SMASH",
            kPanel.mX + kPanel.mWidth / 2, kPanel.mY + 40, FONT_HOUSEOFTERROR20, Color(255, 170, 110), DS_ALIGN_CENTER);
        PvzpDrawString(&aG, gPacketList ? std::format("ENERGY: {}   (they come next round, you get the energy now)", Energy()) :
            gMalletFree ? std::format("BUDGET: {}   (free, it never costs energy)", gFreeMallet) : std::format("ENERGY: {}", Energy()),
            kPanel.mX + kPanel.mWidth / 2, kPanel.mY + 70, FONT_BRIANNETOD12, Color(120, 200, 255), DS_ALIGN_CENTER);
        int aLimit = MalletLimit();
        for (int i = 0; i < static_cast<int>(gMalletKinds.size()) && i < 3 * MALLET_COLS; i++)
        {
            Rect r = MalletRect(i);
            ZombieType aType = gMalletKinds[i].first;
            int aCost = MalletCost(aType);
            bool aDim = gPacketList ? (aType == gBan || aType == gBan2) : aLimit < aCost;   // v4.25
            DrawButton(&aG, r, r.Contains(aMouseX, aMouseY), aDim);
            if (ReanimatorCache* aCache = theBoard->mApp->mReanimatorCache.get())
            {
                Graphics aZG(aG);
                aZG.mScaleX = aZG.mScaleY = 0.55f;
                aCache->DrawCachedZombie(&aZG, r.mX + 22, r.mY + 4, aType);
            }
            PvzpDrawString(&aG, gPacketList ? PacketName(aType) : KindNameOf(aType), r.mX + r.mWidth / 2, r.mY + 84, FONT_BRIANNETOD12, aCream, DS_ALIGN_CENTER);
            if (gPacketList && i < NUM_PACKET_KINDS)   // v4.25
                PvzpDrawString(&aG, std::format("x{}  +{}", gMalletKinds[i].second, kPacketKinds[i].mEnergy), r.mX + r.mWidth / 2, r.mY + 102,
                    FONT_BRIANNETOD12, aDim ? Color(255, 120, 100) : Color(140, 255, 140), DS_ALIGN_CENTER);
            else
            PvzpDrawString(&aG, std::format("x{}  -  {}", gMalletKinds[i].second, aCost), r.mX + r.mWidth / 2, r.mY + 102,
                FONT_BRIANNETOD12, aLimit < aCost ? Color(255, 120, 100) : Color(120, 200, 255), DS_ALIGN_CENTER);
        }
        DrawButton(&aG, kMalletBack, kMalletBack.Contains(aMouseX, aMouseY), false);
        PvzpDrawString(&aG, "BACK", kMalletBack.mX + kMalletBack.mWidth / 2, kMalletBack.mY + 28, FONT_HOUSEOFTERROR16, aCream, DS_ALIGN_CENTER);
    }

    void DrawMines(Graphics& aG, int aMouseX, int aMouseY)
    {
        static const Color kNumColors[9] = { Color(0, 0, 0), Color(40, 80, 255), Color(30, 150, 40), Color(230, 40, 40),
            Color(30, 30, 160), Color(150, 30, 30), Color(30, 150, 150), Color(40, 40, 40), Color(120, 120, 120) };
        Color aCream(255, 240, 210);
        aG.SetColor(Color(25, 30, 45, 240));
        aG.FillRect(kDave);
        aG.SetColor(Color(150, 170, 220));
        aG.DrawRect(kDave.mX, kDave.mY, kDave.mWidth - 1, kDave.mHeight - 1);
        aG.DrawRect(kDave.mX + 2, kDave.mY + 2, kDave.mWidth - 5, kDave.mHeight - 5);
        int aMid = kDave.mX + kDave.mWidth / 2;
        PvzpDrawString(&aG, "MINESWEEPER", aMid, kDave.mY + 34, FONT_HOUSEOFTERROR20, Color(180, 210, 255), DS_ALIGN_CENTER);
        PvzpDrawString(&aG, std::format("{} mines. Win: +{} sun, +{} energy. Right click: flag", MINES_COUNT, MINES_SUN, MINES_ENERGY),
            aMid, kDave.mY + 56, FONT_BRIANNETOD12, aCream, DS_ALIGN_CENTER);
        bool aShowMines = gMinesState == MS_LOST || gMinesState == MS_WON;
        for (int x = 0; x < MINES_W; x++)
            for (int y = 0; y < MINES_H; y++)
            {
                int px = kMinesX + x * MINES_CELL, py = kMinesY + y * MINES_CELL;
                Rect r(px, py, MINES_CELL, MINES_CELL);
                if (gMineOpen[x][y] || (aShowMines && gMine[x][y]))
                {
                    aG.SetColor(gMine[x][y] && gMineOpen[x][y] ? Color(230, 60, 50) : Color(200, 200, 190));
                    aG.FillRect(r);
                    aG.SetColor(Color(130, 130, 120));
                    aG.DrawRect(px, py, MINES_CELL - 1, MINES_CELL - 1);
                    if (gMine[x][y])
                    {
                        aG.SetColor(Color(20, 20, 20));
                        aG.FillRect(px + 8, py + 8, 14, 14);
                        aG.FillRect(px + 13, py + 4, 4, 22);
                        aG.FillRect(px + 4, py + 13, 22, 4);
                    }
                    else if (int n = MinesAround(x, y))
                        PvzpDrawString(&aG, std::to_string(n), px + MINES_CELL / 2, py + 21, FONT_BRIANNETOD12, kNumColors[n], DS_ALIGN_CENTER);
                    continue;
                }
                bool aHover = r.Contains(aMouseX, aMouseY) && (gMinesState == MS_FRESH || gMinesState == MS_PLAYING);
                aG.SetColor(aHover ? Color(150, 165, 200) : Color(115, 125, 160));
                aG.FillRect(r);
                aG.SetColor(Color(185, 195, 225));
                aG.FillRect(px, py, MINES_CELL, 2);
                aG.FillRect(px, py, 2, MINES_CELL);
                aG.SetColor(Color(50, 55, 80));
                aG.FillRect(px, py + MINES_CELL - 2, MINES_CELL, 2);
                aG.FillRect(px + MINES_CELL - 2, py, 2, MINES_CELL);
                if (gMineFlag[x][y])
                {
                    aG.SetColor(Color(40, 30, 20));
                    aG.FillRect(px + 13, py + 6, 3, 18);
                    aG.SetColor(Color(230, 40, 40));
                    aG.FillRect(px + 16, py + 6, 9, 7);
                }
            }
        int aFlags = 0;
        for (int x = 0; x < MINES_W; x++)
            for (int y = 0; y < MINES_H; y++)
                if (gMineFlag[x][y])
                    aFlags++;
        std::string aLine = gMinesState == MS_WON ? std::format("YOU WIN! +{} sun, +{} energy", MINES_SUN, MINES_ENERGY) :
            gMinesState == MS_LOST ? std::string("BOOM! No prize this time.") :
            gMinesState == MS_PLAYING ? std::format("Mines left: {}", MINES_COUNT - aFlags) : std::string("Click a square to start.");
        PvzpDrawString(&aG, aLine, aMid, kMinesY + MINES_H * MINES_CELL + 22, FONT_BRIANNETOD12,
            gMinesState == MS_WON ? Color(140, 255, 140) : gMinesState == MS_LOST ? Color(255, 120, 100) : aCream, DS_ALIGN_CENTER);
        bool aCanNew = gMinesState != MS_PLAYING && gMinesWait <= 0;
        DrawButton(&aG, kMinesNew, kMinesNew.Contains(aMouseX, aMouseY) && aCanNew, !aCanNew);
        std::string aNew = (gMinesState == MS_WON || gMinesState == MS_LOST) && gMinesWait > 0 ?
            std::format("NEW GAME in {}", (gMinesWait + 99) / 100) : std::string("NEW GAME");
        PvzpDrawString(&aG, aNew, kMinesNew.mX + kMinesNew.mWidth / 2, kMinesNew.mY + 21, FONT_BRIANNETOD12, aCream, DS_ALIGN_CENTER);
        DrawButton(&aG, kMinesBack, kMinesBack.Contains(aMouseX, aMouseY), false);
        PvzpDrawString(&aG, "BACK TO DAVE", kMinesBack.mX + kMinesBack.mWidth / 2, kMinesBack.mY + 21, FONT_BRIANNETOD12, aCream, DS_ALIGN_CENTER);
    }

    // v4.22: the Whack a Zombie screen
    void DrawWhack(Graphics& aG, int aMouseX, int aMouseY)
    {
        WhackCheckTime();
        Color aCream(255, 240, 210);
        aG.SetColor(Color(20, 20, 40, 245));
        aG.FillRect(-BOARD_OFFSET, 0, BOARD_WIDTH + BOARD_OFFSET, BOARD_HEIGHT);
        int aLeft = 0;   // the screen's left edge (the shop panels use screen spots too)
        int aMid = aLeft + 400;
        int aShakeX = gWhackShake > 0 ? Sexy::Rand(9) - 4 : 0, aShakeY = gWhackShake > 0 ? Sexy::Rand(9) - 4 : 0;
        if (gWhackShake > 0)
            gWhackShake--;
        int aX0 = aMid - WHACK_W * WHACK_PIXEL / 2 + aShakeX, aY0 = 30 + aShakeY;
        bool aFlash = gWhackState == WS_WON || (gWhackShake > 3);
        for (int y = 0; y < WHACK_H; y++)
        {
            const char* aRow = kWhackSprite[y];
            for (int x = 0; x < WHACK_W && aRow[x]; x++)
            {
                Color c = WhackColor(aRow[x]);
                if (c.mAlpha == 0)
                    continue;
                if (aFlash && aRow[x] != 'K')
                    c = Color(std::min(255, c.mRed + 70), std::min(255, c.mGreen + 70), std::min(255, c.mBlue + 70));
                aG.SetColor(c);
                aG.FillRect(aX0 + x * WHACK_PIXEL, aY0 + y * WHACK_PIXEL, WHACK_PIXEL, WHACK_PIXEL);
            }
        }
        PvzpDrawString(&aG, "WHACK A ZOMBIE", aLeft + 120, 50, FONT_HOUSEOFTERROR20, Color(140, 255, 140), DS_ALIGN_CENTER);
        PvzpDrawString(&aG, std::format("{} clicks", WHACK_CLICKS), aLeft + 120, 80, FONT_BRIANNETOD12, aCream, DS_ALIGN_CENTER);
        PvzpDrawString(&aG, std::format("in {} second{}", WHACK_MS / 1000.0, WHACK_MS == 1000 ? "" : "s"), aLeft + 120, 96, FONT_BRIANNETOD12, aCream, DS_ALIGN_CENTER);
        PvzpDrawString(&aG, std::format("Win: +{} sun", MINES_SUN), aLeft + 120, 120, FONT_BRIANNETOD12, Color(255, 230, 90), DS_ALIGN_CENTER);
        if (!Free())
            PvzpDrawString(&aG, std::format("+{} energy", MINES_ENERGY), aLeft + 120, 136, FONT_BRIANNETOD12, Color(120, 200, 255), DS_ALIGN_CENTER);
        // hits and the time left
        PvzpDrawString(&aG, std::format("{} / {}", gWhackHits, WHACK_CLICKS), aLeft + 680, 70, FONT_HOUSEOFTERROR20, Color(255, 230, 160), DS_ALIGN_CENTER);
        float aLeftFrac = gWhackState == WS_GOING ? 1.0f - std::min(1.0f, (NowMs() - gWhackStart) / static_cast<float>(WHACK_MS)) :
            gWhackState == WS_READY ? 1.0f : 0.0f;
        aG.SetColor(Color(60, 60, 60));
        aG.FillRect(aLeft + 610, 90, 140, 16);
        aG.SetColor(aLeftFrac > 0.3f ? Color(90, 220, 90) : Color(230, 80, 60));
        aG.FillRect(aLeft + 610, 90, static_cast<int>(140 * aLeftFrac), 16);
        std::string aLine = gWhackState == WS_WON ? std::string("WHACKED! You win!") :
            gWhackState == WS_LOST ? std::format("Too slow! {} of {}.", gWhackHits, WHACK_CLICKS) :
            gWhackState == WS_GOING ? std::string("CLICK CLICK CLICK!") :
            gWhackWait > 0 ? std::format("Next game in {} s", (gWhackWait + 99) / 100) : std::string("Click the zombie to start!");
        PvzpDrawString(&aG, aLine, aMid, 585 - 50, FONT_HOUSEOFTERROR20,
            gWhackState == WS_WON ? Color(140, 255, 140) : gWhackState == WS_LOST ? Color(255, 120, 100) : aCream, DS_ALIGN_CENTER);
        bool aOver = gWhackState == WS_WON || gWhackState == WS_LOST;
        if (gWhackState == WS_READY || (aOver && NowMs() - gWhackEnd >= 700))
        {
            DrawButton(&aG, kWhackBack, kWhackBack.Contains(aMouseX, aMouseY), false);
            PvzpDrawString(&aG, "BACK TO DAVE", kWhackBack.mX + kWhackBack.mWidth / 2, kWhackBack.mY + 25, FONT_HOUSEOFTERROR16, aCream, DS_ALIGN_CENTER);
        }
    }

    void DrawDave(Board* theBoard, Graphics& aG, int aMouseX, int aMouseY)
    {
        if (gWhackView)
        {
            DrawWhack(aG, aMouseX, aMouseY);   // v4.22
            return;
        }
        if (gMinesView)
        {
            DrawMines(aG, aMouseX, aMouseY);   // v4.20
            return;
        }
        Color aCream(255, 240, 210);
        aG.SetColor(Color(40, 25, 15, 235));
        aG.FillRect(kDave);
        aG.SetColor(Color(230, 170, 60));
        aG.DrawRect(kDave.mX, kDave.mY, kDave.mWidth - 1, kDave.mHeight - 1);
        aG.DrawRect(kDave.mX + 2, kDave.mY + 2, kDave.mWidth - 5, kDave.mHeight - 5);
        int aMid = kDave.mX + kDave.mWidth / 2;
        PvzpDrawString(&aG, "CRAZY DAVE'S SHOP", aMid, kDave.mY + 34, FONT_HOUSEOFTERROR20, Color(255, 210, 110), DS_ALIGN_CENTER);
        PvzpDrawString(&aG, Free() ? std::string("FREE IN SANDBOX (sells for sun)") : std::format("ENERGY: {}", Energy()), aMid, kDave.mY + 58, FONT_BRIANNETOD12, Color(120, 200, 255), DS_ALIGN_CENTER);

        bool aGoldCant = GoldCount() >= MAX_GOLD || Cant(GOLD_COST);
        DrawButton(&aG, kGoldBuy, kGoldBuy.Contains(aMouseX, aMouseY), aGoldCant);
        DrawGoldenSunflower(theBoard, &aG, kGoldBuy.mX + 4, kGoldBuy.mY + 10, 0.7f);
        PvzpDrawString(&aG, "GOLDEN", kGoldBuy.mX + 66, kGoldBuy.mY + 20, FONT_BRIANNETOD12, Color(255, 220, 140), DS_ALIGN_LEFT);
        PvzpDrawString(&aG, "SUNFLOWER", kGoldBuy.mX + 66, kGoldBuy.mY + 35, FONT_BRIANNETOD12, Color(255, 220, 140), DS_ALIGN_LEFT);
        PvzpDrawString(&aG, std::format("cost: {}", GOLD_COST), kGoldBuy.mX + 66, kGoldBuy.mY + 52, FONT_BRIANNETOD12, aGoldCant ? Color(255, 120, 100) : Color(120, 200, 255), DS_ALIGN_LEFT);
        PvzpDrawString(&aG, "worth more in time", kGoldBuy.mX + 66, kGoldBuy.mY + 67, FONT_BRIANNETOD12, aCream, DS_ALIGN_LEFT);

        bool aGiftCant = Cant(GIFT_COST);
        DrawButton(&aG, kGiftBuy, kGiftBuy.Contains(aMouseX, aMouseY), aGiftCant);
        DrawGiftBox(&aG, kGiftBuy.mX + 10, kGiftBuy.mY + 16);
        PvzpDrawString(&aG, "GIFT BOX", kGiftBuy.mX + 66, kGiftBuy.mY + 20, FONT_BRIANNETOD12, Color(255, 220, 140), DS_ALIGN_LEFT);
        PvzpDrawString(&aG, std::format("cost: {}", GIFT_COST), kGiftBuy.mX + 66, kGiftBuy.mY + 37, FONT_BRIANNETOD12, aGiftCant ? Color(255, 120, 100) : Color(120, 200, 255), DS_ALIGN_LEFT);
        PvzpDrawString(&aG, "plants? zombies?", kGiftBuy.mX + 66, kGiftBuy.mY + 54, FONT_BRIANNETOD12, aCream, DS_ALIGN_LEFT);
        PvzpDrawString(&aG, "who knows!", kGiftBuy.mX + 66, kGiftBuy.mY + 69, FONT_BRIANNETOD12, aCream, DS_ALIGN_LEFT);

        bool aOrbCant = Cant(ORB_COST);
        DrawButton(&aG, kOrbBuy, kOrbBuy.Contains(aMouseX, aMouseY), aOrbCant);   // v4.21
        if (ModArt_Get("chrono_orb"))
            ModArt_DrawScaled(&aG, "chrono_orb", static_cast<float>(kOrbBuy.mX + 6), static_cast<float>(kOrbBuy.mY + 2), 0.55f);
        PvzpDrawString(&aG, std::format("CHRONO ORB - cost: {}", ORB_COST), aMid, kOrbBuy.mY + 20, FONT_BRIANNETOD12,
            aOrbCant ? Color(255, 120, 100) : Color(170, 225, 255), DS_ALIGN_CENTER);
        if (gFreeMallet >= 0)
        {
            DrawButton(&aG, kFreeMallet, kFreeMallet.Contains(aMouseX, aMouseY), false);
            PvzpDrawString(&aG, std::format("USE YOUR FREE MALLET (budget {})", gFreeMallet), aMid, kFreeMallet.mY + 19,
                FONT_BRIANNETOD12, Color(255, 230, 160), DS_ALIGN_CENTER);
        }
        PvzpDrawString(&aG, "GOLDEN SUNFLOWERS (click one to sell it)", aMid, kDave.mY + 244, FONT_BRIANNETOD12, aCream, DS_ALIGN_CENTER);
        for (int i = 0; i < MAX_GOLD; i++)
        {
            Rect r = GoldRect(i);
            bool aHave = gGold[i] >= 0;
            aG.SetColor(aHave && r.Contains(aMouseX, aMouseY) ? Color(120, 90, 30) : Color(60, 40, 20));
            aG.FillRect(r);
            aG.SetColor(Color(20, 10, 5));
            aG.DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
            if (!aHave)
                continue;
            DrawGoldenSunflower(theBoard, &aG, r.mX + 4, r.mY + 2, 0.65f);
            PvzpDrawString(&aG, std::to_string(GoldValue(gGold[i])), r.mX + r.mWidth / 2, r.mY + 76, FONT_BRIANNETOD12, Color(255, 230, 90), DS_ALIGN_CENTER);
        }
        PvzpDrawString(&aG, gGiftText, aMid, kDave.mY + 352, FONT_BRIANNETOD12, Color(200, 255, 180), DS_ALIGN_CENTER);
        if (gMinesOwned || Free())
        {
            DrawButton(&aG, kMinesButton, kMinesButton.Contains(aMouseX, aMouseY), false);   // v4.20
            PvzpDrawString(&aG, "PLAY MINESWEEPER", aMid, kMinesButton.mY + 21, FONT_BRIANNETOD12, Color(255, 230, 160), DS_ALIGN_CENTER);
        }
        if (gWhackOwned || Free())
        {
            DrawButton(&aG, kWhackButton, kWhackButton.Contains(aMouseX, aMouseY), gWhackWait > 0);   // v4.22
            std::string aW = gWhackWait > 0 ? std::format("WHACK A ZOMBIE (in {} s)", (gWhackWait + 99) / 100) : std::string("PLAY WHACK A ZOMBIE");
            PvzpDrawString(&aG, aW, aMid, kWhackButton.mY + 21, FONT_BRIANNETOD12, Color(160, 255, 160), DS_ALIGN_CENTER);
        }
        DrawButton(&aG, kDaveClose, kDaveClose.Contains(aMouseX, aMouseY), false);
        PvzpDrawString(&aG, "CLOSE", kDaveClose.mX + kDaveClose.mWidth / 2, kDaveClose.mY + 22, FONT_HOUSEOFTERROR16, aCream, DS_ALIGN_CENTER);
    }
}

void Purgatory_Update(Board* theBoard)
{
    if (!OnLawn(theBoard) || gShop)
        return;
    for (int& g : gGold)
        if (g >= 0)
            g++;   // Golden Sunflowers are worth more the longer the lawn plays
    if (gMinesWait > 0)
        gMinesWait--;   // v4.20
    if (gWhackWait > 0)
        gWhackWait--;   // v4.22
    if (gTrapPendingRow >= 0)
    {
        int aRow = gTrapPendingRow;
        gTrapPendingRow = -1;
        FlyTrapChomp(theBoard, aRow);   // v4.28: the fly trap that went off during the zombies' update
    }
    if (gTrapQuiet > 0)
        gTrapQuiet--;   // v4.24
    if (gTrapAnim > 0)
        gTrapAnim--;
    CherryUpdate(theBoard);   // v5.07
    for (; gPendingOrbs > 0; gPendingOrbs--)
        Chrono_DropPacket(theBoard, SeedType::SEED_CHRONO_ORB);   // v4.21
    for (; gPendingLumos > 0; gPendingLumos--)
        Chrono_DropPacket(theBoard, SeedType::SEED_LUMOS_PEA);
    if (gPendingZombies > 0 && theBoard->mCurrentWave >= 1)
    {
        SpawnGiftZombies(theBoard, gPendingZombies);
        gPendingZombies = 0;
    }
}

bool Purgatory_MouseDown(Board* theBoard, int x, int y, int theClickCount)
{
    if (!OnLawn(theBoard))
        return false;
    LawnApp* aApp = theBoard->mApp;
    if (gMallet)
        return MalletClick(theBoard, x, y, theClickCount);   // the list takes every click until it is closed
    if (!Purgatory_ShopOpen(theBoard))
    {
        // v4.19: Crazy Dave's shop on the lawn; the game keeps going, clicks outside it go to the lawn
        if (gDave && DaveClick(theBoard, x, y, theClickCount))
            return true;
        if (gCarKeys && theClickCount > 0 && kLawnDave.Contains(x, y))
        {
            gDave = !gDave;
            aApp->PlaySample(SOUND_TAP);
            return true;
        }
        if (gCherryOwned && theClickCount > 0 && kLawnCherry.Contains(x, y))
        {
            CherryCall(theBoard, false);   // v5.07: 425 sun, once a round
            return true;
        }
        return false;
    }
    if (gDave)
    {
        DaveClick(theBoard, x, y, theClickCount);
        return true;   // the upgrade shop stays behind it
    }
    if (kDone.Contains(x, y))
    {
        CloseShop(theBoard);
        return true;
    }
    if (gCarKeys && kShopDave.Contains(x, y))
    {
        gDave = true;
        aApp->PlaySample(SOUND_TAP);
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
    if (!OnLawn(theBoard))
        return;
    bool aShop = Purgatory_ShopOpen(theBoard) && theBoard == gShopBoard;
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    int aMouseX = theBoard->mApp->mWidgetManager->mLastMouseX - theBoard->mX;
    int aMouseY = theBoard->mApp->mWidgetManager->mLastMouseY - theBoard->mY;
    Color aCream(255, 240, 210);
    if (gTrapAnim > 0)
        DrawFlyTrap(aG);   // v4.24
    if (!aShop)
    {
        DrawCherryBomber(theBoard, aG);   // v5.07
        if (gCherryOwned)
        {
            bool aDim = gCherryUsed || !theBoard->CanTakeSunMoney(CHERRY_SUN);
            DrawButton(&aG, kLawnCherry, kLawnCherry.Contains(aMouseX, aMouseY) && !aDim, aDim);
            PvzpDrawString(&aG, gCherryState != CB_NONE ? "BOMBS AWAY!" : gCherryUsed ? "CHERRY: NEXT ROUND" : std::format("CHERRY BOMBER: {} SUN", CHERRY_SUN),
                kLawnCherry.mX + kLawnCherry.mWidth / 2, kLawnCherry.mY + 21, FONT_BRIANNETOD12, aCream, DS_ALIGN_CENTER);
        }
        // v4.19: on the lawn, the CRAZY DAVE button once the Car Keys are bought, his shop and a free Mallet's list
        if (gCarKeys)
        {
            DrawButton(&aG, kLawnDave, kLawnDave.Contains(aMouseX, aMouseY) || gDave, false);
            PvzpDrawString(&aG, "CRAZY DAVE", kLawnDave.mX + kLawnDave.mWidth / 2, kLawnDave.mY + 21, FONT_BRIANNETOD12, aCream, DS_ALIGN_CENTER);
        }
        if (gMallet)
            DrawMallet(theBoard, aG, aMouseX, aMouseY);
        else if (gDave)
            DrawDave(theBoard, aG, aMouseX, aMouseY);
        return;
    }
    aG.SetColor(Color(0, 0, 0, 120));
    aG.FillRect(-BOARD_OFFSET, 0, BOARD_WIDTH + BOARD_OFFSET, BOARD_HEIGHT);
    if (gMallet)
    {
        DrawMallet(theBoard, aG, aMouseX, aMouseY);
        return;
    }
    aG.SetColor(Color(35, 15, 25, 240));
    aG.FillRect(kPanel);
    aG.SetColor(Color(200, 90, 60));
    aG.DrawRect(kPanel.mX, kPanel.mY, kPanel.mWidth - 1, kPanel.mHeight - 1);
    aG.DrawRect(kPanel.mX + 2, kPanel.mY + 2, kPanel.mWidth - 5, kPanel.mHeight - 5);
    int aRound = theBoard->mChallenge ? theBoard->mChallenge->mSurvivalStage + 2 : 2;
    PvzpDrawString(&aG, std::format("ZOMBIE PURGATORY - BEFORE ROUND {}", aRound),
        kPanel.mX + kPanel.mWidth / 2, kPanel.mY + 40, FONT_HOUSEOFTERROR20, Color(255, 170, 110), DS_ALIGN_CENTER);
    PvzpDrawString(&aG, std::format("ENERGY: {}   (what you don't spend stays)", Energy()), kPanel.mX + kPanel.mWidth / 2,
        kPanel.mY + 64, FONT_BRIANNETOD12, Color(120, 200, 255), DS_ALIGN_CENTER);

    for (int i = 0; i < NUM_UPGRADES; i++)
    {
        Rect r = UpgradeRect(i);
        bool aBought = UpgradeDone(i);   // v4.22
        bool aCant = !aBought && i != UP_MALLET && i != UP_PACKET && Energy() < UpgradeCost(i);
        DrawButton(&aG, r, r.Contains(aMouseX, aMouseY) && !aBought, aBought || aCant);
        {
            Graphics aIG(aG);   // v4.25: the rows are shorter, so the icons are drawn smaller
            aIG.mTransX += r.mX + 14;
            aIG.mTransY += r.mY + 3;
            aIG.mScaleX = aIG.mScaleY = 0.72f;
            DrawIcon(&aIG, i, 0, 0);
        }
        std::string aName = kUpgrades[i].mName;
        if (i == UP_HEAD_START && gHeadStart >= 1)
            aName = gHeadStart >= 2 ? "HEAD START (30 s)" : "HEAD START II";   // v4.22
        if (i == UP_FLY_TRAP && gFlyTraps > 0)
            aName += std::format(" ({} ready)", gFlyTraps);   // v4.24
        PvzpDrawString(&aG, aName, r.mX + 62, r.mY + 11, FONT_BRIANNETOD12, Color(255, 220, 140), DS_ALIGN_LEFT);
        std::string aCost = aBought ? "BOUGHT" : i == UP_MALLET ? "cost: depends on the zombie" : i == UP_PACKET ? "free: it PAYS you energy" : std::format("cost: {} energy", UpgradeCost(i));
        PvzpDrawString(&aG, aCost, r.mX + 62, r.mY + 22, FONT_BRIANNETOD12, aBought ? Color(140, 255, 140) : aCant ? Color(255, 120, 100) : Color(120, 200, 255), DS_ALIGN_LEFT);
        // the text, on two lines that fit the box
        std::string aText = i == UP_HEAD_START && gHeadStart == 1 ? std::string("Make it +30 s before each round's zombies.") : std::string(kUpgrades[i].mText);
        size_t aCut = std::string::npos;
        while (FONT_BRIANNETOD12->StringWidth(aText.substr(0, aCut)) > r.mWidth - 66)
        {
            size_t aSpace = aText.rfind(' ', aCut == std::string::npos ? aCut : aCut - 1);
            if (aSpace == std::string::npos || aSpace == 0)
                break;
            aCut = aSpace;
        }
        PvzpDrawString(&aG, aText.substr(0, aCut), r.mX + 62, r.mY + 33, FONT_BRIANNETOD12, aCream, DS_ALIGN_LEFT);
        if (aCut != std::string::npos)
            PvzpDrawString(&aG, aText.substr(aCut + 1), r.mX + 62, r.mY + 44, FONT_BRIANNETOD12, aCream, DS_ALIGN_LEFT);
    }
    int aPacks = 0;
    for (int b : gBatteries)
        if (b > 0)
            aPacks++;
    std::string aLine = aPacks ? std::format("Battery packs working: {} (+{} energy next round)", aPacks, aPacks * BATTERY_ENERGY) : "";
    if (gBan != ZombieType::ZOMBIE_INVALID)
        aLine += std::format("{}Smashed for next round: {}", aLine.empty() ? "" : "   ", KindNameOf(gBan));
    if (gBan2 != ZombieType::ZOMBIE_INVALID)
        aLine += std::format("{}Free Mallet: {}", aLine.empty() ? "" : "   ", KindNameOf(gBan2));   // v4.19
    if (gAddKind >= 0)
        aLine += std::format("{}Sold for next round: {} x{}", aLine.empty() ? "" : "   ", PacketName(kPacketKinds[gAddKind].mType), kPacketKinds[gAddKind].mCount);   // v4.25
    PvzpDrawString(&aG, aLine, kPanel.mX + kPanel.mWidth / 2, kDone.mY - 4, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
    if (gCarKeys)
    {
        DrawButton(&aG, kShopDave, kShopDave.Contains(aMouseX, aMouseY), false);   // v4.19
        PvzpDrawString(&aG, "CRAZY DAVE", kShopDave.mX + kShopDave.mWidth / 2, kShopDave.mY + 27, FONT_HOUSEOFTERROR16, aCream, DS_ALIGN_CENTER);
    }
    DrawButton(&aG, kDone, kDone.Contains(aMouseX, aMouseY), false);
    PvzpDrawString(&aG, "DONE - PICK PLANTS", kDone.mX + kDone.mWidth / 2, kDone.mY + 28, FONT_HOUSEOFTERROR16, aCream, DS_ALIGN_CENTER);
    if (gDave)
        DrawDave(theBoard, aG, aMouseX, aMouseY);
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
    if (gHeadStart)
        sLine += std::format(" | +{} s head start", gHeadStart * HEAD_START_TICKS / 100);   // v4.22
    if (gFlyTraps)
        sLine += std::format(" | {} fly trap{}", gFlyTraps, gFlyTraps == 1 ? "" : "s");   // v4.24
    if (gPiggy)
        sLine += " | piggy bank";
    if (int aGold = GoldCount())
        sLine += std::format(" | {} golden", aGold);   // v4.19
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

// v4.19: Crazy Dave's shop (its own save field, so v4.17-4.18 saves still load)
void Purgatory_GetDaveSave(int32_t* theInts)
{
    std::fill(theInts, theInts + PURGATORY_DAVE_SAVE_INTS, 0);
    if (!Purgatory_Active())
        return;
    theInts[0] = 1;
    theInts[1] = (gCarKeys ? 1 : 0) | (gMinesOwned ? 2 : 0) | (gHeadStart << 2) | (gWhackOwned ? 16 : 0) |
        (gPiggy ? 32 : 0) | (std::min(gFlyTraps, MAX_FLY_TRAPS) << 6) | (gSelected ? 256 : 0) |
        (gCherryOwned ? 512 : 0) | (gCherryUsed ? 1024 : 0) | (std::min(7, gCherryState == CB_NONE ? 0 : gCherryShots + static_cast<int>(gCherries.size())) << 11);   // v5.07   // v4.27: 256 Selected Energy   // v4.24: 32 the Piggy Bank, fly traps x64   // v4.20: bit 2 the Minesweeper cartridge, v4.22: Head Start level x4, 16 Whack a Zombie
    for (int i = 0; i < MAX_GOLD; i++)
        theInts[2 + i] = gGold[i];
    theInts[7] = gFreeMallet + 1;
    theInts[8] = gPendingZombies | (std::min(gPendingOrbs, 255) << 8) | (std::min(gPendingLumos, 127) << 16) | ((gAddKind + 1) << 24);   // v4.25: the Zombie Seed Packet's pick   // v4.21: orbs and Lumos Peas too
    theInts[9] = static_cast<int>(gBan2) + 1;
}

void Purgatory_SetDaveSave(const int32_t* theInts)
{
    if (theInts[0] != 1 || !Purgatory_Active())
        return;
    gCarKeys = (theInts[1] & 1) != 0;
    gMinesOwned = (theInts[1] & 2) != 0;
    gHeadStart = std::clamp((theInts[1] >> 2) & 3, 0, 2);   // v4.22
    gWhackOwned = (theInts[1] & 16) != 0;
    gPiggy = (theInts[1] & 32) != 0;   // v4.24
    gSelected = (theInts[1] & 256) != 0;   // v4.27
    gCherryOwned = (theInts[1] & 512) != 0;   // v5.07
    gCherryUsed = (theInts[1] & 1024) != 0;
    CherryReset();
    if (int aShots = std::min((theInts[1] >> 11) & 7, CHERRY_SHOTS))
    {
        gCherryState = CB_IN;   // quit while he was shooting: he drops in again with the cherries he had left
        gCherryShots = aShots;
    }
    gFlyTraps = std::clamp((theInts[1] >> 6) & 3, 0, MAX_FLY_TRAPS);
    for (int i = 0; i < MAX_GOLD; i++)
        gGold[i] = std::max(-1, theInts[2 + i]);
    gFreeMallet = std::max(-1, theInts[7] - 1);
    gPendingZombies = std::clamp(theInts[8] & 255, 0, 20);
    gPendingOrbs = (theInts[8] >> 8) & 255;
    gPendingLumos = (theInts[8] >> 16) & 127;
    gAddKind = std::clamp(((theInts[8] >> 24) & 31) - 1, -1, NUM_PACKET_KINDS - 1);   // v4.25
    gBan2 = theInts[9] > 0 ? static_cast<ZombieType>(theInts[9] - 1) : ZombieType::ZOMBIE_INVALID;
}

// v4.21 (Bubba: "Add this shop stuff for free in sandbox"): the Sandbox ITEMS tab's shop packets
void Purgatory_SandboxItem(Board* theBoard, int theItem)
{
    if (theBoard == nullptr)
        return;
    LawnApp* aApp = theBoard->mApp;
    switch (theItem)
    {
    case PURGATORY_SANDBOX_DAVE:
        gSandboxShop = true;
        gWhackView = false;   // v4.22
        gDave = !gDave;
        gMinesView = false;
        aApp->PlaySample(SOUND_TAP);
        break;
    case PURGATORY_SANDBOX_SUN:
        theBoard->AddSunMoney(SUN_STASH);
        aApp->PlaySample(SOUND_CHIME);
        break;
    case PURGATORY_SANDBOX_MOWERS:
        RepairMowers(theBoard);
        aApp->PlaySample(SOUND_CHIME);
        break;
    case PURGATORY_SANDBOX_FLY_TRAP:   // v4.24: free, and at once, on the lane of the zombie nearest the house
    {
        Zombie* aNear = nullptr;
        for (Zombie* aZombie : theBoard->mZombies)
            if (!aZombie->mDead && !aZombie->mMindControlled && aZombie->mZombieType != ZombieType::ZOMBIE_BOSS &&
                (aNear == nullptr || aZombie->mPosX < aNear->mPosX))
                aNear = aZombie;
        if (aNear == nullptr)
        {
            aApp->PlaySample(SOUND_BUZZER);
            break;
        }
        gSandboxShop = true;   // so Purgatory_Update and Purgatory_Draw run the chomp
        FlyTrapChomp(theBoard, aNear->mRow);
        break;
    }
    case PURGATORY_SANDBOX_CHERRY:   // v5.07: free, as often as you like
        gSandboxShop = true;
        CherryCall(theBoard, true);
        break;
    case PURGATORY_SANDBOX_PLANT_FOOD:
        if (PlantFood_IsActiveOnBoard(theBoard) && theBoard->mPlantFood.mCount < PlantFood_GetMaxSlots(aApp))
        {
            theBoard->mPlantFood.mCount++;
            aApp->PlaySample(SOUND_CHIME);
        }
        else
            aApp->PlaySample(SOUND_BUZZER);
        break;
    default:
        break;
    }
}

void Purgatory_DrawSandboxIcon(Graphics* g, int theItem, float x, float y, float theScale)
{
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    aG.mTransX += x;
    aG.mTransY += y;
    aG.mScaleX = aG.mScaleY = theScale;   // (the icons are drawn shapes, about 40 px)
    int aId = theItem == PURGATORY_SANDBOX_SUN ? UP_SUN : theItem == PURGATORY_SANDBOX_MOWERS ? UP_MOWERS :
        theItem == PURGATORY_SANDBOX_PLANT_FOOD ? UP_PLANT_FOOD : theItem == PURGATORY_SANDBOX_FLY_TRAP ? UP_FLY_TRAP : theItem == PURGATORY_SANDBOX_CHERRY ? UP_CHERRY : UP_CAR_KEYS;
    DrawIcon(&aG, aId, 2, 0);
}
