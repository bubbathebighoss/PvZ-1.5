// PvZ 1.5 (v5.57, Bubba: "he is the same as pvz 2 but he can shoot up roofs"): the Electric Pea (`SEED_ELECTRIC_PEA`, a
// Primal-style Peashooter underneath), won in Zombie Lab Endless. PvZ 2's Electric Peashooter: his orb goes through every zombie
// in the lane for a little damage, and every half second lightning jumps from it to 2 zombies in its lane and the lanes beside it.
// The orb follows the slant of a roof instead of hitting it. Plant Food: 3 big orbs at the closest zombies, each bursts into 6.
// Bubba's own picture, cut by tools/pvz15/gen_electric_pea.py.
#pragma once

class Plant;
class Projectile;
namespace Sexy { class Graphics; }

constexpr int ELECTRIC_PEA_LAUNCH_RATE = 240;   // PvZ 2's 2.25 to 2.4 seconds

enum ElectricOrb   // Projectile::mOrb
{
    ORB_NONE = 0,
    ORB_NORMAL,
    ORB_BIG,       // Plant Food's
    ORB_SMALL      // what a big one bursts into
};

bool ElectricPea_Is(const Plant* thePlant);
void ElectricPea_Shot(Projectile* theProjectile);                       // his pea becomes an orb (from Primal_OnFire)
void ElectricPea_FoodTick(Plant* thePlant, int theTick);
void ElectricPea_UpdateOrb(Projectile* theOrb);                         // instead of Projectile::UpdateMotion
int  ElectricPea_OrbDamage(const Projectile* theOrb);
void ElectricPea_DrawOrb(Projectile* theOrb, Sexy::Graphics* g);
