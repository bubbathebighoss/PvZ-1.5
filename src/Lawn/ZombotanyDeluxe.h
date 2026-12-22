#pragma once
// PvZ 1.5 (v3.32): Zombotany Deluxe (page 2 of the Mini-games, next to Zombotany 3). Bubba: "I will try to add every plant
// in this for later on (also it's endless)". It is the Day Endless survival game mode (GAMEMODE_SURVIVAL_ENDLESS_STAGE_1)
// with this flag on: rounds keep coming, most of the zombies are plant zombies, and it has its own name, save file
// (_ztdeluxe) and best flags (mChallengeRecords[ZT_DELUXE_RECORD]).
//
// The new plant zombies are Zombie::mZTDeluxe (ZTD_* below). To add one: a new ZTD_ value before NUM_ZTD_KINDS and a row
// in kKinds (ZombotanyDeluxe.cpp) with its body, head and when it starts coming; then its behavior in ZombotanyDeluxe_Update
// (and ZombotanyDeluxe_EatPlant if it does something on a bite). The vanilla Zombotany zombies come too.

namespace Sexy { class Graphics; }
class Zombie;
class Board;
class Plant;
class Projectile;
class LawnApp;

enum
{
    ZTD_NONE = 0,
    ZTD_SUNFLOWER,        // makes Basic Zombies
    ZTD_TWIN_SUNFLOWER,   // after 2 Sunflower Zombies: makes 2 Basic Zombies or 1 Conehead
    ZTD_CHERRY,           // a Jack-in-the-Box Zombie whose box is a Cherry Bomb
    ZTD_SNOWPEA,          // frozen peas slow your plants
    ZTD_REPEATER,         // 2 peas a shot
    ZTD_CHOMPER,          // swallows a plant whole, then walks slowly while chewing
    ZTD_POTATO,           // v3.32 (Bubba): arms for a moment, then blows up the plant he touches
    ZTD_SUNSHROOM,        // v3.35 (Bubba): makes Imps while small, then grows and makes Basic Zombies
    ZTD_FUME,             // v3.36 (Bubba): fumes like a Fume-shroom, hitting every plant up to 4 tiles ahead
    ZTD_GRAVEBUSTER,      // v3.36: runs at a plant, chews it for a second, it breaks and he dies too
    ZTD_HYPNO,            // v3.36: hypnotizes every plant he touches (it fights for the zombies)
    ZTD_SCAREDY,          // v3.37 (Bubba): hides near your plants like a Snorkel Zombie, only comes up to eat
    ZTD_ICE,              // v3.37: once he's far in, freezes all your plants (and he's used up)
    ZTD_DOOM,             // v3.37: once he's far in, a Doom-shroom blast on your plants (and he's used up)
    ZTD_LILYPAD,          // v3.37: a Lily Pad head carrying a plant that drops, hypnotized, where he dies
    ZTD_THREEPEATER,      // v3.37: shoots peas in his lane and the ones above and below
    ZTD_TORCHWOOD,        // v3.37: peas going through him catch fire (yours and the zombies')
    ZTD_TANGLEKELP,       // v3.39 (Bubba): like a Squash Zombie, but only one plant: he drags it under and is gone
    ZTD_SPIKEWEED,        // v3.39: hurts the plants right in front of him a lot
    ZTD_SEASHROOM,        // v3.41 (Bubba): sea only; a Puff-shroom Zombie (peas do nothing) who puffs spores at close plants
    ZTD_PLANTERN,         // v3.42 (Bubba): clears the fog around him and speeds up zombies in the 3x3 around him
    ZTD_CACTUS,           // v3.42: shoots spikes that hurt a bit more than peas
    ZTD_BLOVER,           // v3.42: once he's far in, blows every plant one tile back (a Tall-nut shelters its lane)
    ZTD_SPLITPEA,         // v3.42: shoots in front and behind
    ZTD_STARFRUIT,        // v3.42: shoots stars five ways, like a Starfruit
    ZTD_PUMPKIN,          // v3.42: like the Lily Pad Zombie (carries a plant that drops hypnotized), with a Wall-nut Zombie's health
    ZTD_MAGNET,           // v3.42: steals sun falling from the sky
    ZTD_CABBAGE,          // v3.43 (Bubba): lobs cabbages at your plants, like a Cabbage-pult
    ZTD_KERNEL,           // v3.43: lobs kernels, and now and then butter that stops a plant for a moment
    ZTD_MELON,            // v3.43: lobs melons that splash the plants around
    ZTD_WINTERMELON,      // v3.43: lobs winter melons that splash and slow your plants (needs zombie coins)
    ZTD_FLOWERPOT,        // v3.43: like the Lily Pad Zombie, with a Flower Pot head
    ZTD_COFFEE,           // v3.43: every zombie he touches is boosted (walks faster)
    ZTD_GARLIC,           // v3.43: every zombie he touches is moved to the next lane, like garlic
    ZTD_MARIGOLD,         // v3.43: earns zombie coins, which unlock (and pay for) the upgrade plant zombies
    ZTD_GLOOM,            // v3.43: fumes all around him like a Gloom-shroom (needs zombie coins)
    ZTD_CATTAIL,          // v3.43: water only; shoots spikes at the nearest plant anywhere (needs zombie coins)
    ZTD_GOLDMAGNET,       // v3.43: steals sun from your sun counter (needs zombie coins)
    ZTD_SPIKEROCK,        // v3.43: the Spikeweed Zombie, with more damage (needs zombie coins)
    ZTD_COBCANNON,        // v3.43: every 45 s lobs a cob at your plants; an Umbrella Leaf blocks it (needs zombie coins)
    NUM_ZTD_KINDS
};

constexpr int ZT_DELUXE_RECORD = 75;

// v3.39 (Bubba): the maps Zombotany Deluxe can be played on (buttons under it on Mini-games page 2)
enum
{
    ZTD_WORLD_DAY = 0,
    ZTD_WORLD_NIGHT,
    ZTD_WORLD_POOL,
    ZTD_WORLD_FOG,
    ZTD_WORLD_BLIZZARD,   // the day roof with the Blizzard weather and snowy picture
    ZTD_WORLD_DEEP_SEA,   // the pool lawn, all water, with the Deep Sea's rules
    NUM_ZTD_WORLDS
};
int         ZombotanyDeluxe_World();          // -1 when not playing it
const char* ZombotanyDeluxe_WorldName(int theWorld);
const char* ZombotanyDeluxe_SaveTag();
const char* ZombotanyDeluxe_BoardName();
bool        ZombotanyDeluxe_Blizzard();
bool        ZombotanyDeluxe_DeepSea();
// Sandbox Zombies tab (v3.39): one entry per kind
const char* ZombotanyDeluxe_Short(int theKind);
int         ZombotanyDeluxe_BaseType(int theKind);   // a ZombieType
void        ZombotanyDeluxe_DrawIcon(Sexy::Graphics* g, LawnApp* theApp, int theKind, float x, float y, float theScale);   // mChallengeRecords slot (game modes use 0..71; 72..74 Survival Deluxe)

bool        ZombotanyDeluxe_Active();
bool        ZombotanyDeluxe_Open(LawnApp* theApp, bool theCheat);   // beat Zombotany 2, like Zombotany 3
void        ZombotanyDeluxe_Start(LawnApp* theApp, int theWorld = ZTD_WORLD_DAY);
void        ZombotanyDeluxe_ClearFlag();
const char* ZombotanyDeluxe_Name(int theKind);

Zombie*     ZombotanyDeluxe_Spawn(Board* theBoard, int theKind, int theRow, int theFromWave);
void        ZombotanyDeluxe_Make(Zombie* theZombie, int theKind);
bool        ZombotanyDeluxe_Hidden(Zombie* theZombie);   // v3.37: a hiding Scaredy-shroom Zombie can't be hit
int         ZombotanyDeluxe_DrawAlpha(Zombie* theZombie, int theAlpha);
void        ZombotanyDeluxe_ProjectileUpdate(Projectile* theProjectile);
void        ZombotanyDeluxe_ClearFog(Board* theBoard);   // v3.42: Plantern Zombies clear the fog (from Board::UpdateFog)
int         ZombotanyDeluxe_ShotDamage(Projectile* theProjectile, int theDamage);   // v3.42: a Cactus Zombie's spike hurts more   // v3.37: Torchwoods and Torchwood Zombies light peas
float       ZombotanyDeluxe_Speed(Zombie* theZombie, float theVelX);   // v3.36: the Grave Buster Zombie runs
void        ZombotanyDeluxe_OverrideWaves(Board* theBoard);   // after PickZombieWaves: plant zombies in the waves
void        ZombotanyDeluxe_OnZombieInit(Zombie* theZombie);
void        ZombotanyDeluxe_MakeRandom(Zombie* theZombie);   // v3.92: the Zombie Lab: a random plant zombie on this body (any kind open)   // which plant a wave's Peashooter / Basic / Jack zombie is
void        ZombotanyDeluxe_Update(Zombie* theZombie);
bool        ZombotanyDeluxe_EatPlant(Zombie* theZombie, Plant* thePlant);   // true: handled, no normal bite
bool        ZombotanyDeluxe_DropHead(Zombie* theZombie);    // true: his head was a plant (no zombie head falls)
bool        ZombotanyDeluxe_OwnShooter(Zombie* theZombie);  // true: not the vanilla Peashooter Zombie's shooting
void        ZombotanyDeluxe_GetCoins(int& theCoins, int& theEarned);   // v3.44: saved with the board
void        ZombotanyDeluxe_SetCoins(int theCoins, int theEarned);
void        ZombotanyDeluxe_LobHit(Projectile* theProjectile, Plant* thePlant);   // v3.43: a pult zombie's lob landed (thePlant may be null)
void        ZombotanyDeluxe_PeaHitPlant(Projectile* theProjectile, Plant* thePlant);   // a Snow Pea Zombie's pea slows plants
