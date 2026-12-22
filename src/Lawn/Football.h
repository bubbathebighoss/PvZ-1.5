#pragma once
// PvZ 1.5 (v2.99): Bubba's football zombies and the Football Match challenge (More menu > Challenges, a day lawn).
// Each one is a vanilla zombie with Zombie::mFootball set (saved). No art of their own yet: they're tinted.
//   FB_ALLSTAR_IMP  an Imp (500 health). Football Zombies and All-Stars kick him forward when they catch up to him.
//   FB_ALLSTAR      a Football Zombie that charges in when it spawns and tackles away the first plant it reaches.
//   FB_GIGA         a Football Zombie with twice the helmet and health.
//   FB_BLITZER      a giga All-Star: twice the helmet and health, charges and tackles the first plant away.
//   FB_BLITZER_IMP  a tougher All-Star Imp (900 health), also kicked forward. v3.00 (Bubba): he charges, hits the plant
//                   for one Wall-nut stage of damage, lies knocked out for a while, gets up and charges again.
//   FB_GARG         a Gargantuar that walks faster and throws 3 Imps (at 3/4, 1/2 and 1/4 health): an Imp, an
//                   All-Star Imp and a Blitzer Imp.
#include "../ConstEnums.h"

class Board;
class Zombie;
namespace Sexy { class Color; }

constexpr int FOOTBALL_MATCH_FIRST_WAVE = 6000;   // v3.00: ticks before the first wave (a normal level waits 1800)
constexpr int FOOTBALL_MATCH_START_SUN = 300;

enum
{
    FB_NONE = 0,
    FB_ALLSTAR_IMP,
    FB_ALLSTAR,
    FB_GIGA,
    FB_BLITZER,
    FB_BLITZER_IMP,
    FB_GARG,
    NUM_FB_KINDS
};
// PvZ 1.5 (v3.46): the Football Mech boss and his football (FootballMech.cpp). Outside NUM_FB_KINDS so they're not on the Sandbox tab.
constexpr int FB_MECH = 20;
constexpr int FB_BALL = 21;

ZombieType  Football_BaseType(int theKind);
const char* Football_Name(int theKind);
const char* Football_ShortName(int theKind);
int         Football_Cost(int theKind);
bool        Football_Tint(int theKind, Sexy::Color& theColor);   // false: no tint
void        Football_Make(Zombie* theZombie, int theKind);
Zombie*     Football_Spawn(Board* theBoard, int theKind, int theRow, int theFromWave);

void        Football_OnZombieInit(Zombie* theZombie);   // Football Match: the waves' zombies become football ones
void        Football_OverrideWaves(Board* theBoard);    // Football Match: only football zombies, Imps and Gargantuars
void        Football_Update(Zombie* theZombie);         // kicks, charges, knock-outs
bool        Football_KnockedOut(Zombie* theZombie);     // a Blitzer lying on the ground
bool        Football_PickSpeed(Zombie* theZombie);      // true: it set mVelX
void        Football_DrawTint(Zombie* theZombie, Sexy::Color& theColorOverride);
bool        Football_GargThrowNow(Zombie* theZombie);   // the Football Gargantuar's 3 throws
void        Football_GargThrew(Zombie* theGarg, Zombie* theImp);
bool        Football_RandomSuppressed();            // v3.03: a zombie being made by Football_Spawn / the Football Gargantuar
void        Football_SuppressRandom(bool theOn);        // while the Football Gargantuar makes his Imp

// PvZ 1.5 (v3.46): the Football Mech boss fight (FootballMech.cpp)
namespace Sexy { class Graphics; }
void        FootballMech_OnInitLevel(Board* theBoard);
void        FootballMech_UpdateBoard(Board* theBoard);
bool        FootballMech_UpdateZombie(Zombie* theZombie);     // true: his (or the ball's) normal update is skipped
bool        FootballMech_Draw(Zombie* theZombie, Sexy::Graphics* g);   // true: drawn (the ball)
void        FootballMech_DrawOverlay(Board* theBoard, Sexy::Graphics* g);
void        FootballMech_DrawIcon(Sexy::Graphics* g, int x, int y);
bool        FootballMech_IsMech(Zombie* theZombie);
bool        FootballMech_IsBall(Zombie* theZombie);
bool        FootballMech_Untouchable(Zombie* theZombie);      // the ball while it flies
