// PvZ 1.5 (v4.69, Bubba): the 19 Columns mini-game. "add 19 collum to minigames, add buffs and debuffs": a day lawn that is
// 19 columns long instead of 9. The screen shows about 9 of them at a time and scrolls (edges of the screen, arrow keys, the
// wheel or the little map at the bottom). Some plants are stronger on the long lawn and some are weaker (kChanges in
// LongLawn.cpp). A mod challenge (CHALLENGE_LONG_LAWN) started from Mini-games page 2, like the Fusion Lab.
//
// v4.73 (Bubba): two more of them on Mini-games page 3: 19 Rows (CHALLENGE_LONG_ROWS: 19 lanes, the normal 9 columns) and
// 19 19 19! (CHALLENGE_LONG_BOTH: 19 by 19). LongLawn_Active() is true in all three.
// v4.75 (Bubba): 19 Rows has no plant buffs or nerfs (LongLawn_Change and the functions after it do nothing there).
//
// The size itself is LawnCols() / LawnRight() / LawnCam() in GameConstants.h: 9 / 800 / 0 everywhere else. Things on the lawn
// use lawn x (0..1600); the mouse and the UI use screen x, so lawn x = screen x + LawnCam().
// The same downwards: LawnRows() / LawnLanes() / LawnBottom(), and lawn y = screen y + LawnCamY().
//
// v4.80 (Bubba): Sandbox and the Map Editor can pick any size up to 25 by 25 (Cheats_PickedLawnSize; saved in custom maps).
// LongLawn_Scrolls() is true on every lawn bigger than the screen, LongLawn_Active() only in the three mini-games (their
// waves, sun, mowers and buffs). A tall lawn (LawnTall()) keeps its world: the pool lawn gets more pools, the roof more roof.
#pragma once

#include "../ConstEnums.h"

class LawnApp;
class Board;
class Plant;
class Projectile;
namespace Sexy { class Graphics; class Image; }

bool LongLawn_Active();
void LongLawn_SetSize(bool theNewBoard);     // LawnCols() and LawnRows() for the level that starts (a new Board: back to normal)
void LongLawn_PickRows(Board* theBoard);     // v4.80: the rows, once the board knows its world
bool LongLawn_WaterLane(int theRow);         // v4.80: on a tall pool lawn
bool LongLawn_Scrolls();                     // v4.80: any lawn bigger than the normal one
void LongLawn_OverrideWaves(Board* theBoard);
void LongLawn_Update(Board* theBoard);       // scrolling, and sun off the screen picks itself up
void LongLawn_Wheel(int theDelta);
bool LongLawn_OnMap(Board* theBoard, int x, int y);   // v4.80: the mouse is on the little map
bool LongLawn_WheelOnLawn();                 // v4.80: in Sandbox, the wheel is for the lawn right now
bool LongLawn_MouseDown(Board* theBoard, int x, int y);   // screen x: the little map, the BUFFS button and panel
bool LongLawn_DrawBackground(Board* theBoard, Sexy::Graphics* g, Sexy::Image* theImage);   // true = drawn (the 9-column picture made longer)
bool LongLawn_DrawPicture(Board* theBoard, Sexy::Graphics* g, Sexy::Image* theImage, int theX, int theY);   // v4.80: the same for a picture that isn't the game's
void LongLawn_Draw(Board* theBoard, Sexy::Graphics* g);   // the little map, the arrows, the BUFFS button and panel (screen)

bool LongLawn_PastNormal(float theX, float theY);          // v4.80: on a part of the lawn the normal one doesn't have
bool LongLawn_OffScreen(float theX, float theY);           // v4.73: too far off the screen to draw

int  LongLawn_Waves();
int  LongLawn_StartSun();
// v4.73: with 19 rows
int  LongLawn_FirstWave(int theTicks);       // more time to set up
int  LongLawn_SunTime(int theTicks);         // ticks until the next sun from the sky
int  LongLawn_RefreshSpeed();                // how fast the seed packets recharge
bool LongLawn_HasMowers();                   // mod challenges have none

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
int  LongLawn_LaunchTime(Plant* thePlant, int theTicks);   // v4.71 (Bubba): the Scaredy-shroom's wait, shorter the farther the zombie (v4.73: and the Threepeater's and Starfruit's with 19 rows)

// v4.80 (Bubba): the LAWN SIZE panel (Sandbox's SIZE button, the Map Editor's SETTINGS)
void LongLawn_OpenSize(Board* theBoard);
bool LongLawn_SizeOpen();
void LongLawn_CloseSize();
bool LongLawn_SizeMouseDown(Board* theBoard, int x, int y, int theClickCount);
void LongLawn_DrawSize(Board* theBoard, Sexy::Graphics* g);
