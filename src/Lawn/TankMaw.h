// PvZ 1.5 (v5.25, Bubba): the Tank Maw, the third titan: a Gatling Pea Turret planted on a Titan Chomper Maw.
// `SEED_TANK_MAW`, a Primal-style Cob Cannon underneath like the other two, so two tiles wide.
// He shoots like the turret (GatlingTurret.cpp does it). When a zombie gets close he stops and bites like the Maw
// (TitanChomper.cpp does that), and chews twice as fast (Bubba: "Make tank maw chew faster"). Then he shoots the heads of what he ate, TANK_HEADS of each zombie.
// A head hits as hard as that zombie's health was when he swallowed it, so one that other plants shot at first hits less.
#pragma once
#include "../ConstEnums.h"

class Board;
class LawnApp;
class Plant;
class Projectile;
class Zombie;
namespace Sexy { class Graphics; }

constexpr int TANK_HEADS = 3;             // Bubba: "he does the heads x3"
constexpr double TANK_CHEW = 0.5;         // his digestion time next to the Titan Chomper Maw's
constexpr int TANK_HEAD_WAIT = 15;        // ticks from one head to the next
constexpr int TANK_HEADS_KEPT = 16;       // zombies he can keep the heads of at once (Plant::mTankHeads)

bool TankMaw_Is(const Plant* thePlant);
bool TankMaw_KeepsHeads(const Plant* thePlant);   // v5.40: him or the Angler-shroom (ShroomTitans.h): the mouth is their second weapon
bool TankMaw_Unlocked(LawnApp* theApp);   // made one before: he's in the Almanac
Plant* TankMaw_Target(Board* theBoard, int theCol, int theRow, SeedType theSeed);   // the Titan Chomper Maw a turret goes on there, or (v5.41) the turret a Maw goes on
void TankMaw_Make(Plant* theMaw);
void TankMaw_Setup(Plant* thePlant);
void TankMaw_Update(Plant* thePlant);
void TankMaw_KeepHead(Plant* thePlant, Zombie* theZombie);   // about to be swallowed
bool TankMaw_TakeHead(Plant* thePlant, int& theDamage, ZombieType& theType);   // v5.40: the next one, for the Angler-shroom's X
int  TankMaw_HeadsLeft(const Plant* thePlant);
void TankMaw_Muzzle(const Plant* thePlant, int thePea, int& theX, int& theY);
bool TankMaw_Fired(Projectile* theProjectile);               // true: it's a head, not a pea
void TankMaw_DrawHead(Projectile* theProjectile, Sexy::Graphics* g);
