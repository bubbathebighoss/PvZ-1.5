// PvZ 1.5 (v4.69, Bubba): the 19 Columns mini-game. "add 19 collum to minigames, add buffs and debuffs": a day lawn that is
// 19 columns long instead of 9. The screen shows about 9 of them at a time and scrolls (edges of the screen, arrow keys, the
// wheel or the little map at the bottom). Some plants are stronger on the long lawn and some are weaker (kChanges in
// LongLawn.cpp). A mod challenge (CHALLENGE_LONG_LAWN) started from Mini-games page 2, like the Fusion Lab.
//
// The size itself is LawnCols() / LawnRight() / LawnCam() in GameConstants.h: 9 / 800 / 0 everywhere else. Things on the lawn
// use lawn x (0..1600); the mouse and the UI use screen x, so lawn x = screen x + LawnCam().
#pragma once

#include "../ConstEnums.h"

class LawnApp;
class Board;
class Plant;
class Projectile;
namespace Sexy { class Graphics; class Image; }

constexpr int LONG_LAWN_COLS = 19;
constexpr int LONG_LAWN_WAVES = 30;          // 3 huge waves (v4.71; 2 before)
constexpr int LONG_LAWN_START_SUN = 200;     // a long walk to fill

bool LongLawn_Active();
void LongLawn_SetSize(bool theNewBoard);     // LawnCols() for the level that starts (a new Board: back to 9)
void LongLawn_OverrideWaves(Board* theBoard);
void LongLawn_Update(Board* theBoard);       // scrolling, and sun off the screen picks itself up
void LongLawn_Wheel(int theDelta);
bool LongLawn_MouseDown(Board* theBoard, int x, int y);   // screen x: the little map, the BUFFS button and panel
bool LongLawn_DrawBackground(Board* theBoard, Sexy::Graphics* g, Sexy::Image* theImage);   // true = drawn (the 9-column picture made longer)
void LongLawn_Draw(Board* theBoard, Sexy::Graphics* g);   // the little map, the arrows, the BUFFS button and panel (screen)

int  LongLawn_Change(SeedType theSeed);      // 1 stronger here, -1 weaker here, 0 the same
void LongLawn_DrawPacketMark(Sexy::Graphics* g, float x, float y, SeedType theSeed);
int  LongLawn_ShotPercent(Projectile* theProjectile);   // damage in percent
int  LongLawn_BallDamage(int theDamage);      // the Bowling Bulb's
int  LongLawn_SpikeDamage(int theDamage);
int  LongLawn_FumeRange(int theRange);
int  LongLawn_LobRange(SeedType theSeed);    // the pults' reach in pixels, 0 = no limit
int  LongLawn_MineTime(int theTicks);
int  LongLawn_CobTime(int theTicks);
int  LongLawn_WaveTime(int theTicks, int theWave);       // v4.71: ticks until the next wave, shorter late
int  LongLawn_ZombiePoints(int thePoints, int theWave);  // v4.71 (Bubba): only the later game gets harder
bool LongLawn_StaysAwake(SeedType theSeed);   // v4.71: the Scaredy-shroom, though it's day
int  LongLawn_LaunchTime(Plant* thePlant, int theTicks);   // v4.71 (Bubba): the Scaredy-shroom's wait, shorter the farther the zombie
