// PvZ 1.5 (v5.01, Bubba): Pot Fight, on Mini-games page 3. A Gatling Pea on a Flower Pot drone against Dr. Zomboss,
// in the night sky with no lawn and no waves. Its own full-screen widget, like Chess, not a Board. The rules are in
// PotFightSim.h; this draws them with the game's own Zombot, plants and helmets plus mod-art/potfight_*.png.
#pragma once
#include <cstdint>

class LawnApp;

constexpr uint32_t POT_FIGHT_WON = 1u << 25;   // in mPurchases[79], next to the Mega Magnet-shroom's and the others

void PotFight_Open(LawnApp* theApp);   // over the Mini-games screen
void PotFight_Close(LawnApp* theApp);
bool PotFight_Beaten(LawnApp* theApp);  // for the trophy on its button, and (v5.09) the Acid-shroom
