#ifndef __PRIMAL_H__
#define __PRIMAL_H__

// =====================================================================================
//  PvZ 1.5: the Jurassic Marsh plants (Danny's idea)
//
//  Won by beating the Jurassic Marsh levels in Extra Levels:
//    Level 1  Primal Sunflower    - makes big 50-sun suns
//    Level 2  Primal Peashooter   - heavy peas (double damage) that always knock zombies back
//    Level 3  Primal Potato Mine  - arms 3 times as fast, bigger blast, and a new Potato Mine
//                                   pops up where it blew
//    Level 4  Perfume-shroom      - when planted, hypnotizes every zombie and dinosaur in its lane
//                                   (hypnotized dinosaurs stampede down the lane, trampling zombies)
//    Level 5  Mega Chomper goes on sale in Crazy Dave's shop: chews 4 times as fast, and
//             bites the zombies he can't swallow (like Gargantuars) for 10 times the damage
//
//  On the board each one is its plain plant (Sunflower, Peashooter, ...) with mMegaFusion
//  set to its own seed type (like the Mega Threepeater), so saves keep it. The switch
//  happens at the top of Plant::PlantInitialize, so the Almanac shows it the same way.
// =====================================================================================

#include "../ConstEnums.h"

class Plant;
class Projectile;
class Zombie;
class Board;
namespace Sexy { class Color; class Graphics; }

SeedType        Primal_BaseSeed(SeedType theSeedType);              // SEED_NONE if it isn't one of them
bool            Primal_Is(const Plant* thePlant, SeedType theSpecial);
// v3.28: the Giga Cattail is fed Lily Pads / Sea-shrooms planted on her (stacking faster shots and more health)
Plant*          Primal_GigaFeedTarget(Board* theBoard, int theGridX, int theGridY, SeedType theSeedType);
bool            Primal_IsGigaFood(SeedType theSeedType);   // v3.73
Plant*          Primal_GigaFeedAtPixel(Board* theBoard, int theX, int theY, SeedType theSeedType);   // v3.73
void            Primal_GigaFeed(Plant* thePlant, SeedType theSeedType);
// v3.69: plants fused into Scylla Leviathan (Plant::mScyllaFuse, Projectile::mScyllaFx)
constexpr int SCYLLA_FUSE_ICE = 1, SCYLLA_FUSE_FIRE = 2, SCYLLA_FUSE_DOOM = 3;
// v3.76 (Bubba: "add the more fusions"): Tangle Kelp spores pull zombies under, Cattail spores pierce
constexpr int SCYLLA_FUSE_KELP = 4, SCYLLA_FUSE_PIERCE = 5;
constexpr int SCYLLA_KELP_EVERY = 12, SCYLLA_KELP_PULL_TICKS = 60, SCYLLA_PIERCE_COUNT = 3;
bool            Primal_IsScyllaFuse(SeedType theSeedType);   // v3.76
// v3.79 (Bubba): a Scylla fused with a Scylla makes 3 Kraken-shrooms; a Kraken-shroom moved onto a Scylla with the Glove boosts her
constexpr int KRAKEN_COUNT = 3, KRAKEN_HEALTH = 300, KRAKEN_BOOST_SHROOMS = 3;
bool            Primal_IsKraken(const Plant* thePlant);
bool            Primal_KrakenFuse(Board* theBoard, Plant* theKraken, int theX, int theY);   // true = fused into a Scylla there
bool            Primal_GigaTakes(const Plant* thePlant, SeedType theSeedType);   // v3.76: food or a fusion she takes
bool            Primal_ScyllaPierce(Projectile* theProjectile, Zombie* theZombie);   // v3.76: true = the spore flies on
constexpr int SCYLLA_FIRE_MULT = 2, SCYLLA_DOOM_MULT = 15, SCYLLA_DOOM_SLOW = 4, SCYLLA_ICE_FREEZE_EVERY = 10, SCYLLA_SEA_SHROOM_SHOTS = 25;
void            Primal_ScyllaHit(Projectile* theProjectile, Zombie* theZombie);
int             Primal_GigaLaunch(const Plant* thePlant, int theTicks);
int             Primal_GigaShots(const Plant* thePlant);
bool Primal_IsSpikeMark(Plant* thePlant, int theCounter);   // v5.60
void            Primal_GigaBurst(Plant* thePlant);   // v3.52: her Plant Food, an electric burst down her lane   // v3.30: spikes per round
bool            Primal_DrawGiga(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
void            Primal_DrawGigaStacks(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
void            Primal_Setup(Plant* thePlant);                      // arming time
void            Primal_Planted(Plant* thePlant);                    // Board::AddPlant: the Perfume-shroom goes off
bool            Primal_Tint(const Plant* thePlant, Sexy::Color& theColor);
bool            Primal_SeedTint(SeedType theSeedType, Sexy::Color& theColor);
void            Primal_OnFire(Plant* thePlant, Projectile* theProjectile);
bool            Primal_BigSun(const Plant* thePlant);
int             Primal_ChomperDigestTime(const Plant* thePlant, int theNormal);
int             Primal_ChomperBiteDamage(const Plant* thePlant, int theNormal);
int             Primal_PotatoRadius(const Plant* thePlant, int theNormal);
void            Primal_PotatoBlown(Plant* thePlant);                // after it blew: a new Potato Mine
const char*     Primal_ToolTip(SeedType theSeedType);
int             Primal_MoonBathValue(const Plant* thePlant);       // v3.56: what its next sun is worth
bool            Primal_MoonBathSun(Plant* thePlant);               // v3.56: drops its sun (false if it isn't a Moon-bath-shroom)
bool            Primal_DrawMoonBath(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
ProjectileType  Cornucopia_PickShot(bool& theLettuce);              // v2.32: one random food for the Cornucopia-pult

#endif
