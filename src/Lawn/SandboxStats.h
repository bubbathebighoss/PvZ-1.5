// PvZ 1.5 (v4.52, Bubba): Sandbox stat displays, all with Shift held.
//   Shift+F7: zombie health, each press goes OFF -> BAR -> NUMBERS -> OFF (armor shown apart from the body).
//   Shift+F8: plant health, the same three.
//   Shift+F9: other stats on / off: small timers on plants and zombies (Chomper chewing, Potato Mine arming,
//             Hunter Zombie's rifle, Lume-shroom's light, Sunflower's next sun, Cob Cannon reload, chill, butter...).
// Only in Sandbox (and the Map Editor, which is a Sandbox). Not saved: each new run of the game starts with them off.
#pragma once

#include "../SexyAppFramework/misc/KeyCodes.h"

class Board;
namespace Sexy { class Graphics; }

bool SandboxStats_KeyDown(Board* theBoard, Sexy::KeyCode theKey, bool theShift);   // from Cheats_BoardKeyDown
void SandboxStats_Draw(Board* theBoard, Sexy::Graphics* g);                         // from Cheats_DrawBoard, Sandbox only
