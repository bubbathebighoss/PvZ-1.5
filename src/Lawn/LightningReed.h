// PvZ 1.5 (v4.62, Bubba): the Lightning Reed (`SEED_LIGHTNING_REED`, a Primal-style Peashooter underneath), 125 sun, won by
// beating Moon 4: he zaps the closest zombie in his lane and the lanes beside it for light damage, and the zap jumps on to the
// zombies near it. One zap is enough for a Zombie Crow. Plant Food: a storm that hits every zombie in his three lanes.
// Bubba's own animated picture, cut by tools/pvz15/gen_lightning_reed.py.
#pragma once
#include "../ConstEnums.h"

class Board;
class Plant;
class Zombie;
namespace Sexy { class Graphics; }

bool        LightningReed_Is(const Plant* thePlant);
void        LightningReed_Update(Plant* thePlant);      // instead of Plant::UpdateShooter's peas
void        LightningReed_PowerUp(Plant* thePlant, int theTicks);   // v5.11: zaps twice as fast; 0 = for good
void        LightningReed_UpdatePower(Plant* thePlant);
void        LightningReed_FoodTick(Plant* thePlant, int theTick);
const char* LightningReed_Art(const Plant* thePlant);

// v4.65 (Bubba): the Zaptail (`SEED_ZAPTAIL`, a Primal-style Peashooter underneath), a mini Lightning Reed for 75 sun. Up to 5 on
// one tile, all of them one Plant (`Plant::mZaptails`): a Zaptail planted on a Zaptail joins it, and heals it. They take turns
// zapping. Won by beating Moon 7. Bubba's picture, zaptail_1..5 (gen_zaptail.py).
// Plant Food (Bubba): 1 to 4 do what a Lightning Reed does; all 5 make a storm cloud that goes around the lawn and zaps.
static constexpr int ZAPTAIL_MAX = 5;
bool        Zaptail_Is(const Plant* thePlant);
const char* Zaptail_Art(const Plant* thePlant);
Plant*      Zaptail_StackTarget(Board* theBoard, int theCol, int theRow, SeedType theSeedType);   // the Zaptails a new one can join
void        Zaptail_Join(Plant* theStack, int theCount);

void        Zaptail_StormCloud(Plant* thePlant);

// the bolts and storm clouds, drawn over the lawn; they aren't saved
void        LightningReed_Reset();
void        LightningReed_UpdateBolts(Board* theBoard);
enum BoltColor { BOLT_BLUE = 0, BOLT_PURPLE = 1, BOLT_RED = 2 };   // v5.56: red is the Electric Currant's
void        LightningReed_AddBolt(float theX1, float theY1, float theX2, float theY2, BoltColor theColor);   // v4.63: the Volt-shroom's too
void        LightningReed_BoltTo(float theX, float theY, Zombie* theZombie, BoltColor theColor);
// v4.93: a zap that jumps on from this zombie to the ones near it (a Mortar Zapper-pult's melon); he takes none of it himself
void        LightningReed_JumpFrom(Board* theBoard, Zombie* theZombie, int theDamageFlags, int theJumps, int theDamage);
void        LightningReed_DrawJagged(Sexy::Graphics* g, float theX1, float theY1, float theX2, float theY2, unsigned int theSeed, int theAlpha, BoltColor theColor);   // v5.56
void        LightningReed_DrawBolts(Board* theBoard, Sexy::Graphics* g);
