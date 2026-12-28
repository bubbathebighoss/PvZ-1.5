#pragma once
// PvZ 1.5 (v3.96, Bubba): the Zombie Maker, the 4th button of the Zombie Lab page. Its own full-screen
// widget over the More menu (like Chess). Bubba: "start of just making a body and head editor where you
// can use images or use already used images, then he will add other stuff", plus accessories (cones,
// buckets, flags, rally flags...), each one either "just for show" or doing its real job.
// A made zombie is a head, a body and up to 3 accessories. Each part is a picture from the game (drawn
// from the zombies' own animations), one of the mod's pictures, or a PNG in the MY PICTURES folder
// (<save folder>/userdata/pvz15_zombie_maker/pictures). They are saved in
// <save folder>/userdata/pvz15_zombie_maker/zombies.txt as key lines, so more parts can be added later.
// Made zombies can be placed in the Lab Sandbox (Zombies tab).

#include "../ConstEnums.h"
#include <memory>
#include <string>
#include <vector>

class LawnApp;
class Board;
class Zombie;
namespace Sexy { class Graphics; class MemoryImage; }

constexpr int ZOMBIE_MAKER_MAX = 16;

void        ZombieMaker_Open(LawnApp* theApp);
void        ZombieMaker_Close(LawnApp* theApp);
bool        ZombieMaker_IsOpen();

int         ZombieMaker_Count();                       // how many made zombies there are
std::string ZombieMaker_Name(int theIndex);
void        ZombieMaker_DrawIcon(Sexy::Graphics* g, int theIndex, float x, float y, float theScale);   // a 50x50 slot at scale 1
std::unique_ptr<Sexy::MemoryImage> ZombieMaker_RenderHead(ZombieType theType);   // v5.25: a game zombie's head as a picture, null if it has none (TankMaw.cpp)
Zombie*     ZombieMaker_Spawn(Board* theBoard, int theIndex, int theRow, float theX);
bool        ZombieMaker_DrawZombie(Zombie* theZombie, Sexy::Graphics* g);   // Zombie::Draw
class Plant;
void        ZombieMaker_Update(Zombie* theZombie);                  // v3.97: abilities, from Zombie::Update
bool        ZombieMaker_RallyCall(Zombie* theZombie, const std::vector<int>& theRows);   // v3.99: true = it called its own picks
void        ZombieMaker_LabWave(Board* theBoard, int theWave, bool theFlagWave);   // v3.98: saved ones join the Zombie Lab waves
bool        ZombieMaker_EatPlant(Zombie* theZombie, Plant* thePlant); // v3.97: true = don't eat it (vaulting)
