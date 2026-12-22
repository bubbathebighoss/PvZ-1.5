// PvZ 1.5 (v4.42, Bubba): the Lumberjack Zombie (`Zombie::mLumberjack`, a Basic Zombie underneath). "He wields both an axe
// and a wooden log. Once he loses enough health, he places his log, crushing any plants on that tile, and takes out his axe,
// which he eventually uses to deal massive damage to another plant, before continuing down his lane as normal. The log is a
// blocker and has some hp." In the Forest from level 2 on; also Sandbox, the Map Editor and I, Zombie Endless Deluxe.
// Drawn as Bubba's animated picture (`mod-art/lumberjack_*.png`, cut by tools/pvz15/gen_lumberjack.py).
#pragma once

class Board;
class GridItem;
class Plant;
class Projectile;
class Zombie;
namespace Sexy { class Graphics; }

void Lumberjack_Make(Zombie* theZombie);
void Lumberjack_OnZombieInit(Zombie* theZombie);                // some of the Forest's Basic Zombies
void Lumberjack_Update(Zombie* theZombie);
bool Lumberjack_Busy(const Zombie* theZombie);                  // putting the log down or swinging: he stands still
bool Lumberjack_EatPlant(Zombie* theZombie, Plant* thePlant);   // from Zombie::EatPlant: true = the axe instead of a bite
bool Lumberjack_DrawZombie(Zombie* theZombie, Sexy::Graphics* g);

// The log on the lawn (`GRIDITEM_LOG`, its health in mGridItemCounter): straight shots hit it, nothing can be planted there
GridItem* Lumberjack_LogAt(Board* theBoard, int theGridX, int theGridY);
void Lumberjack_UpdateLog(GridItem* theLog);
void Lumberjack_DrawLog(GridItem* theLog, Sexy::Graphics* g);
bool Lumberjack_StopShot(Projectile* theProjectile);            // from Projectile::Update: true = it hit a log and is gone
void Lumberjack_Explosion(Board* theBoard, int theX, int theY, int theRadius, int theRow, int theRowRange);
void Lumberjack_BurnRow(Board* theBoard, int theRow, int theCol = -1);   // a Jalapeno (v4.48: or only this column of the lane)
