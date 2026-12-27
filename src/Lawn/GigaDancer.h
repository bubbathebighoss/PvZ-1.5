// PvZ 1.5 (Bubba): the Giga Dancer (`Zombie::mGigaDancer`, a Dancing Zombie underneath): "spawns dancer zombies in a
// square shape". He moonwalks in and calls 8 Backup Dancers, one on every tile around him (a Dancing Zombie calls 4 in a
// plus), and new ones when they fall. The 4 on the corners are `Zombie::mGigaFollowerID`; everything that goes over his
// dancers uses Zombie::NumBackupDancers / BackupDancerID.
// Every Dancing Zombie in Giga Gathering; also Sandbox, the Map Editor, I, Zombie Endless Deluxe and Versus. Drawn as Bubba's
// picture, made to dance by tools/pvz15/gen_giga_dancer.py (`mod-art/giga_dancer_*.png`).
#pragma once

class PvzpParticleSystem;
class Zombie;
namespace Sexy { class Graphics; }

void GigaDancer_Make(Zombie* theZombie);
bool GigaDancer_Mirrored(Zombie* theZombie);   // his picture turned around: moonwalking in, or hypnotized
bool GigaDancer_DrawZombie(Zombie* theZombie, Sexy::Graphics* g);
void GigaDancer_HeadFell(PvzpParticleSystem* theParticle);
