// PvZ 1.5 (v5.34, Bubba): the Brood-shroom, the fifth titan: Jicamagicker's trick on the Gloom-shroom of a Puff-shroom, a
// Gloom-shroom and a Puff-shroom side by side (kTricks in GatlingTurret.cpp).
// `SEED_BROOD_SHROOM`, a Primal-style Cob Cannon underneath like the others, so two tiles wide.
// Every 1.9 seconds he attacks: 4 bursts, each 20 piercing damage to all zombies in the 3x5 around him (3 lanes, 5 tiles) and
// one 20 damage spore that flies off the lawn in each of the 8 directions. A mushroom, so he sleeps by day.
#pragma once

class LawnApp;
class Plant;
namespace Sexy { class Graphics; }

constexpr int BROOD_HEALTH = 1000;     // Bubba: not the titans' 600
constexpr int BROOD_WAIT = 190;        // ticks from one attack to the next (Bubba: 1.9 s)
constexpr int BROOD_BURSTS = 4;        // Bubba: 20x4
constexpr int BROOD_BURST_GAP = 28;    // the same as a Gloom-shroom's
constexpr int BROOD_DAMAGE = 20;

bool BroodShroom_Is(const Plant* thePlant);
bool BroodShroom_Shoots(const Plant* thePlant); // v5.39: him, Juggerboard (NutTitans.h) a Broad Cannon (MelonCannon.h) or a Brutter-shroom (KernelTitans.h), who attacks just like him
bool BroodShroom_Unlocked(LawnApp* theApp);     // made one before: he's in the Almanac
void BroodShroom_Setup(Plant* thePlant);
void BroodShroom_Ready(Plant* thePlant);        // the attack part of it, without his health
void BroodShroom_Update(Plant* thePlant);       // from Plant::UpdateAbilities, so only while he's awake
void BroodShroom_FoodTick(Plant* thePlant, int theTick);
bool BroodShroom_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
