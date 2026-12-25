// PvZ 1.5 (v4.29, Bubba): Versus. See Versus.h.
#include "Versus.h"
#include "VersusNet.h"
#include "VersusTeams.h"
#include "AutoBattle.h"
#include "Board.h"
#include "Coin.h"
#include "CursorObject.h"
#include "GridItem.h"
#include "Forest.h"
#include "Gods.h"
#include "Moon.h"
#include "Plant.h"
#include "Zombie.h"
#include "Widget/GameButton.h"
#include "Widget/GameSelector.h"
#include "System/ReanimationLawn.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpStringFile.h"
#include "graphics/GLInterface.h"
#include "graphics/Graphics.h"
#include "graphics/MemoryImage.h"
#include "graphics/Font.h"
#include "widget/Widget.h"
#include "widget/WidgetManager.h"
#include <algorithm>
#include <format>
#include <memory>
#include <string>
#include <vector>

using namespace Sexy;

#include "Cheats.h"   // after the namespace, like the other mod files that use its Graphics*
#include "PlantFood.h"

namespace
{
    enum { MODE_SAME_COMPUTER, MODE_VS_COMPUTER, MODE_TWO_COMPUTERS, NUM_MODES };
    enum { RESULT_PLAYING, RESULT_PLANTS, RESULT_ZOMBIES, RESULT_LEFT, RESULT_RIGHT, RESULT_DRAW };

    // ---- the match's settings (kept while the game runs, so PLAY AGAIN and the next match remember them) ----
    int     gMatch = VERSUS_MATCH_PVZ;    // v4.57: who against who
    int     gMode = MODE_SAME_COMPUTER;
    bool    gHumanPlants = true;          // against the computer: which side you play
    int     gLevel = 1;                   // the computer's difficulty, 0..4
    bool    gBansOn = false;
    int     gLength = 1;
    int     gLawn = VERSUS_LAWN_DAY;      // v4.64
    std::vector<SeedType> gBannedSeeds;
    std::vector<int> gBannedZombies;      // Sandbox Zombies-tab entries (Cheats_DeluxeZombieEntries)
    std::vector<int> gPicked;             // v4.32 (Bubba): the zombies the zombie side brings, same numbers
    std::vector<int> gLastPicks;          // what the zombie player chose last time
    std::vector<int> gTeamPicks[2];       // v4.57: the mirror matches: what the left and the right side bring
    std::vector<int> gLastTeamPicks[NUM_VERSUS_MATCHES][2];
    int     gWins[2] = {};                // plants, zombies (v4.57: or left, right): since these settings were started

    const int NUM_DIFFICULTIES = 5;
    const char* const kLevelNames[NUM_DIFFICULTIES] = { "EASY", "NORMAL", "HARD", "EXPERT", "INSANE" };
    // All numbers are first guesses.
    struct Difficulty
    {
        float   mBrains;        // the computer's zombies: how fast brains come in
        float   mThink;         // how long the computer waits between decisions (smaller is faster)
        int     mRandomLane;    // % of zombies sent anywhere instead of at the weakest lane
        int     mBonusSun;      // the computer's plants: extra sun every 10 seconds
        bool    mEmergency;     // the computer's plants: Cherry Bombs and Squashes when a lane is about to fall
    };
    const Difficulty kDifficulty[NUM_DIFFICULTIES] = {
        { 0.65f, 3.0f,  80, 0,  false },
        { 1.0f,  1.6f,  45, 0,  true },
        { 1.35f, 1.0f,  25, 15, true },
        { 1.8f,  0.7f,  10, 35, true },
        { 2.4f,  0.45f, 0,  70, true },
    };
    const int kMinutes[3] = { 3, 5, 8 };
    const char* const kLengthNames[3] = { "SHORT (3 MIN)", "NORMAL (5 MIN)", "LONG (8 MIN)" };

    // v4.64: the lawns
    const char* const kLawnNames[NUM_VERSUS_LAWNS] = { "DAY", "NIGHT", "POOL", "FOG", "ROOF", "MOON", "FOREST" };
    const char* const kLawnInfo[NUM_VERSUS_LAWNS] = {
        "The front lawn. Sun falls from the sky.",
        "No sun from the sky, but mushrooms are awake and Vampire Zombies can come.",
        "6 lanes, and 2 are water. Plants need Lily Pads, and only some zombies can swim.",
        "The pool at night, with fog over the zombies' side.",
        "Plants need Flower Pots, and only lobbed shots get over the slope.",
        "The roof at night. A blood moon makes the zombies fast every minute!",
        "Plants can't see through the bushes. Blow them up!",
    };
    const char* const kTeamLawnInfo[NUM_VERSUS_LAWNS] = {
        "The front lawn.", "Mushrooms and Vampire Zombies can come.", "", "", "", "", "The woods, without the bushes.",
    };
    const int NIGHT_SUN = 250, DAY_SUN = 150;   // what the plants start with; no sun falls at night
    const int NUM_FOREST_BUSHES = 4;
    const int BLOOD_MOON_FIRST = 3000, BLOOD_MOON_EVERY = 6000;   // ticks after the zombies start

    const int NUM_BANS = 3;               // for each side
    const int VERSUS_PREP = 3000;         // 30 s for the plants to get started; the zombies can only raise Graves
    const int GRAVE_COST = 50, MAX_GRAVES = 8, GRAVE_FIRST_COL = 6;
    const int GRAVE_BRAINS = 25, GRAVE_TICKS = 2400;   // about what a Sunflower makes
    const int PLANT_EATEN_BRAINS = 10;
    const float BRAINS_A_TICK = 0.025f;   // 2.5 a second, a bit more as the match goes on

    const int NUM_PICKS = 9;              // v4.32: zombies to bring, plus the Grave everyone has

    struct Card { int mEntry; std::string mName; int mCost; int mRecharge; int mFrom; int mWeight; };   // mFrom: ticks after the prep until it opens
    std::vector<Card> gCards;             // 0 the Grave, then the picked zombies
    const int ENTRY_ZOMBIE = static_cast<int>(ZombieType::ZOMBIE_NORMAL);   // the plain Zombie: can't be banned, so there's always something to send

    // the bigger the price, the longer it recharges and the later it opens
    void MakeCards()
    {
        gCards = { { -1, "Grave", GRAVE_COST, 500, 0, 0 } };
        for (int e : gPicked)
        {
            int c = Cheats_VersusCost(e);
            gCards.push_back({ e, Cheats_ZombieEntryName(e), c, std::min(150 + std::max(0, c - 50) * 7, 6000), std::min(std::max(0, c - 75) * 20, 12000),
                c <= 75 ? 10 : c <= 150 ? 6 : c <= 250 ? 4 : 2 });
        }
    }

    // every zombie that can come to a Versus match and that this profile has unlocked, cheapest first
    std::vector<int> ZombiePool(LawnApp* theApp)
    {
        std::vector<int> aPool;
        for (int e : Cheats_DeluxeZombieEntries())
            if (Cheats_VersusCost(e) > 0 && !Cheats_ZombieEntryLocked(theApp, e))
                aPool.push_back(e);
        std::stable_sort(aPool.begin(), aPool.end(), [](int a, int b) { return Cheats_VersusCost(a) < Cheats_VersusCost(b); });
        return aPool;
    }

    template <class T> bool Has(const std::vector<T>& theList, T theItem) { return std::find(theList.begin(), theList.end(), theItem) != theList.end(); }

    // a mix of cheap, middle and big ones (the computer's, and the RANDOM button)
    std::vector<int> RandomPicks(LawnApp* theApp, const std::vector<int>& theBanned)
    {
        std::vector<int> aPool = ZombiePool(theApp), aPicks = { ENTRY_ZOMBIE };
        std::erase_if(aPool, [&](int e) { return Has(theBanned, e) || e == ENTRY_ZOMBIE; });
        const int kUpTo[] = { 100, 100, 150, 175, 225, 300, 450, 5000 }, kFrom[] = { 0, 0, 100, 100, 150, 175, 250, 400 };
        for (int i = 0; i < NUM_PICKS - 1; i++)
        {
            std::vector<int> aFits;
            for (int e : aPool)
                if (!Has(aPicks, e) && Cheats_VersusCost(e) <= kUpTo[i] && Cheats_VersusCost(e) >= kFrom[i])
                    aFits.push_back(e);
            if (aFits.empty())
                for (int e : aPool)
                    if (!Has(aPicks, e))
                        aFits.push_back(e);
            if (!aFits.empty())
                aPicks.push_back(aFits[Rand(static_cast<int>(aFits.size()))]);
        }
        return aPicks;
    }

    // ---- the match being played (reset at every InitLevel) ----
    struct Grave { int mCol, mRow, mTimer; };
    struct Popup { int mX, mY, mTime; std::string mText; };
    Board*  gBoard = nullptr;
    int     gTick = 0;
    int     gResult = RESULT_PLAYING;
    bool    gCleared = false;
    int     gAction = 0;
    float   gBrains = 0.0f;
    int     gReadyAt[NUM_PICKS + 1] = {}; // tick each card can be used again
    int     gCard = 1;
    int     gLane = 2;
    int     gSent = 0;
    int     gPlantsEaten = 0;
    int     gAIThink = 0;
    int     gAISaveFor = -1;
    std::vector<Grave> gGraves;
    std::vector<Popup> gPopups;
    int     gMouseX = -1, gMouseY = -1;

    bool Teams() { return gMatch != VERSUS_MATCH_PVZ; }

    // v4.64: why a lawn can't be picked, or nullptr if it can
    const char* LawnProblem(LawnApp* theApp, int theLawn)
    {
        if (Teams() && theLawn != VERSUS_LAWN_DAY && theLawn != VERSUS_LAWN_NIGHT && theLawn != VERSUS_LAWN_FOREST)
            return "That lawn is only for Plants vs Zombies.";
        if ((theLawn == VERSUS_LAWN_POOL || theLawn == VERSUS_LAWN_FOG) && !theApp->HasSeedType(SeedType::SEED_LILYPAD))
            return "You need the Lily Pad to play on this lawn.";
        if ((theLawn == VERSUS_LAWN_ROOF || theLawn == VERSUS_LAWN_MOON) && !theApp->HasSeedType(SeedType::SEED_FLOWERPOT))
            return "You need the Flower Pot to play on this lawn.";
        return nullptr;
    }
    bool ZombiesAreHuman() { return gMode != MODE_VS_COMPUTER || !gHumanPlants; }
    bool ZombiesUseMouse() { return gMode == MODE_VS_COMPUTER && !gHumanPlants; }
    int  SendTicks() { return kMinutes[gLength] * 6000; }
    int  MatchEnd() { return VERSUS_PREP + SendTicks(); }
    int  NumRows(Board* theBoard) { return theBoard->StageHas6Rows() ? 6 : 5; }
    int  NumCards() { return static_cast<int>(gCards.size()); }
    // v4.64: lanes are 85 tall on the pool and the roof, and the roof's left half slopes
    int  LaneHeight(Board* theBoard) { return theBoard->StageHas6Rows() || theBoard->StageHasRoof() ? 85 : 100; }
    int  LaneAt(Board* theBoard, int x, int y) { return std::clamp(theBoard->PixelToGridY(std::clamp(x, 40, 759), y), 0, NumRows(theBoard) - 1); }
    bool CardOpen(int i) { return i == 0 || gTick >= VERSUS_PREP + gCards[i].mFrom; }

    bool PlantCanBeBanned(LawnApp* theApp, SeedType s)
    {
        // Sunflowers can't be banned, so the plants always have a way to get sun
        // v4.64: nor what the lawn can't be planted without
        if ((s == SeedType::SEED_LILYPAD && Versus_LawnHasPool()) || (s == SeedType::SEED_FLOWERPOT && Versus_LawnHasRoof()))
            return false;
        return s != SeedType::SEED_SUNFLOWER && s != SeedType::SEED_IMITATER && !Gods_IsGod(s) && theApp->HasSeedType(s);
    }

    std::string Clock(int theTicks)
    {
        int s = (theTicks + 99) / 100;
        return std::format("{}:{:02}", s / 60, s % 60);
    }

    const int BAR_Y = 560;
    Rect CardRect(int i)  { return Rect(88 + i * 64, BAR_Y, 62, 40); }

    // ---- the zombies' side ------------------------------------------------------------------------------------
    int NumGraves(Board* theBoard)
    {
        int n = 0;
        for (const Grave& v : gGraves)
            if (theBoard->GetGraveStoneAt(v.mCol, v.mRow))
                n++;
        return n;
    }

    // the zombie side's right-most free square in the lane, then any other lane if theAnyLane
    bool FindGraveSpot(Board* theBoard, int theLane, bool theAnyLane, int& theCol, int& theRow)
    {
        int aRows = NumRows(theBoard);
        for (int i = 0; i < (theAnyLane ? aRows : 1); i++)
        {
            int r = (theLane + i) % aRows;
            for (int c = 8; c >= GRAVE_FIRST_COL; c--)
                if (theBoard->CanAddGraveStoneAt(c, r) && Forest_BushAt(theBoard, c, r) == nullptr && theBoard->GetTopPlantAt(c, r, PlantPriority::TOPPLANT_ANY) == nullptr)
                {
                    theCol = c;
                    theRow = r;
                    return true;
                }
        }
        return false;
    }

    // Why a card can't be used, or nullptr if it can
    const char* CardProblem(Board* theBoard, int i)
    {
        if (gTick >= MatchEnd())
            return "Time is up, no more zombies!";
        if (i != 0 && gTick < VERSUS_PREP)
            return "The zombies can only raise Graves until the match starts!";
        if (!CardOpen(i))
            return "That zombie isn't ready to come yet!";
        if (gTick < gReadyAt[i])
            return "That one is still recharging!";
        if (gBrains < gCards[i].mCost)
            return "Not enough brains!";
        if (i == 0 && NumGraves(theBoard) >= MAX_GRAVES)
            return "That's all the Graves you can have!";
        return nullptr;
    }

    bool UseCard(Board* theBoard, int i, int theLane, bool theAnyLane)
    {
        if (i == 0)
        {
            int aCol, aRow;
            if (!FindGraveSpot(theBoard, theLane, theAnyLane, aCol, aRow))
                return false;
            theBoard->AddAGraveStone(aCol, aRow);
            theBoard->mApp->PlayFoley(FoleyType::FOLEY_DIRT_RISE);
            gGraves.push_back({ aCol, aRow, GRAVE_TICKS / 2 });
        }
        else
        {
            if (!Cheats_EntryCanGoInRow(theBoard, gCards[i].mEntry, theLane) || Cheats_SpawnZombieEntry(theBoard, gCards[i].mEntry, theLane, 800.0f) == nullptr)
                return false;
            gSent++;
        }
        gBrains -= gCards[i].mCost;
        gReadyAt[i] = gTick + gCards[i].mRecharge;
        return true;
    }

    void HumanSend(Board* theBoard)
    {
        if (gResult != RESULT_PLAYING)
            return;
        const char* aProblem = CardProblem(theBoard, gCard);
        if (aProblem == nullptr && !UseCard(theBoard, gCard, gLane, false))
            aProblem = gCard == 0 ? "No room for a Grave in that lane!" : Cheats_EntryCanGoInRow(theBoard, gCards[gCard].mEntry, gLane) ? "No room for more zombies!" :
                theBoard->mPlantRow[gLane] == PlantRowType::PLANTROW_POOL ? "That zombie can't swim! Pick a land lane." : "That zombie only goes in the water!";   // v4.64
        if (aProblem)
        {
            theBoard->mApp->PlaySample(SOUND_BUZZER);
            theBoard->DisplayAdvice(aProblem, MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
            return;
        }
        if (gCard != 0)
            theBoard->mApp->PlaySample(SOUND_TAP);
    }

    // a click by the player who sends zombies with the mouse (v4.33: also one that came from the other computer)
    void ZombieClick(Board* theBoard, int x, int y)
    {
        for (int i = 0; i < NumCards(); i++)
            if (CardRect(i).Contains(x, y))
            {
                gCard = i;
                theBoard->mApp->PlaySample(SOUND_TAP);
                return;
            }
        if (y >= 80 && y < BAR_Y)
        {
            gLane = LaneAt(theBoard, x, y);
            HumanSend(theBoard);
        }
    }

    void ZombieKey(Board* theBoard, int theKey)
    {
        int aRows = NumRows(theBoard);
        if (theKey == VersusNet::KEY_UP || theKey == VersusNet::KEY_DOWN)
            gLane = (gLane + (theKey == VersusNet::KEY_UP ? aRows - 1 : 1)) % aRows;
        else if (theKey == VersusNet::KEY_LEFT || theKey == VersusNet::KEY_RIGHT)
            gCard = (gCard + (theKey == VersusNet::KEY_LEFT ? NumCards() - 1 : 1)) % NumCards();
        else if (theKey == VersusNet::KEY_SEND)
            HumanSend(theBoard);
    }

    // v4.33: what the player on the other computer did
    void UpdateRemote(Board* theBoard)
    {
        if (gMode != MODE_TWO_COMPUTERS)
            return;
        VersusNet::Input v;
        while (VersusNet::PopInput(v))
        {
            if (Teams())
            {
                // v4.57: the other computer plays the right side
                if (gResult != RESULT_PLAYING)
                    continue;
                if (v.mType == VersusNet::INPUT_CLICK)
                    VersusTeams_Click(theBoard, TEAM_RIGHT, v.mX, v.mY);
                else if (v.mType == VersusNet::INPUT_KEY)
                    VersusTeams_Key(theBoard, v.mX);
                else if (v.mType == VersusNet::INPUT_MOVE)
                    VersusTeams_Hover(theBoard, TEAM_RIGHT, v.mX, v.mY);
                continue;
            }
            if (v.mType == VersusNet::INPUT_CLICK)
                ZombieClick(theBoard, v.mX, v.mY);
            else if (v.mType == VersusNet::INPUT_KEY)
                ZombieKey(theBoard, v.mX);
            else if (v.mType == VersusNet::INPUT_MOVE && v.mY >= 80 && v.mY < BAR_Y)
                gLane = LaneAt(theBoard, v.mX, v.mY);
        }
        if (VersusNet::GetState() != VersusNet::NET_HOST_CONNECTED)
        {
            // they left (or the Wi-Fi did): the computer takes over the zombies
            VersusNet::Stop();
            gMode = MODE_VS_COMPUTER;
            gHumanPlants = true;
            if (Teams())
                VersusTeams_ComputerTakesOver();
            theBoard->DisplayAdvice(Teams() ? "The other player left! The computer plays their side now." : "The other player left! The computer plays the zombies now.", MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
        }
    }

    int KeyFor(KeyCode theKey)
    {
        switch (theKey)
        {
        case KeyCode::KEYCODE_UP:     return VersusNet::KEY_UP;
        case KeyCode::KEYCODE_DOWN:   return VersusNet::KEY_DOWN;
        case KeyCode::KEYCODE_LEFT:   return VersusNet::KEY_LEFT;
        case KeyCode::KEYCODE_RIGHT:  return VersusNet::KEY_RIGHT;
        case KeyCode::KEYCODE_RETURN: return VersusNet::KEY_SEND;
        default:                      return -1;
        }
    }

    // the host: sends the finished picture on, about 20 times a second
    void SendScreen()
    {
        // clicks made while the plants are being chosen or the game is paused don't count later
        LawnApp* aApp = gLawnApp;
        if (aApp && aApp->mBoard && Versus_Active() && (aApp->mGameScene != GameScenes::SCENE_PLAYING || aApp->mBoard->mPaused))
            for (VersusNet::Input v; VersusNet::PopInput(v);) {}
        if (!VersusNet::WantsFrame())
            return;
        GLint v[4] = {};
        glGetIntegerv(GL_VIEWPORT, v);   // the game's part of the window, without black bars
        if (v[2] <= 0 || v[3] <= 0 || v[2] > 8192 || v[3] > 8192)
            return;
        std::vector<uint8_t> aPixels(static_cast<size_t>(v[2]) * v[3] * 4);
        glReadPixels(v[0], v[1], v[2], v[3], GL_RGBA, GL_UNSIGNED_BYTE, aPixels.data());
        VersusNet::PushFrame(std::move(aPixels), v[2], v[3]);
    }

    void UpdateBrains(Board* theBoard)
    {
        float aRate = ZombiesAreHuman() ? 1.0f : kDifficulty[gLevel].mBrains;
        if (gTick < MatchEnd())
            gBrains += (BRAINS_A_TICK + 0.0000015f * gTick) * aRate;
        if (theBoard->mPlantsEaten > gPlantsEaten)
            gBrains += static_cast<float>((theBoard->mPlantsEaten - gPlantsEaten) * PLANT_EATEN_BRAINS);
        gPlantsEaten = theBoard->mPlantsEaten;

        std::erase_if(gGraves, [&](const Grave& v) { return theBoard->GetGraveStoneAt(v.mCol, v.mRow) == nullptr; });   // a Grave Buster ate it
        for (Grave& v : gGraves)
        {
            if (gTick >= MatchEnd() || --v.mTimer > 0)
                continue;
            v.mTimer = GRAVE_TICKS;
            gBrains += GRAVE_BRAINS * aRate;
            if (ZombiesAreHuman())
                gPopups.push_back({ theBoard->GridToPixelX(v.mCol, v.mRow) + 40, theBoard->GridToPixelY(v.mCol, v.mRow) + 30, 90, std::format("+{}", GRAVE_BRAINS) });
        }
        for (Popup& v : gPopups)
            v.mTime--;
        std::erase_if(gPopups, [](const Popup& v) { return v.mTime <= 0; });
    }

    void UpdateZombieAI(Board* theBoard)
    {
        const Difficulty& aLevel = kDifficulty[gLevel];
        if (gTick >= MatchEnd() || --gAIThink > 0)
            return;
        gAIThink = static_cast<int>((60 + Rand(90)) * aLevel.mThink);
        // Graves first, then more as the match goes on; none near the end, they wouldn't pay for themselves
        int aWant = std::min(MAX_GRAVES, 2 + gLevel / 2 + gTick / 5000);
        if (gTick < MatchEnd() - 6000 && NumGraves(theBoard) < aWant && (gTick < VERSUS_PREP || Rand(3) == 0) &&
            CardProblem(theBoard, 0) == nullptr && UseCard(theBoard, 0, Rand(NumRows(theBoard)), true))
            return;
        if (gTick < VERSUS_PREP)
            return;
        if (gAISaveFor < 0)
        {
            int aTotal = 0;
            for (int i = 1; i < NumCards(); i++)
                if (CardOpen(i))
                    aTotal += gCards[i].mWeight;
            int aRoll = Rand(std::max(1, aTotal));
            gAISaveFor = 1;
            for (int i = 1; i < NumCards(); i++)
                if (CardOpen(i) && (aRoll -= gCards[i].mWeight) < 0)
                {
                    gAISaveFor = i;
                    break;
                }
        }
        int aLane = AutoBattle_WeakRow(theBoard, aLevel.mRandomLane);
        if (!Cheats_EntryCanGoInRow(theBoard, gCards[gAISaveFor].mEntry, aLane))
        {
            // v4.64: it can't swim (or only swims): any lane it can be in
            std::vector<int> aLanes;
            for (int r = 0; r < NumRows(theBoard); r++)
                if (Cheats_EntryCanGoInRow(theBoard, gCards[gAISaveFor].mEntry, r))
                    aLanes.push_back(r);
            if (!aLanes.empty())
                aLane = aLanes[Rand(static_cast<int>(aLanes.size()))];
        }
        if (CardProblem(theBoard, gAISaveFor) == nullptr && UseCard(theBoard, gAISaveFor, aLane, false))
            gAISaveFor = -1;
        else if (gTick < gReadyAt[gAISaveFor])
            gAISaveFor = -1;   // recharging: think of something else
    }

    bool AnyEnemyZombie(Board* theBoard)
    {
        for (Zombie* z : theBoard->mZombies)
            if (!z->mDead && !z->IsDeadOrDying() && !z->mMindControlled)
                return true;
        return false;
    }

    void Finish(Board* theBoard, int theResult)
    {
        if (gResult != RESULT_PLAYING)
            return;
        gResult = theResult;
        bool aFirst = theResult == RESULT_PLANTS || theResult == RESULT_LEFT;
        if (theResult != RESULT_DRAW)
            gWins[aFirst ? 0 : 1]++;
        bool aHumanWon = gMode != MODE_VS_COMPUTER || (Teams() ? aFirst : gHumanPlants == aFirst);
        theBoard->mApp->PlaySample(aHumanWon ? SOUND_WINMUSIC : SOUND_LOSEMUSIC);
        if (theBoard->mCursorObject->mCursorType != CursorType::CURSOR_TYPE_NORMAL)
        {
            theBoard->RefreshSeedPacketFromCursor();
            theBoard->ClearCursor();
        }
    }

    // ---- drawing ----------------------------------------------------------------------------------------------
    Rect PanelRect()      { return Rect(180, 165, 440, 250); }
    Rect AgainRect()      { return Rect(210, 352, 180, 46); }
    Rect MenuRect()       { return Rect(410, 352, 180, 46); }

    void DrawBox(Graphics* g, const Rect& r, const std::string& theText, bool theOver, bool theOn = false, bool theGray = false)
    {
        g->SetColor(theGray ? Color(80, 72, 62) : theOn ? Color(60, 130, 50) : theOver ? Color(170, 115, 60) : Color(130, 85, 40));
        g->FillRect(r);
        g->SetColor(theOn ? Color(255, 235, 120) : Color(60, 35, 15));
        g->DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
        g->DrawRect(r.mX + 1, r.mY + 1, r.mWidth - 3, r.mHeight - 3);
        if (!theText.empty())
            PvzpDrawString(g, theText, r.mX + r.mWidth / 2, r.mY + r.mHeight / 2 + 7, FONT_HOUSEOFTERROR16, theGray ? Color(170, 160, 145) : Color(255, 240, 200), DS_ALIGN_CENTER);
    }

    void DrawShadowed(Graphics* g, const std::string& theText, int x, int y, decltype(FONT_HOUSEOFTERROR16) theFont, const Color& theColor)
    {
        PvzpDrawString(g, theText, x + 1, y + 1, theFont, Color(0, 0, 0, 190), DS_ALIGN_CENTER);
        PvzpDrawString(g, theText, x, y, theFont, theColor, DS_ALIGN_CENTER);
    }

    // a card's picture: the zombie, or a little drawn gravestone
    void DrawCardPicture(LawnApp* theApp, Graphics* g, int i, const Rect& r, float theScale)
    {
        Graphics aG(*g);
        aG.ClipRect(r.mX + 2, r.mY + 2, r.mWidth - 4, r.mHeight - 4);
        if (i == 0)
        {
            int cx = r.mX + r.mWidth / 2, h = static_cast<int>(110 * theScale), w = static_cast<int>(84 * theScale);
            aG.SetColor(Color(110, 110, 120));
            aG.FillRect(cx - w / 2, r.mY + 8, w, h);
            aG.FillRect(cx - w / 2 + 3, r.mY + 5, w - 6, 3);
            aG.SetColor(Color(70, 70, 80));
            aG.FillRect(cx - w / 2 + 4, r.mY + 13, w - 8, 2);
            aG.FillRect(cx - w / 2 + 4, r.mY + 18, w - 8, 2);
            return;
        }
        if (theApp->mReanimatorCache)
            Cheats_DrawZombieEntryIcon(&aG, theApp, gCards[i].mEntry, r.mX + (r.mWidth - 40) / 2.0f, r.mY + 1.0f, 40.0f);
    }

    void DrawZombieBar(Board* theBoard, Graphics* g)
    {
        // the lane the next zombie goes to
        int aY = theBoard->GridToPixelY(8, gLane), aHeight = LaneHeight(theBoard);
        int aLeft = theBoard->StageHasRoof() ? 440 : 40;   // only the flat half of a roof
        g->SetColor(Color(190, 60, 220, 34));
        g->FillRect(aLeft, aY, 760 - aLeft, aHeight - 2);
        g->SetColor(Color(190, 60, 220, 210));
        for (int i = 0; i < 22; i++)
            g->FillRect(758 + i, aY + aHeight / 2 - i, 1, i * 2 + 1);
        g->FillRect(780, aY + aHeight / 2 - 10, 16, 20);

        g->SetColor(Color(25, 18, 32, 225));
        g->FillRect(0, BAR_Y - 2, 800, 42);
        PvzpDrawString(g, "BRAINS", 44, BAR_Y + 13, FONT_BRIANNETOD12, Color(255, 180, 210), DS_ALIGN_CENTER);
        PvzpDrawString(g, std::format("{}", static_cast<int>(gBrains)), 44, BAR_Y + 34, FONT_HOUSEOFTERROR20, Color(255, 215, 230), DS_ALIGN_CENTER);
        for (int i = 0; i < NumCards(); i++)
        {
            Rect r = CardRect(i);
            bool aCanUse = CardProblem(theBoard, i) == nullptr;
            g->SetColor(i == gCard ? Color(120, 70, 140) : Color(70, 60, 80));
            g->FillRect(r);
            DrawCardPicture(theBoard->mApp, g, i, r, 0.24f);
            if (!aCanUse)
            {
                g->SetColor(Color(0, 0, 0, 120));
                g->FillRect(r);
            }
            // recharging, or not open yet: a cover that shrinks
            int aWait = gReadyAt[i] - gTick, aFull = gCards[i].mRecharge;
            if (!CardOpen(i))
            {
                aWait = VERSUS_PREP + gCards[i].mFrom - gTick;
                aFull = VERSUS_PREP + gCards[i].mFrom;
            }
            if (aWait > 0)
            {
                g->SetColor(Color(0, 0, 0, 130));
                g->FillRect(r.mX, r.mY, r.mWidth, std::min(r.mHeight, r.mHeight * aWait / std::max(1, aFull) + 1));
            }
            PvzpDrawString(g, std::format("{}", gCards[i].mCost), r.mX + r.mWidth / 2 + 1, r.mY + 38, FONT_BRIANNETOD12, Color(0, 0, 0), DS_ALIGN_CENTER);
            PvzpDrawString(g, std::format("{}", gCards[i].mCost), r.mX + r.mWidth / 2, r.mY + 37, FONT_BRIANNETOD12, gBrains >= gCards[i].mCost ? Color(255, 255, 255) : Color(255, 130, 120), DS_ALIGN_CENTER);
            g->SetColor(i == gCard ? Color(255, 230, 110) : Color(30, 25, 35));
            g->DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
            if (i == gCard)
                g->DrawRect(r.mX + 1, r.mY + 1, r.mWidth - 3, r.mHeight - 3);
        }
        DrawShadowed(g, gCards[gCard].mName, std::clamp(CardRect(gCard).mX + 31, 80, 720), BAR_Y - 7, FONT_BRIANNETOD12, Color(255, 235, 150));

        for (const Popup& v : gPopups)
            DrawShadowed(g, v.mText, v.mX, v.mY - (90 - v.mTime) / 3, FONT_HOUSEOFTERROR16, Color(255, 170, 210));
    }

    void DrawClock(Graphics* g)
    {
        bool aPrep = gTick < VERSUS_PREP, aOver = gTick >= MatchEnd();
        std::string aTime = aPrep ? Clock(VERSUS_PREP - gTick) : aOver ? "0:00" : Clock(MatchEnd() - gTick);
        Color aColor = aPrep ? Color(170, 230, 255) : aOver ? Color(255, 130, 110) : Color(255, 230, 130);
        if (ZombiesAreHuman())
        {
            PvzpDrawString(g, aPrep ? "STARTS" : aOver ? "LAST" : "TIME", 770, BAR_Y + 13, FONT_BRIANNETOD12, aColor, DS_ALIGN_CENTER);
            PvzpDrawString(g, aTime, 770, BAR_Y + 34, FONT_HOUSEOFTERROR16, aColor, DS_ALIGN_CENTER);
        }
        else
        {
            std::string aText = aPrep ? std::format("Zombies start in {}", aTime) : aOver ? "Time is up! Beat the last zombies!" : std::format("Hold the lawn for {}", aTime);
            DrawShadowed(g, std::format("{}   ({})", aText, kLevelNames[gLevel]), 400, 594, FONT_HOUSEOFTERROR16, aColor);
        }
    }

    void DrawResult(Graphics* g)
    {
        if (gResult == RESULT_PLAYING)
            return;
        Rect aPanel = PanelRect();
        bool aPlants = gResult == RESULT_PLANTS || gResult == RESULT_LEFT;   // the side on the left
        bool aGreen = gMatch == VERSUS_MATCH_ZVZ ? gResult == RESULT_RIGHT : aPlants;   // the hypnotized side is purple
        g->SetColor(Color(0, 0, 0, 120));
        g->FillRect(0, 0, 800, 600);
        g->SetColor(aGreen ? Color(45, 85, 35) : Color(70, 40, 80));
        g->FillRect(aPanel);
        g->SetColor(Color(25, 20, 15));
        g->DrawRect(aPanel.mX, aPanel.mY, aPanel.mWidth - 1, aPanel.mHeight - 1);
        g->DrawRect(aPanel.mX + 2, aPanel.mY + 2, aPanel.mWidth - 5, aPanel.mHeight - 5);
        const char* aTitle = gResult == RESULT_DRAW ? "IT'S A TIE!" : gResult == RESULT_LEFT ? "THE LEFT SIDE WINS!" : gResult == RESULT_RIGHT ? "THE RIGHT SIDE WINS!" :
            aPlants ? "PLANTS WIN!" : "ZOMBIES WIN!";
        DrawShadowed(g, aTitle, 400, aPanel.mY + 50, FONT_HOUSEOFTERROR28, aGreen ? Color(150, 255, 120) : Color(235, 150, 255));
        std::string aLine = Teams() ? "Good match!" : aPlants ? "The lawn held until the end!" : "The zombies ate your brains!";
        if (gMode == MODE_VS_COMPUTER)
            aLine = gResult == RESULT_DRAW ? std::format("You tied with the {} computer!", kLevelNames[gLevel]) :
                std::format("{} the {} computer!", (Teams() || gHumanPlants) == aPlants ? "You beat" : "You lost to", kLevelNames[gLevel]);
        PvzpDrawString(g, aLine, 400, aPanel.mY + 88, FONT_BRIANNETOD16, Color(255, 240, 200), DS_ALIGN_CENTER);
        PvzpDrawString(g, Teams() ? VersusTeams_ResultLine() : std::format("Zombies sent: {}      Plants eaten: {}", gSent, gPlantsEaten), 400, aPanel.mY + 116, FONT_BRIANNETOD12, Color(255, 230, 180), DS_ALIGN_CENTER);
        PvzpDrawString(g, Teams() ? std::format("Matches won:   Left {}   Right {}", gWins[0], gWins[1]) : std::format("Matches won:   Plants {}   Zombies {}", gWins[0], gWins[1]), 400, aPanel.mY + 150, FONT_HOUSEOFTERROR16, Color(255, 225, 120), DS_ALIGN_CENTER);
        DrawBox(g, AgainRect(), "PLAY AGAIN", AgainRect().Contains(gMouseX, gMouseY));
        DrawBox(g, MenuRect(), "MENU", MenuRect().Contains(gMouseX, gMouseY));
    }
}

bool Versus_Active()
{
    return Cheats_IsVersus();
}

int Versus_Lawn() { return gLawn; }
bool Versus_LawnIsNight() { return gLawn == VERSUS_LAWN_NIGHT || gLawn == VERSUS_LAWN_FOG || gLawn == VERSUS_LAWN_MOON; }
bool Versus_LawnHasPool() { return gLawn == VERSUS_LAWN_POOL || gLawn == VERSUS_LAWN_FOG; }
bool Versus_LawnHasRoof() { return gLawn == VERSUS_LAWN_ROOF || gLawn == VERSUS_LAWN_MOON; }
bool Versus_IsOnLawn(int theLawn) { return Versus_Active() && gLawn == theLawn; }

int Versus_Background()
{
    static const BackgroundType kBackgrounds[NUM_VERSUS_LAWNS] = { BackgroundType::BACKGROUND_1_DAY, BackgroundType::BACKGROUND_2_NIGHT,
        BackgroundType::BACKGROUND_3_POOL, BackgroundType::BACKGROUND_4_FOG, BackgroundType::BACKGROUND_5_ROOF, BackgroundType::BACKGROUND_6_BOSS,
        BackgroundType::BACKGROUND_1_DAY };   // the Forest's picture is drawn over the day lawn
    return static_cast<int>(kBackgrounds[gLawn]);
}

bool Versus_IsTeams()
{
    return Versus_Active() && Teams();
}

bool Versus_PlantsAreHuman()
{
    return !Teams() && (gMode != MODE_VS_COMPUTER || gHumanPlants);   // v4.57: the mirror matches have their own cards, no seed bank
}

bool Versus_SeedBanned(SeedType theSeed)
{
    return Versus_Active() && !Teams() && std::find(gBannedSeeds.begin(), gBannedSeeds.end(), theSeed) != gBannedSeeds.end();
}

void Versus_Reset(Board* theBoard)
{
    gBoard = Versus_Active() ? theBoard : nullptr;
    gTick = 0;
    gResult = RESULT_PLAYING;
    gCleared = false;
    gAction = 0;
    gBrains = 100.0f;
    std::fill(std::begin(gReadyAt), std::end(gReadyAt), 0);
    gCard = 0;
    gLane = 2;
    gSent = 0;
    gPlantsEaten = 0;
    gAIThink = 200;
    gAISaveFor = -1;
    gGraves.clear();
    gPopups.clear();
    MakeCards();
    if (gBoard)
        theBoard->mSunMoney = Versus_LawnIsNight() ? NIGHT_SUN : DAY_SUN;
    if (gBoard && !Teams() && gLawn == VERSUS_LAWN_FOREST)
    {
        // v4.64: a bush in columns 5-7 of all lanes but one
        int aSkip = Rand(5);
        for (int i = 1; i <= NUM_FOREST_BUSHES; i++)
            Forest_AddBush(theBoard, 4 + Rand(3), (aSkip + i) % 5);
    }
    VersusTeamsSetup aTeams;
    if (gBoard && Teams())
    {
        const Difficulty& aLevel = kDifficulty[gLevel];
        aTeams = { gMatch, { gTeamPicks[0], gTeamPicks[1] }, gMode != MODE_VS_COMPUTER, SendTicks(),
            aLevel.mBrains, aLevel.mThink, aLevel.mRandomLane, aLevel.mBonusSun };
    }
    VersusTeams_Reset(theBoard, aTeams);
}

void Versus_Update(Board* theBoard)
{
    if (!Versus_Active() || theBoard != gBoard || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    if (gResult != RESULT_PLAYING)
    {
        if (!gCleared)
            for (Zombie* z : theBoard->mZombies)
                if (!z->mDead)
                    z->DieNoLoot();
        gCleared = true;
        UpdateRemote(theBoard);
        return;
    }
    UpdateRemote(theBoard);
    gTick++;
    if (Teams())
    {
        int aWinner = VersusTeams_Update(theBoard);
        if (aWinner != TEAM_PLAYING)
            Finish(theBoard, aWinner == TEAM_LEFT ? RESULT_LEFT : aWinner == TEAM_RIGHT ? RESULT_RIGHT : RESULT_DRAW);
        return;
    }
    if (gTick == 1 && ZombiesAreHuman())
        theBoard->DisplayAdvice(ZombiesUseMouse() ? "Click a card at the bottom, then click a lane. Graves make brains!" :
            gMode == MODE_TWO_COMPUTERS ? "Zombie player: click a card, then a lane. Graves make brains!" :
            "Zombie player: left/right picks, up/down picks the lane, Enter sends!", MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
    if (gTick == VERSUS_PREP)
    {
        theBoard->mApp->PlaySample(SOUND_AWOOGA);
        theBoard->DisplayAdvice("The zombies are coming!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        if (gCard == 0 && NumCards() > 1)
            gCard = 1;
    }
    if (gTick == MatchEnd() - 3000)
        theBoard->DisplayAdvice("30 seconds left!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    if (gTick == MatchEnd())
    {
        theBoard->mApp->PlaySample(SOUND_FINALWAVE);
        theBoard->DisplayAdvice("Time is up! If the last zombies fall, the plants win!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    }

    if (gLawn == VERSUS_LAWN_MOON && gTick < MatchEnd() && gTick >= VERSUS_PREP + BLOOD_MOON_FIRST && (gTick - VERSUS_PREP - BLOOD_MOON_FIRST) % BLOOD_MOON_EVERY == 0)
        Moon_Rise(theBoard);   // v4.64

    UpdateBrains(theBoard);
    if (!ZombiesAreHuman())
        UpdateZombieAI(theBoard);
    if (!Versus_PlantsAreHuman())
    {
        const Difficulty& aLevel = kDifficulty[gLevel];
        if (gTick % 1000 == 0)
            theBoard->mSunMoney += aLevel.mBonusSun;
        AutoBattle_PlantStep(theBoard, gTick, aLevel.mThink, aLevel.mEmergency);
    }
    // v4.32: a minute after time is up the plants win anyway, so one stuck zombie can't keep the match going
    if (gTick >= MatchEnd() && (!AnyEnemyZombie(theBoard) || gTick >= MatchEnd() + 6000))
        Finish(theBoard, RESULT_PLANTS);
}

bool Versus_ZombiesWon(Board* theBoard, Zombie* theZombie)
{
    if (!Versus_Active() || theBoard != gBoard)
        return false;
    if (theZombie == nullptr || theZombie->mMindControlled)
        return true;
    theZombie->DieNoLoot();
    if (Teams())
        return true;   // Zombies vs Zombies counts them itself, before they get this far
    Finish(theBoard, RESULT_ZOMBIES);
    return true;
}

int Versus_TakeAction()
{
    int a = gAction;
    gAction = 0;
    return a;
}

bool Versus_MouseDown(Board* theBoard, int x, int y, int theClickCount)
{
    if (!Versus_Active() || theBoard != gBoard || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return false;
    if (theBoard->mMenuButton->IsMouseOver())
        return false;
    if (gResult != RESULT_PLAYING)
    {
        if (theClickCount > 0 && AgainRect().Contains(x, y))
        {
            theBoard->mApp->PlaySample(SOUND_GRAVEBUTTON);
            gAction = 1;
        }
        else if (theClickCount > 0 && MenuRect().Contains(x, y))
        {
            theBoard->mApp->PlaySample(SOUND_TAP);
            gAction = 2;
        }
        return true;
    }
    if (!ZombiesUseMouse() && !Teams())
        return false;   // the mouse is the plants'
    if (theClickCount <= 0)
        return true;
    if (Cheats_ClickSpeedButton(theBoard, x, y))
        return true;
    if (Teams())
    {
        VersusTeams_Click(theBoard, TEAM_LEFT, x, y);
        return true;
    }
    ZombieClick(theBoard, x, y);
    return true;
}

bool Versus_KeyDown(Board* theBoard, KeyCode theKey)
{
    if (!Versus_Active() || theBoard != gBoard || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING ||
        theBoard->mPaused || theBoard->mApp->GetDialogCount() > 0 || (Teams() ? gMode == MODE_VS_COMPUTER : !ZombiesAreHuman()) ||
        gMode == MODE_TWO_COMPUTERS || KeyFor(theKey) < 0)   // v4.33: on Two Computers the zombies' keys are the other player's
        return false;
    if (Teams())
    {
        if (gResult == RESULT_PLAYING)
            VersusTeams_Key(theBoard, KeyFor(theKey));
        return true;
    }
    ZombieKey(theBoard, KeyFor(theKey));
    return true;
}

void Versus_Draw(Board* theBoard, Graphics* g)
{
    if (!Versus_Active() || theBoard != gBoard || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    int aOldX = gMouseX, aOldY = gMouseY;
    gMouseX = theBoard->mApp->mWidgetManager->mLastMouseX;
    gMouseY = theBoard->mApp->mWidgetManager->mLastMouseY;
    if (Teams())
    {
        VersusTeams_Draw(theBoard, g, gMouseX, gMouseY);
        DrawResult(g);
        return;
    }
    if (ZombiesUseMouse() && (gMouseX != aOldX || gMouseY != aOldY) && gMouseY >= 80 && gMouseY < BAR_Y)
        gLane = LaneAt(theBoard, gMouseX, gMouseY);   // the lane follows the mouse
    if (ZombiesAreHuman())
        DrawZombieBar(theBoard, g);
    DrawClock(g);
    DrawResult(g);
}

// ---- The setup screen ----------------------------------------------------------------------------------------

class VersusWidget : public Widget
{
public:
    // v4.32: PAGE_PICK, the zombie player's zombies. v4.33: PAGE_NET..PAGE_REMOTE are Two Computers (keep them last)
    // v4.57: PAGE_TEAM_* are the mirror matches' bans and picks, first the left side's, then the right side's
    enum { PAGE_SETUP, PAGE_BAN_PLANTS, PAGE_BAN_ZOMBIES, PAGE_PICK, PAGE_TEAM_BAN_LEFT, PAGE_TEAM_BAN_RIGHT, PAGE_TEAM_PICK_LEFT, PAGE_TEAM_PICK_RIGHT, PAGE_NET, PAGE_HOST, PAGE_JOIN, PAGE_REMOTE };
    LawnApp*    mApp;
    int         mPage = PAGE_SETUP;
    int         mMouseX = -1, mMouseY = -1;
    std::vector<SeedType> mSeeds;          // what can be banned
    std::vector<SeedType> mBanSeeds;
    std::vector<int> mBanZombies;
    std::vector<int> mPool;                // v4.32: the zombies to ban or bring
    std::vector<int> mPicks;
    std::vector<int> mTeamPool;            // v4.57: the mirror matches
    std::vector<int> mTeamBans[2], mTeamPicks[2];
    // v4.33: Two Computers
    std::string mCode;                     // the joiner: the digits typed so far
    int         mPickedHost = 0;
    std::string mNote;                     // why the last try didn't work
    bool        mStarted = false;
    std::vector<uint8_t> mFrame;
    std::unique_ptr<MemoryImage> mPicture;

    explicit VersusWidget(LawnApp* theApp) : mApp(theApp)
    {
        mWantsFocus = true;
        CheckLawn();
    }

    // v4.64: another match or another profile can rule the lawn out
    void CheckLawn()
    {
        if (LawnProblem(mApp, gLawn) != nullptr)
            gLawn = VERSUS_LAWN_DAY;
    }

    // what can be banned and brought on this lawn (v4.64: asked again each time the setup page is left)
    void MakePools()
    {
        CheckLawn();
        mSeeds.clear();
        for (int s = 0; s < SeedType::NUM_SEEDS_IN_CHOOSER; s++)
            if (PlantCanBeBanned(mApp, static_cast<SeedType>(s)))
                mSeeds.push_back(static_cast<SeedType>(s));
        mPool = ZombiePool(mApp);
    }

    static Rect MatchRect(int i)  { return Rect(35 + i * 247, 50, 236, 40); }
    static Rect ModeRect(int i)   { return Rect(35 + i * 247, 98, 236, 58); }
    static Rect SideRect(int i)   { return Rect(160 + i * 245, 186, 235, 42); }
    static Rect LevelRect(int i)  { return Rect(100 + i * 122, 264, 114, 40); }
    static Rect LawnRect(int i)   { return Rect(35 + i * 105, 334, 100, 38); }   // v4.64
    static Rect LengthRect(int i) { return Rect(35 + i * 157, 432, 152, 38); }
    static Rect BansRect(int i)   { return Rect(521 + i * 125, 432, 120, 38); }
    static Rect NetRect(int i)    { return Rect(80 + i * 330, 170, 310, 120); }
    static Rect HostRow(int i)    { return Rect(220, 130 + i * 46, 360, 40); }
    static Rect LeaveRect()       { return Rect(728, 2, 70, 22); }
    static Rect BackRect()        { return Rect(160, 530, 150, 48); }
    static Rect NextRect()        { return Rect(490, 530, 150, 48); }
    static Rect SeedRect(int i)   { return Rect(18 + (i % 15) * 51, 92 + (i / 15) * 52, 49, 50); }
    static Rect RandomRect()      { return Rect(325, 530, 150, 48); }
    bool Over(const Rect& r) const { return r.Contains(mMouseX, mMouseY); }

    // a new profile can have fewer than 3 to ban (the plain Zombie never counts)
    int BansLeft() const
    {
        if (TeamBan())
            return std::min(NUM_BANS, TeamBansPossible()) - static_cast<int>(mTeamBans[TeamSide()].size());
        return mPage == PAGE_BAN_PLANTS ? std::min(NUM_BANS, static_cast<int>(mSeeds.size())) - static_cast<int>(mBanSeeds.size()) :
            std::min(NUM_BANS, static_cast<int>(mPool.size()) - 1) - static_cast<int>(mBanZombies.size());
    }

    // v4.57: the mirror matches' pages
    bool TeamPage() const { return mPage >= PAGE_TEAM_BAN_LEFT && mPage <= PAGE_TEAM_PICK_RIGHT; }
    bool TeamBan() const { return mPage == PAGE_TEAM_BAN_LEFT || mPage == PAGE_TEAM_BAN_RIGHT; }
    int  TeamSide() const { return mPage == PAGE_TEAM_BAN_RIGHT || mPage == PAGE_TEAM_PICK_RIGHT ? TEAM_RIGHT : TEAM_LEFT; }
    bool TeamBanned(int e) const { return Has(mTeamBans[0], e) || Has(mTeamBans[1], e); }
    int  TeamBansPossible() const   // half of what can be banned each, so both sides get the same
    {
        int n = 0;
        for (int e : mTeamPool)
            n += VersusTeams_CanBan(gMatch, e);
        return n / 2;
    }
    void ComputerBansForTeam()
    {
        int aMax = std::min(NUM_BANS, TeamBansPossible());
        while (static_cast<int>(mTeamBans[TEAM_RIGHT].size()) < aMax)
        {
            int e = mTeamPool[Rand(static_cast<int>(mTeamPool.size()))];
            if (VersusTeams_CanBan(gMatch, e) && !TeamBanned(e))
                mTeamBans[TEAM_RIGHT].push_back(e);
        }
    }
    bool NextTeamPage()
    {
        bool aComputer = gMode == MODE_VS_COMPUTER;
        if (mPage == PAGE_SETUP || mPage == PAGE_HOST)
        {
            mTeamPool = VersusTeams_Pool(mApp, gMatch);
            for (int s : { 0, 1 })
            {
                mTeamBans[s].clear();
                mTeamPicks[s].clear();
            }
        }
        if (gBansOn && (mPage == PAGE_SETUP || mPage == PAGE_HOST))
            mPage = PAGE_TEAM_BAN_LEFT;
        else if (gBansOn && mPage == PAGE_TEAM_BAN_LEFT && !aComputer)
            mPage = PAGE_TEAM_BAN_RIGHT;
        else if (mPage != PAGE_TEAM_PICK_LEFT && mPage != PAGE_TEAM_PICK_RIGHT)
        {
            if (aComputer && gBansOn)
                ComputerBansForTeam();
            mPage = PAGE_TEAM_PICK_LEFT;
        }
        else if (mPage == PAGE_TEAM_PICK_LEFT && !aComputer)
            mPage = PAGE_TEAM_PICK_RIGHT;
        else
            return false;
        if (mPage == PAGE_TEAM_PICK_LEFT || mPage == PAGE_TEAM_PICK_RIGHT)
        {
            mTeamPicks[TeamSide()] = gLastTeamPicks[gMatch][TeamSide()];   // last time's picks are kept
            std::erase_if(mTeamPicks[TeamSide()], [&](int e) { return !Has(mTeamPool, e) || TeamBanned(e); });
        }
        return true;
    }

    bool BansFull() const { return TeamPage() && !TeamBan() ? !mTeamPicks[TeamSide()].empty() : mPage == PAGE_PICK ? !mPicks.empty() : BansLeft() <= 0; }

    // Which side's bans come after the page we're on; false = start the match
    bool NextPage()
    {
        if (mPage == PAGE_SETUP)
            MakePools();
        if (gMode == MODE_TWO_COMPUTERS && mPage == PAGE_SETUP)
        {
            mPage = PAGE_NET;
            mNote.clear();
            return true;
        }
        if (Teams())
            return NextTeamPage();
        bool aZombiesPick = gMode != MODE_VS_COMPUTER || !gHumanPlants;   // the zombie player bans plants
        bool aPlantsPick = gMode != MODE_VS_COMPUTER || gHumanPlants;     // the plant player bans zombies
        if (gBansOn && (mPage == PAGE_SETUP || mPage == PAGE_HOST) && aZombiesPick)
            mPage = PAGE_BAN_PLANTS;
        else if (gBansOn && (mPage == PAGE_SETUP || mPage == PAGE_BAN_PLANTS) && aPlantsPick)
            mPage = PAGE_BAN_ZOMBIES;
        else if (mPage != PAGE_PICK && aZombiesPick)
        {
            // v4.32 (Bubba): after the bans, the zombie player chooses; last time's picks are kept
            if (gMode == MODE_VS_COMPUTER)
                ComputerBansZombies();
            mPage = PAGE_PICK;
            mPicks = gLastPicks;
            std::erase_if(mPicks, [&](int e) { return !Has(mPool, e) || Has(mBanZombies, e); });
        }
        else
            return false;
        return true;
    }

    void ComputerBansZombies()
    {
        while (gBansOn && static_cast<int>(mBanZombies.size()) < std::min(NUM_BANS, static_cast<int>(mPool.size()) - 1))
        {
            int e = mPool[Rand(static_cast<int>(mPool.size()))];
            if (e != ENTRY_ZOMBIE && !Has(mBanZombies, e))
                mBanZombies.push_back(e);
        }
    }

    void Start()
    {
        if (!Teams() && gBansOn && gMode == MODE_VS_COMPUTER)
        {
            // the computer picks its own bans
            while (gHumanPlants && static_cast<int>(mBanSeeds.size()) < std::min(NUM_BANS, static_cast<int>(mSeeds.size())))
            {
                SeedType s = mSeeds[Rand(static_cast<int>(mSeeds.size()))];
                if (std::find(mBanSeeds.begin(), mBanSeeds.end(), s) == mBanSeeds.end())
                    mBanSeeds.push_back(s);
            }
        }
        if (Teams())
        {
            if (gMode == MODE_VS_COMPUTER)
            {
                std::vector<int> aBans = mTeamBans[0];
                aBans.insert(aBans.end(), mTeamBans[1].begin(), mTeamBans[1].end());
                mTeamPicks[TEAM_RIGHT] = VersusTeams_RandomPicks(mApp, gMatch, aBans);
            }
            else
                gLastTeamPicks[gMatch][TEAM_RIGHT] = mTeamPicks[TEAM_RIGHT];
            gLastTeamPicks[gMatch][TEAM_LEFT] = mTeamPicks[TEAM_LEFT];
            for (int s : { 0, 1 })
                gTeamPicks[s] = mTeamPicks[s];
        }
        else if (mPage == PAGE_PICK)
            gPicked = gLastPicks = mPicks;
        else
            gPicked = RandomPicks(mApp, mBanZombies);   // the computer brings its own
        gBannedSeeds = mBanSeeds;
        gBannedZombies = mBanZombies;
        gWins[0] = gWins[1] = 0;
        mStarted = true;
        LawnApp* aApp = mApp;
        aApp->PlaySample(SOUND_GRAVEBUTTON);
        Cheats_QueueVersus();
        Versus_CloseMenu(aApp);
    }

    void Update() override
    {
        Widget::Update();
        MarkDirty();
        if (gMode == MODE_TWO_COMPUTERS)
            UpdateNet();   // last: it can start the match, which closes this screen
    }

    void Fail(int thePage, const char* theNote)
    {
        VersusNet::Stop();
        mApp->PlaySample(SOUND_BUZZER);
        mNote = theNote;
        mPage = thePage;
        mBanSeeds.clear();
        mBanZombies.clear();
        mCode.clear();
        if (thePage == PAGE_JOIN)
            VersusNet::StartSearch(PLANTFOOD_MOD_VERSION);
    }

    void UpdateNet()
    {
        VersusNet::State aState = VersusNet::GetState();
        if (mPage == PAGE_HOST)
        {
            if (aState == VersusNet::NET_HOST_CONNECTED)
            {
                mApp->PlaySample(SOUND_AWOOGA);
                if (!NextPage())
                    Start();
            }
            else if (aState == VersusNet::NET_LOCKED)
                Fail(PAGE_NET, "Too many wrong codes, so hosting stopped. Try again!");
            else if (aState != VersusNet::NET_HOSTING)
                Fail(PAGE_NET, "This computer couldn't host. Is another copy of the game open?");
        }
        else if (mPage == PAGE_BAN_PLANTS || mPage == PAGE_BAN_ZOMBIES || mPage == PAGE_PICK || TeamPage())
        {
            if (aState != VersusNet::NET_HOST_CONNECTED)
            {
                Fail(PAGE_NET, "The other player left.");
                return;
            }
            VersusNet::Input v;
            while (VersusNet::PopInput(v))
            {
                if (!HostWatches() || (v.mType != VersusNet::INPUT_CLICK && v.mType != VersusNet::INPUT_MOVE))
                    continue;   // the joiner bans the plants and picks the zombies
                mMouseX = v.mX;
                mMouseY = v.mY;
                if (v.mType == VersusNet::INPUT_CLICK)
                    BanClick(v.mX, v.mY);
                if (mStarted)
                    return;
            }
        }
        else if (mPage == PAGE_JOIN)
        {
            if (aState == VersusNet::NET_JOINED)
            {
                mPage = PAGE_REMOTE;
                mPicture.reset();
                mApp->PlaySample(SOUND_AWOOGA);
            }
            else if (aState == VersusNet::NET_BAD_CODE)
                Fail(PAGE_JOIN, "That code isn't right. Look at the other computer!");
            else if (aState == VersusNet::NET_BAD_VERSION)
                Fail(PAGE_JOIN, "The computers have different versions of the mod. They need the same one!");
            else if (aState != VersusNet::NET_SEARCHING && aState != VersusNet::NET_JOINING)
                Fail(PAGE_JOIN, "Couldn't connect. Is the other computer still hosting?");
        }
        else if (mPage == PAGE_REMOTE)
        {
            if (aState != VersusNet::NET_JOINED)
            {
                Fail(PAGE_NET, "The match is over: the other computer left.");
                return;
            }
            if (VersusNet::TakeFrame(mFrame))
            {
                if (mPicture == nullptr)
                {
                    mPicture = std::make_unique<MemoryImage>(mApp);
                    mPicture->Create(VersusNet::FRAME_W, VersusNet::FRAME_H);
                }
                uint32_t* aBits = mPicture->GetBits();
                for (int i = 0; i < VersusNet::FRAME_W * VersusNet::FRAME_H; i++)
                    aBits[i] = 0xFF000000u | (mFrame[i * 3] << 16) | (mFrame[i * 3 + 1] << 8) | mFrame[i * 3 + 2];
                mPicture->BitsChanged();
            }
        }
    }

    bool HostWatches() const { return gMode == MODE_TWO_COMPUTERS && (mPage == PAGE_BAN_PLANTS || mPage == PAGE_PICK || (TeamPage() && TeamSide() == TEAM_RIGHT)); }   // the joiner is picking

    void MouseMove(int x, int y) override
    {
        if (mPage == PAGE_REMOTE && (x != mMouseX || y != mMouseY))
            VersusNet::SendInput(VersusNet::INPUT_MOVE, x, y);
        if (HostWatches() && !BackRect().Contains(x, y))
            return;
        mMouseX = x;
        mMouseY = y;
    }
    void MouseDrag(int x, int y) override { MouseMove(x, y); }

    void Label(Graphics* g, const char* theText, int y, int x = 400)
    {
        PvzpDrawString(g, theText, x, y, FONT_BRIANNETOD16, Color(220, 255, 190), DS_ALIGN_CENTER);
    }

    void DrawSetup(Graphics* g)
    {
        const char* kMatches[NUM_VERSUS_MATCHES] = { "PLANTS VS ZOMBIES", "ZOMBIES VS ZOMBIES", "PLANTS VS PLANTS" };
        for (int i = 0; i < NUM_VERSUS_MATCHES; i++)
            DrawBox(g, MatchRect(i), kMatches[i], Over(MatchRect(i)), gMatch == i);
        PvzpDrawString(g, "VERSUS", 400, 38, FONT_HOUSEOFTERROR28, Color(255, 225, 80), DS_ALIGN_CENTER);
        const char* kModes[NUM_MODES] = { "SAME COMPUTER", "AGAINST THE COMPUTER", "TWO COMPUTERS" };
        const char* kModeInfo[NUM_MODES] = { "Two players, one computer", Teams() ? "You're on the left" : "Play either side", "On the same Wi-Fi at home" };
        for (int i = 0; i < NUM_MODES; i++)
        {
            Rect r = ModeRect(i);
            DrawBox(g, r, "", Over(r), gMode == i);
            PvzpDrawString(g, kModes[i], r.mX + r.mWidth / 2, r.mY + 27, FONT_HOUSEOFTERROR16, Color(255, 240, 200), DS_ALIGN_CENTER);
            PvzpDrawString(g, kModeInfo[i], r.mX + r.mWidth / 2, r.mY + 47, FONT_BRIANNETOD12, Color(235, 225, 190), DS_ALIGN_CENTER);
        }
        if (gMode == MODE_VS_COMPUTER)
        {
            if (Teams())
            {
                Label(g, "Use the mouse: click a card at the bottom, then the lawn.", 194);
                Label(g, "The computer plays the right side.", 222);
            }
            else
            {
                Label(g, "You are...", 178);
                DrawBox(g, SideRect(0), "THE PLANTS", Over(SideRect(0)), gHumanPlants);
                DrawBox(g, SideRect(1), "THE ZOMBIES", Over(SideRect(1)), !gHumanPlants);
            }
            Label(g, "How good is the computer?", 256);
            for (int i = 0; i < NUM_DIFFICULTIES; i++)
                DrawBox(g, LevelRect(i), kLevelNames[i], Over(LevelRect(i)), gLevel == i);
        }
        else if (gMode == MODE_TWO_COMPUTERS)
        {
            Label(g, "Open VERSUS on both computers, with the same version of the mod.", 200);
            Label(g, Teams() ? "One hosts and plays the left side. The other joins and plays the right side." :
                "One hosts and plays the plants. The other joins and plays the zombies.", 228);
            Label(g, "The host's choices below are the ones that count.", 256);
        }
        else if (Teams())
        {
            Label(g, "Left player: use the mouse. Click a card at the bottom, then the lawn.", 200);
            Label(g, "Right player: use the arrow keys and Enter.", 228);
            Label(g, gMatch == VERSUS_MATCH_ZVZ ? "Left and right pick a zombie, up and down pick a lane." : "Go down past the last lane to pick a card, then up again to plant it.", 256);
        }
        else
        {
            Label(g, "Plant player: use the mouse, like always.", 200);
            Label(g, "Zombie player: use the arrow keys and Enter.", 228);
            Label(g, "Choose 9 zombies to bring. Left and right pick one, up and down pick a lane.", 256);
            Label(g, "Graves make more brains to spend!", 284);
        }
        // v4.64 (Bubba): the lawn, and what's different on it (the one under the mouse, else the one picked)
        Label(g, "Which lawn?", 326);
        int aShown = gLawn;
        for (int i = 0; i < NUM_VERSUS_LAWNS; i++)
        {
            DrawBox(g, LawnRect(i), kLawnNames[i], Over(LawnRect(i)), gLawn == i, LawnProblem(mApp, i) != nullptr);
            if (Over(LawnRect(i)))
                aShown = i;
        }
        const char* aProblem = LawnProblem(mApp, aShown);
        PvzpDrawString(g, aProblem ? aProblem : Teams() ? kTeamLawnInfo[aShown] : kLawnInfo[aShown], 400, 392, FONT_BRIANNETOD16, Color(255, 235, 170), DS_ALIGN_CENTER);
        Label(g, "How long?", 424, 268);
        for (int i = 0; i < 3; i++)
            DrawBox(g, LengthRect(i), kLengthNames[i], Over(LengthRect(i)), gLength == i);
        Label(g, "Each side bans 3?", 424, 643);
        DrawBox(g, BansRect(0), "BANS OFF", Over(BansRect(0)), !gBansOn);
        DrawBox(g, BansRect(1), "BANS ON", Over(BansRect(1)), gBansOn);
        Label(g, gMatch == VERSUS_MATCH_ZVZ ? "First to get 5 zombies across wins! Or whoever has more when time runs out." :
            gMatch == VERSUS_MATCH_PVP ? "Knock out 3 of their 5 Prize Sunflowers to win! Or have more left when time runs out." :
            "Zombies win if one gets in the house. Plants win if they last until time runs out!", 502);
        DrawBox(g, BackRect(), "BACK", Over(BackRect()));
        DrawBox(g, NextRect(), Teams() || gBansOn || gMode != MODE_VS_COMPUTER || !gHumanPlants ? "NEXT" : "START!", Over(NextRect()));
    }

    void DrawNet(Graphics* g)
    {
        PvzpDrawString(g, "TWO COMPUTERS", 400, 52, FONT_HOUSEOFTERROR28, Color(255, 225, 80), DS_ALIGN_CENTER);
        if (mPage == PAGE_NET)
        {
            const char* kNames[2] = { "HOST", "JOIN" };
            const char* kInfo[2] = { Teams() ? "Play the left side on this computer" : "Play the plants on this computer",
                Teams() ? "Play the right side on this computer" : "Play the zombies on this computer" };
            for (int i = 0; i < 2; i++)
            {
                Rect r = NetRect(i);
                DrawBox(g, r, "", Over(r));
                PvzpDrawString(g, kNames[i], r.mX + r.mWidth / 2, r.mY + 58, FONT_HOUSEOFTERROR28, Color(255, 240, 200), DS_ALIGN_CENTER);
                PvzpDrawString(g, kInfo[i], r.mX + r.mWidth / 2, r.mY + 92, FONT_BRIANNETOD16, Color(235, 225, 190), DS_ALIGN_CENTER);
            }
            Label(g, "Both computers have to be on the same Wi-Fi.", 350);
            Label(g, "Windows may ask about the network the first time you host.", 378);
            Label(g, "Get a grown-up to answer that. It only needs private networks.", 406);
        }
        else if (mPage == PAGE_HOST)
        {
            Label(g, "Waiting for the other player...", 170);
            Label(g, "Tell them this code:", 230);
            PvzpDrawString(g, VersusNet::Code(), 400, 290, FONT_HOUSEOFTERROR28, Color(150, 255, 120), DS_ALIGN_CENTER);
            Label(g, "On the other computer: VERSUS, TWO COMPUTERS, NEXT, JOIN.", 360);
            Label(g, "If Windows asks about the network, get a grown-up.", 388);
        }
        else
        {
            std::vector<VersusNet::HostInfo> aHosts = VersusNet::Hosts();
            bool aJoining = VersusNet::GetState() == VersusNet::NET_JOINING;
            Label(g, aJoining ? "Joining..." : aHosts.empty() ? "Looking for the other computer..." : "Found! Type the code from the other computer.", 105);
            for (int i = 0; i < static_cast<int>(aHosts.size()); i++)
                DrawBox(g, HostRow(i), aHosts[i].mName, Over(HostRow(i)), i == mPickedHost);
            std::string aCode;
            for (int i = 0; i < 4; i++)
                aCode += i < static_cast<int>(mCode.size()) ? std::string(1, mCode[i]) + " " : "- ";
            PvzpDrawString(g, "CODE:  " + aCode, 400, 420, FONT_HOUSEOFTERROR28, Color(150, 255, 120), DS_ALIGN_CENTER);
            DrawBox(g, NextRect(), "JOIN", Over(NextRect()), false, !CanJoin());
        }
        PvzpDrawString(g, mNote, 400, 490, FONT_BRIANNETOD16, Color(255, 150, 130), DS_ALIGN_CENTER);
        DrawBox(g, BackRect(), "BACK", Over(BackRect()));
    }

    void DrawRemote(Graphics* g)
    {
        g->SetColor(Color(0, 0, 0));
        g->FillRect(0, 0, mWidth, mHeight);
        if (mPicture)
            g->DrawImage(mPicture.get(), 0, 0);
        else
            Label(g, "Connected! Waiting for the picture...", 300);
        DrawBox(g, LeaveRect(), "", Over(LeaveRect()));
        PvzpDrawString(g, "LEAVE", LeaveRect().mX + 35, LeaveRect().mY + 16, FONT_BRIANNETOD12, Color(255, 240, 200), DS_ALIGN_CENTER);
    }

    bool CanJoin() const
    {
        return VersusNet::GetState() == VersusNet::NET_SEARCHING && mCode.size() == 4 && mPickedHost < static_cast<int>(VersusNet::Hosts().size());
    }

    void TryJoin()
    {
        if (!CanJoin())
        {
            mApp->PlaySample(SOUND_BUZZER);
            return;
        }
        mApp->PlaySample(SOUND_TAP);
        mNote.clear();
        std::string aAddress = VersusNet::Hosts()[mPickedHost].mAddress;
        VersusNet::Join(aAddress, mCode);
    }

    void NetClick(int x, int y)
    {
        if (mPage == PAGE_NET)
        {
            for (int i = 0; i < 2; i++)
                if (NetRect(i).Contains(x, y))
                {
                    mApp->PlaySample(SOUND_TAP);
                    mNote.clear();
                    mCode.clear();
                    mPickedHost = 0;
                    if (i == 0)
                        VersusNet::StartHost(PLANTFOOD_MOD_VERSION);   // if it fails, UpdateNet says so
                    else
                        VersusNet::StartSearch(PLANTFOOD_MOD_VERSION);
                    gPreSwapHook = SendScreen;
                    mPage = i == 0 ? PAGE_HOST : PAGE_JOIN;
                    return;
                }
        }
        else if (mPage == PAGE_JOIN)
        {
            if (NextRect().Contains(x, y))
                TryJoin();
            for (int i = 0; i < static_cast<int>(VersusNet::Hosts().size()); i++)
                if (HostRow(i).Contains(x, y))
                    Set(mPickedHost, i);
        }
    }

    void DrawBanMark(Graphics* g, const Rect& r)
    {
        g->SetColor(Color(200, 0, 0, 90));
        g->FillRect(r);
        PvzpDrawString(g, "X", r.mX + r.mWidth / 2, r.mY + r.mHeight / 2 + 14, FONT_HOUSEOFTERROR28, Color(255, 50, 50), DS_ALIGN_CENTER);
    }

    void DrawTeamPage(Graphics* g)
    {
        int aSide = TeamSide(), aMax = VersusTeams_MaxPicks(gMatch);
        const std::vector<int>& aPicks = mTeamPicks[aSide];
        const char* aThings = gMatch == VERSUS_MATCH_PVP ? "PLANTS" : "ZOMBIES";
        bool aGreen = (aSide == TEAM_LEFT) == (gMatch == VERSUS_MATCH_PVP);
        PvzpDrawString(g, std::format("{} PLAYER: {} {}", aSide == TEAM_LEFT ? "LEFT" : "RIGHT", TeamBan() ? "BAN 3" : "CHOOSE YOUR", aThings), 400, 44,
            FONT_HOUSEOFTERROR28, aGreen ? Color(150, 255, 120) : Color(235, 160, 255), DS_ALIGN_CENTER);
        std::string aText = !TeamBan() ? std::format("Picked {} of {}. The number is how {} it costs.", aPicks.size(), aMax, gMatch == VERSUS_MATCH_PVP ? "much sun" : "many brains") :
            BansLeft() > 0 ? std::format("Pick {} more. Nobody can bring them, not even you!", BansLeft()) : "All picked!";
        for (int i = 0; i < static_cast<int>(mTeamPool.size()); i++)
        {
            int e = mTeamPool[i];
            Rect r = SeedRect(i);
            bool aOn = !TeamBan() && Has(aPicks, e);
            g->SetColor(aOn ? Color(70, 150, 60) : Over(r) ? Color(120, 110, 140) : Color(75, 70, 90));
            g->FillRect(r);
            VersusTeams_DrawItem(mApp, g, gMatch, e, r);
            std::string aCost = std::format("{}", VersusTeams_Cost(gMatch, e));
            PvzpDrawString(g, aCost, r.mX + r.mWidth / 2 + 1, r.mY + 48, FONT_BRIANNETOD12, Color(0, 0, 0), DS_ALIGN_CENTER);
            PvzpDrawString(g, aCost, r.mX + r.mWidth / 2, r.mY + 47, FONT_BRIANNETOD12, Color(255, 255, 255), DS_ALIGN_CENTER);
            if (aOn)
            {
                g->SetColor(Color(255, 235, 120));
                g->DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
                g->DrawRect(r.mX + 1, r.mY + 1, r.mWidth - 3, r.mHeight - 3);
            }
            if (TeamBanned(e))
                DrawBanMark(g, r);
            if (Over(r))
                aText = std::format("{}: {} {}{}", VersusTeams_Name(gMatch, e), VersusTeams_Cost(gMatch, e), gMatch == VERSUS_MATCH_PVP ? "sun" : "brains",
                    TeamBanned(e) ? " (banned!)" : TeamBan() && !VersusTeams_CanBan(gMatch, e) ? " (can't be banned)" : "");
        }
        PvzpDrawString(g, aText, 400, 74, FONT_BRIANNETOD16, Color(255, 240, 200), DS_ALIGN_CENTER);
        DrawBox(g, BackRect(), "BACK", Over(BackRect()));
        if (!TeamBan())
            DrawBox(g, RandomRect(), "RANDOM", Over(RandomRect()));
        bool aLast = mPage == PAGE_TEAM_PICK_RIGHT || (mPage == PAGE_TEAM_PICK_LEFT && gMode == MODE_VS_COMPUTER);
        DrawBox(g, NextRect(), aLast ? "START!" : "NEXT", Over(NextRect()), false, !BansFull());
    }

    void TeamClick(int x, int y)
    {
        int aSide = TeamSide();
        if (!TeamBan() && RandomRect().Contains(x, y))
        {
            std::vector<int> aBans = mTeamBans[0];
            aBans.insert(aBans.end(), mTeamBans[1].begin(), mTeamBans[1].end());
            mApp->PlaySample(SOUND_TAP);
            mTeamPicks[aSide] = VersusTeams_RandomPicks(mApp, gMatch, aBans);
        }
        for (int i = 0; i < static_cast<int>(mTeamPool.size()); i++)
        {
            if (!SeedRect(i).Contains(x, y))
                continue;
            int e = mTeamPool[i];
            if (TeamBan() ? !VersusTeams_CanBan(gMatch, e) || Has(mTeamBans[1 - aSide], e) : TeamBanned(e))
                mApp->PlaySample(SOUND_BUZZER);
            else if (TeamBan())
                ToggleBan(mTeamBans[aSide], e, std::min(NUM_BANS, TeamBansPossible()));
            else
                ToggleBan(mTeamPicks[aSide], e, VersusTeams_MaxPicks(gMatch));
        }
    }

    void DrawBans(Graphics* g)
    {
        if (TeamPage())
        {
            DrawTeamPage(g);
            return;
        }
        bool aPlants = mPage == PAGE_BAN_PLANTS, aPick = mPage == PAGE_PICK;
        int aLeft = BansLeft();
        PvzpDrawString(g, aPick ? "ZOMBIE PLAYER: CHOOSE YOUR ZOMBIES" : aPlants ? "ZOMBIE PLAYER: BAN 3 PLANTS" : "PLANT PLAYER: BAN 3 ZOMBIES", 400, 44,
            FONT_HOUSEOFTERROR28, aPlants || aPick ? Color(235, 160, 255) : Color(150, 255, 120), DS_ALIGN_CENTER);
        std::string aText = aPick ? std::format("Picked {} of {}. The number is how many brains it costs.", mPicks.size(), NUM_PICKS) :
            aLeft > 0 ? std::format("Pick {} more. Click again to take one back.", aLeft) : "All picked!";
        for (int i = 0; i < static_cast<int>(aPlants ? mSeeds.size() : mPool.size()); i++)
        {
            Rect r = SeedRect(i);
            bool aOn = aPick && Has(mPicks, mPool[i]);
            if (aPlants)
                g->SetColor(Over(r) ? Color(110, 130, 80) : Color(70, 90, 50));
            else
                g->SetColor(aOn ? Color(70, 150, 60) : Over(r) ? Color(120, 90, 140) : Color(75, 60, 90));
            g->FillRect(r);
            Graphics aG(*g);
            aG.ClipRect(r);
            if (aPlants)
            {
                aG.mScaleX = aG.mScaleY = 0.55f;
                Plant::DrawSeedType(&aG, mSeeds[i], SeedType::SEED_NONE, DrawVariation::VARIATION_NORMAL, r.mX + 3.0f, r.mY + 4.0f);
                if (Has(mBanSeeds, mSeeds[i]))
                    DrawBanMark(g, r);
                if (Over(r))
                    aText = Plant::GetNameString(mSeeds[i], SeedType::SEED_NONE);
                continue;
            }
            int e = mPool[i];
            if (mApp->mReanimatorCache)
                Cheats_DrawZombieEntryIcon(&aG, mApp, e, r.mX + 2.0f, r.mY + 1.0f, 45.0f);
            std::string aCost = std::format("{}", Cheats_VersusCost(e));
            PvzpDrawString(g, aCost, r.mX + 26, r.mY + 49, FONT_BRIANNETOD12, Color(0, 0, 0), DS_ALIGN_CENTER);
            PvzpDrawString(g, aCost, r.mX + 25, r.mY + 48, FONT_BRIANNETOD12, Color(255, 215, 230), DS_ALIGN_CENTER);
            if (aOn)
            {
                g->SetColor(Color(255, 235, 120));
                g->DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
                g->DrawRect(r.mX + 1, r.mY + 1, r.mWidth - 3, r.mHeight - 3);
            }
            if (Has(mBanZombies, e))
                DrawBanMark(g, r);
            if (Over(r))
                aText = std::format("{}: {} brains{}", Cheats_ZombieEntryName(e), Cheats_VersusCost(e),
                    aPick && Has(mBanZombies, e) ? " (banned!)" : !aPick && e == ENTRY_ZOMBIE ? " (can't be banned)" : "");
        }
        PvzpDrawString(g, aText, 400, 74, FONT_BRIANNETOD16, Color(255, 240, 200), DS_ALIGN_CENTER);
        bool aLast = aPick || (!aPlants && gMode == MODE_VS_COMPUTER);
        DrawBox(g, BackRect(), "BACK", Over(BackRect()));
        if (aPick)
            DrawBox(g, RandomRect(), "RANDOM", Over(RandomRect()));
        DrawBox(g, NextRect(), aLast ? "START!" : "NEXT", Over(NextRect()), false, !BansFull());
    }

    void Draw(Graphics* g) override
    {
        if (mPage == PAGE_REMOTE)
        {
            DrawRemote(g);
            return;
        }
        g->SetColor(Color(28, 45, 30));
        g->FillRect(0, 0, mWidth, mHeight);
        g->SetColor(Color(45, 30, 55));
        g->FillRect(mWidth / 2, 0, mWidth / 2, mHeight);   // the plants' half and the zombies' half
        if (mPage == PAGE_SETUP)
            DrawSetup(g);
        else if (mPage >= PAGE_NET)
            DrawNet(g);
        else
            DrawBans(g);
    }

    template <class T> void ToggleBan(std::vector<T>& theList, T theItem, int theMax = NUM_BANS)
    {
        auto it = std::find(theList.begin(), theList.end(), theItem);
        if (it != theList.end())
            theList.erase(it);
        else if (static_cast<int>(theList.size()) < theMax)
            theList.push_back(theItem);
        else
        {
            mApp->PlaySample(SOUND_BUZZER);
            return;
        }
        mApp->PlaySample(SOUND_TAP);
    }

    void GoBack()
    {
        mApp->PlaySample(SOUND_TAP);
        if (mPage == PAGE_SETUP)
        {
            Versus_CloseMenu(mApp);
            return;
        }
        VersusNet::Stop();   // v4.33
        gPreSwapHook = nullptr;
        mPage = mPage == PAGE_HOST || mPage == PAGE_JOIN || mPage == PAGE_REMOTE ? PAGE_NET : PAGE_SETUP;
        mNote.clear();
        mCode.clear();
        mPicture.reset();
        mBanSeeds.clear();
        mBanZombies.clear();
    }

    // the ban pages and the setup page's NEXT / START
    void NextClick()
    {
        if (mPage != PAGE_SETUP && !BansFull())
        {
            mApp->PlaySample(SOUND_BUZZER);
            return;
        }
        if (NextPage())
            mApp->PlaySample(SOUND_TAP);
        else
            Start();
    }

    void BanClick(int x, int y)
    {
        if (NextRect().Contains(x, y))
        {
            NextClick();
            return;
        }
        if (TeamPage())
        {
            TeamClick(x, y);
            return;
        }
        if (mPage == PAGE_BAN_PLANTS)
        {
            for (int i = 0; i < static_cast<int>(mSeeds.size()); i++)
                if (SeedRect(i).Contains(x, y))
                    ToggleBan(mBanSeeds, mSeeds[i]);
        }
        if (mPage == PAGE_BAN_ZOMBIES)
        {
            for (int i = 0; i < static_cast<int>(mPool.size()); i++)
                if (SeedRect(i).Contains(x, y))
                {
                    if (mPool[i] == ENTRY_ZOMBIE)
                        mApp->PlaySample(SOUND_BUZZER);
                    else
                        ToggleBan(mBanZombies, mPool[i]);
                }
        }
        if (mPage == PAGE_PICK)
        {
            if (RandomRect().Contains(x, y))
            {
                mApp->PlaySample(SOUND_TAP);
                mPicks = RandomPicks(mApp, mBanZombies);
            }
            for (int i = 0; i < static_cast<int>(mPool.size()); i++)
                if (SeedRect(i).Contains(x, y))
                {
                    if (Has(mBanZombies, mPool[i]))
                        mApp->PlaySample(SOUND_BUZZER);
                    else
                        ToggleBan(mPicks, mPool[i], NUM_PICKS);
                }
        }
    }

    using Widget::MouseDown;
    void MouseDown(int x, int y, int theBtnNum, int theClickCount) override
    {
        (void)theClickCount;
        mMouseX = x;
        mMouseY = y;
        if (theBtnNum != 0)
            return;
        if (mPage == PAGE_REMOTE)
        {
            if (LeaveRect().Contains(x, y))
                GoBack();
            else
                VersusNet::SendInput(VersusNet::INPUT_CLICK, x, y);
            return;
        }
        if (BackRect().Contains(x, y))
        {
            GoBack();
            return;
        }
        if (mPage >= PAGE_NET)
        {
            NetClick(x, y);
            return;
        }
        if (mPage != PAGE_SETUP)
        {
            if (!HostWatches())
                BanClick(x, y);
            return;
        }
        if (NextRect().Contains(x, y))
        {
            NextClick();
            return;
        }
        for (int i = 0; i < NUM_VERSUS_MATCHES; i++)
            if (MatchRect(i).Contains(x, y))
            {
                Set(gMatch, i);
                CheckLawn();
            }
        for (int i = 0; i < NUM_VERSUS_LAWNS; i++)
            if (LawnRect(i).Contains(x, y))
            {
                if (LawnProblem(mApp, i) != nullptr)
                    mApp->PlaySample(SOUND_BUZZER);
                else
                    Set(gLawn, i);
            }
        for (int i = 0; i < NUM_MODES; i++)
            if (ModeRect(i).Contains(x, y))
                Set(gMode, i);
        for (int i = 0; i < 3; i++)
            if (LengthRect(i).Contains(x, y))
                Set(gLength, i);
        for (int i = 0; i < 2; i++)
        {
            if (BansRect(i).Contains(x, y))
                Set(gBansOn, i == 1);
            if (!Teams() && gMode == MODE_VS_COMPUTER && SideRect(i).Contains(x, y))
                Set(gHumanPlants, i == 0);
        }
        for (int i = 0; gMode == MODE_VS_COMPUTER && i < NUM_DIFFICULTIES; i++)
            if (LevelRect(i).Contains(x, y))
                Set(gLevel, i);
    }

    template <class T> void Set(T& theSetting, T theValue)
    {
        mApp->PlaySample(SOUND_TAP);
        theSetting = theValue;
    }

    void KeyDown(KeyCode theKey) override
    {
        if (theKey == KeyCode::KEYCODE_ESCAPE)
            GoBack();
        else if (mPage == PAGE_REMOTE && KeyFor(theKey) >= 0)
            VersusNet::SendInput(VersusNet::INPUT_KEY, KeyFor(theKey), 0);
        else if (mPage == PAGE_JOIN && theKey == KeyCode::KEYCODE_BACK && !mCode.empty())
            mCode.pop_back();
        else if (mPage == PAGE_JOIN && theKey == KeyCode::KEYCODE_RETURN)
            TryJoin();
    }

    void KeyChar(char theChar) override
    {
        if (mPage == PAGE_JOIN && theChar >= '0' && theChar <= '9' && mCode.size() < 4)
            mCode += theChar;
    }
};

static VersusWidget* gVersusMenu = nullptr;

void Versus_OpenMenu(LawnApp* theApp)
{
    if (gVersusMenu)
        return;
    gVersusMenu = new VersusWidget(theApp);
    gVersusMenu->Resize(0, 0, BOARD_WIDTH, BOARD_HEIGHT);
    theApp->mWidgetManager->AddWidget(gVersusMenu);
    theApp->mWidgetManager->BringToFront(gVersusMenu);
    theApp->mWidgetManager->SetFocus(gVersusMenu);
}

void Versus_LeaveNet()
{
    gPreSwapHook = nullptr;
    VersusNet::Stop();
}

void Versus_CloseMenu(LawnApp* theApp)
{
    if (gVersusMenu == nullptr)
        return;
    VersusWidget* aMenu = gVersusMenu;
    gVersusMenu = nullptr;
    theApp->mWidgetManager->RemoveWidget(aMenu);
    theApp->SafeDeleteWidget(aMenu);
    if (theApp->mGameSelector)
        theApp->mWidgetManager->SetFocus(theApp->mGameSelector.get());
}
