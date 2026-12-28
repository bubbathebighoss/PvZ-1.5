// PvZ 1.5 (v5.81, Bubba): electrical posts, wires and crossing signs, on the Sandbox's and Map Editor's TILES tab. Bubba's words:
// "add electrical posts, these do nothing and gargs can pick them up, they can only have 2, they spawn with one. wires connect
// electrical posts making electric currents, also add crossing signs that work like mining spots and can be picked up by gargs".
//  - E-POST: a Gargantuar's own telephone pole, standing on its tile. Does nothing, and nothing can be planted there.
//  - WIRE: click a post, then another one (or drag from post to post): a current runs between them that hurts zombies going
//    under it. The same two posts again take the wire away. A wire is gone once one of its posts is.
//  - CROSSING: the duck crossing sign some Gargantuars carry. A zombie at it crosses to the lane above or below (50/50), like in
//    a mining zone, but walking. Plants can share its tile.
//  - A Gargantuar walks in with one thing in his hand, so he can pick up one more (Zombie::mGargCarry). He drops it when he falls.
// The tiles themselves are SandboxTile::mPole (SandboxTiles.cpp); the pictures are the game's own.
#pragma once
#include <vector>

class Board;
class Reanimation;
class Zombie;
namespace Sexy { class Graphics; class Color; }

enum PoleKind { POLE_NONE, POLE_POST, POLE_CROSSING };

struct PostWire { int mCol1 = 0, mRow1 = 0, mCol2 = 0, mRow2 = 0; };

void    ElectricPosts_Reset();
bool    ElectricPosts_WireTool(Board* theBoard, int theCol, int theRow, bool theNewClick);   // the WIRE tool on this tile
void    ElectricPosts_CancelWire();                                      // another tool was used
const std::vector<PostWire>& ElectricPosts_Wires();                      // for custom maps
void    ElectricPosts_AddWire(const PostWire& theWire);
void    ElectricPosts_Update(Board* theBoard);                           // the current, and Gargantuars picking things up
void    ElectricPosts_DrawWires(Board* theBoard, Sexy::Graphics* g);     // over the lawn
void    ElectricPosts_DrawPole(Sexy::Graphics* g, int theKind, float theBaseX, float theBaseY, float theScale, float theLean = 0.0f);
void    ElectricPosts_DrawCarried(Zombie* theZombie, Reanimation* theBody, Sexy::Graphics* g, const Sexy::Color& theColor);   // behind his body
