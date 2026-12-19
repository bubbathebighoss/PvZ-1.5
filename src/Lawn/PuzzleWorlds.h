#pragma once
// PvZ 1.5 (v2.79): Puzzle page 2, Vasebreaker and I, Zombie on other worlds (Day, Fog, Roof, Blizzard).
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
    NUM_PUZZLE_WORLDS
};
constexpr int NUM_PUZZLE_WORLD_LEVELS = NUM_PUZZLE_WORLDS - 1;   // per kind (Vasebreaker, I, Zombie)

// mChallengeRecords slots 80..87 (game modes only use 0..71): wins of Vasebreaker Day..Blizzard, then I, Zombie Day..Blizzard
constexpr int PUZZLE_WORLD_RECORD = 80;
int         PuzzleWorlds_RecordSlot(bool theIZombie, int theWorld);

void        PuzzleWorlds_Start(LawnApp* theApp, bool theIZombie, int theWorld);
void        PuzzleWorlds_ClearFlag();
int         PuzzleWorlds_World();            // PUZZLE_WORLD_NONE unless playing one
bool        PuzzleWorlds_IZombie();          // playing an I, Zombie world (else a Vasebreaker one)
const char* PuzzleWorlds_Name();             // "Vasebreaker: Day"..., nullptr if none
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
