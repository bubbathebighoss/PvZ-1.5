#pragma once
// PvZ 1.5 (v3.03): Survival Endless Deluxe (Survival page 4). Survival Endless where every zombie but the bosses can come,
// and every round is on a random world. Three versions (Bubba's design):
//   Normal  - any world: Day, Night, Pool, Fog, Roof, Blizzard
//   5 Lanes - only Day, Night, Roof, Blizzard
//   6 Lanes - only Fog, Pool
// Going from 5 lanes to 6, your top lane is copied to the new bottom lane; going from 6 to 5, the bottom lane's plants
// are refunded. Plants put on water get a free Lily Pad, on the roof a free Flower Pot; plants that can't stay are refunded.
// It is the Pool Endless game mode with this flag on: own background, waves, name, save file (_sdeluxe0..2) and best
// flags (mChallengeRecords[SURVIVAL_DELUXE_RECORD + version]).

class Board;
class LawnApp;
class Zombie;

enum
{
    SD_VERSION_NORMAL = 0,
    SD_VERSION_5_LANES,
    SD_VERSION_6_LANES,
    NUM_SD_VERSIONS
};

enum
{
    SD_WORLD_DAY = 0,
    SD_WORLD_NIGHT,
    SD_WORLD_POOL,
    SD_WORLD_FOG,
    SD_WORLD_ROOF,
    SD_WORLD_BLIZZARD,   // the day roof, snowy picture and Blizzard weather
    NUM_SD_WORLDS
};

constexpr int SURVIVAL_DELUXE_RECORD = 72;   // 72..74 (game modes use 0..71)
// v3.05 (Bubba: "way too hard"): more to start with, more time before each round's first wave, smaller waves
constexpr int SURVIVAL_DELUXE_START_SUN = 200;
constexpr int SURVIVAL_DELUXE_FIRST_WAVE = 3000;   // ticks (a normal survival round waits 1800 at most)
int         SurvivalDeluxe_ZombiePoints(int thePoints);   // two thirds of the normal wave

bool        SurvivalDeluxe_Active();
void        SurvivalDeluxe_ClearFlag();
bool        SurvivalDeluxe_Open(LawnApp* theApp);              // beat Roof survival, like Blizzard Survival
void        SurvivalDeluxe_Start(LawnApp* theApp, int theVersion);
int         SurvivalDeluxe_Version();
const char* SurvivalDeluxe_VersionName(int theVersion);
const char* SurvivalDeluxe_SaveTag();                          // "" unless playing it
const char* SurvivalDeluxe_Name();                             // "Endless Deluxe: Night" etc., or nullptr
int         SurvivalDeluxe_Background();                       // BackgroundType, or -1 unless playing it
bool        SurvivalDeluxe_Blizzard();                         // this round is the Blizzard world
int         SurvivalDeluxe_SavedWorld();                       // for the save file
void        SurvivalDeluxe_LoadedWorld(int theWorld);
void        SurvivalDeluxe_PickZombies(Board* theBoard);       // after the normal survival picks: everything but bosses
void        SurvivalDeluxe_OnZombieInit(Zombie* theZombie);    // the mod's zombies (football, Rally, Gladiantuar, Zombotany 3)
void        SurvivalDeluxe_NewRound(Board* theBoard);          // between rounds: the next world, plants moved over
