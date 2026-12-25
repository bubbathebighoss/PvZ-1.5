#pragma once
// PvZ 1.5 (v4.88, Bubba): the Puff-shroom Pack, a one-time upgrade on the TOOLS page of Crazy Dave's shop: "it lets you put
// three puff shrooms on a tile, or even like 2 pult shrooms and a puff shroom". Up to PUFF_PACK_MAX small mushrooms share a
// tile, in any mix (Bubba calls them "tiny shrooms"): Puff-shroom, Pult-shroom, Spore Shooter, Unrooted-shroom, Star-shroom, Sea-shroom (in the water), and a
// Cocoon-shroom, who turns into one of those.
// "Make zaptail able to be with tiny shrooms, but not 3 or more of them": one Zaptail fits with 1 or 2 tiny shrooms.
// v4.91 (Bubba): "2 zaptails and a tiny shroom possible on 1 tile". So 3 in all, in any mix with a tiny shroom in it.
// Each one is a plant of its own on the same tile: it shoots, is eaten (the front one first), dug up (the one clicked), moved
// and fed Plant Food by itself. Board::GetPlantsOnLawn gives the first one as the tile's normal plant; code that has to reach
// all of them loops over mPlants or uses PuffPack_Members. They stand side by side: Plant::mPackX / mPackY is how far each one
// has been moved from the middle of the tile (already in mX / mY), kept up by PuffPack_Update.
// Owned = mPurchases[79] bit 30.

#include "../ConstEnums.h"
#include <vector>

class Board;
class LawnApp;
class Plant;

static constexpr int PUFF_PACK_MAX = 3;
constexpr StoreItem STORE_ITEM_PUFF_PACK = static_cast<StoreItem>(111);   // not an mPurchases slot: never index with it

bool    PuffPack_Owned(LawnApp* theApp);
void    PuffPack_Give(uint32_t* thePurchases);

bool    TinyShroom_Is(const Plant* thePlant);                          // one of the small mushrooms
int     TinyShroom_Count(Board* theBoard, int theGridX, int theGridY);
bool    PuffPack_IsMember(const Plant* thePlant);                      // a tiny shroom or a Zaptail: something that can share its tile
std::vector<Plant*> PuffPack_Members(Board* theBoard, int theGridX, int theGridY);
bool    PuffPack_HasRoom(Board* theBoard, int theGridX, int theGridY, SeedType theSeedType);   // some are there already, and this one fits with them
bool    PuffPack_ZaptailsFit(Board* theBoard, const Plant* theMoved, int theGridX, int theGridY);   // v4.91: every Zaptail of a moved plant fits with the tiny shrooms there
Plant*  PuffPack_Nearest(Plant* thePlant, int x, int y);               // the one of thePlant's pack under the mouse (or thePlant)
Plant*  PuffPack_Sleeper(Plant* thePlant);                             // one of its pack a Coffee Bean would wake (or thePlant)
void    PuffPack_Update(Board* theBoard);                              // from Board::UpdateGame: where each one stands (again after some moved in or out)
void    PuffPack_ResetSpot(Plant* thePlant);                           // its mX / mY were just set to the middle of a tile
float   PuffPack_ArtScale(const Plant* thePlant);      // pictures shrink to fit beside the others
