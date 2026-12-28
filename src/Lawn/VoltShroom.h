// PvZ 1.5 (v4.63, Bubba): the Volt-shroom (`SEED_VOLT_SHROOM`, a Primal-style Fume-shroom underneath), 225 sun, won by beating
// Moon 5. He shocks every zombie in the 3 lanes by 5 tiles around him all the time: about 40 damage a second, shared evenly
// between them. Sleeps in the day. Plant Food: 3 seconds of shocks in a bigger area that aren't shared.
// Bubba's own animated picture, cut by tools/pvz15/gen_volt_shroom.py.
#pragma once

class Plant;

bool        VoltShroom_Is(const Plant* thePlant);
void        VoltShroom_Update(Plant* thePlant);       // instead of Plant::UpdateShooter's fumes
void        VoltShroom_FoodTick(Plant* thePlant, int theTick);
const char* VoltShroom_Art(const Plant* thePlant);
