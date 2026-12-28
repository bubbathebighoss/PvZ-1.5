#pragma once
// PvZ 1.5 (v2.76): Zombotany 3 (page 2 of the Mini-games) and its new plant zombies.
//  - Umbrella Leaf Zombie: lobbed shots (Cabbage, Kernel, Melon...) bounce off him.
//  - Puff-shroom Zombie (an Imp, v2.77): so short that normal shots fly over him (v5.68), see Zombotany3_FliesOver.
//  - Legendary Umbrella Puff-shroom Zombie: both, big and gold, in the last wave of April Fools.
//  - Imitater Zombie: holds an Imitater and makes a random hypnotized plant every 45 seconds.
// They're Zombie::mZombotany3 on a ZOMBIE_PEA_HEAD (Umbrella, Legendary), a ZOMBIE_IMP (Puff) or a ZOMBIE_NORMAL (Imitater).

class Zombie;
class Board;
class Projectile;
class LawnApp;
namespace Sexy { class Graphics; }

enum
{
    ZT3_NONE = 0,
    ZT3_UMBRELLA,      // Umbrella Leaf Zombie
    ZT3_PUFF,          // Puff-shroom Zombie
    ZT3_LEGENDARY,     // Legendary Umbrella Puff-shroom Zombie
    ZT3_IMITATER,      // Imitater Zombie
    NUM_ZT3_KINDS
};

constexpr int ZOMBOTANY3_RECORD = 99;           // mChallengeRecords slot: Zombotany 3 wins

void        Zombotany3_Start(LawnApp* theApp);  // from page 2 of the Mini-games
bool        Zombotany3_Active();                // playing Zombotany 3 (GAMEMODE_CHALLENGE_WAR_AND_PEAS_2 with the flag)
void        Zombotany3_ClearFlag();

Zombie*     Zombotany3_Spawn(Board* theBoard, int theKind, int theRow, int theFromWave);   // AddZombieInRow + Make
void        Zombotany3_Make(Zombie* theZombie, int theKind);   // the zombie must be a ZOMBIE_PEA_HEAD for the head kinds
void        Zombotany3_OnZombieInit(Zombie* theZombie);
void        Zombotany3_OverrideWaves(Board* theBoard);   // v2.77: Zombotany 3 turns some Peashooter Zombies into Imps (Puff-shroom Zombies)
void        Zombotany3_OnWave(Board* theBoard, int theWave);  // after a wave spawns: Imitaters (Zombotany 3), the Legendary (April Fools)
void        Zombotany3_Update(Zombie* theZombie);
bool        Zombotany3_PlantHypno(Board* theBoard, int theSeed, int theCol, int theRow, bool theHypno);   // v3.37: shared with Zombotany Deluxe's Lily Pad Zombie
void        Zombotany3_DropHead(Zombie* theZombie);
bool        Zombotany3_FliesOver(const Projectile* theProjectile, const Zombie* theZombie);   // v5.68: over a Puff-shroom Zombie, on to whoever is behind him
bool        Zombotany3_Immune(Zombie* theZombie, Projectile* theProjectile);   // true: the shot bounces off
void        Zombotany3_Bounce(Projectile* theProjectile, Zombie* theZombie);   // the effect, then the shot is gone
const char* Zombotany3_Name(int theKind);
void        Zombotany3_DrawIcon(Sexy::Graphics* g, LawnApp* theApp, int theKind, float x, float y, float theScale);
