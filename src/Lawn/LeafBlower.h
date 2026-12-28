// PvZ 1.5 (v4.40, Bubba): the Leaf Blower Zombie (`Zombie::mLeafBlower`, a Basic Zombie underneath). "Instead of eating
// plants, he pushes every plant in his lane back one tile upon coming into contact with one. As a result, the plant on the
// leftmost tile will be flung off the lawn." In the Forest from level 1 on; also Sandbox, the Map Editor and I, Zombie
// Endless Deluxe. Drawn as Bubba's animated picture (`mod-art/leaf_blower_0..8.png`).
#pragma once

class Plant;
class Zombie;
namespace Sexy { class Graphics; }

void LeafBlower_Make(Zombie* theZombie);
void LeafBlower_OnZombieInit(Zombie* theZombie);                // some of the Forest's Basic Zombies
void LeafBlower_Update(Zombie* theZombie);
bool LeafBlower_EatPlant(Zombie* theZombie, Plant* thePlant);   // from Zombie::EatPlant: true = he blew instead of biting
bool LeafBlower_DrawZombie(Zombie* theZombie, Sexy::Graphics* g);
void LeafBlower_SlidePlant(Plant* thePlant);                    // from Plant::Update: a pushed plant sliding to its new tile
