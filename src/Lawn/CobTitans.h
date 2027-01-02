// PvZ 1.5 (v5.83, Bubba): two titans made from a real Cob Cannon: an Ice-shroom planted on one makes a Cryo Cannon ("the whole
// map gets frozen on shot"), a Jalapeno a Pyro Cannon ("does more damage and has a half recharge").
// They stay Cob Cannons in everything else (loading, the click, the aim), so the Cob Cannon's own code runs them: they are
// `SEED_COBCANNON` with mMegaFusion, and only what is here is different. Not in kTricks: no Jicamagicker needed.
#pragma once
#include "../ConstEnums.h"

class Board;
class LawnApp;
class Plant;
class Projectile;
namespace Sexy { class Graphics; class Image; }

enum CobKind { COB_PLAIN = 0, COB_ICE = 1, COB_FIRE = 2, COB_BUTTER = 3 };   // Projectile::mCobKind

constexpr bool CobTitans_IsSeed(SeedType theSeed)
{
    return theSeed == SeedType::SEED_CRYO_CANNON || theSeed == SeedType::SEED_PYRO_CANNON || theSeed == SeedType::SEED_KERNEL_PEA ||
        theSeed == SeedType::SEED_KERNEL_NUT || theSeed == SeedType::SEED_KERNEL_MAW ||   // v5.94: KernelTitans.h
        theSeed == SeedType::SEED_BRUTTER_SHROOM || theSeed == SeedType::SEED_CABBAGE_KERNEL || theSeed == SeedType::SEED_KERNEL_CANNON;   // v5.97: there too
}

bool CryoCannon_Is(const Plant* thePlant);
bool PyroCannon_Is(const Plant* thePlant);
bool CobTitans_Is(const Plant* thePlant);   // only those two
// v5.85 (Bubba): "add kernel pea, he shoots 12 kernels, 3 (or 6 when boosted) of these can be butter": a Gatling Pea Turret planted on a
// Cob Cannon. He loads no cobs and nobody aims him: GatlingTurret.cpp runs him, ask GatlingTurret_HasGun about his shooting.
constexpr int KERNEL_SHOTS = 12, KERNEL_BUTTERS = 3;   // a shot, and how many of those get the Kernel-pult's 1 in 4 chance of butter. Boosted he shoots twice
bool KernelPea_Is(const Plant* thePlant);
SeedType KernelPea_Fusion(const Plant* thePlant, SeedType theSeed);   // for NutTitans_Target / NutTitans_Make: SEED_NONE if these two don't make him (v5.94, v5.97: or one of KernelTitans.h's five)
bool CobTitans_Unlocked(LawnApp* theApp, SeedType theTitan);   // made one before: he's in the Almanac
bool CobTitans_Unlock(LawnApp* theApp, SeedType theTitan);     // true the first time
Plant* CobTitans_Target(Board* theBoard, int theCol, int theRow, SeedType theSeed);   // the Cob Cannon there that an Ice-shroom or Jalapeno goes into
void CobTitans_Make(Plant* theCannon, SeedType theSeed);
void CobTitans_Setup(Plant* thePlant);
void CobTitans_Update(Plant* thePlant);
int  CobTitans_ReloadTicks(const Plant* thePlant, int theTicks);
void CobTitans_Launched(Plant* thePlant, Projectile* theCob);  // from Plant::Fire
void CobTitans_Butter(const Projectile* theCob);                // v5.84: a Butter Pumpkin's cob landed
int  CobTitans_Blasts(const Projectile* theCob);               // how many times a cob goes off where it lands
Sexy::Image* CobTitans_Cob(const Projectile* theCob, Sexy::Image* theImage);
bool CobTitans_Draw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
