// PvZ 1.5 (v3.85, Bubba): the Magic Paintbrush mini-game. No seed packets: click an empty tile and paint a plant.
// The game guesses which plant the painting looks like (colors and shape, compared with each plant's own picture)
// and plants that real plant there. Painting with the main colors costs 25 sun, with the color wheel 100.
#pragma once

class LawnApp;
class Board;
namespace Sexy { class Graphics; }

constexpr int PAINTBRUSH_RECORD = 70;   // mChallengeRecords slot: wins (GAMEMODE_UPSELL's slot, which is never played)

void        Paintbrush_Start(LawnApp* theApp);
bool        Paintbrush_Active();
void        Paintbrush_ClearFlag();
const char* Paintbrush_SaveTag();       // "" when not playing it

bool        Paintbrush_IsOpen();        // the painting panel is up (the board stands still)
void        Paintbrush_OnInitLevel(Board* theBoard);
bool        Paintbrush_TileClick(Board* theBoard, int x, int y, int theClickCount);   // true = it opened the panel
bool        Paintbrush_MouseDown(Board* theBoard, int x, int y, int theClickCount);   // true = the panel took it
bool        Paintbrush_MouseDrag(Board* theBoard, int x, int y);
bool        Paintbrush_MouseUp(Board* theBoard, int x, int y);
void        Paintbrush_Draw(Board* theBoard, Sexy::Graphics* g);
