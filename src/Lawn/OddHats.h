// PvZ 1.5 (v5.06, Bubba): two zombies with the "wrong" hat.
//   - Metal Conehead: a Conehead (same health) whose cone is metal, so a Magnet-shroom can take it.
//   - Rubber Buckethead: a Buckethead (same health) whose bucket is rubber, so no magnet can.
// They are the game's own Conehead and Buckethead with Zombie::mOddHat set; the hats are the game's pictures, recolored when the game runs.
#ifndef __ODDHATS_H__
#define __ODDHATS_H__

class LawnApp;
class Zombie;
struct MagnetItem;
namespace Sexy { class Graphics; class Image; }

enum OddHatKind
{
    ODD_HAT_NONE,
    ODD_HAT_METAL_CONE,
    ODD_HAT_RUBBER_BUCKET
};

int          OddHats_BaseType(int theKind);                  // the ZombieType underneath
void         OddHats_Make(Zombie* theZombie, int theKind);   // only on that type
void         OddHats_OnWaveZombie(Zombie* theZombie);        // a zombie of a wave: some Coneheads and Bucketheads turn into them
bool         OddHats_IsMetalCone(const Zombie* theZombie);   // while he still wears it
bool         OddHats_IsRubberBucket(const Zombie* theZombie);
void         OddHats_Dress(Zombie* theZombie);               // the recolored hat, at every draw
Sexy::Image* OddHats_Image(int theKind, int theDamageIndex);
void         OddHats_MagnetTake(Zombie* theZombie, MagnetItem* theItem);   // the metal cone flies to the magnet
void         OddHats_DrawIcon(Sexy::Graphics* g, int theKind, float x, float y);   // like DrawCachedZombie, with g's scale

#endif
