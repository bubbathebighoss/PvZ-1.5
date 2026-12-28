// PvZ 1.5 (v5.42, Bubba): the Melon Cannon, or Titan Melon Barrage, and the four titans he makes with the others.
// Jicamagicker makes him on the Kernel-pult of a Melon-pult, a Kernel-pult and a Melon-pult (GatlingTurret.cpp has the trick).
// He is aimed by hand like a Cob Cannon: 40 melons go up and come down in the 5x3 around the click, about half of them on
// a random zombie in there and the rest anywhere in it.
//   Melon Tank      a Jugger-nut and a Melon Cannon: a wall (`JuggerNut_IsTough`) with the barrage
//   Gatling Cannon  a Gatling Pea Turret and a Melon Cannon: shoots by himself (`GatlingTurret_HasGun`), 5 melons a shot. No barrage
//   Chompomelon     a Titan Chomper Maw and a Melon Cannon: bites (`TitanChomper_Bites`) or shoots. He can't eat while he
//                   reloads or shoot while he eats, and with a zombie close by he reloads twice as fast
//   Broad Cannon    a Brood-shroom and a Melon Cannon: fumes and spores (`BroodShroom_Shoots`) and the barrage
// Either half is planted on the other, or dropped on it with the Glove (NutTitans.cpp does that for every pair).
// Primal-style Cob Cannons like the other titans. Plant::mMelonLoad / mMelonLeft / mMelonX / mMelonRow run the barrage, not
// mState, so the Maw's biting and the Brood-shroom's bursts go on as they are.
#pragma once
#include "../ConstEnums.h"

class Board;
class LawnApp;
class Plant;
class Projectile;
namespace Sexy { class Graphics; class Image; }

constexpr int MELON_BARRAGE = 40;          // melons (Bubba)
constexpr int MELON_FIRST_LOAD = 500;      // ticks until his first one, and
constexpr int MELON_RELOAD = 3000;         // between two (Claude's pick: a Cob Cannon's)
constexpr int MELON_GAP = 4;               // ticks from one melon to the next
constexpr int MELON_REACH = 200;           // px to each side of the click: 5 tiles
constexpr int GATLING_MELONS = 5;          // a shot of the Gatling Cannon (Bubba)

constexpr bool MelonCannon_IsSeed(SeedType theSeed)   // one of the five
{
    return theSeed >= SeedType::SEED_MELON_CANNON && theSeed <= SeedType::SEED_BROAD_CANNON;
}

bool MelonCannon_Is(const Plant* thePlant);
bool MelonTank_Is(const Plant* thePlant);
bool GatlingCannon_Is(const Plant* thePlant);
bool Chompomelon_Is(const Plant* thePlant);
bool BroadCannon_Is(const Plant* thePlant);
bool MelonCannon_Any(const Plant* thePlant);
bool MelonCannon_Aims(const Plant* thePlant);      // one of those you click and aim (v5.83: the Salad Cannon too)
bool MelonCannon_Unlocked(LawnApp* theApp, SeedType theTitan);   // made one before: he's in the Almanac
bool MelonCannon_Unlock(LawnApp* theApp, SeedType theTitan);     // true the first time
SeedType    MelonCannon_Fusion(const Plant* thePlant, SeedType theSeed);   // what that titan turns into with this one on him
const char* MelonCannon_FusionText(SeedType theTitan);
void MelonCannon_Setup(Plant* thePlant);
void MelonCannon_Update(Plant* thePlant);
bool MelonCannon_Ready(const Plant* thePlant);     // a click aims him
bool MelonCannon_Busy(const Plant* thePlant);      // shooting or reloading: a Chompomelon can't bite
void MelonCannon_Fire(Plant* thePlant, int theX, int theY);
void MelonCannon_PlantFood(Plant* thePlant);
bool MelonCannon_ComeDown(Projectile* theMelon);   // from Projectile::UpdateLobMotion; true while it's going up
void MelonCannon_Landed(Projectile* theMelon, Plant* theHit);   // v5.63: a barrage's melon splashes the other side's plants
enum ShotLook { SHOT_HYPNO, SHOT_ICE, SHOT_FIRE };   // v5.83: ice and fire are a Cryo and a Pyro Cannon's cobs (CobTitans.h)
Sexy::Image* MelonCannon_Recolored(Sexy::Image* theShot, ShotLook theLook);   // v5.63: a melon or a cob from a hypnotized plant is purple
bool MelonCannon_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);   // all but the Chompomelon (TitanChomper_Draw)
void MelonCannon_DrawAim(Board* theBoard, Sexy::Graphics* g);   // the 5x3 under the mouse while one is aimed
