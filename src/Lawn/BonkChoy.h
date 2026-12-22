// PvZ 1.5 (v4.43, Bubba): Bonk Choy (`SEED_BONK_CHOY`, beat Forest 3, 150 sun), a Chomper underneath. He punches the
// closest zombie next to him every 0.36 seconds, in front of him or right behind him. Plant Food: three seconds of
// punches at every zombie in the 3x3 around him.
#pragma once

class Plant;

bool BonkChoy_Is(const Plant* thePlant);
void BonkChoy_Update(Plant* thePlant);            // from Plant::UpdateAbilities, instead of the Chomper's bite
void BonkChoy_PlantFood(Plant* thePlant);
const char* BonkChoy_Art(const Plant* thePlant);  // bobbing, or a fist out in front of or behind him
