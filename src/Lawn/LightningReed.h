// PvZ 1.5 (v4.62, Bubba): the Lightning Reed (`SEED_LIGHTNING_REED`, a Primal-style Peashooter underneath), 125 sun, won by
// beating Moon 4: he zaps the closest zombie in his lane and the lanes beside it for light damage, and the zap jumps on to the
// zombies near it. One zap is enough for a Zombie Crow. Plant Food: a storm that hits every zombie in his three lanes.
// Bubba's own animated picture, cut by tools/pvz15/gen_lightning_reed.py.
#pragma once

class Board;
class Plant;
class Zombie;
namespace Sexy { class Graphics; }

bool        LightningReed_Is(const Plant* thePlant);
void        LightningReed_Update(Plant* thePlant);      // instead of Plant::UpdateShooter's peas
void        LightningReed_FoodTick(Plant* thePlant, int theTick);
const char* LightningReed_Art(const Plant* thePlant);

// the bolts, drawn over the lawn; they aren't saved
void        LightningReed_Reset();
void        LightningReed_UpdateBolts(Board* theBoard);
void        LightningReed_AddBolt(float theX1, float theY1, float theX2, float theY2, bool thePurple);   // v4.63: the Volt-shroom's too
void        LightningReed_BoltTo(float theX, float theY, Zombie* theZombie, bool thePurple);
void        LightningReed_DrawBolts(Board* theBoard, Sexy::Graphics* g);
