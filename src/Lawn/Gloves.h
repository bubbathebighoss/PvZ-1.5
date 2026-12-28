#pragma once
// PvZ 1.5 (v5.86, Bubba): four more glove items (ShovelTools.h has the shop, the Almanac and the shovel's slot).
//   Separate: takes a fused titan or an upgraded plant apart. One half (or the plant the upgrade went on) stays, the other half
//             (or the upgrade) comes back as a seed packet. A titan from Jicamagicker's trick turns back into its plants.
//             NEW FUSIONS AND UPGRADES need a row in kSplits (Gloves.cpp); Take counts its refund from the same rows.
//   Exchange: click two plants and they swap places. Same layer only: Pumpkins with Pumpkins, bare pots with bare pots...
//   Take:     digs a plant up and gives back all the sun it cost, with everything that went into it, and its seed packets
//             are done recharging (v5.87). In levels where plants
//             don't cost sun (conveyor belts, Vasebreaker) it gives back the seed packets.
//   Heal:     everybody on the clicked tile is back at full health.

#include "../ConstEnums.h"
#include <vector>

class Board;
class Plant;

bool Gloves_SeparateMouseDown(Board* theBoard, int x, int y);
bool Gloves_ExchangeMouseDown(Board* theBoard, int x, int y);
bool Gloves_TakeMouseDown(Board* theBoard, int x, int y);
bool Gloves_HealMouseDown(Board* theBoard, int x, int y);
int  Gloves_SunCost(SeedType theSeed);   // everything that went into it
bool Gloves_Rearranging();               // a plant is being put back, not planted: no Mirror zombie for it

// in ShovelTools.cpp, shared by all the gloves
SeedType ShovelTools_PlantedAs(Plant* thePlant);
Plant*   ShovelTools_MovePlant(Board* theBoard, Plant* thePlant, int theCol, int theRow);
Plant*   ShovelTools_Held(Board* theBoard);              // nullptr = nobody
void     ShovelTools_Hold(Board* theBoard, Plant* thePlant);
void     ShovelTools_Hint(Board* theBoard, const char* theText);
void     ShovelTools_Used(Board* theBoard, int theTool, int theLength = -1);
int      ShovelTools_RechargeTicks(int theTool);
bool     ShovelTools_Drop(Board* theBoard);              // put the item back; always true
