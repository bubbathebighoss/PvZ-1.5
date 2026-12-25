// PvZ 1.5 (v5.38, Bubba): the Peanut Titan ("juggernut plus titan pea") and Chompizilla ("juggernut plus chomper maw").
// A Jugger-nut and a Gatling Pea Turret, or a Jugger-nut and a Titan Chomper Maw: either one planted on the other, or
// dropped on it with the Glove. `SEED_PEANUT_TITAN` and `SEED_CHOMPIZILLA`, Primal-style Cob Cannons like the other titans.
// They are the other titans' code: the Jugger-nut's health, nut power and crushing immunity (`JuggerNut_IsTough`), with
// the turret's gun (`GatlingTurret_HasGun`) or the Maw's mouth (`TitanChomper_Bites`).
#pragma once
#include "../ConstEnums.h"

class Board;
class LawnApp;
class Plant;
namespace Sexy { class Graphics; }

bool   PeanutTitan_Is(const Plant* thePlant);
bool   Chompizilla_Is(const Plant* thePlant);
bool   NutTitans_Is(const Plant* thePlant);              // one of the two
bool   PeanutTitan_Unlocked(LawnApp* theApp);            // made one before: he's in the Almanac (GatlingTurret.cpp has the bits)
bool   Chompizilla_Unlocked(LawnApp* theApp);
Plant* NutTitans_Target(Board* theBoard, int theCol, int theRow, SeedType theSeed);   // the titan there that this one fuses with
void   NutTitans_Make(Plant* theHalf, SeedType theSeed);
void   NutTitans_Setup(Plant* thePlant);
void   PeanutTitan_Muzzle(const Plant* thePlant, int thePea, int& theX, int& theY);
bool   PeanutTitan_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
