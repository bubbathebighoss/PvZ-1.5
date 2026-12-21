#pragma once
// PvZ 1.5 (v2.93): I, Zombie Endless Deluxe (Bubba's ask, from the PvZ DLC Edition). Puzzle PAGE 3 on the challenge
// screen: you pick up to 9 zombie packets from every zombie on the Sandbox Zombies tab (not the bosses), then play
// vanilla I, Zombie Endless (GAMEMODE_PUZZLE_I_ZOMBIE_ENDLESS) with those packets. Zombies that have a vanilla
// I, Zombie packet use it; every other one is SEED_ZOMBIE_DELUXE_FIRST + its Sandbox entry.
// Easter egg: a Puff-shroom sometimes comes as a Marigold, which gives 8 silver coins when it's eaten.
// Own save file (_izdeluxe) and best streak (mChallengeRecords[IZ_DELUXE_RECORD]).
#include "../ConstEnums.h"
#include <vector>
#include <string>

class Board;
class Plant;
class LawnApp;
namespace Sexy { class Graphics; }

constexpr int IZ_DELUXE_RECORD = 79;      // mChallengeRecords slot (game modes use 0..71)
constexpr int IZ_DELUXE_MAX_PICKS = 9;    // I, Zombie Endless has 9 packets

bool        IZDeluxe_Active();                       // playing it
void        IZDeluxe_ClearFlag();
bool        IZDeluxe_Open(LawnApp* theApp);          // opens with I, Zombie Endless (beat I, Zombie 9)
void        IZDeluxe_Start(LawnApp* theApp);
const char* IZDeluxe_SaveTag();                      // "" unless playing it

bool        IZDeluxe_IsSeed(SeedType theSeed);       // a SEED_ZOMBIE_DELUXE_* packet
ZombieType  IZDeluxe_BaseType(SeedType theSeed);
int         IZDeluxe_Cost(SeedType theSeed);
std::string IZDeluxe_SeedName(SeedType theSeed);
bool        IZDeluxe_DrawSeed(Sexy::Graphics* g, SeedType theSeed, float x, float y);   // the zombie, drawn where a packet's zombie goes
void        IZDeluxe_SetPackets(Board* theBoard);
class Challenge;
bool        IZDeluxe_Plants(Challenge* theChallenge);    // Bubba's layouts; true if it placed them
bool        IZDeluxe_Place(Board* theBoard, SeedType theSeed, int theGridX, int theGridY);   // true: placed a Deluxe-only zombie
SeedType    IZDeluxe_SwapPlant(SeedType theSeed);    // the Marigold easter egg
void        IZDeluxe_PlantEaten(Plant* thePlant);    // 8 silver coins from an eaten Marigold

// the picker on Puzzle page 3
void        IZDeluxe_DrawPicker(Sexy::Graphics* g, LawnApp* theApp, int theMouseX, int theMouseY);
void        IZDeluxe_PickerWheel(int theDelta);   // v3.51: the picker's scroll bar
void        IZDeluxe_PickerDrag(int x, int y);
void        IZDeluxe_PickerUp();
int         IZDeluxe_PickerClick(LawnApp* theApp, int x, int y);   // 1: START was clicked with zombies picked
