#pragma once
// PvZ 1.5 (v4.13, Bubba): AUTO on the More menu. "autos are auto levels, plant ais fight zombie ais".
//   Plants vs Zombies (CHALLENGE_AUTO_PVZ): a day lawn (1-9). A plant AI picks up the sun and plants Sunflowers,
//     shooters, walls and emergency plants; a zombie AI saves up brains and sends zombies at the weakest lanes, with
//     3 huge pushes. The zombies send for 3 minutes; if the plants hold until the last zombie falls, they win.
//   Football Attack (CHALLENGE_FOOTBALL_ATTACK): "a backward football zombie spawner fights a forwards one, its just
//     football match but only zombies". No plants: a hypnotized team comes in from the house side and walks right,
//     a normal team comes from the right. Getting to the other end is a touchdown; first to AUTO_FOOTBALL_GOAL wins.
//   Auto Chess is Chess.cpp with theAuto set.
// You only watch: clicks on the lawn do nothing (the Menu and SPEED buttons still work). At the end a panel shows who
// won, with WATCH AGAIN and MENU.

class Board;
class Zombie;
class LawnApp;
namespace Sexy { class Graphics; }

constexpr int AUTO_FOOTBALL_GOAL = 5;   // touchdowns to win (a guess)

bool    AutoBattle_Active();                 // either mode
bool    AutoBattle_IsFootball();
void    AutoBattle_Reset(Board* theBoard);   // Board::InitLevel
void    AutoBattle_Update(Board* theBoard);  // Cheats_UpdateBoard
void    AutoBattle_Draw(Board* theBoard, Sexy::Graphics* g);
bool    AutoBattle_MouseDown(Board* theBoard, int x, int y, int theClickCount);   // true: the click is used up
bool    AutoBattle_ZombiesWon(Board* theBoard, Zombie* theZombie);   // true: handled (no game over)
void    AutoBattle_ReachedRight(Zombie* theZombie);   // a hypnotized zombie walked off the right edge
void    AutoBattle_PlantStep(Board* theBoard, int theTick, float theThink, bool theEmergency);   // v4.29: the plant AI, for Versus (theThink: its waits times this)
int     AutoBattle_WeakRow(Board* theBoard, int theRandomPercent);   // v4.29: the lane with the weakest defense
int     AutoBattle_TakeAction();             // Cheats_UpdateApp: 1 = WATCH AGAIN, 2 = MENU, 0 = nothing
