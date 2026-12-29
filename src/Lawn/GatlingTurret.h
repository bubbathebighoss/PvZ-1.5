// PvZ 1.5 (v5.21, Bubba): the Gatling Pea Turret and Jicamagicker's trick that makes one.
// The trick (Repeaters since v5.22, Bubba): Repeater, Threepeater, Repeater side by side in a lane, and Jicamagicker planted on the Threepeater. He
// stands in front of it, lifts his hat, and all of them are gone in a puff that leaves a free turret seed packet.
// v5.24: three Chompers make a Titan Chomper Maw the same way (TitanChomper.h). To add a trick: a row in kTricks.
// The turret (`SEED_GATLING_TURRET`, a Primal-style Cob Cannon underneath, so two tiles wide) shoots 3 peas at a time, one
// above the other, every 0.4 seconds; after 100 shots without a stop every 0.2 seconds (Rapid Charge). The top pea flies
// over Imps. v5.41 (Bubba): Jicamagicker is like a Coffee Bean only for titans: he can only be planted on the middle plant
// of a trick, and does it above that plant's head. v5.61 (Bubba): or on a sleeping titan, which wakes up. He is a plant of his own (`SEED_JICAMAGICKER`), won in Zombie Lab Endless.
#pragma once
#include "../ConstEnums.h"

class Board;
class LawnApp;
class Plant;
class Projectile;
class Zombie;
namespace Sexy { class Graphics; }

constexpr int TURRET_WAIT = 40;            // ticks between two shots (Bubba: 0.4 s)
constexpr int TURRET_WAIT_RAPID = 20;      // Rapid Charge (Bubba: 0.2 s)
constexpr int TURRET_RAPID_SHOTS = 100;    // shots without a stop until then (Bubba)
constexpr int TITAN_HEALTH = 600;          // every titan (Bubba, v5.22) but the ones made out of a Jugger-nut or a Brood-shroom: use it for the next ones too

bool Titan_Recipe(SeedType theTitan, SeedType& theMiddle, SeedType& theSides);   // v5.86: what Jicamagicker makes him of; false = he's no trick's
constexpr bool Titan_IsSeed(SeedType theSeed)   // v5.38: every 2 tile titan; a new one goes here
{
    return theSeed == SeedType::SEED_GATLING_TURRET || theSeed == SeedType::SEED_TITAN_CHOMPER || theSeed == SeedType::SEED_TANK_MAW || theSeed == SeedType::SEED_JUGGER_NUT ||
        theSeed == SeedType::SEED_BROOD_SHROOM || theSeed == SeedType::SEED_PEANUT_TITAN || theSeed == SeedType::SEED_CHOMPIZILLA ||
        theSeed == SeedType::SEED_JUGGERBOARD || theSeed == SeedType::SEED_FORCE_SHROOM || theSeed == SeedType::SEED_ANGLER_SHROOM ||
        (theSeed >= SeedType::SEED_MELON_CANNON && theSeed <= SeedType::SEED_BROAD_CANNON) ||   // v5.42
        theSeed == SeedType::SEED_ARMOR_PUMPKIN ||   // v5.45: a Pumpkin around 2 tiles, not a Cob Cannon like the others
        (theSeed >= SeedType::SEED_GATLING_PUMPKIN && theSeed <= SeedType::SEED_KERNEL_CANNON);   // v5.58, v5.83's nine, v5.84, v5.85, v5.94's two, v5.96, v5.97's three
}
// v5.96 (Bubba): a titan fused with itself, or a fused titan and another one, is a golden titan: a golden card, only the Deluxe
// Glove moves it, and a Crown Pumpkin really boosts it. "No others yet", so only the Crown Pumpkin for now; a new one goes here
constexpr bool Titan_IsGolden(SeedType theSeed) { return theSeed == SeedType::SEED_CROWN_PUMPKIN; }

bool GatlingTurret_Is(const Plant* thePlant);
bool GatlingTurret_HasGun(const Plant* thePlant);  // v5.25: him, a Tank Maw (TankMaw.h), a Peanut Titan (NutTitans.h), the shroom titans (ShroomTitans.h) or a Gatling Cannon (MelonCannon.h, melons), who shoot just like him
bool GatlingTurret_Unlocked(LawnApp* theApp);     // made one before: he's in the Almanac (Sandbox's TITAN tab always has him)
bool GatlingTurret_CanStand(Board* theBoard, int theCol, int theRow);   // both tiles free, and the same kind of ground
bool Titan_Unlock(LawnApp* theApp, SeedType theTitan);   // v5.25: true the first time one is made
void GatlingTurret_Setup(Plant* thePlant);
void GatlingTurret_Update(Plant* thePlant);
void GatlingTurret_FoodTick(Plant* thePlant, int theTick);
bool GatlingTurret_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
void GatlingTurret_Muzzle(const Plant* thePlant, int& theX, int& theY);   // where the pea being shot starts
void GatlingTurret_Fired(Projectile* theProjectile);
void GatlingTurret_SetVolley(int theVolley);
int  GatlingTurret_VolleyBack(const Plant* thePlant);   // px that shot starts further back
bool GatlingTurret_Butter();   // v5.85: the Kernel Pea's shot being made is butter
int  GatlingTurret_Shot();   // v5.42: which one of the shot that is, from 0
bool GatlingTurret_FliesOver(const Projectile* theProjectile, const Zombie* theZombie);

// Jicamagicker's tricks; Plant::mJicamaTicks counts it down on the plant in the middle
Plant* JicamaTrick_Target(Board* theBoard, int theCol, int theRow);   // the plant in the middle, if everything is in place
Plant* JicamaTrick_Middle(Board* theBoard, int theCol, int theRow);   // a plant there that one of his tricks starts on, in place or not
const char* JicamaTrick_Hint(Board* theBoard, int theCol, int theRow);   // what that trick is missing
Plant* JicamaTrick_Sleeper(Board* theBoard, int theCol, int theRow);   // v5.61 (Bubba): a sleeping titan on that tile, he wakes it up like a Coffee Bean
void   JicamaTrick_Start(Plant* thePlant);
void   JicamaTrick_Update(Plant* thePlant);
void   JicamaTrick_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
