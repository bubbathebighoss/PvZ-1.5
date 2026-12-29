// PvZ 1.5 (v5.83, Bubba): the Cabbage Cannon, and the titans he makes with the others.
// Jicamagicker makes him on the middle one of 3 Cabbage-pults side by side (GatlingTurret.cpp has the trick). Bubba's rules:
// a cabbage (40 damage) every 0.75 seconds at somebody in his lane, and in the lanes right above and below it.
//   Cabbage Barrage  a Gatling Pea Turret and him: 6 cabbages a shot, with the turret's rhythm and Rapid Charge
//   Cabbage Tank     a Jugger-nut and him: a wall (`JuggerNut_IsTough`) that shoots cabbages for every 100 damage he takes
//   Brood Cannon     a Brood-shroom and him: his fumes (`BroodShroom_Shoots`), with cabbages instead of spores
//   Salad Cannon     a Melon Cannon and him: aimed (`MelonCannon_Aims`), a barrage of kernels, cabbages, melons and butters, and
//                    (v5.84, Bubba: "he shouldnt shoot cabbages normally") nothing by himself
//   Cabbage Maw      a Titan Chomper Maw and him: bites (`TitanChomper_Bites`), and shoots while he chews
//   Cabbage Pumpkin  an Armor Pumpkin and him: one of ArmorTitans.h's, he only shoots with the code here
// Either half is planted on the other, or dropped on it with the Glove (NutTitans.cpp does that for every pair).
// Primal-style Cob Cannons like the other titans. The shooting is on Plant::mCabbageWait, not mLaunchCounter, so the other
// half's clocks go on as they are.
#pragma once
#include "../ConstEnums.h"

class LawnApp;
class Plant;
class Zombie;
namespace Sexy { class Graphics; }

constexpr int CABBAGE_WAIT = 75;         // ticks between two shots (Bubba: 0.75 s)
constexpr int BARRAGE_CABBAGES = 6;      // a shot of the Cabbage Barrage (Bubba)
constexpr int CABBAGE_HURT = 100;        // damage for a shot of the Cabbage Tank (Bubba)

constexpr bool CabbageCannon_IsSeed(SeedType theSeed)   // him and the five that aren't in armor
{
    return theSeed >= SeedType::SEED_CABBAGE_CANNON && theSeed <= SeedType::SEED_CABBAGE_MAW;
}

bool CabbageCannon_Is(const Plant* thePlant);
bool CabbageBarrage_Is(const Plant* thePlant);
bool CabbageTank_Is(const Plant* thePlant);
bool BroodCannon_Is(const Plant* thePlant);
bool SaladCannon_Is(const Plant* thePlant);
bool CabbageMaw_Is(const Plant* thePlant);
bool CabbageCannon_Any(const Plant* thePlant);      // one of the six, or a Cabbage Kernel (KernelTitans.h)
bool CabbageCannon_Lobs(const Plant* thePlant);     // shoots cabbages in an arc: all but the Brood Cannon and the Salad Cannon, and the Cabbage Pumpkin
bool CabbageCannon_Unlocked(LawnApp* theApp, SeedType theTitan);   // made one before: he's in the Almanac
bool CabbageCannon_Unlock(LawnApp* theApp, SeedType theTitan);     // true the first time
SeedType    CabbageCannon_Fusion(const Plant* thePlant, SeedType theSeed);   // what that titan turns into with this one on him
const char* CabbageCannon_FusionText(SeedType theTitan);
void CabbageCannon_Setup(Plant* thePlant);
void CabbageCannon_Update(Plant* thePlant);
void CabbageCannon_Hurt(Plant* thePlant, int theDamage);           // from JuggerNut_Settle: what the Cabbage Tank really lost
void CabbageCannon_FoodTick(Plant* thePlant, int theTick);
void CabbageCannon_Muzzle(const Plant* thePlant, int& theX, int& theY);
ProjectileType CabbageCannon_Shot(const Plant* thePlant);          // v5.97: some of a Cabbage Kernel's are butter
float CabbageCannon_Spread();                                      // px the cabbage being shot lands off its target
bool CabbageCannon_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);   // all but the Cabbage Maw (TitanChomper_Draw)
float CabbageCannon_Kick(const Plant* thePlant);                   // px his barrels are pulled back
