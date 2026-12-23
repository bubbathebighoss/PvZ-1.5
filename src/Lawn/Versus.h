#pragma once
// PvZ 1.5 (v4.29, Bubba: "add a versus mode"): VERSUS, its own sign on the main menu right under MORE.
//   Same Computer: one player plants with the mouse, the other sends zombies with the arrow keys and Enter.
//   Against the Computer: play either side; the computer's side has 5 difficulties.
//   Two Computers (v4.33): over the home Wi-Fi. The host plays the plants and runs the match; the joiner sees the
//     host's screen (no sounds) and plays the zombies with the mouse or the keys. See VersusNet.h.
// The plants use sun as always. The zombies earn brains: a little all the time, more from Graves (the zombies'
// Sunflowers, real gravestones in columns 7-9 that a Grave Buster can eat) and 10 for every plant they eat.
// The zombies win when one reaches the house. The plants win when the clock runs out and no zombies are left.
// Bans (optional): before the match each side bans 3 of the other side's plants / zombies.
// v4.57 (Bubba): two more matches, Zombies vs Zombies and Plants vs Plants, in every mode: see VersusTeams.h.
// Played as CHALLENGE_VERSUS on the 1-9 day lawn, with lawn mowers, no waves and nothing saved.
#include "../ConstEnums.h"
#include "misc/KeyCodes.h"

class Board;
class Zombie;
class LawnApp;
namespace Sexy { class Graphics; }

bool    Versus_Active();
bool    Versus_IsTeams();                   // v4.57: Zombies vs Zombies or Plants vs Plants
bool    Versus_PlantsAreHuman();            // a person plants (seed chooser, seed bank)
bool    Versus_SeedBanned(SeedType theSeed);
void    Versus_OpenMenu(LawnApp* theApp);   // the setup screen
void    Versus_CloseMenu(LawnApp* theApp);
void    Versus_Reset(Board* theBoard);      // Board::InitLevel
void    Versus_Update(Board* theBoard);     // Cheats_UpdateBoard
void    Versus_Draw(Board* theBoard, Sexy::Graphics* g);
bool    Versus_MouseDown(Board* theBoard, int x, int y, int theClickCount);   // true: the click is used up
bool    Versus_KeyDown(Board* theBoard, Sexy::KeyCode theKey);
bool    Versus_ZombiesWon(Board* theBoard, Zombie* theZombie);   // true: handled (no game over)
void    Versus_LeaveNet();                  // v4.33: ends a Two Computers connection
int     Versus_TakeAction();                // Cheats_UpdateApp: 1 = PLAY AGAIN, 2 = MENU, 0 = nothing
