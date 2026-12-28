#include "Leaderboard.h"
#include "IZombieDeluxe.h"
#include "PuzzleWorlds.h"
#include "SurvivalDeluxe.h"
#include "ZombotanyDeluxe.h"
#include "DeepSea.h"   // v3.76
#include "ZombieLab.h"   // PvZ 1.5 (v3.94)
#include "Gods.h"   // v4.01
#include "Purgatory.h"   // PvZ 1.5 (v4.17)
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpCommon.h"
#include "System/PlayerInfo.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include "FileSystem.h"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <format>
#include <string>
#include <vector>
using namespace Sexy;
#include "Cheats.h"    // v3.78: Full Unlock profiles stay off the boards

using namespace Sexy;

static const int LB_MAX_ROWS = 10;

struct LBRow
{
    uint32_t mId = 0;
    uint32_t mScore = 0;
    std::string mDate;   // YYYY-MM-DD
};

struct LBBoard
{
    std::vector<LBRow> mRows;   // best first
    uint32_t mOpenId = 0;       // the run being played (0 = none)
    uint32_t mOpenScore = 0;
};

static LBBoard gBoards[NUM_LEADERBOARDS];
static uint32_t gNextId = 1;
static std::string gLoadedFor;   // the profile the boards were read for
static bool gLoaded = false;

static const char* BoardName(int theBoard)
{
    static const char* kNames[NUM_LEADERBOARDS] = {
        "I, Zombie Endless Deluxe", "Vasebreaker Endless Deluxe",
        "Survival Endless Deluxe (Normal)", "Survival Endless Deluxe (5 Lanes)", "Survival Endless Deluxe (6 Lanes)",
        "Zombotany Deluxe (Day)", "Zombotany Deluxe (Night)", "Zombotany Deluxe (Pool)",
        "Zombotany Deluxe (Fog)", "Zombotany Deluxe (Blizzard)", "Zombotany Deluxe (Deep Sea)",
        "Deep Dark Sea Endless", "Tree of Wisdom (every profile)", "Zombie Lab Endless",
    };
    return theBoard >= 0 && theBoard < NUM_LEADERBOARDS ? kNames[theBoard] : "";
}

static bool Streaks(int theBoard) { return theBoard == LB_IZ_DELUXE || theBoard == LB_VASE_DELUXE; }

static std::filesystem::path ToPath(const std::string& theUtf8)
{
    return std::filesystem::path(std::u8string(theUtf8.begin(), theUtf8.end()));
}

static std::string Folder() { return GetAppDataPath("userdata/pvz15_leaderboards"); }

static std::string FileFor(LawnApp* theApp)
{
    std::string aName;
    for (char c : theApp->mPlayerInfo->mName)
        aName += (isalnum(static_cast<unsigned char>(c)) || c == ' ') ? c : '_';
    return Folder() + "/" + (aName.empty() ? std::string("player") : aName) + ".txt";
}

// File: "N <next id>", then per board "O <board> <open id> <open score>" and "R <board> <id> <score> <date>"
static void Load(LawnApp* theApp)
{
    if (theApp == nullptr || theApp->mPlayerInfo == nullptr)
        return;
    std::string aFile = FileFor(theApp);
    if (gLoaded && gLoadedFor == aFile)
        return;
    for (LBBoard& aBoard : gBoards)
        aBoard = LBBoard();
    gNextId = 1;
    gLoaded = true;
    gLoadedFor = aFile;
    FILE* aFP = OpenDiskFile(ToPath(aFile), "rb");
    if (aFP == nullptr)
        return;
    char aLine[256];
    while (fgets(aLine, sizeof(aLine), aFP))
    {
        int aBoard = 0;
        unsigned int aA = 0, aB = 0;
        char aDate[32] = {};
        if (aLine[0] == 'N' && sscanf(aLine + 1, "%u", &aA) == 1)
            gNextId = std::max<uint32_t>(gNextId, aA);
        else if (aLine[0] == 'O' && sscanf(aLine + 1, "%d %u %u", &aBoard, &aA, &aB) == 3 && aBoard >= 0 && aBoard < NUM_LEADERBOARDS)
        {
            gBoards[aBoard].mOpenId = aA;
            gBoards[aBoard].mOpenScore = aB;
        }
        else if (aLine[0] == 'R' && sscanf(aLine + 1, "%d %u %u %31s", &aBoard, &aA, &aB, aDate) == 4 && aBoard >= 0 && aBoard < NUM_LEADERBOARDS)
        {
            if (static_cast<int>(gBoards[aBoard].mRows.size()) < LB_MAX_ROWS)
                gBoards[aBoard].mRows.push_back({ aA, aB, aDate });
            gNextId = std::max<uint32_t>(gNextId, aA + 1);
        }
    }
    fclose(aFP);
}

static void Save()
{
    if (!gLoaded)
        return;
    MkDir(Folder());
    FILE* aFP = OpenDiskFile(ToPath(gLoadedFor), "wb");
    if (aFP == nullptr)
        return;
    fprintf(aFP, "N %u\n", gNextId);
    for (int i = 0; i < NUM_LEADERBOARDS; i++)
    {
        if (gBoards[i].mOpenId != 0)
            fprintf(aFP, "O %d %u %u\n", i, gBoards[i].mOpenId, gBoards[i].mOpenScore);
        for (const LBRow& aRow : gBoards[i].mRows)
            fprintf(aFP, "R %d %u %u %s\n", i, aRow.mId, aRow.mScore, aRow.mDate.c_str());
    }
    fclose(aFP);
    InvalidateFileCache();
}

static std::string Today()
{
    std::time_t aNow = std::time(nullptr);
    std::tm* aTm = std::localtime(&aNow);
    if (aTm == nullptr)
        return "-";
    return std::format("{:04}-{:02}-{:02}", aTm->tm_year + 1900, aTm->tm_mon + 1, aTm->tm_mday);
}

int Leaderboard_Current()
{
    if (IZDeluxe_Active())
        return LB_IZ_DELUXE;
    if (VaseDeluxe_Active())
        return LB_VASE_DELUXE;
    if (SurvivalDeluxe_Active())
        return LB_SURVIVAL_NORMAL + std::clamp(SurvivalDeluxe_Version(), 0, 2);
    if (ZombotanyDeluxe_Active())
        return LB_ZTD_FIRST + std::clamp(ZombotanyDeluxe_World(), 0, LB_ZTD_LAST - LB_ZTD_FIRST);
    if (DeepSea_DarkEndless())
        return LB_DEEP_DARK_ENDLESS;   // v3.76
    if (Gods_Active() || Purgatory_Active())
        return -1;                     // v4.17: nor does Zombie Purgatory                     // v4.01: The Gods has no board
    if (ZombieLab_Endless())
        return LB_ZOMBIE_LAB_ENDLESS;  // v3.94
    return -1;
}

void Leaderboard_Report(LawnApp* theApp, uint32_t theScore)
{
    int aId = Leaderboard_Current();
    if (aId < 0 || theScore == 0 || theApp == nullptr || theApp->mPlayerInfo == nullptr)
        return;
    if (Cheats_IsFullUnlockProfile(theApp->mPlayerInfo))
        return;   // v3.78 (Bubba): Full Unlock runs never go on a leaderboard
    Load(theApp);
    LBBoard& aBoard = gBoards[aId];
    if (aBoard.mOpenId == 0 || theScore < aBoard.mOpenScore)
        aBoard.mOpenId = gNextId++;   // a new run
    else if (theScore == aBoard.mOpenScore)
        return;   // nothing new
    aBoard.mOpenScore = theScore;
    auto aIt = std::find_if(aBoard.mRows.begin(), aBoard.mRows.end(), [&](const LBRow& r) { return r.mId == aBoard.mOpenId; });
    if (aIt != aBoard.mRows.end())
    {
        aIt->mScore = theScore;
        aIt->mDate = Today();
    }
    else
        aBoard.mRows.push_back({ aBoard.mOpenId, theScore, Today() });
    std::stable_sort(aBoard.mRows.begin(), aBoard.mRows.end(), [](const LBRow& a, const LBRow& b) { return a.mScore > b.mScore; });
    if (static_cast<int>(aBoard.mRows.size()) > LB_MAX_ROWS)
        aBoard.mRows.resize(LB_MAX_ROWS);
    Save();
}

// ---- v3.76 (Bubba): the Tree of Wisdom board ------------------------------------------------------
// One tree per profile that never starts over, so this board ranks the profiles' trees against each other instead of
// runs. File <folder>/_trees.txt: "T <feet> <date> <profile name>" per profile.
struct TreeRow { uint32_t mFeet; std::string mDate; std::string mName; };
static std::vector<TreeRow> gTrees;
static bool gTreesLoaded = false;

static std::string TreeFile() { return Folder() + "/_trees.txt"; }

static void LoadTrees()
{
    if (gTreesLoaded)
        return;
    gTreesLoaded = true;
    gTrees.clear();
    FILE* aFP = OpenDiskFile(ToPath(TreeFile()), "rb");
    if (aFP == nullptr)
        return;
    char aLine[256];
    while (fgets(aLine, sizeof(aLine), aFP))
    {
        unsigned int aFeet = 0;
        char aDate[32] = {};
        int aUsed = 0;
        if (aLine[0] != 'T' || sscanf(aLine + 1, "%u %31s %n", &aFeet, aDate, &aUsed) < 2 || aUsed <= 0)
            continue;
        std::string aName = aLine + 1 + aUsed;
        while (!aName.empty() && (aName.back() == '\n' || aName.back() == '\r'))
            aName.pop_back();
        if (!aName.empty())
            gTrees.push_back({ aFeet, aDate, aName });
    }
    fclose(aFP);
}

static void SaveTrees()
{
    MkDir(Folder());
    FILE* aFP = OpenDiskFile(ToPath(TreeFile()), "wb");
    if (aFP == nullptr)
        return;
    for (const TreeRow& aRow : gTrees)
        fprintf(aFP, "T %u %s %s\n", aRow.mFeet, aRow.mDate.c_str(), aRow.mName.c_str());
    fclose(aFP);
    InvalidateFileCache();
}

void Leaderboard_TreeReport(LawnApp* theApp, uint32_t theFeet)
{
    if (theApp == nullptr || theApp->mPlayerInfo == nullptr || (theFeet == 0 && !Cheats_IsFullUnlockProfile(theApp->mPlayerInfo)))
        return;
    LoadTrees();
    const std::string& aName = theApp->mPlayerInfo->mName;
    auto aIt = std::find_if(gTrees.begin(), gTrees.end(), [&](const TreeRow& r) { return r.mName == aName; });
    if (Cheats_IsFullUnlockProfile(theApp->mPlayerInfo))
    {
        // v3.78 (Bubba): a Full Unlock profile's tree is taken off the board (and never put on)
        if (aIt != gTrees.end())
        {
            gTrees.erase(aIt);
            SaveTrees();
        }
        return;
    }
    if (aIt != gTrees.end())
    {
        if (aIt->mFeet == theFeet)
            return;
        aIt->mFeet = theFeet;
        aIt->mDate = Today();
    }
    else
        gTrees.push_back({ theFeet, Today(), aName });
    std::stable_sort(gTrees.begin(), gTrees.end(), [](const TreeRow& a, const TreeRow& b) { return a.mFeet > b.mFeet; });
    SaveTrees();
}

static void ReportOwnTree(LawnApp* theApp)
{
    if (theApp && theApp->mPlayerInfo)
        Leaderboard_TreeReport(theApp, theApp->mPlayerInfo->mChallengeRecords[static_cast<int>(GameMode::GAMEMODE_TREE_OF_WISDOM) - static_cast<int>(GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_1)]);
}

// ---- the panel ------------------------------------------------------------------------------
static int gShown = -1;   // the board on the panel, -1 = closed

static Rect ButtonRect() { return Rect(20, 18, 150, 30); }
static Rect PanelRect() { return Rect(140, 80, 520, 440); }
static Rect PrevRect() { Rect p = PanelRect(); return Rect(p.mX + 12, p.mY + 12, 36, 32); }
static Rect NextRect() { Rect p = PanelRect(); return Rect(p.mX + p.mWidth - 48, p.mY + 12, 36, 32); }
static Rect CloseRect() { Rect p = PanelRect(); return Rect(p.mX + p.mWidth / 2 - 60, p.mY + p.mHeight - 44, 120, 32); }

static void DrawBox(Graphics* g, const Rect& r, const Color& theFill, const Color& theEdge)
{
    g->SetColor(theFill);
    g->FillRect(r);
    g->SetColor(theEdge);
    g->DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
}

bool Leaderboard_ButtonHit(int x, int y) { return ButtonRect().Contains(x, y); }

static Rect TreeButtonRect() { return Rect(12, 556, 150, 30); }   // a guess: bottom-left of the Tree of Wisdom screen
bool Leaderboard_TreeButtonHit(int x, int y) { return TreeButtonRect().Contains(x, y); }
void Leaderboard_DrawTreeButton(Graphics* g, int theMouseX, int theMouseY)
{
    Rect r = TreeButtonRect();
    bool aOver = r.Contains(theMouseX, theMouseY) && gShown < 0;
    DrawBox(g, r, aOver ? Color(170, 130, 60) : Color(125, 90, 40), Color(50, 30, 10));
    PvzpDrawString(g, "LEADERBOARD", r.mX + r.mWidth / 2, r.mY + 21, FONT_BRIANNETOD16, Color(255, 240, 150), DS_ALIGN_CENTER);
}

void Leaderboard_DrawButton(Graphics* g, int theMouseX, int theMouseY)
{
    Rect r = ButtonRect();
    bool aOver = r.Contains(theMouseX, theMouseY) && gShown < 0;
    DrawBox(g, r, aOver ? Color(170, 130, 60) : Color(125, 90, 40), Color(50, 30, 10));
    PvzpDrawString(g, "LEADERBOARD", r.mX + r.mWidth / 2, r.mY + 21, FONT_BRIANNETOD16, Color(255, 240, 150), DS_ALIGN_CENTER);
}

void Leaderboard_Open(LawnApp* theApp, int theBoard)
{
    Load(theApp);
    ReportOwnTree(theApp);   // v3.76: a tree grown before this version gets on the board too
    gShown = std::clamp(theBoard, 0, NUM_LEADERBOARDS - 1);
}

bool Leaderboard_IsOpen() { return gShown >= 0; }
void Leaderboard_Close() { gShown = -1; }

void Leaderboard_Draw(Graphics* g, LawnApp* theApp, int theMouseX, int theMouseY)
{
    if (gShown < 0)
        return;
    Load(theApp);
    g->SetColor(Color(0, 0, 0, 140));
    g->FillRect(0, 0, 800, 600);
    Rect p = PanelRect();
    DrawBox(g, p, Color(70, 50, 30), Color(30, 18, 8));
    DrawBox(g, Rect(p.mX + 4, p.mY + 4, p.mWidth - 8, p.mHeight - 8), Color(95, 70, 42), Color(140, 105, 60));
    PvzpDrawString(g, "LEADERBOARD", p.mX + p.mWidth / 2, p.mY + 34, FONT_HOUSEOFTERROR20, Color(255, 240, 0), DS_ALIGN_CENTER);
    PvzpDrawString(g, BoardName(gShown), p.mX + p.mWidth / 2, p.mY + 58, FONT_BRIANNETOD16, Color(255, 255, 255), DS_ALIGN_CENTER);
    for (int k = 0; k < 2; k++)
    {
        Rect r = k == 0 ? PrevRect() : NextRect();
        DrawBox(g, r, r.Contains(theMouseX, theMouseY) ? Color(170, 130, 70) : Color(120, 88, 45), Color(40, 25, 10));
        PvzpDrawString(g, k == 0 ? "<" : ">", r.mX + r.mWidth / 2, r.mY + 25, FONT_HOUSEOFTERROR20, Color(255, 240, 180), DS_ALIGN_CENTER);
    }
    PvzpDrawString(g, std::format("{} / {}", gShown + 1, static_cast<int>(NUM_LEADERBOARDS)), p.mX + p.mWidth / 2, p.mY + 78,
        FONT_BRIANNETOD12, Color(220, 200, 160), DS_ALIGN_CENTER);

    int aTop = p.mY + 110;
    if (gShown == LB_TREE_OF_WISDOM)
    {
        // v3.76: one row per profile, tallest tree first
        LoadTrees();
        PvzpDrawString(g, "RANK", p.mX + 50, aTop - 10, FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
        PvzpDrawString(g, "PROFILE", p.mX + 170, aTop - 10, FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
        PvzpDrawString(g, "HEIGHT", p.mX + 320, aTop - 10, FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
        PvzpDrawString(g, "DATE", p.mX + p.mWidth - 70, aTop - 10, FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
        if (gTrees.empty())
            PvzpDrawString(g, "No trees yet. Grow one with Tree Food!", p.mX + p.mWidth / 2, aTop + 120, FONT_BRIANNETOD16, Color(230, 220, 200), DS_ALIGN_CENTER);
        static const Color kTreeMedal[3] = { Color(255, 215, 0), Color(210, 210, 225), Color(205, 127, 50) };
        for (int i = 0; i < static_cast<int>(gTrees.size()) && i < LB_MAX_ROWS; i++)
        {
            const TreeRow& aRow = gTrees[i];
            int aY = aTop + i * 28;
            if (i % 2 == 0)
            {
                g->SetColor(Color(0, 0, 0, 40));
                g->FillRect(p.mX + 20, aY - 2, p.mWidth - 40, 26);
            }
            Color aColor = i < 3 ? kTreeMedal[i] : Color(255, 255, 255);
            bool aMine = theApp->mPlayerInfo && aRow.mName == theApp->mPlayerInfo->mName;
            PvzpDrawString(g, std::format("{}.", i + 1), p.mX + 50, aY + 18, FONT_BRIANNETOD16, aColor, DS_ALIGN_CENTER);
            PvzpDrawString(g, aRow.mName.substr(0, 16), p.mX + 170, aY + 18, FONT_BRIANNETOD16, aMine ? Color(140, 255, 140) : aColor, DS_ALIGN_CENTER);
            PvzpDrawString(g, std::format("{} {}", aRow.mFeet, aRow.mFeet == 1 ? "foot" : "feet"), p.mX + 320, aY + 18, FONT_BRIANNETOD16, aColor, DS_ALIGN_CENTER);
            PvzpDrawString(g, aRow.mDate, p.mX + p.mWidth - 70, aY + 18, FONT_BRIANNETOD12, Color(230, 220, 200), DS_ALIGN_CENTER);
        }
        Rect c = CloseRect();
        DrawBox(g, c, c.Contains(theMouseX, theMouseY) ? Color(170, 115, 60) : Color(130, 85, 40), Color(60, 35, 15));
        PvzpDrawString(g, "CLOSE", c.mX + c.mWidth / 2, c.mY + 23, FONT_BRIANNETOD16, Color(255, 240, 200), DS_ALIGN_CENTER);
        return;
    }
    if (Cheats_IsFullUnlockProfile(theApp->mPlayerInfo))
    {
        // v3.78 (Bubba): Full Unlock profiles are off the leaderboards
        PvzpDrawString(g, "Full Unlock profiles aren't on the leaderboards.", p.mX + p.mWidth / 2, aTop + 110, FONT_BRIANNETOD16, Color(230, 220, 200), DS_ALIGN_CENTER);
        PvzpDrawString(g, "Play on a normal profile to get on the board!", p.mX + p.mWidth / 2, aTop + 140, FONT_BRIANNETOD16, Color(230, 220, 200), DS_ALIGN_CENTER);
        Rect c = CloseRect();
        DrawBox(g, c, c.Contains(theMouseX, theMouseY) ? Color(170, 115, 60) : Color(130, 85, 40), Color(60, 35, 15));
        PvzpDrawString(g, "CLOSE", c.mX + c.mWidth / 2, c.mY + 23, FONT_BRIANNETOD16, Color(255, 240, 200), DS_ALIGN_CENTER);
        return;
    }
    const LBBoard& aBoard = gBoards[gShown];
    PvzpDrawString(g, "RANK", p.mX + 70, aTop - 10, FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
    PvzpDrawString(g, Streaks(gShown) ? "STREAK" : "FLAGS", p.mX + p.mWidth / 2, aTop - 10, FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
    PvzpDrawString(g, "DATE", p.mX + p.mWidth - 90, aTop - 10, FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
    if (aBoard.mRows.empty())
        PvzpDrawString(g, "No runs yet. Play it to get on the board!", p.mX + p.mWidth / 2, aTop + 120, FONT_BRIANNETOD16, Color(230, 220, 200), DS_ALIGN_CENTER);
    static const Color kMedal[3] = { Color(255, 215, 0), Color(210, 210, 225), Color(205, 127, 50) };
    for (int i = 0; i < static_cast<int>(aBoard.mRows.size()); i++)
    {
        const LBRow& aRow = aBoard.mRows[i];
        int aY = aTop + i * 28;
        bool aOpenRun = aRow.mId == aBoard.mOpenId;
        if (i % 2 == 0)
        {
            g->SetColor(Color(0, 0, 0, 40));
            g->FillRect(p.mX + 20, aY - 2, p.mWidth - 40, 26);
        }
        Color aColor = i < 3 ? kMedal[i] : Color(255, 255, 255);
        PvzpDrawString(g, std::format("{}.", i + 1), p.mX + 70, aY + 18, FONT_BRIANNETOD16, aColor, DS_ALIGN_CENTER);
        std::string aScore = std::format("{} {}", aRow.mScore, Streaks(gShown) ? (aRow.mScore == 1 ? "round" : "rounds") : (aRow.mScore == 1 ? "flag" : "flags"));
        PvzpDrawString(g, aScore, p.mX + p.mWidth / 2, aY + 18, FONT_BRIANNETOD16, aColor, DS_ALIGN_CENTER);
        PvzpDrawString(g, aRow.mDate, p.mX + p.mWidth - 90, aY + 18, FONT_BRIANNETOD12, Color(230, 220, 200), DS_ALIGN_CENTER);
        if (aOpenRun)
            PvzpDrawString(g, "latest", p.mX + p.mWidth - 30, aY + 18, FONT_BRIANNETOD12, Color(140, 255, 140), DS_ALIGN_CENTER);
    }
    Rect c = CloseRect();
    DrawBox(g, c, c.Contains(theMouseX, theMouseY) ? Color(170, 115, 60) : Color(130, 85, 40), Color(60, 35, 15));
    PvzpDrawString(g, "CLOSE", c.mX + c.mWidth / 2, c.mY + 23, FONT_BRIANNETOD16, Color(255, 240, 200), DS_ALIGN_CENTER);
}

void Leaderboard_Click(LawnApp* theApp, int x, int y)
{
    if (gShown < 0)
        return;
    if (PrevRect().Contains(x, y))
        gShown = (gShown + NUM_LEADERBOARDS - 1) % NUM_LEADERBOARDS;
    else if (NextRect().Contains(x, y))
        gShown = (gShown + 1) % NUM_LEADERBOARDS;
    else if (CloseRect().Contains(x, y) || !PanelRect().Contains(x, y))
        gShown = -1;
    else
        return;
    theApp->PlaySample(SOUND_TAP);
}
