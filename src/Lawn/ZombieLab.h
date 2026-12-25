// PvZ 1.5 (v3.92, Bubba): the Zombie Lab. "Add zombie lab witch has some normal zombies, all of zombotany and these 2 guys
// who dont have homes" (the Jack in the Ball-oon and Chrono Zombies). One set level on the day lawn (1-9) drawn as Bubba's
// lab picture (tools/pvz15/zombie_lab.jpg -> gen_zombielab.py -> ZombieLabImage.h), started from its own ZOMBIE LAB button
// on the More menu (v3.93; it was a Challenges card in v3.92). The waves are rewritten after PickZombieWaves and the plant
// zombies are rolled as they are made.
// v3.93 (Bubba): ambush zombies jump out of portals that open on the lawn and close again, and an ENERGY bar fills from
// kills, sun and playing well; 250 energy buys a click on a tile: 50/50 a shield on its column or a laser down its row.
// v3.94 (Bubba): Zombie Lab Endless (the ENDLESS button on the ZOMBIE LAB page): Day Endless on the lab picture with all
// of the above. Every 3 waves Dr. Zomboss comes (one at a time) and a random event happens for 1 wave (`kEvents`, add a
// row to add one): TIDE (columns 3-5 turn to plain water: land plants drown, a Tall-nut can stand in it) and FOG MACHINE
// (a machine in column 1 of the middle lane; fog in a wide cone in front of it, then everything to column 5; Blover
// doesn't help, only a Plantern). Name, save file (_zlendless), best flags in mChallengeRecords[71], a leaderboard.
#pragma once

class Board;
class Zombie;
namespace Sexy { class Graphics; }

void ZombieLab_OverrideWaves(Board* theBoard);
void ZombieLab_OnZombieInit(Zombie* theZombie);
void ZombieLab_Reset();                                   // Board::InitLevel
void ZombieLab_Update(Board* theBoard);                   // Cheats_UpdateBoard
void ZombieLab_OnWave(Board* theBoard, int theWave);      // Board::SpawnZombieWave: the ambush portals
void ZombieLab_ZombieKilled(Zombie* theZombie);           // Zombie::DropLoot: energy
void ZombieLab_SunGained(Board* theBoard, int theAmount); // Board::AddSunMoney: energy
bool ZombieLab_MouseDown(Board* theBoard, int x, int y, int theClickCount);   // the energy bar and the tile click
void ZombieLab_DrawGround(Board* theBoard, Sexy::Graphics* g);   // the portals, under the zombies
void ZombieLab_Draw(Board* theBoard, Sexy::Graphics* g);         // shields, lasers, the bar

constexpr int ZOMBIE_LAB_ENDLESS_RECORD = 71;   // mChallengeRecords slot (GAMEMODE_INTRO's, never played)
bool        ZombieLab_Endless();                  // v3.94: Zombie Lab Endless is being played
void        ZombieLab_StartEndless(class LawnApp* theApp, bool theGods = false, bool thePurgatory = false);   // v4.01: theGods = The Gods (v4.17: Zombie Purgatory)
float       ZombieLab_GetEnergy();                // v4.17: Zombie Purgatory spends it and saves it
void        ZombieLab_SetEnergy(float theEnergy);
void        ZombieLab_AddEnergy(float theEnergy);
void        ZombieLab_ClearEndless();
void        ZombieLab_ToggleFogMachine(Board* theBoard, int theRow);   // v3.95: Sandbox Hazards FOG MACHINE
void        ZombieLab_SandboxEvent(Board* theBoard);                   // v3.95: Sandbox Hazards EVENT
bool        ZombieLab_KeepMusic();                // Zombie::BossDie: Dr. Zomboss dying doesn't stop the endless music
