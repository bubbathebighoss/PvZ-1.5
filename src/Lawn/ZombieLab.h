// PvZ 1.5 (v3.92, Bubba): the Zombie Lab. "Add zombie lab witch has some normal zombies, all of zombotany and these 2 guys
// who dont have homes" (the Jack in the Ball-oon and Chrono Zombies). One set level on the day lawn (1-9) drawn as Bubba's
// lab picture (tools/pvz15/zombie_lab.jpg -> gen_zombielab.py -> ZombieLabImage.h), started from its own ZOMBIE LAB button
// on the More menu (v3.93; it was a Challenges card in v3.92). The waves are rewritten after PickZombieWaves and the plant
// zombies are rolled as they are made.
// v3.93 (Bubba): ambush zombies jump out of portals that open on the lawn and close again, and an ENERGY bar fills from
// kills, sun and playing well; 250 energy buys a click on a tile: 50/50 a shield on its column or a laser down its row.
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
