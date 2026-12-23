// PvZ 1.5 (v4.77, Bubba): two more Zombie Lab Endless plants (kLabPlants in Gods.cpp).
//
// Spore Shooter (`SEED_SPORE_SHOOTER`, a Primal-style Puff-shroom underneath), 25 sun: "he doesnt sleep". A Puff-shroom's
// range and damage (Claude's pick: Bubba gave the cost and that he stays awake).
//
// Cocoon-shroom (`SEED_COCOON_SHROOM`), 50 sun: "he adapts". Board::NewPlant turns him into the plant that suits his tile
// (Cocoon_FormAt), so every way of planting him works:
//     water with no Lily Pad: Sea-shroom       roof, in a pot: Pult-shroom       roof, no pot: Unrooted-shroom
//     anywhere else: a Puff-shroom at night, a Spore Shooter by day
//     All Out Attack: always a Star-shroom (v4.87, Bubba)
// What he turned into is that plant in every way, but marked `Plant::mCocoon` (saved): he never sleeps (Claude's pick), except as
// a Sea-shroom, who sleeps in the day pool like any other (v4.79, Bubba), and he
// adapts again when the Glove moves him or Survival Endless Deluxe changes the world.
// He lies there as Bubba's cocoon first and cracks open (`Plant::mCocoonTicks`, saved): he does nothing until he's out.
// Both pictures are Bubba's own: spore_shooter.png (gen_spore_shooter.py), cocoon_shroom*.png (gen_cocoon_shroom.py).
#ifndef __COCOONSHROOM_H__
#define __COCOONSHROOM_H__

#include "../ConstEnums.h"

class Board;
class Plant;

constexpr int COCOON_FRAME_TICKS = 14;                        // each crack in the cocoon
constexpr int COCOON_OPEN_TICKS = 40 + 5 * COCOON_FRAME_TICKS;   // about a second (a guess)

bool     SporeShooter_Is(const Plant* thePlant);
SeedType Cocoon_FormAt(Board* theBoard, int theGridX, int theGridY);   // what he turns into there
void     Cocoon_Setup(Plant* thePlant);                                 // the plant he just turned into
const char* Cocoon_OpeningArt(const Plant* thePlant);
Plant*   Cocoon_Moved(Board* theBoard, Plant* thePlant, int theGridX, int theGridY);   // the Glove: the new plant if he changes there, else null

#endif
