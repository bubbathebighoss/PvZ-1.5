// PvZ 1.5 (v4.95, Bubba): the plants of Sandbox's DEBUG tab, special versions you can't get in a level.
// To add one: a DEBUG_PLANT_ value here, a row in kDebugPlants and what makes it special in DebugPlants_Place (DebugPlants.cpp).
#pragma once
#include <string>

class Board;
class LawnApp;
class Plant;
namespace Sexy { class Graphics; }

enum DebugPlantKind   // saved in custom maps, so new ones go at the end
{
    DEBUG_PLANT_POWERED_REED,    // Thunderstrike's powered Lightning Reed
    DEBUG_PLANT_ENDLESS_LUME,    // a Lume-shroom that never runs out (Plant::mEndless)
    DEBUG_PLANT_SITTING_BEAN,    // a Coffee Bean that just sits there (Plant::mEndless)
    DEBUG_PLANT_JICAMAGICKER,    // v5.08: Jicamagicker spins and goes away (a Wall-nut underneath, Plant::mEndless). Only for old custom maps
                                 // since v5.22: he's SEED_JICAMAGICKER on the TITAN tab now
    DEBUG_PLANT_SPROUT,          // v5.27 (Bubba): the Zen Garden's Sprout. He just stands there; Plant Food makes him drop a seed packet
    DEBUG_PLANT_POWERED_VOLT,    // v5.60 (Bubba): every electric plant powered by lightning (Plant::mPowered), drawn red.
    DEBUG_PLANT_POWERED_COPPER,  // A new electric plant (Electric_Is) gets one here too
    DEBUG_PLANT_POWERED_MORTAR,
    DEBUG_PLANT_POWERED_ZAPTAIL,
    DEBUG_PLANT_POWERED_CATTAIL,
    DEBUG_PLANT_POWERED_GIGA,
    DEBUG_PLANT_POWERED_CURRANT,
    DEBUG_PLANT_POWERED_PEA,
    NUM_DEBUG_PLANTS
};

bool        DebugPlants_IsPowered(int theKind);   // an electric plant that lightning struck
const char* DebugPlants_Label(int theKind);   // on its packet
const char* DebugPlants_Name(int theKind);
int     DebugPlants_KindOf(const Plant* thePlant);   // -1 = a normal plant
Plant*  DebugPlants_Place(Board* theBoard, int theKind, int theCol, int theRow);   // nullptr if it can't go there
void    DebugPlants_DrawIcon(Sexy::Graphics* g, LawnApp* theApp, int theKind, float x, float y, float theSize);
void    Sprout_PlantFood(Plant* thePlant);        // v5.27 (Bubba): drops a random plant's seed packet (v5.31: the Marigold Sprout's drops 3 Marigolds)

// v5.31 (Bubba): the Marigold Sprout, `SEED_MARIGOLD_SPROUT`, a Primal-style Sprout with the Zen Garden's Marigold flower.
// Silver coins only, slower than a Marigold
constexpr int MARIGOLD_SPROUT_RATE = 4000;        // Claude's pick: 40 seconds
bool    MarigoldSprout_Is(const Plant* thePlant);
void    MarigoldSprout_Setup(Plant* thePlant);
bool    SittingBean_Is(const Plant* thePlant);
bool    Jicamagicker_Is(const Plant* thePlant);
void    Jicamagicker_Setup(Plant* thePlant);     // v5.21: his own seed (SEED_JICAMAGICKER) or the DEBUG tab's
void    Jicamagicker_Update(Plant* thePlant);
bool    Jicamagicker_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);   // false if his picture isn't in this build
