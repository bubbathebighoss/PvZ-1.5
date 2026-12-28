// PvZ 1.5 (v5.69, Bubba): the Test Zombie: "hes a basic zombie with infinite hp, he shows how much damage he took."
// A ZOMBIE_NORMAL with Zombie::mTestZombie set, on Sandbox's Zombies tab only (nothing could ever win against him elsewhere).
// v5.72 (Bubba: "make test zombie not move"): he stands where he is put (only the Deluxe Glove moves him) and eats a plant
// that is right in front of him. The number over his head is all the damage he took since he was put down, and the
// "+N" over it is the last hit. Things that take a whole zombie at once (Tangle Kelp...) can't: they count as 1800, what a
// Cherry Bomb does. Chompers and Maws bite him, like a Gargantuar or a boss.
#ifndef __TESTZOMBIE_H__
#define __TESTZOMBIE_H__

class Board;
class Zombie;
namespace Sexy { class Graphics; }

void TestZombie_Make(Zombie* theZombie);
void TestZombie_Update(Zombie* theZombie);          // from Zombie::Update: counts what he lost and heals him
bool TestZombie_Survives(Zombie* theZombie);        // from Zombie::DieWithLoot: true = he's the Test Zombie and stays
bool TestZombie_RightClick(Board* theBoard, int x, int y);   // lawn x and y; v5.75 (Bubba): a right click removes him
void TestZombie_DrawNumbers(Board* theBoard, Sexy::Graphics* g);

#endif
