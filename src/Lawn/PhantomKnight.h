// PvZ 1.5 (v4.63, Bubba): the Phantom Knight (`Zombie::mPhantom`, a Basic Zombie underneath), Moon level 5. Slow, with 3000 health
// of armor: the culet (900), the helmet (1000) and the cuirass (1100) come off in that order. He punches plants instead of eating
// them, so Hypno-shrooms and Garlic do nothing to him. When the armor is gone it sets a phantom free: it stays in one place and
// possesses a zombie near it, which doubles that zombie's health; if there is none for long enough, it fades away.
// A Magnet-shroom steals the armor piece by piece. A Lume-shroom's light removes the ghost, a Ghost Pepper hurts it, and a Blover
// or a Hurrikale blows it away.
// Bubba's pictures: `mod-art/phantom_*.png`, by tools/pvz15/gen_phantom_knight.py.
#pragma once

class Board;
class Plant;
class Zombie;
namespace Sexy { class Graphics; }

enum PhantomState { PHANTOM_NONE, PHANTOM_KNIGHT, PHANTOM_GHOST };

void PhantomKnight_Make(Zombie* theZombie);
void PhantomKnight_OnZombieInit(Zombie* theZombie);     // some of Moon 5's Basic Zombies
void PhantomKnight_Update(Zombie* theZombie);           // the knight, the ghost, and a zombie it possesses
float PhantomKnight_Speed(const Zombie* theZombie, float theSpeed);
bool PhantomKnight_IsGhost(const Zombie* theZombie);    // floating free: nothing but the things above touches it
bool PhantomKnight_StandsStill(const Zombie* theZombie);
bool PhantomKnight_EatPlant(Zombie* theZombie, Plant* thePlant);   // true = he punches it (or waits to)
void PhantomKnight_TakeBodyDamage(Zombie* theZombie, int theDamage);
void PhantomKnight_HurtGhost(Zombie* theZombie, int theDamage);    // the Ghost Pepper
void PhantomKnight_RemoveGhost(Zombie* theZombie);      // gone, with a puff
void PhantomKnight_BlowAway(Board* theBoard);           // Blover: every ghost on the lawn
void PhantomKnight_FreePossessed(Zombie* theZombie);    // the ghost leaves the zombie it's in, and takes its health along
bool PhantomKnight_MagnetCanSteal(const Zombie* theZombie);
int  PhantomKnight_MagnetSteal(Zombie* theZombie);      // the piece it took, a MagnetItemType (0 = nothing)
bool PhantomKnight_DrawZombie(Zombie* theZombie, Sexy::Graphics* g);
void PhantomKnight_DrawOver(Zombie* theZombie, Sexy::Graphics* g);  // the ghost around a zombie it possesses
