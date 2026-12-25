// PvZ 1.5 (v5.37, Bubba: "like in PVZ 2"): the Iceberg Lettuce, `SEED_ICEBERG`, a Primal-style Sprout.
// Free, 20 s recharge. The first zombie that touches him is frozen for 10 seconds (then slow for 10 more), and he's used up.
// Plant Food freezes every zombie on screen, and he stays. Won in Zombie Lab Endless. Bubba's drawing (gen_iceberg.py).
// The Cabbage-pult upgrade that had this name before is the Coldslaw-pult, `SEED_COLDSLAW_PULT`.
#pragma once

class Plant;

constexpr int ICEBERG_FREEZE_TICKS = 1000;   // PvZ 2's 10 seconds

bool Iceberg_Is(const Plant* thePlant);
void Iceberg_Update(Plant* thePlant);        // from Plant::UpdateAbilities
void Iceberg_PlantFood(Plant* thePlant);
