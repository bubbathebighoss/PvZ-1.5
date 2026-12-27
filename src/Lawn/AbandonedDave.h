// PvZ 1.5 (v5.10, Bubba): Abandoned Dave, a world in Extra Levels (`CHALLENGE_ABANDONED_DAVE`, levels 1-10, Cheats.cpp).
// Vines (`GRIDITEM_VINE`) grow over empty tiles and take them up: only the plain Shovel cuts one, and then the Shovel has to
// recharge. The other levels: a pool full of concrete (3), fog real bad (4), a roof with missing tiles (5), bigger blood
// moons (6), a polluted sea with algae to plant on (8), and Thunderstrike's lightning (7, 9, 10).
#pragma once

#include "../ConstEnums.h"

class Board;
class GridItem;
namespace Sexy { class Graphics; }

constexpr int NUM_DAVE_LEVELS = 10;

struct DaveLevelDef
{
    const char* mName;
    const char* mInfo;       // on its button
    int         mAdventure;  // the Adventure level it's played on
    int         mWaves;      // a huge wave every 10
    int         mPoints;     // % of the usual zombies
    int         mVines;      // vines at the start (0 = no vines in this level)
    int         mVineEvery;  // ticks between two new ones
    int         mVineMax;
};
const DaveLevelDef& AbandonedDave_Def(int theLevel);   // 1..NUM_DAVE_LEVELS

void AbandonedDave_OnInitLevel(Board* theBoard);
void AbandonedDave_Update(Board* theBoard);
void AbandonedDave_DrawGround(Board* theBoard, Sexy::Graphics* g);
int  AbandonedDave_Background();                       // a BackgroundType, or -1
void AbandonedDave_PickZombies(Board* theBoard);

GridItem* AbandonedDave_VineAt(Board* theBoard, int theCol, int theRow);
void AbandonedDave_DrawVine(GridItem* theVine, Sexy::Graphics* g);
// From Board::MouseDownWithTool, before anything else the shovel's slot does: true = the click was about a vine
bool AbandonedDave_ShovelClick(Board* theBoard, int x, int y);

int  AbandonedDave_FogRule();                          // 1 fog, 0 no fog, -1 whatever the lawn has
int  AbandonedDave_LeftFogColumn();
int  AbandonedDave_FogClear(int theSize);              // how far a Plantern reaches
int  AbandonedDave_FogThickness(int theAlpha);        // v5.15: level 5's is see-through
int  AbandonedDave_BlownFogTime(int theTicks);         // how long a Blover keeps the fog away
bool AbandonedDave_Lightning();                        // levels 7, 9 and 10
bool AbandonedDave_BigMoon();                          // level 6
bool AbandonedDave_Polluted();                         // level 8
bool AbandonedDave_NoPool();                           // level 3: the pool is a Concrete Pit (SandboxTiles.cpp)
void AbandonedDave_DrawPoolEdge(Board* theBoard, Sexy::Graphics* g);   // level 3: instead of the pool picture
bool AbandonedDave_Algae(int theCol, int theRow);      // level 8: water you can plant on
bool AbandonedDave_HoleBlocks(Board* theBoard, int theCol, int theRow, SeedType theSeedType);   // level 5: only plants that fly
bool AbandonedDave_HoleStops(Board* theBoard, int theCol, int theRow, SeedType theSeedType);    // the same rule for any hole (v5.44: the Broken Roof tile)
