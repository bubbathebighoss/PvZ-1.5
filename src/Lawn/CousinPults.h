// PvZ 1.5 (v5.35, Bubba): three pults that are cousins of the game's own, each a Primal-style plant on top of its cousin:
//     Popcorn-pult    (`SEED_POPCORN_PULT`,    a Kernel-pult):  70 damage, and when the popcorn lands a kernel pops out of it onto the tile behind that zombie
//     Pumpkin-pult    (`SEED_PUMPKIN_PULT`,    a Cabbage-pult): "does alot of damage", one zombie at a time
//     Cantaloupe-pult (`SEED_CANTALOUPE_PULT`, a Melon-pult):   bursts over the zombies' heads, 120 to everything in the 3x3
// Bubba's numbers: 150 sun and 70 damage (Popcorn-pult); 500 sun, 5 s recharge, half the firing speed, 120 damage (Cantaloupe-pult).
// Claude's picks: Pumpkin-pult is 250 sun and 150 damage; the popped kernel does a Kernel-pult's 20;
// a Popcorn-pult never throws butter; none of them can be upgraded (no Cob Cannon, Winter Melon or Iceberg Lettuce on them).
// Plant Food is their cousins' (a shot at every zombie on screen, more than once), so Cantaloupe-pult's bursts add up on a group.
// The shots stay a PROJECTILE_KERNEL / CABBAGE / MELON, told apart by `Projectile::mCousin`.
// Pumpkin-pult and Cantaloupe-pult are Bubba's drawings, Popcorn-pult is a stand-in (tools/pvz15/gen_cousin_pults.py).
#pragma once

class Plant;
class Projectile;
class Zombie;
namespace Sexy { class Graphics; }

enum CousinShot
{
    COUSIN_NONE,
    COUSIN_POPCORN,
    COUSIN_PUMPKIN,
    COUSIN_CANTALOUPE
};

constexpr int POPCORN_DAMAGE = 70;          // Bubba
constexpr int PUMPKIN_PULT_DAMAGE = 150;
constexpr int CANTALOUPE_DAMAGE = 120;      // Bubba
constexpr int CANTALOUPE_LAUNCH_RATE = 600; // Bubba: half a Melon-pult's speed

CousinShot  CousinPults_Kind(const Plant* thePlant);        // COUSIN_NONE for any other plant
bool        CousinPults_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
void        CousinPults_OnFire(Plant* thePlant, Projectile* theShot);   // from Primal_OnFire
int         CousinPults_Damage(const Projectile* theShot);
bool        CousinPults_DrawShot(Projectile* theShot, Sexy::Graphics* g);
bool        CousinPults_BurstsHere(Projectile* theShot);    // a falling cantaloupe over a zombie's head (Projectile::UpdateLobMotion)
void        CousinPults_Burst(Projectile* theShot);         // the 3x3
void        CousinPults_PopKernel(Projectile* theShot, Zombie* theHit);     // the popcorn's kernel, onto the tile behind theHit; never hits theHit, whom the popcorn hit (v5.36, Bubba)
