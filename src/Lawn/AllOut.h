// PvZ 1.5 (v4.81, Bubba): All Out Attack, a mini-game where the zombies come from all four sides: the normal way, the
// opposite way (out of your house), from above and from below. A mod challenge (CHALLENGE_ALL_OUT) started from
// Mini-games page 3, on the day lawn.
//
// Right = a normal zombie. Left = Zombie::mSandboxFlip. Above and below walk down or up one column: their mRow is the lane
// they are walking into, so plants, shots, bites and mines work like for any zombie in that lane.
// Bubba didn't say how you lose, so that part is Claude's pick: you have 5 brains, and a zombie that gets all the way across
// the lawn (any way) takes one. Your shooters turn around by themselves.
#pragma once

class Board;
class Plant;
class Zombie;
namespace Sexy { class Graphics; }

enum AllOutFrom   // Zombie::mAllOut
{
    ALLOUT_NONE,
    ALLOUT_RIGHT,
    ALLOUT_LEFT,
    ALLOUT_ABOVE,
    ALLOUT_BELOW,
};

bool  AllOut_Active();
bool  AllOut_Vertical(const Zombie* theZombie);     // walks up or down
void  AllOut_OnInitLevel(Board* theBoard);
void  AllOut_OverrideWaves(Board* theBoard);
void  AllOut_OnWave(Board* theBoard, int theWave);  // picks a side for every zombie of the wave
void  AllOut_Update(Board* theBoard);
void  AllOut_Draw(Board* theBoard, Sexy::Graphics* g);

void  AllOut_Walk(Zombie* theZombie, float theOldX);     // turns the step he just took into one up or down
void  AllOut_KeepColumn(Zombie* theZombie);              // instead of drifting to the middle of his lane
bool  AllOut_ChangeColumn(Zombie* theZombie);            // Garlic; true = done
bool  AllOut_CheckEdge(Zombie* theZombie);               // true = nothing left to check (he may be dead)
bool  AllOut_OffLawn(const Zombie* theZombie);           // not on the lawn yet: can't be hit
Plant* AllOut_FindPlant(Zombie* theZombie);              // what an up or down walker bites

void  AllOut_TurnPlant(Plant* thePlant);                 // faces the closest zombie in his lane
