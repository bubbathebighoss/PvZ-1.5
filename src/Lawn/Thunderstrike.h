// PvZ 1.5 (v4.92, Bubba): Thunderstrike, a mini-game in a thunderstorm (`CHALLENGE_THUNDERSTRIKE`, Mini-games page 3, v4.95: night lawn).
// Bubba: lightning periodically hits plants and damages both plants and zombies. A Wall-nut lives through two bolts. A
// Lightning Reed takes no damage and shoots twice as fast from then on (Plant::mPowered). Every five waves lightning comes
// more often; every huge wave it can hit one more plant at once (1, 2, then 3).
#pragma once

class Board;
namespace Sexy { class Graphics; }

void Thunderstrike_OnInitLevel(Board* theBoard);
void Thunderstrike_Update(Board* theBoard);
void Thunderstrike_Draw(Board* theBoard, Sexy::Graphics* g);   // the marks where it is about to strike
