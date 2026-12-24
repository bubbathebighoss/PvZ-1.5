// PvZ 1.5 (v5.11, Bubba): the Copper Reed (`SEED_COPPER_REED`, a Primal-style Peashooter underneath), 25 sun. He doesn't shoot.
// Every lightning strike on him grows his rust by one level (v5.19, Bubba; it was a timer before), up to three. The rust is a layer over him with its own health (v5.18, Bubba): 50, 150 or 450. Zombies that
// eat it up get sick: 20 damage, 50 damage, or dead. He lives on without it with his own 300, and the next strike starts it again.
// He grabs lightning out of the sky, by day too: it hurts the zombies in the 3x3 around him and powers up the Lightning Reeds
// there. In Thunderstrike every bolt goes to a Copper Reed. Plant Food: lightning on zombies and on every Lightning Reed.
// Won in Zombie Lab Endless (v5.19, Bubba: that's where a plant goes when Bubba names no other place), and always there to
// pick in Thunderstrike.
#pragma once

class Board;
class Plant;
class Zombie;

bool        CopperReed_Is(const Plant* thePlant);
int         CopperReed_RustLevel(const Plant* thePlant);     // 1 to 3, 0 = no rust on him
int         CopperReed_RustHealth(const Plant* thePlant);
const char* CopperReed_Art(const Plant* thePlant);
void        CopperReed_Setup(Plant* thePlant);
void        CopperReed_Update(Plant* thePlant);
void        CopperReed_Grab(Plant* thePlant, int thePowerTicks);   // 0 = the Lightning Reeds stay powered up for good (Thunderstrike)
void        CopperReed_FoodTick(Plant* thePlant, int theTick);

void        CopperReed_Bitten(Plant* thePlant, Zombie* theZombie);     // after a bite: whoever is eating him gets sick once the rust is gone
void        CopperReed_Swallowed(Plant* thePlant, Zombie* theZombie);  // before he dies, rust and all
void        CopperReed_UpdateSick(Zombie* theZombie);
