// PvZ 1.5 (v4.51, Bubba): the Bloom-o-rang (`SEED_BLOOM_O_RANG`, a Primal-style Peashooter underneath), 125 sun, won by beating
// Zombie Lab Endless (v4.55; Moon 1 before). Her boomerangs hit up to 3 zombies on the way out and 3 on the way back, and she catches them. Thrown on the slanted
// part of a roof they bounce off the slope: a bounced one does 5 damage to what it hits, and that's her, unless she's dug up
// before it's back; then it flies on into the next plant or zombie.
// A boomerang is a `Projectile` with `mBoom` set; it doesn't use the normal shots' motion or collisions at all.
// Drawn as Bubba's picture (`mod-art/bloom_o_rang.png`; the boomerang is drawn by tools/pvz15/gen_bloom_o_rang.py).
#pragma once

class Plant;
class Projectile;
namespace Sexy { class Graphics; }

enum BoomPhase { BOOM_NONE, BOOM_OUT, BOOM_BACK, BOOM_BOUNCED };   // Projectile::mBoom

static constexpr int BLOOM_LAUNCH_RATE = 290;   // a throw about every 3 seconds: there and back takes as long

bool BloomORang_Is(const Plant* thePlant);
void BloomORang_Shot(const Plant* thePlant, Projectile* theProjectile);   // from Primal_OnFire: the pea becomes a boomerang
void BloomORang_PlantFood(Plant* thePlant);
void BloomORang_UpdateShot(Projectile* theProjectile);                    // instead of Projectile::UpdateMotion
void BloomORang_DrawShot(const Projectile* theProjectile, Sexy::Graphics* g);
