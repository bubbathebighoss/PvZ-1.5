#pragma once
// PvZ 1.5 (v4.34, Bubba): Daily Challenge and Random Run.
// Daily Challenge (the DAILY card on the main menu): the map, the 8 plants and the zombies come from
// today's date alone (DailySetup, own random numbers), so every computer with the same version gets the same one.
// You play for a score (kills, plus a bonus for winning and each mower left); the best score of each day and a
// streak of days in a row are kept in <save folder>/userdata/pvz15_daily/<profile>.txt.
// Random Run (Mini-games page 2): the same thing with a new random setup each time; Restart Level keeps it.
// Its best score is kept apart. Played as CHALLENGE_DAILY on Adventure x-8 of its world.

class Board;
class Zombie;
class LawnApp;
namespace Sexy { class Graphics; }
#include <string>

constexpr int DAILY_SEEDS = 8;

bool        Daily_Active();
bool        Daily_IsRandom();
void        Daily_OpenMenu(LawnApp* theApp);        // the DAILY sign: today's setup, best, streak, PLAY
bool        Daily_PlayedToday(LawnApp* theApp);     // v5.29: for NEW TODAY on the main menu
void        Daily_StartRandom(LawnApp* theApp);     // Mini-games page 2: a new Random Run
int         Daily_RandomBest(LawnApp* theApp);      // for the Random Run button
void        Daily_SetPackets(Board* theBoard);      // from Board::InitLevel
void        Daily_OnInitLevel(Board* theBoard);     // starting sun, score reset, today counts for the streak
void        Daily_PickZombies(Board* theBoard);     // from Cheats_SkyPickZombies
int         Daily_ZombiePoints(int theWave);
void        Daily_ZombieKilled(Zombie* theZombie);  // from Zombie::DropLoot
std::string Daily_Won(LawnApp* theApp, Board* theBoard);   // from Cheats_FinishChallenge: the win message
void        Daily_LevelName(std::string& theName);
