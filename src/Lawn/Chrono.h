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

// v4.21 (Bubba): Chrono Orbs. "obtained by killing chrono zombies or buying them in crazy daves shop": a dead Chrono
// Zombie (not a hypnotized one) drops a Chrono Orb seed packet (`SEED_CHRONO_ORB`, a Primal-style Coffee Bean). Planted on
// a Wall-nut it heals it to full; on a Magnet-shroom it sets off its Plant Food; on a plain Peashooter it makes a
// Chrono Pea (`SEED_CHRONO_PEA`: chrono peas knock back a little, slow like a snow pea and do 2x damage). The Lumos
// Pea (`SEED_LUMOS_PEA`, a Split Pea) goes on a Chrono Pea: chrono peas both ways and a beam down the lane (Gods.cpp).
class Board;
bool Chrono_OrbTarget(const Plant* thePlant);              // Board::CanPlantAt
void Chrono_OrbApply(Plant* thePlant);                     // the Chrono Orb's Coffee Bean special
void Chrono_PeaShot(Projectile* theProjectile);            // Primal_OnFire: a Chrono / Lumos Pea's pea
bool Chrono_IsChronoPea(const Plant* thePlant);
void Chrono_Died(Zombie* theZombie);                       // Zombie::DropLoot: the orb
void Chrono_DropPacket(Board* theBoard, int theSeedType);  // a free seed packet on the lawn (orb, Lumos Pea)
