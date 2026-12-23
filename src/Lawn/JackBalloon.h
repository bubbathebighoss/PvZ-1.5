// PvZ 1.5 (v3.89, Bubba): the Jack in the Ball-oon Zombie, a secret zombie only in the zombie-placing modes (Sandbox,
// the Map Editor / custom maps, I, Zombie Endless Deluxe). A Catapult Zombie (`Zombie::mJackBalloon`) drawn as Bubba's
// picture. Instead of basketballs he launches a big balloon; it floats over the lawn and pops into 3 little balloons,
// which each float over a plant, then drop on it and blow it up.
#pragma once

class Board;
class Zombie;
class Plant;
class Projectile;
namespace Sexy { class Graphics; }

void JackBalloon_Make(Zombie* theZombie);
void JackBalloon_Launch(Zombie* theZombie, Plant* theTarget);   // from Zombie::ZombieCatapultFire
bool JackBalloon_DrawZombie(Zombie* theZombie, Sexy::Graphics* g);   // false = no picture, draw the Catapult Zombie
void JackBalloon_Update(Board* theBoard);
void JackBalloon_Draw(Board* theBoard, Sexy::Graphics* g);
void JackBalloon_Reset();
void JackBalloon_BlowAway(Board* theBoard);   // a Blover blows the balloons away
void JackBalloon_SpikeExplode(Zombie* theZombie);   // v3.90: popped by a Spikeweed: Jack-in-the-Box blast + 1 tiny balloon

// v4.30 (Bubba): a dead Jack in the Ball-oon Zombie (not a hypnotized one) drops a Jack in the Box seed packet
// (`SEED_JACK_BOX`, a Primal-style Coffee Bean). It goes only on a plain Umbrella Leaf, which becomes a Jack Umbrella
// Leaf (`mMegaFusion = SEED_JACK_UMBRELLA`): inside its cover it stops every zombie attack (lobbed shots, the Jack in the
// Ball-oon's balloons, straight zombie shots, Bungees) and sends out a green balloon of its own (at most one every 2 s
// per leaf), which floats over the nearest zombie, drops and hurts the zombies under it.
void JackBalloon_Died(Zombie* theZombie);                  // Zombie::DropLoot: the Jack in the Box packet
bool JackBalloon_BoxTarget(const Plant* thePlant);         // Board::CanPlantAt
void JackBalloon_BoxApply(Plant* thePlant);                // the Jack in the Box's Coffee Bean special
bool JackBalloon_IsJackUmbrella(const Plant* thePlant);
void JackBalloon_Blocked(Plant* theLeaf);                  // an attack hit this leaf's cover: block animation + a balloon
bool JackBalloon_BlockShot(Projectile* theProjectile);     // Projectile::Update: true = the shot is gone
void JackBalloon_DrawLeaf(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
