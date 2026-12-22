// PvZ 1.5 (v3.91, Bubba): the Chrono Zombie. "Shoots chrono peas at your defense. Every 6 seconds, randomly summons a
// Zombie, Conehead Zombie, Buckethead Zombie, or Screen-door Zombie from the portal." A Basic Zombie with
// `Zombie::mChrono`, drawn as Bubba's picture (`mod-art/chrono_zombie.png`: a glowing pea head and a portal held in
// front). Like the Jack in the Ball-oon Zombie he is only in the modes where you put zombies down.
#pragma once

class Zombie;
class Projectile;
class Plant;
namespace Sexy { class Graphics; }

constexpr int CHRONO_PEA = 11;   // Projectile::mZombieSnow for a chrono pea

void Chrono_Make(Zombie* theZombie);
void Chrono_Update(Zombie* theZombie);                     // from Zombie::Update
bool Chrono_DrawZombie(Zombie* theZombie, Sexy::Graphics* g);
void Chrono_PeaHitPlant(Projectile* theProjectile, Plant* thePlant);
