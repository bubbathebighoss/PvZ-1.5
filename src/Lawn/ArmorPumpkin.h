// PvZ 1.5 (v5.45, Bubba): the Armor Pumpkin, "magnet shroom plus 2 pumpkins and a jikimagic. it covers 2 tiles, is immune to
// jack in the box and even heals from it". Jicamagicker's trick on the Magnet-shroom of a Pumpkin, a Magnet-shroom and a
// Pumpkin side by side makes him (kTricks in GatlingTurret.cpp).
// `SEED_ARMOR_PUMPKIN` is a Primal-style Pumpkin, so ask `mSeedType == SEED_PUMPKINSHELL` for a rule about every Pumpkin and
// `ArmorPumpkin_Is` for one about him. He goes around whatever stands on his tile (`mPlantCol`) and the one right of it:
// `Board::GetPumpkinAt`, `GetPlantsOnLawn` and `GetTopPlantAt` find him from both, a loop that compares `mPlantCol` only
// from the left one (`ArmorPumpkin_Covers` knows both).
// A Jack-in-the-Box blast doesn't hurt him or anything inside him, and heals him. He takes metal off zombies like a
// Magnet-shroom, and a Jack-in-the-Box he pulls away heals him too. Ladders don't stay on him.
// v5.58 (Bubba): he moves piece by piece (TitanRig.h), and fuses with the five basic titans (ArmorTitans.h).
// v5.96 (Bubba): the Crown Pumpkin, "aurmor pumpkin plus amour pumpkin, he has double hp and boosts all plants ontop of it", "and
// crown pumpkin REALLY boosts golden titans" (Titan_IsGolden). One Armor Pumpkin planted on another, or dropped on it with a Glove.
// He's an Armor Pumpkin in every way, so `ArmorPumpkin_Is` is true for him too; `CrownPumpkin_Is` is only him. No more fusions.
#pragma once
#include "../ConstEnums.h"

class Board;
class LawnApp;
class Plant;
namespace Sexy { class Graphics; }

constexpr int ARMOR_HEALTH = 8000;       // two Pumpkins
constexpr int CROWN_HEALTH = 2 * ARMOR_HEALTH;   // v5.96 (Bubba): "he has double hp"
constexpr int ARMOR_BLAST_HEAL = 2000;   // from each blast, up to twice his health
constexpr int ARMOR_SPARK_TICKS = 100;   // sparks run over him that long after a heal (Plant::mArmorSpark)
constexpr int ARMOR_BOX_HEAL = 1000;     // from each box he pulls away

constexpr bool ArmorPumpkin_IsSeed(SeedType theSeed) { return theSeed == SeedType::SEED_ARMOR_PUMPKIN || theSeed == SeedType::SEED_CROWN_PUMPKIN; }
bool ArmorPumpkin_Is(const Plant* thePlant);     // v5.96: or a Crown Pumpkin
bool CrownPumpkin_Is(const Plant* thePlant);
bool CrownPumpkin_Unlock(LawnApp* theApp);       // true the first time
bool CrownPumpkin_Unlocked(LawnApp* theApp);
Plant* CrownPumpkin_Under(const Plant* thePlant);   // the Crown Pumpkin that one stands in, on his side
bool ArmorPumpkin_Covers(const Plant* thePlant, int theCol, int theRow);   // he is an Armor Pumpkin, and that tile is one of his two
bool ArmorPumpkin_Unlocked(LawnApp* theApp);     // made one before (GatlingTurret.cpp)
int  ArmorPumpkin_TitanCol(Board* theBoard, int theCol, int theRow);   // v5.67: the same for a titan planted into him
int  ArmorPumpkin_Col(Board* theBoard, int theCol, int theRow);        // his left tile when he's planted there: on a titan he lines up with him
bool ArmorPumpkin_CanStand(Board* theBoard, int theCol, int theRow);
void ArmorPumpkin_Setup(Plant* thePlant);
void ArmorPumpkin_Update(Plant* thePlant);
void ArmorPumpkin_Heal(Plant* thePlant, int theHealth);
void ArmorPumpkin_DrawBack(Plant* thePlant, Sexy::Graphics* g);        // the part behind the plants inside him, drawn by itself (Board.cpp)
float ArmorPumpkin_PullOpen(const Plant* thePlant);                    // px his halves are apart while he pulls something
bool ArmorPumpkin_DrawShell(Plant* thePlant, Sexy::Graphics* g, float theX, float theY, float theOpen, bool theFront);   // v5.58: his back or front, moving
bool ArmorPumpkin_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
