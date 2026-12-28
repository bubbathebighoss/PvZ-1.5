// PvZ 1.5 (v5.24, Bubba): the Titan Chomper Maw, the second titan. Jicamagicker makes one out of three Chompers side by side
// (GatlingTurret.cpp has the trick).
// `SEED_TITAN_CHOMPER`, a Primal-style Cob Cannon underneath like the turret, so two tiles wide.
// He locks on to a zombie in front of him like a Chomper, and TITAN_CHOMPER_WINDUP ticks later he swallows that one, wherever
// it or he is by then, and every zombie within TITAN_CHOMPER_REACH tiles of his mouth. The Glove can move him in between.
// Then he digests for 8 + 3 * ln(health of everything he swallowed) seconds.
#pragma once

class Board;
class LawnApp;
class Plant;
class Zombie;
namespace Sexy { class Graphics; }

constexpr int   TITAN_CHOMPER_WINDUP = 100;       // ticks from locking on to the bite
constexpr float TITAN_CHOMPER_REACH = 1.5f;       // tiles around his mouth (Bubba)
constexpr int   TITAN_CHOMPER_BOSS_BITE = 1800;   // bosses are too big to swallow

bool TitanChomper_Is(const Plant* thePlant);
bool TitanChomper_Bites(const Plant* thePlant);    // v5.25: him, a Tank Maw (TankMaw.h), Chompizilla (NutTitans.h) or a Chompomelon (MelonCannon.h), who bite and chew just like him
bool TitanChomper_ZombieClose(Plant* thePlant);     // v5.42: one he could lock on to
bool TitanChomper_Lock(Plant* thePlant);            // a zombie is close enough: his mouth starts to open
bool TitanChomper_Unlocked(LawnApp* theApp);      // made one before: he's in the Almanac
int  TitanChomper_DigestTicks(double theToughness);
void TitanChomper_Setup(Plant* thePlant);
void TitanChomper_Update(Plant* thePlant);
void TitanChomper_PlantFood(Plant* thePlant);
float TitanChomper_Jaw(const Plant* thePlant);   // v5.67: degrees his upper jaw is turned, less is wider open
bool TitanChomper_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
