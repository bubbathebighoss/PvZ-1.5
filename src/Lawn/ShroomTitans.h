// PvZ 1.5 (v5.40, Bubba): the Force-shroom ("titan pea turret plus brood shroom", "he shoots 3X bullets") and the
// Angler-shroom ("chomper maw plus brood shroom", "he shoots 5 spores every 1.5 seconds, stops while eating and shoots
// their heads in an X shape").
// A Brood-shroom and a Gatling Pea Turret, or a Brood-shroom and a Titan Chomper Maw: either one planted on the other, or
// dropped on it with the Glove. `SEED_FORCE_SHROOM` and `SEED_ANGLER_SHROOM`, Primal-style Cob Cannons like the other titans.
// They are the other titans' code: the Force-shroom has the turret's gun (`GatlingTurret_HasGun`), the Angler-shroom the
// Maw's mouth (`TitanChomper_Bites`), a gun and the Tank Maw's heads (`TankMaw_KeepsHeads`). Both sleep in the day.
#pragma once
#include "../ConstEnums.h"

class Board;
class LawnApp;
class Plant;
namespace Sexy { class Graphics; }

constexpr int FORCE_VOLLEYS = 3;       // the turret's 3 bullets, 3 times behind each other (Bubba: 3X)
constexpr int ANGLER_SPORES = 5;       // Bubba
constexpr int ANGLER_WAIT = 150;       // ticks from one 5 to the next (Bubba: 1.5 s)
constexpr int ANGLER_SPORE_GAP = 8;    // ticks between two of the 5

bool   ForceShroom_Is(const Plant* thePlant);
bool   AnglerShroom_Is(const Plant* thePlant);
bool   ShroomTitans_Is(const Plant* thePlant);              // one of the two
bool   ForceShroom_Unlocked(LawnApp* theApp);               // made one before: he's in the Almanac (GatlingTurret.cpp has the bits)
bool   AnglerShroom_Unlocked(LawnApp* theApp);
Plant* ShroomTitans_Target(Board* theBoard, int theCol, int theRow, SeedType theSeed);   // the titan there that this one fuses with
void   ShroomTitans_Make(Plant* theHalf, SeedType theSeed, bool theAwake = false);   // theAwake: an awake Brood-shroom came with the Glove
void   ShroomTitans_Setup(Plant* thePlant);
void   AnglerShroom_Update(Plant* thePlant);
void   ForceShroom_Muzzle(const Plant* thePlant, int thePea, int theVolley, int& theX, int& theY);
void   AnglerShroom_Muzzle(const Plant* thePlant, int& theX, int& theY);
bool   ForceShroom_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);   // (TitanChomper_Draw draws the Angler-shroom)
