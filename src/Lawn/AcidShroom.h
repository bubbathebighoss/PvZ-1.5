// PvZ 1.5 (v5.09, Bubba): the Acid-shroom (`SEED_ACID_SHROOM`, a Primal-style Sun-shroom underneath, like the Lume-shroom).
// "Makes zombies in a 3x3 take more damage (like 20 to 30) for 6 seconds, kinda like lume shroom." While he's awake he covers
// the 3x3 around him in acid for 6 seconds, then he's gone. Every hit on a zombie in it does 1.5x: a 20 damage pea does 30.
// Several Acid-shrooms on the same zombie don't add up. Won by beating Pot Fight (no save slot of his own: PotFight_Beaten).
// `Plant::mLumeTicks` is his clock too (it's in the saves already): below 0 = Plant Food, the acid is on the whole lawn.
#pragma once

class Board;
class Plant;
class Zombie;
namespace Sexy { class Graphics; class Color; }

bool AcidShroom_Is(const Plant* thePlant);
void AcidShroom_Update(Plant* thePlant);                 // from Plant::UpdateAbilities, so only while he's awake
void AcidShroom_PlantFood(Plant* thePlant);
float AcidShroom_Power(const Plant* thePlant);           // 0 (asleep, or used up) to 1
int AcidShroom_TicksLeft(const Plant* thePlant);
const char* AcidShroom_Art();                            // nullptr = this build doesn't have his picture
void AcidShroom_DrawGround(Board* theBoard, Sexy::Graphics* g);

// `Zombie::mAcid` (not saved): he stands in acid now
void AcidShroom_UpdateZombie(Zombie* theZombie);         // from Zombie::Update
int AcidShroom_Damage(const Zombie* theZombie, int theDamage);   // from Zombie::TakeDamage
void AcidShroom_Tint(const Zombie* theZombie, Sexy::Color& theColor);
