// PvZ 1.5 (v4.93): the Mortar Zapper-pult. See MortarZapper.h. The numbers here are Claude's picks.
#include "MortarZapper.h"
#include "Board.h"
#include "LightningReed.h"
#include "MegaGatling.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "Projectile.h"
#include "Zombie.h"
#include "../ConstEnums.h"

using namespace Sexy;

static const int MELON_ZAP_DAMAGE = 20;      // to each zombie a charged melon's zap jumps on to
static const int MELON_ZAP_JUMPS = 4;        // like a Lightning Reed's
static const int STRETCH_TICKS = 14;         // how long he stays stretched after a shot

bool MortarZapper_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_MORTAR_ZAPPER);
}

void MortarZapper_Fired(Plant* thePlant, Projectile* theMelon)
{
    theMelon->mMortar = true;
    thePlant->mStateCountdown = STRETCH_TICKS;
}

void MortarZapper_MelonHit(Projectile* theMelon, Zombie* theZombie)
{
    if (theZombie != nullptr && theMelon->mBoard != nullptr)
        LightningReed_JumpFrom(theMelon->mBoard, theZombie, theMelon->mDamageRangeFlags, MELON_ZAP_JUMPS, MELON_ZAP_DAMAGE);
}

bool MortarZapper_HasPicture()
{
    return ModArt_Known("mortar_zapper");
}

bool MortarZapper_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    if (!MortarZapper_HasPicture())
        return false;
    int aShot = thePlant->mShootingCounter;   // the melon leaves when it gets to 1
    const char* aArt = aShot > 0 && aShot <= 14 ? "mortar_zapper_shoot_0" :
        thePlant->mBoard != nullptr && thePlant->mStateCountdown > 0 ? "mortar_zapper_shoot_1" : "mortar_zapper";
    return MegaGatling_DrawPlantPicture(thePlant, g, theX, theY, aArt);
}
