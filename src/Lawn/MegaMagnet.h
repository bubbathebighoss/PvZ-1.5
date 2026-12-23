// PvZ 1.5 (v4.63, Bubba): the Mega Magnet-shroom (`SEED_MEGA_MAGNET`, a Primal-style Magnet-shroom underneath), in Crazy Dave's
// shop once Moon 5 is beaten. Takes 5 things before he has to rest, and besides metal also cones, newspapers, ghosts, a whole
// April Fools pile of 10 cones or 20 buckets, and the Imp off a Gargantuar's back.
#pragma once

#include "Plant.h"

class Zombie;
namespace Sexy { class Graphics; }

constexpr float MEGA_MAGNET_SCALE = 1.25f;
constexpr int   MEGA_MAGNET_ITEMS = 5;        // Bubba
constexpr int   MEGA_MAGNET_COST = 200;       // sun (a guess)

bool MegaMagnet_Is(const Plant* thePlant);
bool MegaMagnet_CanTake(Zombie* theZombie);                              // something a normal Magnet-shroom can't
bool MegaMagnet_Take(Zombie* theZombie, MagnetItem* theItem);            // false = leave it to the normal magnet code
bool MegaMagnet_DrawItem(Sexy::Graphics* g, const MagnetItem* theItem, float theX, float theY);   // v4.63's magnet items (also a Phantom Knight's armor)
