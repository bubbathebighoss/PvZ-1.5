// PvZ 1.5 (v5.11, Bubba): the Copper Reed (`SEED_COPPER_REED`, a Primal-style Peashooter underneath), 25 sun. He doesn't shoot.
// He rusts, three levels: 50, 150 and 450 health. Zombies that eat him up get sick from the rust: 20 damage, 50 damage, or dead.
// He grabs lightning out of the sky, by day too: it hurts the zombies in the 3x3 around him and powers up the Lightning Reeds
// there. In Thunderstrike every bolt goes to a Copper Reed. Plant Food: lightning on zombies and on every Lightning Reed.
// Won by beating Thunderstrike, and always there to pick in it.
#pragma once

class Board;
class Plant;
class Zombie;

bool        CopperReed_Is(const Plant* thePlant);
int         CopperReed_RustLevel(const Plant* thePlant);     // 1 to 3
int         CopperReed_TicksToRust(const Plant* thePlant);   // until the next level, 0 = as rusty as he gets
const char* CopperReed_Art(const Plant* thePlant);
void        CopperReed_Setup(Plant* thePlant);
void        CopperReed_Update(Plant* thePlant);
void        CopperReed_Grab(Plant* thePlant, int thePowerTicks);   // 0 = the Lightning Reeds stay powered up for good (Thunderstrike)
void        CopperReed_FoodTick(Plant* thePlant, int theTick);

void        CopperReed_Eaten(Plant* thePlant, Zombie* theZombie);  // before he dies: whoever is eating him gets sick
void        CopperReed_UpdateSick(Zombie* theZombie);
