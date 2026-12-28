// PvZ 1.5 (v4.61, Bubba): the Scarecrow Zombie, the Zombie Crows and the scarecrow tile.
//   - Scarecrow Zombie (`Zombie::mScarecrow` = SCARECROW_ZOMBIE, a Basic Zombie underneath): when he shows up, six crows fly in
//     from the left and swarm him. Near a plant he sends them to peck it; while he eats himself they stay with him. A crow that
//     dies in the flock is replaced by a new one from offscreen, one that dies pecking isn't.
//     In Plant-o-ween and on the Moon from level 4 on; also Sandbox, the Map Editor, I, Zombie Endless Deluxe and Versus.
//   - Zombie Crow (SCARECROW_CROW, a Basic Zombie underneath with its own update and picture): one without a Scarecrow Zombie
//     picks a lane and pecks its front plant until it's shot down. Crows never count as zombies that are left: a wave or a level
//     doesn't wait for them. A Blover blows them away.
//   - Scarecrow tile (`GRIDITEM_SCARECROW`): two crows fly off it every 20 seconds. Nothing can be planted on it and it stays
//     the whole level, only a Grave Buster eats it. Plant-o-ween, Sandbox and the Map Editor.
// Bubba's pictures: `mod-art/scarecrow_zombie_*.png`, `crow_*.png` and `scarecrow_tile.png`, by tools/pvz15/gen_scarecrow.py.
#pragma once

class Board;
class GridItem;
class Zombie;
namespace Sexy { class Graphics; }

enum ScarecrowKind { SCARECROW_NONE, SCARECROW_ZOMBIE, SCARECROW_CROW };

void Scarecrow_Make(Zombie* theZombie);
void Scarecrow_MakeCrow(Zombie* theZombie);             // a crow on its own, starting where the zombie stands
void Scarecrow_OnZombieInit(Zombie* theZombie);         // some Basic Zombies of Plant-o-ween and the Moon's level 4 and 5
void Scarecrow_Update(Zombie* theZombie);               // the Scarecrow Zombie: sends for his crows
void Scarecrow_UpdateCrow(Zombie* theCrow);             // instead of the zombie's own update
bool Scarecrow_IsCrow(const Zombie* theZombie);
bool Scarecrow_CrowUntouchable(const Zombie* theZombie);   // high up, coming or leaving
void Scarecrow_KillCrow(Zombie* theCrow);
void Scarecrow_BlowAway(Board* theBoard);               // a Blover
bool Scarecrow_DrawZombie(Zombie* theZombie, Sexy::Graphics* g);
void Scarecrow_DrawCrow(Zombie* theCrow, Sexy::Graphics* g);

GridItem* Scarecrow_TileAt(Board* theBoard, int theGridX, int theGridY);
GridItem* Scarecrow_AddTile(Board* theBoard, int theGridX, int theGridY);
int  Scarecrow_CountTiles(Board* theBoard);
void Scarecrow_UpdateTile(GridItem* theTile);
void Scarecrow_DrawTile(GridItem* theTile, Sexy::Graphics* g);

void Scarecrow_OnInitLevel(Board* theBoard);            // Plant-o-ween's two scarecrows
void Scarecrow_OnWave(Board* theBoard, int theWave);    // and its crows that just fly in
