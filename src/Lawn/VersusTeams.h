#pragma once
// PvZ 1.5 (v4.57, Bubba: "add zombies vs zombies and plants vs plants to versus"): the two mirror matches of Versus.
// Bubba didn't say how they work, so the rules and numbers are Claude's picks.
//   Zombies vs Zombies: both sides earn brains and send zombies, the left team from the house (hypnotized, walking
//     right), the right team from the street. They fight where they meet. A zombie that gets all the way across scores;
//     first to TEAM_GOAL wins, or the one ahead when time is up (tied: a minute of overtime, the next one wins).
//   Plants vs Plants: columns 2-4 belong to the left side, 6-8 to the right (hypnotized, facing left), and either side
//     can plant in column 5. Each side starts with 5 Prize Sunflowers in its back column. Knocking out 3 of the other
//     side's wins, or having more left when time is up. Suns go straight to the side that made them.
// Side 0 is the left one, always a person with the mouse. Side 1 is the computer, the keyboard, or the other computer.
// The setup screen, the bans, the network and the result panel are Versus.cpp's.
#include "misc/Rect.h"
#include <string>
#include <vector>

class Board;
class LawnApp;
class Plant;
class Projectile;
class Zombie;
namespace Sexy { class Graphics; }

enum { VERSUS_MATCH_PVZ, VERSUS_MATCH_ZVZ, VERSUS_MATCH_PVP, NUM_VERSUS_MATCHES };
enum { TEAM_PLAYING = -1, TEAM_LEFT, TEAM_RIGHT, TEAM_DRAW };

struct VersusTeamsSetup
{
    int     mMatch = VERSUS_MATCH_PVZ;
    std::vector<int> mPicks[2];         // Sandbox Zombies-tab entries, or SeedTypes
    bool    mRightHuman = true;
    int     mTicks = 30000;
    // the computer's side
    float   mIncome = 1.0f;
    float   mThink = 1.0f;
    int     mRandomLane = 0;            // %
    int     mBonusSun = 0;              // every 10 seconds
};

// ---- what can be brought (theMatch is ZVZ or PVP) ----
std::vector<int> VersusTeams_Pool(LawnApp* theApp, int theMatch);
int             VersusTeams_MaxPicks(int theMatch);
bool            VersusTeams_CanBan(int theMatch, int theItem);
std::string     VersusTeams_Name(int theMatch, int theItem);
int             VersusTeams_Cost(int theMatch, int theItem);
void            VersusTeams_DrawItem(LawnApp* theApp, Sexy::Graphics* g, int theMatch, int theItem, const Sexy::Rect& theRect);
std::vector<int> VersusTeams_RandomPicks(LawnApp* theApp, int theMatch, const std::vector<int>& theBanned);

// ---- the match ----
void            VersusTeams_Reset(Board* theBoard, const VersusTeamsSetup& theSetup);
int             VersusTeams_Update(Board* theBoard);      // TEAM_PLAYING, or who won
void            VersusTeams_Draw(Board* theBoard, Sexy::Graphics* g, int theMouseX, int theMouseY);
void            VersusTeams_Click(Board* theBoard, int theSide, int x, int y);
void            VersusTeams_Hover(Board* theBoard, int theSide, int x, int y);
void            VersusTeams_Key(Board* theBoard, int theKey);   // the right side; VersusNet::KEY_*
void            VersusTeams_ComputerTakesOver();
std::string     VersusTeams_ResultLine();

// ---- hooks for the game's own files; they do nothing outside these matches ----
bool            VersusTeams_ZombiesFight();               // Zombies vs Zombies is being played
bool            VersusTeams_PlantsFight();                // Plants vs Plants is being played
bool            VersusTeams_TakesSun(Plant* thePlant, int theAmount);   // Plant::UpdateProductionPlant
void            VersusTeams_FlipPea(Zombie* theZombie, Projectile* thePea);  // the left team's Peashooter Zombies
bool            VersusTeams_PrizeHit(Plant* thePlant);    // a blast only hurts a Prize Sunflower
bool            VersusTeams_IsPrize(const Plant* thePlant);   // can't be knocked back either
