// PvZ 1.5 (v4.36, Bubba): the Forest, a world in Extra Levels (`CHALLENGE_FOREST`, levels 1-5, Cheats.cpp) on Bubba's
// forest lawn. Bushes (`GRIDITEM_BUSH`) grow on it: plants can't see zombies in or behind a bush, and straight shots stop
// at it, so explosions are the way to go. An explosion burns a bush: the charred picture shows for a second, then the
// tile is a normal empty one. Beating level 1 gives the Beeshooter (`SEED_BEESHOOTER`, a Peashooter underneath): he shoots
// bees forward and backward, sees through bushes, and his bees get stronger flying through flower plants.
#pragma once

class Board;
class GridItem;
class Plant;
class Projectile;
class Zombie;
namespace Sexy { class Graphics; }

constexpr int FOREST_BEE_MAX_POLLEN = 4;   // Bubba: "pollineated the most (4 times)"

void Forest_OnInitLevel(Board* theBoard);          // puts the bushes down (Forest levels, and v4.99: Thunderstrike)
void Forest_UpdateBoard(Board* theBoard);          // the hint when a Forest level starts

GridItem* Forest_AddBush(Board* theBoard, int theGridX, int theGridY);
GridItem* Forest_BushAt(Board* theBoard, int theGridX, int theGridY);   // charred ones too
// v4.41 (Bubba): the final wave's surprise zombies come out of the bushes (like the graves at night)
bool Forest_Ambush(Board* theBoard);               // from Board::SpawnZombiesFromGraves: every bush left lets one out; false = not the Forest
Zombie* Forest_StepOut(GridItem* theBush, int theZombieType, int theWave);   // one zombie out of this bush
bool Forest_IsCharred(const GridItem* theBush);
void Forest_UpdateBush(GridItem* theBush);
void Forest_DrawBush(GridItem* theBush, Sexy::Graphics* g);

bool Forest_ZombieHidden(const Plant* thePlant, Zombie* theZombie);     // true = a bush is in the way of this plant
bool Forest_StopShot(Projectile* theProjectile);   // from Projectile::Update: true = it hit a bush and is gone
void Forest_Explosion(Board* theBoard, int theX, int theY, int theRadius, int theRow, int theRowRange);   // burns the bushes in it
void Forest_BurnRow(Board* theBoard, int theRow, int theCol = -1);  // a Jalapeno (v4.48: or only this column of the lane)

void Forest_BeeShot(const Plant* thePlant, Projectile* theProjectile);  // makes a Beeshooter's pea a bee
const char* Forest_BeeshooterArt(const Plant* thePlant);                 // v4.42: Bubba's moving Beeshooter
void Forest_UpdateBee(Projectile* theProjectile);  // flower plants it flies through
void Forest_DrawBee(const Projectile* theProjectile, Sexy::Graphics* g);
bool Forest_ZombieBehind(Plant* thePlant);
