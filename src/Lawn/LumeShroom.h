// PvZ 1.5 (v4.46, Bubba): the Lume-shroom (`SEED_LUME_SHROOM`, a Primal-style Sun-shroom underneath). "They can be planted on
// roof and sleep. Mechanically, they are a combination of Sun-shroom and Plantern, illuminating a large area of the lawn ...
// all zombies within their range lose all of their buffs and drop small sun upon defeat." He lights up while he's awake, for 6
// seconds, then he's gone; asleep he waits for a Coffee Bean. Won by beating Forest 4.
// Drawn as Bubba's pictures (`mod-art/lume_shroom_*.png`, cut by tools/pvz15/gen_lume_shroom.py).
#pragma once

class Board;
class Plant;
class Zombie;
namespace Sexy { class Graphics; }

bool LumeShroom_Is(const Plant* thePlant);
void LumeShroom_Update(Plant* thePlant);              // from Plant::UpdateAbilities, so only while he's awake
void LumeShroom_PlantFood(Plant* thePlant);
float LumeShroom_Power(const Plant* thePlant);
int LumeShroom_TicksLeft(const Plant* thePlant);       // v4.52: ticks of light left (Sandbox stats)        // how bright he is, 0 (asleep) to 1
bool LumeShroom_WholeLawn(const Plant* thePlant);     // his Plant Food: the light reaches everywhere
int LumeShroom_FogSize(const Plant* thePlant);        // tiles of fog he clears each way, 0 = none
bool LumeShroom_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);

// `Zombie::mLumeLit`: he's in a Lume-shroom's light now, or (`mLumeMarked`, v4.51) was in his Plant Food's. What counts as a buff is skipped while it's on: a Lifeguard's whistle,
// the Giga-Gladiantuar's roar, a Coffee Bean Zombie's and a Plantern Zombie's speed, an angry Newspaper (or made) Zombie's.
// `Zombie::mLumeShine`: only the light itself, for the Vampire Zombie.
void LumeShroom_UpdateZombie(Zombie* theZombie);      // from Zombie::Update
void LumeShroom_ZombieDied(Zombie* theZombie);        // from Zombie::DropLoot: a small sun
