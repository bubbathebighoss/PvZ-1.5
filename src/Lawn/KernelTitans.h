// PvZ 1.5 (v5.94, Bubba): two more titans made from a Cob Cannon, like the Kernel Pea (their recipes and save bits are in CobTitans.cpp).
// Kernel Nut, a Jugger-nut planted on one: "butters zombies who eat it and makes a 3x3 butter tile when killed".
// Kernel Maw, a Titan Chomper Maw planted on one: "shoots kernels, his chomp butters 3x3, he shoots a butter for each zombie killed. an imp is a
// kernel and a garg is 2 butters and a kernel".
// v5.97 (Bubba): three more. Brutter-shroom, a Brood-shroom planted on one: "shoots kernels spores and butter". Cabbage Kernel, a Cabbage Cannon
// planted on one: "he shoots butter and cabbages". Kernel Cannon, a Melon Cannon planted on one (which titan it takes is Claude's pick): "shoots tons
// of butter and kernel". They are the Brood-shroom's code (BroodShroom_Shoots), the Cabbage Cannon's (CabbageCannon_Any, CabbageCannon_Lobs) and the
// Melon Cannon's (MelonCannon_Any, MelonCannon_Aims).
// The nut is the Jugger-nut's code (JuggerNut_IsTough) and the Maw the Titan Chomper Maw's (TitanChomper_Bites); only what is here is new.
#pragma once
#include "../ConstEnums.h"

class Plant;
class Zombie;

constexpr int MAW_KERNELS = 3, MAW_KERNEL_WAIT = 75;   // Claude's pick: 3 kernels of 20 every 0.75 seconds

constexpr int KERNEL_BARRAGE = 80, KERNEL_GAP = 2;         // v5.97, Claude's pick: a Kernel Cannon's barrage, twice a Melon Cannon's in the same time

bool KernelNut_Is(const Plant* thePlant);
bool KernelMaw_Is(const Plant* thePlant);
bool BrutterShroom_Is(const Plant* thePlant);
bool CabbageKernel_Is(const Plant* thePlant);
bool KernelCannon_Is(const Plant* thePlant);
const char* KernelTitans_FusionText(SeedType theTitan);
void KernelTitans_Setup(Plant* thePlant);
void KernelNut_Bitten(Plant* thePlant, Zombie* theZombie);   // from Zombie::EatPlant
void KernelNut_Died(Plant* thePlant);                        // from Plant::Die
void KernelMaw_Ate(Plant* thePlant, Zombie* theZombie);      // one zombie swallowed, before it's gone
void KernelMaw_Chomped(Plant* thePlant);                     // his mouth is shut: butter in the 3x3 in front of him
void KernelMaw_Update(Plant* thePlant);
void KernelMaw_FoodTick(Plant* thePlant, int theTick);
ProjectileType KernelMaw_Shot();                             // what is being fired, and how far off the middle
float KernelMaw_Spread();
ProjectileType BrutterShroom_Shot(int theIndex);             // v5.97: the next of a ring of 8 (0 starts a new ring)
ProjectileType KernelTitans_CornShot(ProjectileType theOther);   // 1 in 4 is butter, the rest is that
void KernelMaw_Muzzle(const Plant* thePlant, int& theX, int& theY);
