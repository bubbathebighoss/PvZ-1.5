#pragma once
// PvZ 1.5 (v5.93, Bubba): the Tree of Wisdom in Not Very Zen Garden. "add tree of wisdom where zombies eat your tree and
// it gets smaller, they eat and leave and your tree of wisdom has ALOT of hp. your normal tree is not affected."
//   - The 4th button beside the three gardens, for whoever has a Tree of Wisdom. It starts as tall as the real one
//     (at least 10 feet).
//   - Zombies walk in from both sides, eat until they're full and walk off again. Every bite makes the tree smaller.
//   - Waves never stop (NotZen.cpp sends them); it ends when the tree is eaten up.
//   - The real tree is only read (its height), never changed. Best wave: the _tree file next to the gardens' ones.

class Board;
class Zombie;
class LawnApp;
namespace Sexy { class Graphics; }

enum TreeZombieState { TREE_ZOMBIE_NONE, TREE_ZOMBIE_COMING, TREE_ZOMBIE_EATING, TREE_ZOMBIE_LEAVING };   // Zombie::mTreeState

bool    NotZenTree_Has(LawnApp* theApp);           // a Tree of Wisdom from Crazy Dave's shop
void    NotZenTree_Init(Board* theBoard);
bool    NotZenTree_Update(Board* theBoard);        // true: the tree is eaten up
void    NotZenTree_Send(Zombie* theZombie, int theCost);   // a wave zombie: picks his side and how hungry he is
void    NotZenTree_UpdateZombie(Zombie* theZombie);        // Zombie::CheckIfPreyCaught, for a zombie with mTreeState
void    NotZenTree_DrawBackground(Board* theBoard, Sexy::Graphics* g);   // the sky, the hill and the tree
void    NotZenTree_DrawBar(Sexy::Graphics* g);     // how much of it is left
int     NotZenTree_RealFeet(LawnApp* theApp);
int     NotZenTree_LaneY(int theRow);
float   NotZenTree_HillDrop(float theX, int theRow);        // how far down the hill somebody at x stands
