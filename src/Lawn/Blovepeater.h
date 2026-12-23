// PvZ 1.5 (v4.94, Bubba): the Blovepeater (`SEED_BLOVEPEATER`, a Repeater underneath). He shoots 2 peas down his lane, and two
// little Blovers stand in front of him. When a zombie gets close, one of them blows every zombie near him back 3 tiles and is
// tired; the next time the other one goes. A while after the last blow both are awake again (Bubba: "after a bit they are both back").
// Claude's picks: 275 sun, won by beating the Fusion Lab, 20 seconds of rest, Gargantuars and Zombonis can be blown back too.
// Bubba's picture (blovepeater_d_*.png) is only in the builds the project makes, not in the repo; without it he's drawn as a
// Repeater with two of the game's own Blovers.
#pragma once

#include "Primal.h"

class Plant;
class Zombie;
namespace Sexy { class Graphics; }

constexpr int BLOVE_BLOVERS = 2;

inline bool Blovepeater_Is(const Plant* thePlant) { return Primal_Is(thePlant, SeedType::SEED_BLOVEPEATER); }
void Blovepeater_Update(Plant* thePlant);       // from Plant::UpdateAbilities
void Blovepeater_PlantFood(Plant* thePlant);    // both Blovers awake, and they blow the whole lane back (on top of the pea storm)
bool Blovepeater_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);        // false: no picture, draw the Repeater
void Blovepeater_DrawExtras(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);  // the wind (and the Blovers, without the picture)
void Blovepeater_UpdatePush(Zombie* theZombie); // a zombie sliding back (Zombie::mBlowPush), from Zombie::Update
