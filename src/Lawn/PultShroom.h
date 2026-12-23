// PvZ 1.5 (v4.55, Bubba): the Pult-shroom (`SEED_PULT_SHROOM`, a Primal-style Puff-shroom underneath), "hurls puffs at a medium
// range": he lobs a Puff-shroom's puff in a low arc at the first zombie within about 4 tiles. A lob goes over shields, bushes and
// logs, and a roof's slope doesn't stop it. Sleeps in the day. Won by beating Moon 1.
// Drawn as Bubba's animated picture (tools/pvz15/gen_pult_shroom.py); the throw is his own little cap swung over his head.
#pragma once

class Plant;
class Projectile;
class Zombie;

static constexpr int PULT_SHROOM_RANGE = 340;       // a Fume-shroom's; a Puff-shroom's is 230
static constexpr int PULT_SHROOM_LOB_TICKS = 80;    // how long a puff is in the air (a Cabbage-pult's cabbage: 120)

bool PultShroom_Is(const Plant* thePlant);
// v4.65 (Bubba): the Unrooted-shroom (`SEED_UNROOTED_SHROOM`), won by beating Moon 6, 15 sun: his puffs are lobbed "like pults"
// down his whole lane (a Puff-shroom's 20 damage), and he stands on the roof without a Flower Pot. Otherwise a small mushroom
// like the Pult-shroom. Drawn as a stand-in, unrooted_shroom_draft.png (gen_unrooted_shroom.py), until Bubba sends a picture.
bool UnrootedShroom_Is(const Plant* thePlant);
bool PultShroom_Lobs(const Plant* thePlant);        // v4.56: a Pult-shroom, Unrooted-shroom or Mortar-shroom: not a small, close-range Puff-shroom, though it is one underneath
void PultShroom_Lob(Plant* thePlant, Projectile* thePuff, Zombie* theTarget, float theReach = PULT_SHROOM_RANGE);   // from Plant::Fire
const char* PultShroom_Art(const Plant* thePlant);
// The color-changing skin (Bubba): gray on the packet and when planted; a right click on one changes him to the next color.
// Won by beating a Moon level without planting a Pult-shroom (once you have him); on / off with the Almanac's arrow. Looks only.
static constexpr int NUM_PULT_COLORS = 5;           // gray, orange-red, brown, red, green
class Board;
class LawnApp;
bool PultShroom_RightClick(Board* theBoard, int x, int y);
bool PultShroom_AllColors(Board* theBoard);         // one of every color on the lawn right now

int PultShroom_LobTicks(const Plant* thePlant);     // any lobbing plant: how long its shots fly
