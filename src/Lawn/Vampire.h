// PvZ 1.5 (v4.50, Bubba): the Vampire Zombie (`Zombie::mVampire`, a Basic Zombie underneath), the Moon's first zombie. Eating
// plants heals him, but one bite of a Garlic turns him to ash. In daylight or a Lume-shroom's light he
// stands still with his hands over his face (v4.51) and burns up in 8 seconds.
// On every Moon level; also Sandbox, the Map Editor and I, Zombie Endless Deluxe. Drawn as Bubba's animated
// picture (`mod-art/vampire_0..9.png`, cut by tools/pvz15/gen_vampire.py; `vampire_cover_*` by gen_vampire_cover.py).
#pragma once

class Plant;
class Zombie;
namespace Sexy { class Graphics; }

void Vampire_Make(Zombie* theZombie);
void Vampire_OnZombieInit(Zombie* theZombie);              // some of the Moon's Basic Zombies
void Vampire_Update(Zombie* theZombie);
bool Vampire_Burning(Zombie* theZombie);             // in daylight or a Lume-shroom's light
bool Vampire_EatPlant(Zombie* theZombie, Plant* thePlant); // top of Zombie::EatPlant: true = no bite: it was Garlic, he's gone, or he's burning
void Vampire_Bite(Zombie* theZombie, bool thePlantDied);   // after a bite that hurt a plant: he heals
bool Vampire_DrawZombie(Zombie* theZombie, Sexy::Graphics* g);
