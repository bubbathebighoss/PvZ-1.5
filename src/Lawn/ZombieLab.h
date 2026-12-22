// PvZ 1.5 (v3.92, Bubba): the Zombie Lab. "Add zombie lab witch has some normal zombies, all of zombotany and these 2 guys
// who dont have homes" (the Jack in the Ball-oon and Chrono Zombies). A Challenges card (CHALLENGE_ZOMBIE_LAB), one set
// level on the day lawn (1-9) drawn as Bubba's lab picture (tools/pvz15/zombie_lab.jpg -> gen_zombielab.py ->
// ZombieLabImage.h). The waves are rewritten after PickZombieWaves and the plant zombies are rolled as they are made.
#pragma once

class Board;
class Zombie;

void ZombieLab_OverrideWaves(Board* theBoard);
void ZombieLab_OnZombieInit(Zombie* theZombie);
