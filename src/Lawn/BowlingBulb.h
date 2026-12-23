// PvZ 1.5 (v4.66, Bubba): the Bowling Bulb (`SEED_BOWLING_BULB`, a Primal-style Peashooter underneath), 200 sun, won by beating
// Moon 3. He rolls a small red ball, then a medium blue one, then a big yellow one, and starts over. A ball gets stronger the
// longer it has been rolling. Like in Wall-nut Bowling it bounces off a zombie into the next lane. On a roof it does half
// damage while it rolls up the slanted part, and speeds up on the flat part.
// A ball is a `Projectile` with `mBowlBall` set (1 red, 2 blue, 3 yellow); it doesn't use the normal shots' motion or collisions.
// Drawn as Bubba's picture (`mod-art/bowling_bulb.png`; the balls are drawn by tools/pvz15/gen_bowling_bulb.py).
#pragma once

class Plant;
class Projectile;
namespace Sexy { class Graphics; }

static constexpr int BOWLING_LAUNCH_RATE = 300;   // a ball every 3 seconds

bool BowlingBulb_Is(const Plant* thePlant);
void BowlingBulb_Shot(Plant* thePlant, Projectile* theProjectile);   // from Primal_OnFire: the pea becomes the next ball
void BowlingBulb_PlantFood(Plant* thePlant);
int BowlingBulb_Damage(const Projectile* theBall);                   // from Projectile::GetDamage
void BowlingBulb_UpdateBall(Projectile* theBall);                    // instead of Projectile::UpdateMotion
void BowlingBulb_DrawBall(const Projectile* theBall, Sexy::Graphics* g);
