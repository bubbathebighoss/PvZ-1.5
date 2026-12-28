// PvZ 1.5 (v5.32, Bubba): the Goo-shroom (`SEED_GOO_SHROOM`, a Primal-style Scaredy-shroom, so he hides like one).
// His spores are goo: 5 damage on a hit, then damage over time that goes past armor, straight to the zombie's own health.
// Won in Zombie Lab Endless.
#pragma once

class Board;
class Plant;
class Projectile;
class Zombie;
namespace Sexy { class Graphics; class Color; }

constexpr int GOO_HIT_DAMAGE = 5;     // Bubba
constexpr int GOO_TICKS = 500;        // the rest are Claude's picks: 5 seconds,
constexpr int GOO_EVERY = 50;         // twice a second,
constexpr int GOO_DAMAGE = 10;        // 10 each: 20 a second, 100 in all. More goo starts the 5 seconds again, it doesn't stack

bool GooShroom_Is(const Plant* thePlant);
bool GooPeashooter_Is(const Plant* thePlant);                // v5.33 (Bubba): `SEED_GOO_PEASHOOTER`, a Primal-style Peashooter with the same goo; never hides, never sleeps
bool GooShroom_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);   // Bubba's pictures: normal, hiding, asleep
bool GooShroom_DrawGoo(Sexy::Graphics* g);                   // his shot, Bubba's picture
void GooShroom_PlantFood(Plant* thePlant);                   // goo on every zombie (he rapid-fires like a Scaredy-shroom too)
void GooShroom_Hit(Zombie* theZombie);                       // goo lands on a zombie (`Zombie::mGooTicks`)
void GooShroom_UpdateZombie(Zombie* theZombie);              // from Zombie::Update
void GooShroom_Tint(const Zombie* theZombie, Sexy::Color& theColor);
