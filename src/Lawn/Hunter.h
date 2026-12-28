// PvZ 1.5 (v4.47, Bubba): the Hunter Zombie (`Zombie::mHunter`, a Basic Zombie underneath). "He wields a hunting rifle and
// will fire at the front most plant in his lane in roughly 13 second intervals, either destroying it or dealing heavy damage
// if the plant in question has enough health to tank the shot. his weakness is magnet shroom." In Forest level 5; also
// Sandbox, the Map Editor and I, Zombie Endless Deluxe. Drawn as Bubba's animated picture (`mod-art/hunter_*.png`, cut by
// tools/pvz15/gen_hunter.py).
#pragma once

class Plant;
class Zombie;
namespace Sexy { class Graphics; }

void Hunter_Make(Zombie* theZombie);
void Hunter_OnZombieInit(Zombie* theZombie);     // some of Forest 5's Basic Zombies
void Hunter_Update(Zombie* theZombie);
bool Hunter_Busy(const Zombie* theZombie);       // aiming or shooting: he stands still
bool Hunter_EatPlant(Zombie* theZombie);         // from Zombie::EatPlant: true = he's busy with his rifle
bool Hunter_MagnetCanSteal(Zombie* theZombie);
bool Hunter_MagnetSteal(Zombie* theZombie);      // takes the rifle; true if it did
bool Hunter_DrawZombie(Zombie* theZombie, Sexy::Graphics* g);
