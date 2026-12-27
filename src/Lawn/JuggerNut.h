// PvZ 1.5 (v5.28, Bubba): Jugger-nut, the wall of the titans. Jicamagicker makes one out of a Wall-nut, a Tall-nut and a
// Wall-nut side by side (GatlingTurret.cpp has the trick).
// `SEED_JUGGER_NUT`, a Primal-style Cob Cannon underneath like the others, so two tiles wide.
// He takes damage * 10 / (x + 10), x = the nut plants on the lawn, himself too, and never less than a third of it.
// Nothing can crush him, or what he stands on: `Plant::Squish` and `SquishAllInSquare` ask JuggerNut_Shields.
#pragma once

class LawnApp;
class Plant;
class Zombie;
namespace Sexy { class Graphics; }

constexpr int JUGGER_HEALTH = 32000;   // Bubba (not TITAN_HEALTH)

bool   JuggerNut_Is(const Plant* thePlant);
bool   JuggerNut_IsTough(const Plant* thePlant);      // v5.38: him or one of the titans made out of him (NutTitans.h): takes less damage, can't be crushed, is a nut
int    JuggerNut_Stage(int theHealth, int theMax);    // 1 whole, 3 very cracked, like a Wall-nut
bool   JuggerNut_Unlocked(LawnApp* theApp);           // made one before: he's in the Almanac
int    JuggerNut_Nuts(const Plant* thePlant);         // Bubba's x
double JuggerNut_Share(int theNuts);                  // the part of the damage he takes, 1/3 to 1
void   JuggerNut_Setup(Plant* thePlant);
void   JuggerNut_SyncHealth(Plant* thePlant);         // his health was set, not hurt
void   JuggerNut_Settle(Plant* thePlant);             // gives back the part of the damage since last time that he doesn't take
void   JuggerNut_PlantFood(Plant* thePlant);
bool   JuggerNut_Shields(const Plant* thePlant);      // him, or anything on or under him: can't be crushed
void   JuggerNut_Clank(Plant* thePlant);              // something heavy just hit him
bool   JuggerNut_Stops(Zombie* theZombie);            // a Zomboni or Catapult Zombie has driven into him
bool   JuggerNut_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
