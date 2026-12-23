// PvZ 1.5 (v4.92, Bubba): Thunderstrike, a mini-game in a thunderstorm (`CHALLENGE_THUNDERSTRIKE`, Mini-games page 3, v4.95: night lawn).
// Bubba: lightning periodically hits plants and damages both plants and zombies. A Wall-nut lives through two bolts. A
// Lightning Reed takes no damage and shoots twice as fast from then on (Plant::mPowered). Every five waves lightning comes
// more often; every huge wave it can hit one more plant at once (1, 2, then 3).
// v5.02 (Bubba): a bolt that strikes a powered Lightning Reed goes on to a zombie; with none on the lawn he keeps it until there is one.
// v5.02 (Bubba): the LIGHTNING STORM weather (`WEATHER_LIGHTNING`) of Sandbox and custom maps is this lightning too.
// v5.04 (Bubba): a bolt that strikes a Zaptail clones him on his tile; if no more fit there, a Zaptail seed packet drops.
#pragma once

class Board;
namespace Sexy { class Graphics; }

void Thunderstrike_StrikeTile(Board* theBoard, int theCol, int theRow);   // v5.02 (Bubba): LIGHTNING on Sandbox's Hazards tab
void Thunderstrike_OnInitLevel(Board* theBoard);
void Thunderstrike_Update(Board* theBoard);
void Thunderstrike_Draw(Board* theBoard, Sexy::Graphics* g);   // the marks where it is about to strike
