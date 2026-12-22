// PvZ 1.5 (v3.89, Bubba): the Jack in the Ball-oon Zombie, a secret zombie only in the zombie-placing modes (Sandbox,
// the Map Editor / custom maps, I, Zombie Endless Deluxe). A Catapult Zombie (`Zombie::mJackBalloon`) drawn as Bubba's
// picture. Instead of basketballs he launches a big balloon; it floats over the lawn and pops into 3 little balloons,
// which each float over a plant, then drop on it and blow it up.
#pragma once

class Board;
class Zombie;
class Plant;
namespace Sexy { class Graphics; }

void JackBalloon_Make(Zombie* theZombie);
void JackBalloon_Launch(Zombie* theZombie, Plant* theTarget);   // from Zombie::ZombieCatapultFire
bool JackBalloon_DrawZombie(Zombie* theZombie, Sexy::Graphics* g);   // false = no picture, draw the Catapult Zombie
void JackBalloon_Update(Board* theBoard);
void JackBalloon_Draw(Board* theBoard, Sexy::Graphics* g);
void JackBalloon_Reset();
void JackBalloon_BlowAway(Board* theBoard);   // a Blover blows the balloons away
void JackBalloon_SpikeExplode(Zombie* theZombie);   // v3.90: popped by a Spikeweed: Jack-in-the-Box blast + 1 tiny balloon
