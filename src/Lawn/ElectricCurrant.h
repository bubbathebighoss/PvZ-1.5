// PvZ 1.5 (v5.56, Bubba): the Electric Currant (`SEED_ELECTRIC_CURRANT`, a Primal-style Sprout underneath), won in Zombie Lab
// Endless, and what the electric plants share (their mint is the Fila-mint, FAMILY_FILA).
// Bubba's rules: two Electric Currants in the same row or the same column make an electric fence between them, 40 damage a second
// to every zombie in it, gone as soon as one of the two is. A zombie on his own tile gets a burst of 48 every 1.5 seconds; the
// fence stays on. Both can push a zombie back half a tile or into the next lane. Zombies that bite him go to another lane, like
// with a Garlic, and he makes the electric plants around him faster.
// Bubba's own picture, cut by tools/pvz15/gen_electric_currant.py.
#pragma once

class Board;
class Plant;
namespace Sexy { class Graphics; class Image; }

bool ElectricCurrant_Is(const Plant* thePlant);
void ElectricCurrant_Setup(Plant* thePlant);
void ElectricCurrant_Update(Plant* thePlant);                       // from Plant::UpdateAbilities
void ElectricCurrant_FoodTick(Plant* thePlant, int theTick);
void ElectricCurrant_Draw(Board* theBoard, Sexy::Graphics* g);      // the fences, over the lawn

// the electric plants: Lightning Reed, Zaptail, Volt-shroom, Copper Reed, Mortar Zapper-pult, Electric Pea, Electric and Giga Cattail, and him.
// On the lawn they are a Peashooter, a Cattail... so Family_Of(mSeedType) doesn't know them: Family_OfPlant asks this.
bool Electric_Is(const Plant* thePlant);
int  Electric_Times(Plant* thePlant);       // 2 while a Fila-mint's boost is on: for damage that isn't a projectile's
void Electric_ExtraTick(Plant* thePlant);   // one more tick on whatever he shoots, zaps or grabs with
void Electric_UpdateNear(Plant* thePlant);  // faster beside an Electric Currant or his fence, or after lightning struck

// v5.60 (Bubba): an electric plant is boosted in the 3x3 around an Electric Currant and the 3x3 along his fences (1.5 times as
// fast, Plant::mElecNear; not the Electric Currants themselves), and by lightning that strikes him (twice as fast,
// Plant::mPowered; it doesn't hurt him). A boosted Lightning Reed is drawn as the one that was struck, all the others are red.
void Electric_PowerUp(Plant* thePlant, int theTicks);    // 0 = for good
void Electric_UpdatePower(Plant* thePlant);
Sexy::Image* Electric_RedPicture(const char* theArt);
Sexy::Image* Electric_Look(const Plant* thePlant, const char* theArt);   // the picture to draw him with: theArt, or theArt in red
void Electric_MintStrikes(Board* theBoard, Plant* theMint);         // a Fila-mint is planted
