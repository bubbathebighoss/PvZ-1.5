// PvZ 1.5 (v4.66, Bubba): the Bowling Bulb (`SEED_BOWLING_BULB`, a Primal-style Peashooter underneath), 200 sun, won by beating
// Moon 8 (v4.68; Moon 3 in v4.66). He rolls a small red ball, then a medium blue one, then a big yellow one, and starts over. A ball gets stronger the
// longer it has been rolling. Like in Wall-nut Bowling it bounces off a zombie into the next lane. On a roof it does half
// damage while it rolls up the slanted part, and speeds up on the flat part.
// A ball is a `Projectile` with `mBowlBall` set (1 red, 2 blue, 3 yellow, 4-10 the Mega's); it doesn't use the normal shots' motion or collisions.
// Drawn as Bubba's picture (`mod-art/bowling_bulb.png`; the balls are drawn by tools/pvz15/gen_bowling_bulb.py).
// v4.68 (Bubba): the Mega Bowling Bulb (`SEED_MEGA_BOWLING_BULB`), 450 sun, in Crazy Dave's shop once Moon 10 is beaten: the same with
// seven balls, teal, blue, orange, red, purple, green and pink, from the lightest to the heaviest.
#pragma once

class Plant;
class Projectile;
namespace Sexy { class Graphics; }

static constexpr int BOWLING_LAUNCH_RATE = 300;   // a ball every 3 seconds
static constexpr int MEGA_BOWLING_LAUNCH_RATE = 250;

bool BowlingBulb_Is(const Plant* thePlant);    // the normal one only
bool BowlingBulb_Any(const Plant* thePlant);   // him or the Mega
void BowlingBulb_Shot(Plant* thePlant, Projectile* theProjectile);   // from Primal_OnFire: the pea becomes the next ball
void BowlingBulb_PlantFood(Plant* thePlant);
int BowlingBulb_Damage(const Projectile* theBall);                   // from Projectile::GetDamage
void BowlingBulb_UpdateBall(Projectile* theBall);                    // instead of Projectile::UpdateMotion
void BowlingBulb_DrawBall(const Projectile* theBall, Sexy::Graphics* g);
