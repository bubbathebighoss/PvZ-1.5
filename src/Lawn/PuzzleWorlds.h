#pragma once
// PvZ 1.5 (v2.79): Puzzle page 2, Vasebreaker and I, Zombie on other worlds (Day, Fog, Roof, Blizzard; v2.80: Pool).
// Each one is a vanilla puzzle game mode (Vasebreaker 9 / I, Zombie 9) with a world flag on: its own background,
// vases or plants, zombie packets, name, save file and trophy. Opens once that kind's level 9 is beaten.

class Board;
class Challenge;
class LawnApp;

enum
{
    PUZZLE_WORLD_NONE = 0,
    PUZZLE_WORLD_DAY,
    PUZZLE_WORLD_FOG,        // the night lawn with fog rolled over it
    PUZZLE_WORLD_ROOF,
    PUZZLE_WORLD_BLIZZARD,   // the day roof, snowy picture and Blizzard weather
    PUZZLE_WORLD_POOL,       // v2.80 (last, so the v2.79 trophies and saves keep their numbers)
    NUM_PUZZLE_WORLDS
};
constexpr int NUM_PUZZLE_WORLD_LEVELS = NUM_PUZZLE_WORLDS - 1;   // per kind (Vasebreaker, I, Zombie)

// mChallengeRecords slots 80..87 (game modes only use 0..71): wins of Vasebreaker Day..Blizzard, then I, Zombie Day..Blizzard;
// v2.80: 88 Vasebreaker Pool, 89 I, Zombie Pool
constexpr int PUZZLE_WORLD_RECORD = 80;
int         PuzzleWorlds_RecordSlot(bool theIZombie, int theWorld);

void        PuzzleWorlds_Start(LawnApp* theApp, bool theIZombie, int theWorld);
void        PuzzleWorlds_ClearFlag();
int         PuzzleWorlds_World();            // PUZZLE_WORLD_NONE unless playing one
bool        PuzzleWorlds_IZombie();          // playing an I, Zombie world (else a Vasebreaker one)
const char* PuzzleWorlds_Name();             // the puzzle's name ("Sunny Smash"...), nullptr if none
const char* PuzzleWorlds_LevelName(bool theIZombie, int theWorld, int theLine);   // v2.80: line 0/1 of the button label
const char* PuzzleWorlds_WorldName(int theWorld);
int         PuzzleWorlds_ScreenWorld(int theColumn);   // the world in each column of Puzzle page 2
bool        PuzzleWorlds_Pool();             // v2.81: Football Zombies swim here (Zombie::ZombieTypeCanGoInPool)
int         PuzzleWorlds_IZombieBrains();    // v2.80: 6 on the Pool (one per lane), else 5
bool        PuzzleWorlds_ZombieBlockedAt(Board* theBoard, int theGridX, int theGridY, int theSeedType);   // non-swimmers off the water
const char* PuzzleWorlds_SaveTag();          // "_pwvday"..., "" if none
int         PuzzleWorlds_Background();       // a BackgroundType, or -1
bool        PuzzleWorlds_Fog();
int         PuzzleWorlds_LeftFogColumn();
bool        PuzzleWorlds_Blizzard();
bool        PuzzleWorlds_MushroomsAwake();   // the day boards keep mushrooms awake (Vasebreaker hands them out)
bool        PuzzleWorlds_NoPots();           // Vasebreaker on the roof: plants need no pot
bool        PuzzleWorlds_NoStartPots();      // no starting pot columns on the roof boards

bool        PuzzleWorlds_Populate(Challenge* theChallenge);        // Vasebreaker vases; false if not a world
bool        PuzzleWorlds_IZombiePlants(Challenge* theChallenge);   // I, Zombie plants; false if not a world
void        PuzzleWorlds_SetPackets(Board* theBoard);              // I, Zombie zombie packets

// ---- PvZ 1.5 (v2.96): the Deluxe endless modes on every world (Bubba) -------------------------------------------
// I, Zombie Endless Deluxe (IZombieDeluxe.h) and Vasebreaker Endless Deluxe: v2.97 (Bubba) every round is on a random
// world, Night (PUZZLE_WORLD_NONE, the vanilla board) or Day, Fog, Roof, Blizzard, Pool. They run the vanilla endless game
// mode with the world flag on, so everything above (background, fog, snow, water lanes, pots) works the same.
// Vasebreaker Endless Deluxe: Gargantuar vases (the dark zombie vase) let out a Gargantuar, a Giga-Gargantuar or a
// Gladiantuar; breaking a vase gives sun (plant vase 75, zombie vase 150, Gargantuar vase 250) and 150 sun buys a new
// plant vase (button at the top left).
#include "../ConstEnums.h"
#include <cstdint>
class GridItem;
namespace Sexy { class Graphics; }

constexpr int VASE_DELUXE_RECORD = 78;   // mChallengeRecords slot: Vasebreaker Endless Deluxe's best streak (v2.97)
constexpr int VASE_DELUXE_PLANT_VASE_COST = 150;
constexpr int VASE_DELUXE_SUN_PLANT = 75, VASE_DELUXE_SUN_ZOMBIE = 150, VASE_DELUXE_SUN_GARG = 250;

void        PuzzleWorlds_SetDeluxe(bool theIZombie, int theWorld);   // after Cheats_ClearModeVariants, before PreNewGame
int         PuzzleWorlds_RandomDeluxeWorld();
bool        PuzzleWorlds_DeluxeNextWorld();      // between rounds: picks the next world, true if a Deluxe mode (then Board::PuzzleWorldsNewRound)
int         PuzzleWorlds_DeluxeSavedWorld();     // saved with the board (-1 if not a Deluxe mode)
void        PuzzleWorlds_DeluxeLoadedWorld(int theWorld);
uint32_t    PuzzleWorlds_DeluxeBest(LawnApp* theApp, bool theIZombie);
bool        PuzzleWorlds_DeluxeSaveStreak(LawnApp* theApp, uint32_t theStreak);   // true: Vasebreaker Deluxe, handled here
bool        PuzzleWorlds_PlacePlant(Challenge* theChallenge, SeedType theSeed, int theCol, int theRow);   // with its pot / Lily Pad

bool        VaseDeluxe_Active();
bool        VaseDeluxe_Open(LawnApp* theApp);            // opens with Vasebreaker 9
void        VaseDeluxe_Start(LawnApp* theApp);
void        VaseDeluxe_AfterPopulate(Challenge* theChallenge);
bool        VaseDeluxe_PotOpened(Challenge* theChallenge, GridItem* thePot);   // true: it let the zombie out itself
bool        VaseDeluxe_IsGargPot(const GridItem* thePot);
void        VaseDeluxe_Draw(Board* theBoard, Sexy::Graphics* g);
bool        VaseDeluxe_MouseDown(Board* theBoard, int x, int y);
void        VaseDeluxe_DrawPage(Sexy::Graphics* g, LawnApp* theApp, int theMouseX, int theMouseY);   // Puzzle page 4
bool        VaseDeluxe_PageClick(LawnApp* theApp, int x, int y);   // true: PLAY
