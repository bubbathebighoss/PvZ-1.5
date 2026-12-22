// PvZ 1.5 (v3.52, Bubba: "add a leaderboard for each endless delux"): the top 10 runs of every Endless Deluxe mode,
// one board per mode (and per map for Survival Endless Deluxe and Zombotany Deluxe), kept for each profile in
// <save folder>/userdata/pvz15_leaderboards/<profile>.txt.
#ifndef PVZ15_LEADERBOARD_H
#define PVZ15_LEADERBOARD_H

#include <cstdint>

class LawnApp;
namespace Sexy { class Graphics; }

enum LeaderboardId
{
    LB_IZ_DELUXE = 0,
    LB_VASE_DELUXE,
    LB_SURVIVAL_NORMAL,     // Survival Endless Deluxe, one per version (SurvivalDeluxe_Version)
    LB_SURVIVAL_5,
    LB_SURVIVAL_6,
    LB_ZTD_FIRST,           // Zombotany Deluxe, one per map (ZTD_WORLD_*)
    LB_ZTD_LAST = LB_ZTD_FIRST + 5,
    LB_DEEP_DARK_ENDLESS,   // v3.76: Deep Dark Sea Endless
    LB_TREE_OF_WISDOM,      // v3.76: every profile's Tree of Wisdom, tallest first (one shared file, not per profile)
    LB_ZOMBIE_LAB_ENDLESS,  // v3.94: Zombie Lab Endless (after the tree so saved board numbers stay)
    NUM_LEADERBOARDS
};

// The board of the Endless Deluxe mode being played, or -1
int         Leaderboard_Current();
// A run's score so far (flags or streak). The same run keeps one row: it's updated as long as the score keeps growing;
// a lower score means a new run.
void        Leaderboard_Report(LawnApp* theApp, uint32_t theScore);
// v3.76: this profile's Tree of Wisdom is now theFeet tall (Challenge::TreeOfWisdomGrow, and when the panel opens)
void        Leaderboard_TreeReport(LawnApp* theApp, uint32_t theFeet);

// The button and the panel, on the Challenges screen
bool        Leaderboard_ButtonHit(int x, int y);
// v3.76: the Tree of Wisdom's own LEADERBOARD button, on its board (bottom-left)
bool        Leaderboard_TreeButtonHit(int x, int y);
void        Leaderboard_DrawTreeButton(Sexy::Graphics* g, int theMouseX, int theMouseY);
void        Leaderboard_DrawButton(Sexy::Graphics* g, int theMouseX, int theMouseY);
void        Leaderboard_Open(LawnApp* theApp, int theBoard);
bool        Leaderboard_IsOpen();
void        Leaderboard_Close();
void        Leaderboard_Draw(Sexy::Graphics* g, LawnApp* theApp, int theMouseX, int theMouseY);
void        Leaderboard_Click(LawnApp* theApp, int x, int y);

#endif
