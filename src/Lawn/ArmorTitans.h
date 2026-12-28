// PvZ 1.5 (v5.58, Bubba: "make fusions with him"): the Armor Pumpkin and one of the five basic titans in one plant.
//   Gatling Pumpkin   and a Gatling Pea Turret (`GatlingTurret_HasGun`)
//   Chomp-o'-lantern  and a Titan Chomper Maw (`TitanChomper_Bites`)
//   Jugger-pumpkin    and a Jugger-nut (`JuggerNut_IsTough`, so the only one nothing can crush)
//   Broodkin          and a Brood-shroom (`BroodShroom_Shoots`, asleep by day)
//   Pumpkin Cannon    and a Melon Cannon (`MelonCannon_Aims`)
// Either half is planted on the other, or dropped on it with the Glove (NutTitans.cpp does that for every pair); an Armor
// Pumpkin planted on a titan that's already made of two still only goes around it.
// v5.67 (Bubba: "make pumpkin titants still let stuff on top of it"): each of them is his two tiles' Pumpkin (`GetPumpkinAt`,
// `ArmorPumpkin_Covers`), so plants or a titan can stand in him, and he's put around plants like the Armor Pumpkin.
// Each one does what the other half does, and has the armor's rules too (Claude's picks): 8000 health (Jugger-pumpkin 40000)
// and up to twice that, blasts and boxes heal him, he pulls metal. Ask `ArmorPumpkin_Armored` for a rule about the armor.
// Primal-style Cob Cannons like the other titans. The magnet has a clock of its own (Plant::mArmorState / mArmorWait), so
// the other half's mState and mStateCountdown go on as they are.
#pragma once
#include "../ConstEnums.h"

class Board;
class LawnApp;
class Plant;
namespace Sexy { class Graphics; }

constexpr int ARMOR_JUGGER_HEALTH = 40000;   // the Jugger-nut's and the Armor Pumpkin's

constexpr bool ArmorTitans_IsSeed(SeedType theSeed)
{
    return theSeed >= SeedType::SEED_GATLING_PUMPKIN && theSeed <= SeedType::SEED_CABBAGE_PUMPKIN;
}

bool GatlingPumpkin_Is(const Plant* thePlant);
bool ChompOLantern_Is(const Plant* thePlant);
bool JuggerPumpkin_Is(const Plant* thePlant);
bool Broodkin_Is(const Plant* thePlant);
bool PumpkinCannon_Is(const Plant* thePlant);
bool CabbagePumpkin_Is(const Plant* thePlant);                           // v5.83: him and a Cabbage Cannon, who shoots (CabbageCannon.h)
bool ArmorTitans_Is(const Plant* thePlant);                              // one of the six
bool ArmorTitans_Holds(const Plant* thePlant);                           // v5.77: and without the OG skin, so plants can stand in him
int  ArmorTitans_Lift(const Plant* thePlant);                            // px the titan in the OG skin stands higher, in the pumpkin
// v5.77 (Bubba: "if you plant a titan, and plants its corrisponing titan pumpkin, it unlocks the og skin for them, this is the
// only skin that changes a plant, with this skin you cant plant ontop like before"): how they were in v5.58, a blue and red titan
// standing in a blue and red pumpkin. Unlocked with both on the lawn at once, turned on and off with the Almanac's arrow for the
// ones planted from then on (`Plant::mOgSkin`, saved); one with plants in him already never gets it
SeedType ArmorTitans_Other(SeedType theTitan);                            // the titan he is made from
bool ArmorTitans_OgUnlocked(LawnApp* theApp, SeedType theTitan);
bool ArmorTitans_OgOn(LawnApp* theApp, SeedType theTitan);
void ArmorTitans_ToggleOg(LawnApp* theApp, SeedType theTitan);
bool ArmorTitans_PlantsOg(LawnApp* theApp, SeedType theTitan);           // for the planting rules: OgOn, or the skin of the one a Glove is moving
void ArmorTitans_SetMoving(const Plant* thePlant);
bool ArmorPumpkin_Armored(const Plant* thePlant);                        // one of them or the Armor Pumpkin himself
bool ArmorTitans_Unlocked(LawnApp* theApp, SeedType theTitan);           // made one before: he's in the Almanac
bool ArmorTitans_Unlock(LawnApp* theApp, SeedType theTitan);             // true the first time
SeedType    ArmorTitans_Fusion(const Plant* thePlant, SeedType theSeed); // what a plant on the lawn turns into when that one is planted on it
const char* ArmorTitans_FusionText(SeedType theTitan);
bool        ArmorTitans_KeyHeld();                                       // v5.67 (Bubba): they only fuse while F is held, else he goes around the titan
SeedType    ArmorTitans_Waiting(Board* theBoard, int theCol, int theRow, SeedType theSeed);   // what F would make on that tile
bool        ArmorTitans_WantsKey(Board* theBoard);                       // the plant in your hand fuses with one on the lawn: F isn't Plant Food now
void        ArmorTitans_DrawHint(Board* theBoard, Sexy::Graphics* g);    // by the mouse
void ArmorTitans_Setup(Plant* thePlant);
void ArmorTitans_Update(Plant* thePlant);                                // his magnet; the other half has its own update
bool ArmorTitans_InMagnet();                                             // that is running right now
void ArmorTitans_PlantFood(Plant* thePlant);                             // the armor's half of it
const char* ArmorTitans_Look(const Plant* thePlant);                     // v5.67: his pictures are mod-art/pt_<look>_*.png
void ArmorTitans_DrawBack(Plant* thePlant, Sexy::Graphics* g);           // v5.67: behind the plants in him
Plant* ArmorTitans_CoffeeFor(Plant* theInside, Plant* thePumpkin);       // v5.67: whom a Coffee Bean on that tile wakes up
bool ArmorTitans_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
