#pragma once
// PvZ 1.5 (v5.47, Bubba): Not Very Zen Garden. "mini game where you watch your zen garden plants in the zen garden
// fight zombies". Mini-games page 3, always open. CHALLENGE_NOT_ZEN: the player's own Zen Garden plants, in their pots
// and in their own spots on the greenhouse picture (4 lanes), fight zombies that walk in from the right. You only watch.
//   - v5.80 (Bubba: "make it so you can select night garden or sea garden"): the normal garden, the Mushroom Garden or the
//     Aquarium. The plants of the one you pick fight there (v5.47 put everybody in the greenhouse).
//   - v5.93 (Bubba): or your Tree of Wisdom, which zombies come to eat (NotZenTree.h).
//   - A sprout can't fight yet; small and medium plants are smaller, slower and weaker than full-grown ones.
//   - Plants that are used once (Cherry Bomb, Squash...) wait until they're needed and grow back 3 waves later.
//   - Sun picks itself up; every NOTZEN_FOOD_SUN of it gives one plant its Plant Food.
//   - Waves never stop. A mower in each lane; the first zombie that gets through after that ends it.
// The real garden is only read: nothing that happens here changes it. Best wave: userdata/pvz15_notzen/<profile>.txt (_night, _sea, _tree).

#include "../ConstEnums.h"

class Board;
class Plant;
class Zombie;
class LawnApp;
namespace Sexy { class Graphics; }

constexpr int NOTZEN_FOOD_SUN = 500;

bool    NotZen_Active();
bool    NotZen_HasFighters(LawnApp* theApp, GardenType theGarden);   // a plant there that is more than a sprout
void    NotZen_PickGarden(GardenType theGarden); // v5.80: before Cheats_StartNotZen
void    NotZen_PickTree();                       // v5.93: the Tree of Wisdom instead of a garden
bool    NotZen_IsTree();
GardenType NotZen_Garden();
BackgroundType NotZen_Background();
void    NotZen_OnInitLevel(Board* theBoard);     // Board::InitLevel: puts the garden on the board
void    NotZen_Update(Board* theBoard);          // Cheats_UpdateBoard
void    NotZen_Draw(Board* theBoard, Sexy::Graphics* g);
bool    NotZen_MouseDown(Board* theBoard, int x, int y, int theClickCount);   // true: the click is used up
bool    NotZen_ZombiesWon(Board* theBoard, Zombie* theZombie);                // true: handled (no game over)
int     NotZen_TakeAction();                     // Cheats_UpdateApp: 1 = WATCH AGAIN, 2 = MENU, 0 = nothing
bool    NotZen_Waiting();                        // a plant is being made that must not go off yet (Plant::IsInPlay)
bool    NotZen_Holds(Plant* thePlant);           // v5.80: an awake Ice-shroom or Doom-shroom (night garden) still has to wait
bool    NotZen_PlantSkipsTick(Plant* thePlant);  // plants that aren't full-grown are slower
float   NotZen_PlantScale(Plant* thePlant);      // and smaller
int     NotZen_GridToPixelX(int theCol, int theRow);
int     NotZen_GridToPixelY(int theCol, int theRow);
int     NotZen_PixelToGridX(int theX, int theY);
int     NotZen_PixelToGridY(int theX, int theY);
