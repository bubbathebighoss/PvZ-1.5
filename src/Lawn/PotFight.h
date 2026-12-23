// PvZ 1.5 (v5.01, Bubba): Pot Fight, on Mini-games page 3. A Gatling Pea on a Flower Pot drone against Dr. Zomboss,
// in the night sky with no lawn and no waves. Its own full-screen widget, like Chess, not a Board. The rules are in
// PotFightSim.h; this draws them with the game's own Zombot, plants and helmets plus mod-art/potfight_*.png.
#pragma once

class LawnApp;

void PotFight_Open(LawnApp* theApp);   // over the Mini-games screen
void PotFight_Close(LawnApp* theApp);
bool PotFight_Beaten(LawnApp* theApp);  // for the trophy on its button
