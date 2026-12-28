// PvZ 1.5 (v4.58, Bubba): the Skeleton Zombie (`Zombie::mSkeleton`, a Basic Zombie underneath). 200 health; when that is gone he
// falls into a pile of bones that lies there for 7 seconds, then he gets up with all 200 back and walks on. He is only gone for
// good once the pile's own 500 health is gone, and the pile never gets any of it back.
// From Moon level 2 on; also Sandbox, the Map Editor, I, Zombie Endless Deluxe, Versus and the Almanac.
// Bubba's pictures: `mod-art/skeleton_0..11.png` and `skeleton_pile.png`, by tools/pvz15/gen_skeleton.py.
#pragma once

class Zombie;
namespace Sexy { class Graphics; }

enum SkeletonState { SKELETON_NONE, SKELETON_WALKING, SKELETON_PILE };

void Skeleton_Make(Zombie* theZombie);
void Skeleton_OnZombieInit(Zombie* theZombie);          // some of the Moon's Basic Zombies
void Skeleton_Update(Zombie* theZombie);
bool Skeleton_Down(const Zombie* theZombie);            // a pile of bones: doesn't walk or bite
void Skeleton_TakeBodyDamage(Zombie* theZombie, int theDamage);
bool Skeleton_ApplyBurn(Zombie* theZombie);             // explosions: they knock him down, or finish the pile. false = burn him like any zombie
bool Skeleton_DrawZombie(Zombie* theZombie, Sexy::Graphics* g);
