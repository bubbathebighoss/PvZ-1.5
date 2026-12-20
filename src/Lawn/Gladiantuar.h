#pragma once
// PvZ 1.5 (v2.84): the Giga-Gladiantuar boss fight (Bubba's design), on the More menu's BOSS FIGHTS page (v2.85).
// A day lawn whose middle row (lane 3) is roof: plants there need a Flower Pot (v2.86; column 5 before).
// The boss is a big red-eyed Giga-gargantuar (Zombie::mGladiantuar == GLAD_BOSS) standing at the right end
// of one lane. Every few seconds he picks an attack:
//  - calls up a bunch of zombies out of the ground (Basic / Conehead; phase 2: Conehead / Buckethead)
//  - throws a vase with a special zombie in it (Pole Vaulter, Newspaper, Dancing, Pogo; phase 2 also Ladder, Catapult)
//  - slams the ground twice: each slam sends a shockwave down his lane that knocks every plant back one tile, or
//    throws it off the lawn if there's no room behind it (a Tall-nut takes damage instead; Spikeweed and Spikerock
//    are skipped)
//  - roars: every zombie glows red and walks and eats 1.5x as fast for 10 seconds
//  - changes lanes (jumps)
//  - (v2.90) a hand (Bubba's art) comes up out of the ground and a Gargantuar climbs out (2 in phase 2), at most every 25 s
//  - phase 2 only: zombie hands (Zombie::mGladiantuar == GLAD_HAND) come up under plants and pull them underground
//    after 8 seconds unless they're killed first
// At half health he calls a huge wave of his special zombies and leaves for a while, you get 500 sun, then he
// comes back in phase 2. Beating him wins the level.
// Vampire, Hunter and Leaf Blower zombies and Thornmoss aren't in the mod, so they're left out ("ignore unadded stuff").

class Zombie;
class Board;
class Plant;
namespace Sexy { class Graphics; class Color; }

enum
{
    GLAD_NONE = 0,
    GLAD_BOSS,      // the Giga-Gladiantuar himself
    GLAD_HAND,      // a zombie hand that steals a plant
    GLAD_PLAIN,     // v2.92: the plain Gladiantuar (not Giga) from Gargantuar's Feast: a walking Gargantuar with a helmet
};

bool    Gladiantuar_Active();                                  // playing the Giga-Gladiantuar challenge
void    Gladiantuar_OnInitLevel(Board* theBoard);              // the roof lane and its Flower Pots
void    Gladiantuar_UpdateBoard(Board* theBoard);              // (v2.91: on any board once he's there)
Zombie* Gladiantuar_SpawnAnywhere(Board* theBoard, int theRow, int theX);   // v2.91: Sandbox, Map Editor, custom maps              // brings the boss in, runs shockwaves, vases, the roar
bool    Gladiantuar_UpdateZombie(Zombie* theZombie);           // true: the boss / a hand did its own update (skip the normal one)
bool    Gladiantuar_TakeDamage(Zombie* theZombie, int& theDamage);  // true: handled (boss health, hands); the plain one's helmet takes its share off theDamage
bool    Gladiantuar_Immovable(Zombie* theZombie);              // boss or hand: no mowing, hypnosis or knockback
void    Gladiantuar_DrawOverlay(Board* theBoard, Sexy::Graphics* g);   // shockwaves, flying vases, health bar
void    Gladiantuar_DrawHand(Zombie* theZombie, Sexy::Graphics* g);
bool    Gladiantuar_DrawBoss(Zombie* theZombie, Sexy::Graphics* g);       // v2.90: Bubba's picture of him; false if it can't load
void    Gladiantuar_DrawPortrait(Sexy::Graphics* g, int x, int y, int theSize);   // v2.90: for the Almanac
float   Gladiantuar_SpeedScale(Zombie* theZombie);             // 1.5 while roared
int     Gladiantuar_EatDamage(Zombie* theZombie, int theDamage);
bool    Gladiantuar_Tint(Zombie* theZombie, Sexy::Color& theOverride, Sexy::Color& theAdditive, bool& theEnableAdditive);
void    Gladiantuar_DrawIcon(Sexy::Graphics* g, int x, int y);   // the card picture
// v2.85 Double Trouble (a Challenges card): Dr. Zomboss's level (5-10) with the Giga-Gladiantuar standing in front of him.
// The level is won when both are beaten, in either order.
bool    Gladiantuar_HoldsLevelAward(Zombie* theZombie);    // Dr. Zomboss died but the Giga-Gladiantuar is still up
bool    Gladiantuar_GivesLevelAward(Zombie* theZombie);    // the Giga-Gladiantuar died after Dr. Zomboss
void    Gladiantuar_ZombossDied(Board* theBoard);

// v2.92 the plain Gladiantuar (Gargantuar's Feast, Bubba's stats): 3000 health plus a 3000 helmet, slow, no Imp,
// can't be chilled, frozen, buttered, knocked back, blown back or hypnotized. His axe smashes every plant in the
// 3x3 around the plant he hits and leaves a crater in the middle. A Magnet-shroom pulls the helmet off.
// The helmet's health is kept in Zombie::mGladCount.
void    Gladiantuar_MakePlain(Zombie* theZombie);              // theZombie is a ZOMBIE_GARGANTUAR
bool    Gladiantuar_IsPlain(const Zombie* theZombie);
bool    Gladiantuar_PlainSmash(Zombie* theZombie, Plant* thePlant);   // true: did the 3x3 smash
bool    Gladiantuar_MagnetCanSteal(Zombie* theZombie);      // the plain one still has his helmet
bool    Gladiantuar_MagnetSteal(Zombie* theZombie);            // takes it off; true if it did
bool    Gladiantuar_DrawPlain(Zombie* theZombie, Sexy::Graphics* g);   // Bubba's art: body + helmet stage; false if it can't load
void    Gladiantuar_DrawPlainPortrait(Sexy::Graphics* g, int x, int y, int theSize);   // v2.93: Sandbox bar / I, Zombie packet picture
