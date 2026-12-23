// PvZ 1.5 (v4.60, Bubba): the Blood Orange (`SEED_BLOOD_ORANGE`, a Primal-style Cherry Bomb underneath): "a halved version of a
// Cherry Bomb, costing half as much, but only dealing half the damage. Additionally, any zombies that survive the explosion
// receive the Blood Moon effect. He is also a flying plant", so no Flower Pot or Lily Pad. Won by beating Moon 8 (Moon 3 before v4.66).
// Bubba's own animated picture, cut by tools/pvz15/gen_blood_orange.py.
#pragma once

class Plant;
class Zombie;
namespace Sexy { class Graphics; }

constexpr int BLOOD_ORANGE_DAMAGE = 900;        // half a Cherry Bomb's 1800
constexpr int BLOOD_ORANGE_RAGE_TICKS = 500;    // as long as a blood moon (Claude's pick)

bool BloodOrange_Is(const Plant* thePlant);
void BloodOrange_Hit(const Plant* thePlant, Zombie* theZombie);   // from Board::KillAllZombiesInRadius, instead of ApplyBurn
void BloodOrange_UpdateZombie(Zombie* theZombie);                 // counts the blood moon effect down
bool BloodOrange_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
