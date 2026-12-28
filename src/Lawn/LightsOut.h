// PvZ 1.5 (v4.44, Bubba): Lights Out!, Forest level 4 and a mini-game (`CHALLENGE_LIGHTS_OUT`, Mini-games page 2). The lawn is
// pitch black: you only see what's near your mouse, near a Plantern, or in a lane a Jalapeno just went off in (other
// explosions flash too). The plants come on a conveyor belt. The plants themselves still see in the dark.
#pragma once

class Board;
struct PvzpWeightedArray;
namespace Sexy { class Graphics; }

bool LightsOut_Active();
void LightsOut_OnInitLevel();
void LightsOut_UpdateBoard(Board* theBoard);
void LightsOut_Draw(Board* theBoard, Sexy::Graphics* g);       // the dark, over the lawn and under the seed bank
void LightsOut_FlashRow(Board* theBoard, int theRow);          // a Jalapeno, from Board::DoFwoosh
void LightsOut_FlashColumn(int theCol);                        // v4.48: a Mega Jalapeno's column
void LightsOut_FlashAt(int theX, int theY, int theRadius);     // any other explosion
int LightsOut_ConveyorSeeds(Board* theBoard, PvzpWeightedArray* theArray);   // how many it put in; 0 = not this level
