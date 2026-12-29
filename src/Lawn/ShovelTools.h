#pragma once
// PvZ 1.5 (v3.78, Bubba): the items (called shovel swap-outs until v5.71). Bought on the TOOLS page of Crazy Dave's shop; once one is owned, clicking
// the shovel in the seed chooser cycles which tool sits in the shovel's slot for the level.
//   Butter:    click a zombie to butter it (stuck for a while, like a Kernel-pult's butter).
//   Ladder:    click a plant to lean a ladder on it, like a Ladder Zombie's (zombies climb over it). Not in Endangered.
//   Lotus Pad: a free Lily Pad on an empty water tile.
//   Glove:     click a plant to pick it up, then click a tile to put it there.
//   Deluxe Glove (v4.89, Bubba): the Glove, but it takes everything that shares a tile at once (tiny shrooms, Zaptails), and
//              it can move zombies too: click a zombie, then a tile. Not bosses, Bungees, bobsleds or anyone in the middle of
//              a jump; only swimmers go in the water. Owned = mPurchases[79] bit 29 (slot 78 is full).
//   Separate, Exchange, Take, Heal (v5.86, Bubba): what they do is in Gloves.cpp. Owned = mPurchases[47] bits 23-26.
//   Shoot (v5.90, Bubba): GloveShot.cpp. Owned = mPurchases[47] bit 28.
//   Zombie Glove (v5.92, Bubba): "who moves zombies". The Deluxe Glove's rules for zombies, no plants, and back twice as fast. Bit 29.
//   Anything hypnotized counts as a plant and a zombie (v5.92, Bubba): the Glove moves hypnotized zombies, the Zombie Glove hypnotized plants.
// Each one recharges after use, but not in Sandbox (numbers are guesses). Saved in mPurchases[78]: bits 20-23 owned, bits 29-31 the pick (its 4th bit is
// mPurchases[47] bit 27).

#include "../ConstEnums.h"
#include <string>

class LawnApp;
class Board;
namespace Sexy { class Graphics; }

enum ShovelTool
{
    SHOVEL_TOOL_SHOVEL = 0,
    SHOVEL_TOOL_BUTTER,
    SHOVEL_TOOL_LADDER,
    SHOVEL_TOOL_LOTUS,
    SHOVEL_TOOL_GLOVE,
    SHOVEL_TOOL_DELUXE_GLOVE,   // v4.89
    SHOVEL_TOOL_SEPARATE,       // v5.86
    SHOVEL_TOOL_EXCHANGE,
    SHOVEL_TOOL_TAKE,
    SHOVEL_TOOL_HEAL,
    SHOVEL_TOOL_SHOOT,          // v5.90
    SHOVEL_TOOL_ZOMBIE_GLOVE,   // v5.92: the last glove (Used() counts from GLOVE to this one)
    NUM_SHOVEL_TOOLS
};

constexpr StoreItem STORE_ITEM_TOOL_BUTTER = static_cast<StoreItem>(96);   // not mPurchases slots: bits of slot 78
constexpr StoreItem STORE_ITEM_TOOL_LADDER = static_cast<StoreItem>(97);
constexpr StoreItem STORE_ITEM_TOOL_LOTUS  = static_cast<StoreItem>(98);
constexpr StoreItem STORE_ITEM_TOOL_GLOVE  = static_cast<StoreItem>(99);
constexpr StoreItem STORE_ITEM_TOOL_DELUXE_GLOVE = static_cast<StoreItem>(120);   // v4.89
constexpr StoreItem STORE_ITEM_TOOL_SEPARATE = static_cast<StoreItem>(121);   // v5.86: these four in the order of ShovelTool
constexpr StoreItem STORE_ITEM_TOOL_EXCHANGE = static_cast<StoreItem>(122);
constexpr StoreItem STORE_ITEM_TOOL_TAKE     = static_cast<StoreItem>(123);
constexpr StoreItem STORE_ITEM_TOOL_HEAL     = static_cast<StoreItem>(124);
constexpr StoreItem STORE_ITEM_TOOL_SHOOT    = static_cast<StoreItem>(125);   // v5.90
constexpr StoreItem STORE_ITEM_TOOL_ZOMBIE_GLOVE = static_cast<StoreItem>(126);   // v5.92

// the shop
SeedType    ShovelTools_GloveSeed(Board* theBoard);   // v5.67: the plant either Glove is holding, SEED_NONE if none
bool        ShovelTools_IsStoreItem(StoreItem theItem);
bool        ShovelTools_StoreOwned(LawnApp* theApp, StoreItem theItem);
int         ShovelTools_StoreCost(StoreItem theItem);
void        ShovelTools_StoreBought(LawnApp* theApp, StoreItem theItem);
const char* ShovelTools_StoreDaveText(StoreItem theItem);
void        ShovelTools_DrawStoreIcon(Sexy::Graphics* g, StoreItem theItem, int x, int y);
void        ShovelTools_FullUnlock(uint32_t* thePurchases);

// the Almanac's ITEMS tab (v5.71). A new item needs a text in ShovelTools_AlmanacText; the rest comes by itself
bool        ShovelTools_Owned(LawnApp* theApp, int theTool);
void        ShovelTools_DrawPicture(Sexy::Graphics* g, int theTool, float cx, float cy, float theSize);
const char* ShovelTools_AlmanacText(int theTool);
std::string ShovelTools_AlmanacCost(int theTool);
std::string ShovelTools_AlmanacRecharge(int theTool);

// the pick
bool        ShovelTools_AnyOwned(LawnApp* theApp);
int         ShovelTools_Selected(LawnApp* theApp);   // a ShovelTool; SHOVEL if the pick isn't owned
const char* ShovelTools_Name(int theTool);

// the seed chooser's shovel button
void        ShovelTools_DrawChooser(Board* theBoard, Sexy::Graphics* g, int theMouseX, int theMouseY);
bool        ShovelTools_ChooserClick(Board* theBoard, int x, int y);
bool        ShovelTools_BoardRightClick(Board* theBoard, int x, int y);   // v3.79: swap during a level too

// on the lawn
void        ShovelTools_Reset();                       // Board::InitLevel
void        ShovelTools_CursorCleared();               // Board::ClearCursor
bool        ShovelTools_HoldsZombie();                 // v5.92: a zombie hangs from a glove
bool        ShovelTools_IsPlainShovel(Board* theBoard);                // v5.10: no other item is picked
void        ShovelTools_UsedShovel(Board* theBoard, int theTicks);     // v5.10: the plain Shovel has to recharge (a vine)
void        ShovelTools_DrawShovelRecharge(Board* theBoard, Sexy::Graphics* g, int x, int y);
bool        ShovelTools_Recharging(Board* theBoard);   // the picked tool can't be picked up yet
bool        ShovelTools_DrawBankTool(Board* theBoard, Sexy::Graphics* g, int x, int y, bool theInCursor);   // false = draw the shovel
bool        ShovelTools_DrawCursor(Board* theBoard, Sexy::Graphics* g);   // false = draw the shovel
bool        ShovelTools_MouseDown(Board* theBoard, int x, int y);         // true = handled (cursor is the shovel)
const char* ShovelTools_ToolTip(Board* theBoard);      // nullptr = the shovel's own
