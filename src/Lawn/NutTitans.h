// PvZ 1.5 (v5.38, Bubba): the Peanut Titan ("juggernut plus titan pea") and Chompizilla ("juggernut plus chomper maw").
// v5.39 (Bubba): and Juggerboard, "just a combo of both" the Jugger-nut and the Brood-shroom.
// A Jugger-nut and a Gatling Pea Turret, a Jugger-nut and a Titan Chomper Maw, or a Jugger-nut and a Brood-shroom: either one planted on the other, or
// dropped on it with the Glove. `SEED_PEANUT_TITAN`, `SEED_CHOMPIZILLA` and `SEED_JUGGERBOARD`, Primal-style Cob Cannons like the other titans.
// They are the other titans' code: the Jugger-nut's health, nut power and crushing immunity (`JuggerNut_IsTough`), with
// the turret's gun (`GatlingTurret_HasGun`) the Maw's mouth (`TitanChomper_Bites`) or the Brood-shroom's fumes and
// spores (`BroodShroom_Shoots`; Juggerboard sleeps by day like him).
#pragma once
#include "../ConstEnums.h"

class Board;
class LawnApp;
class Plant;
namespace Sexy { class Graphics; }

bool   PeanutTitan_Is(const Plant* thePlant);
bool   Chompizilla_Is(const Plant* thePlant);
bool   Juggerboard_Is(const Plant* thePlant);
bool   NutTitans_Is(const Plant* thePlant);              // one of the three
bool   PeanutTitan_Unlocked(LawnApp* theApp);            // made one before: he's in the Almanac (GatlingTurret.cpp has the bits)
bool   Chompizilla_Unlocked(LawnApp* theApp);
bool   Juggerboard_Unlocked(LawnApp* theApp);
Plant* NutTitans_Target(Board* theBoard, int theCol, int theRow, SeedType theSeed);   // the titan there that this one fuses with
Plant* NutTitans_Make(Plant* theHalf, SeedType theSeed, bool theAwake = false);   // theAwake: an awake Brood-shroom came with the Glove. Returns the new titan
void   NutTitans_Setup(Plant* thePlant);
void   PeanutTitan_Muzzle(const Plant* thePlant, int thePea, int& theX, int& theY);
bool   PeanutTitan_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
