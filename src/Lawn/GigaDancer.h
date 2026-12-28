// PvZ 1.5 (Bubba): the Giga Dancer (`Zombie::mGigaDancer`, a Dancing Zombie underneath): "spawns dancer zombies in a
// square shape". He moonwalks in and calls 8 real Dancing Zombies (v5.62, Bubba: "should spawn dancers not bacup ones"),
// one on every tile around him, and new ones 10 seconds after one falls. The 4 on the corners are `Zombie::mGigaFollowerID`;
// everything that goes over his dancers uses Zombie::NumBackupDancers / BackupDancerID.
// The ones he calls (GIGA_DANCER_CALLED) snap their fingers for their own Backup Dancers, only where nobody stands yet, so
// the square gets a ring of 12 more. The whole group moves together: when one eats or calls, everybody waits.
// Every Dancing Zombie in Giga Gathering; also Sandbox, the Map Editor, I, Zombie Endless Deluxe and Versus. Drawn as Bubba's
// picture, made to dance by tools/pvz15/gen_giga_dancer.py (`mod-art/giga_dancer_*.png`).
#pragma once

class PvzpParticleSystem;
class Zombie;
namespace Sexy { class Graphics; }

enum { GIGA_DANCER_NONE = 0, GIGA_DANCER_HIMSELF = 1, GIGA_DANCER_CALLED = 2 };   // Zombie::mGigaDancer

bool GigaDancer_Is(const Zombie* theZombie);   // the Giga Dancer himself
void GigaDancer_Make(Zombie* theZombie);
bool GigaDancer_Mirrored(Zombie* theZombie);   // his picture turned around: moonwalking in, or hypnotized
bool GigaDancer_DrawZombie(Zombie* theZombie, Sexy::Graphics* g);
void GigaDancer_HeadFell(PvzpParticleSystem* theParticle);
Zombie* GigaDancer_CallDancer(Zombie* theGiga);   // a Dancing Zombie of his, not in his place yet
bool GigaDancer_Calling();                        // one is being made right now
int GigaDancer_SummonDelay(Zombie* theDancer);
bool GigaDancer_SpotTaken(Zombie* theDancer, int theIndex);   // no Backup Dancer there for a dancer he called
bool GigaDancer_GroupStands(Zombie* theZombie);
bool GigaDancer_GroupChilled(Zombie* theZombie);
void GigaDancer_LeaveGroup(Zombie* theZombie);    // hypnotized
