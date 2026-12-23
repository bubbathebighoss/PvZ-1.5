// PvZ 1.5 (v4.87, Bubba): the Star-shroom (`SEED_STAR_SHROOM`, a Primal-style Starfruit underneath), "a short range starfruit".
// He shoots the Starfruit's five stars, but they fizzle out as far away as a Puff-shroom's spore (Projectile::mShortStar), and he
// only shoots when a zombie is close enough. In All Out Attack a Cocoon-shroom turns into him (Cocoon_FormAt).
// Plant Food (Bubba): he throws one shooting star at the strongest zombie on the screen, 1600 damage (Projectile::mShootingStar).
// Claude's picks: 75 sun, he never sleeps (so he works on All Out Attack's day lawn), won by beating All Out Attack.
// Bubba's own picture: star_shroom.png (gen_star_shroom.py).
#ifndef __STARSHROOM_H__
#define __STARSHROOM_H__

#include "Primal.h"

class Plant;
class Projectile;

constexpr int   STAR_SHROOM_TICKS = 75;                            // how long his stars fly, like a Puff-shroom's spore
constexpr float STAR_SHROOM_RANGE = STAR_SHROOM_TICKS * 3.33f;     // about 3 tiles

constexpr int   SHOOTING_STAR_DAMAGE = 1600;                       // Bubba
constexpr int   STAR_FOOD_TICKS = 300, STAR_FOOD_WAIT = 20, STAR_FOOD_AFTER = 40;   // his Plant Food glow: all of it, before the throw, after it

inline bool StarShroom_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_STAR_SHROOM); }
void StarShroom_FoodTick(Plant* thePlant, int theTick);
void StarShroom_UpdateShootingStar(Projectile* theStar);

#endif
