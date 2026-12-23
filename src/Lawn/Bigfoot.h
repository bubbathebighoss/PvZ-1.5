// PvZ 1.5 (v4.45, Bubba): the Bigfoot Zombie (`Zombie::mBigfoot`, a Zombie Yeti underneath). "He is a variant of the Zombie
// Yeti with more health and the ability to change lanes. Upon death, he will drop a variety of different gemstones ... worth
// 1000." One comes each time Forest level 4 is played again after beating it; also Sandbox, the Map Editor and I, Zombie
// Endless Deluxe. Drawn as Bubba's animated picture (`mod-art/bigfoot_*.png`, cut by tools/pvz15/gen_bigfoot.py).
#pragma once

class Board;
class Zombie;
namespace Sexy { class Graphics; }

inline constexpr int NUM_BIGFOOT_GEMS = 5;   // Coin::mGemKind 1..5: ruby, emerald, sapphire, topaz, amethyst

void Bigfoot_Make(Zombie* theZombie);
void Bigfoot_OnWave(Board* theBoard, int theWave);    // from Board::SpawnZombieWave
void Bigfoot_Update(Zombie* theZombie);               // changes lanes
void Bigfoot_DropGems(Zombie* theZombie, int theX, int theY);
bool Bigfoot_DrawZombie(Zombie* theZombie, Sexy::Graphics* g);
const char* Bigfoot_GemArt(int theKind);              // the picture of a gem in mod-art/
