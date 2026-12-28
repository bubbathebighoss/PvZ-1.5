// PvZ 1.5 (v4.39, Bubba): Chard Guard (`SEED_CHARD_GUARD`, beat Forest 2, 75 sun), a Wall-nut underneath. He has three
// leaves: when a zombie walks up to him he uses one to throw every zombie close to him three tiles back. With no leaves
// left he just blocks (1500 health). Wall-nut First Aid (planting another one on him) heals him and brings the leaves back.
// A zombie he threw can be blown away by a Blover before it lands.
#pragma once

class Plant;
class Zombie;

constexpr int CHARD_LEAVES = 3;
constexpr int CHARD_HEALTH = 1500;

bool ChardGuard_Is(const Plant* thePlant);
void ChardGuard_Update(Plant* thePlant);            // from Plant::UpdateAbilities
bool ChardGuard_CanThrow(const Plant* thePlant, Zombie* theZombie, bool theHeavyToo = false);   // (v4.94: the Blovepeater asks too, and moves Gargantuars and Zombonis)
bool ChardGuard_CanBeMoved(const Plant* thePlant, Zombie* theZombie, bool theHeavyToo = false);   // v5.56: the same, in any lane
bool ChardGuard_NeedsAid(const Plant* thePlant);    // Wall-nut First Aid would do something: hurt, or leaves missing
void ChardGuard_PlantFood(Plant* thePlant);         // leaves and health back, armor, and he throws his whole lane
const char* ChardGuard_Art(const Plant* thePlant);  // his picture with the leaves he has left
float ChardGuard_Lean(const Plant* thePlant);       // he leans into a throw

void ChardGuard_UpdateFling(Zombie* theZombie);     // a thrown zombie flying (Zombie::mChardFling), from Zombie::Update
