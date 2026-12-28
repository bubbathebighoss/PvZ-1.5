// PvZ 1.5 (v4.56, Bubba): the Mortar-shroom (`SEED_MORTAR_SHROOM`, a Primal-style Puff-shroom underneath): "functions as both a
// Scaredy-shroom for the roof and a mini Melon-pult": he lobs moderate spores that splash, at the first zombie in his lane that is
// more than about 1.5 tiles away; closer ones he ignores. 75 sun, sleeps in the day. Won by beating Moon 2.
// Pictures by tools/pvz15/gen_mortar_shroom.py. The aiming and everything he shares with the Pult-shroom is in PultShroom.h.
#pragma once

class Plant;
class Projectile;
class Zombie;
namespace Sexy { class Graphics; }

static constexpr int MORTAR_BLIND_RANGE = 120;        // 1.5 tiles from his middle to the zombie's
static constexpr int MORTAR_EXTRA_DAMAGE = 20;        // on top of a puff's 20: half a melon's 80; a third of it splashes
static constexpr float MORTAR_SPORE_SCALE = 1.6f;

bool MortarShroom_Is(const Plant* thePlant);
bool MortarShroom_TooClose(const Plant* thePlant, Zombie* theZombie);
void MortarShroom_Fire(Plant* thePlant, Projectile* theSpore, Zombie* theTarget);   // from Plant::Fire
void MortarShroom_Splash(Projectile* theSpore);       // looks only; the damage is Projectile::DoSplashDamage
bool MortarShroom_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
