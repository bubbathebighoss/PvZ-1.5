#pragma once
// PvZ 1.5 (v5.90, Bubba): the Shoot glove, an item (ShovelTools.h has the shop, the Almanac and the shovel's slot).
// "it can be flipped with a and d, it shoots a powerful shot down a lane." Hold it over a lane and click: the shot starts at the
// glove and flies the way it points, through every zombie. Claude's picks: 1800 damage each, 60 s recharge, the price, the name.

class Board;
namespace Sexy { class Graphics; }

void GloveShot_Reset();                       // Board::InitLevel: no shots, pointing right
bool GloveShot_Holding(Board* theBoard);      // it's in your hand
bool GloveShot_Left();                        // which way it points
void GloveShot_Turn(Board* theBoard, bool theLeft);
bool GloveShot_RightClick(Board* theBoard);   // Android has no A and D: a two-finger tap turns it. true = done
bool GloveShot_MouseDown(Board* theBoard, int x, int y);
void GloveShot_Update(Board* theBoard);
void GloveShot_Draw(Board* theBoard, Sexy::Graphics* g);   // in lawn coordinates
