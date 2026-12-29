// PvZ 1.5 (v5.94, Bubba): two more titans made from a Cob Cannon, like the Kernel Pea (their recipes and save bits are in CobTitans.cpp).
// Kernel Nut, a Jugger-nut planted on one: "butters zombies who eat it and makes a 3x3 butter tile when killed".
// Kernel Maw, a Titan Chomper Maw planted on one: "shoots kernels, his chomp butters 3x3, he shoots a butter for each zombie killed. an imp is a
// kernel and a garg is 2 butters and a kernel".
// The nut is the Jugger-nut's code (JuggerNut_IsTough) and the Maw the Titan Chomper Maw's (TitanChomper_Bites); only what is here is new.
#pragma once
#include "../ConstEnums.h"

class Plant;
class Zombie;

constexpr int MAW_KERNELS = 3, MAW_KERNEL_WAIT = 75;   // Claude's pick: 3 kernels of 20 every 0.75 seconds

bool KernelNut_Is(const Plant* thePlant);
bool KernelMaw_Is(const Plant* thePlant);
void KernelTitans_Setup(Plant* thePlant);
void KernelNut_Bitten(Plant* thePlant, Zombie* theZombie);   // from Zombie::EatPlant
void KernelNut_Died(Plant* thePlant);                        // from Plant::Die
void KernelMaw_Ate(Plant* thePlant, Zombie* theZombie);      // one zombie swallowed, before it's gone
void KernelMaw_Chomped(Plant* thePlant);                     // his mouth is shut: butter in the 3x3 in front of him
void KernelMaw_Update(Plant* thePlant);
void KernelMaw_FoodTick(Plant* thePlant, int theTick);
ProjectileType KernelMaw_Shot();                             // what is being fired, and how far off the middle
float KernelMaw_Spread();
void KernelMaw_Muzzle(const Plant* thePlant, int& theX, int& theY);
