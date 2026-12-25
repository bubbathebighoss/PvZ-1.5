// PvZ 1.5 (v4.56): the Mortar-shroom. See MortarShroom.h. The 75 sun and 1.5 tiles are Bubba's, the other numbers Claude's picks.
#include "MortarShroom.h"
#include "Board.h"
#include "MegaGatling.h"
#include "MortarZapper.h"
#include "Plant.h"
#include "Primal.h"
#include "Projectile.h"
#include "PultShroom.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include <cstdlib>

using namespace Sexy;

bool MortarShroom_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_MORTAR_SHROOM);
}

bool MortarShroom_TooClose(const Plant* thePlant, Zombie* theZombie)
{
    if ((!MortarShroom_Is(thePlant) && !MortarZapper_Is(thePlant)) || theZombie->mZombieType == ZombieType::ZOMBIE_BOSS)
        return false;
    Rect aRect = theZombie->GetZombieRect();
    return std::abs(aRect.mX + aRect.mWidth / 2 - (thePlant->mX + 40)) < MORTAR_BLIND_RANGE;
}

void MortarShroom_Fire(Plant* thePlant, Projectile* theSpore, Zombie* theTarget)
{
    theSpore->mMortar = true;
    PultShroom_Lob(thePlant, theSpore, theTarget, 500.0f);
}

void MortarShroom_Splash(Projectile* theSpore)
{
    static const int kSpots[4][2] = { { -34, 6 }, { 30, 4 }, { -14, -22 }, { 14, 20 } };
    for (const auto& aSpot : kSpots)
        theSpore->mApp->AddPvzpParticle(theSpore->mPosX - 8.0f + aSpot[0], theSpore->mPosY + theSpore->mPosZ + 12.0f + aSpot[1],
            theSpore->mRenderOrder + 1, ParticleEffect::PARTICLE_PUFF_SPLAT);
}

bool MortarShroom_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    static const char* kFrames[12] = { "mortar_shroom_0", "mortar_shroom_1", "mortar_shroom_2", "mortar_shroom_3", "mortar_shroom_4", "mortar_shroom_5",
        "mortar_shroom_6", "mortar_shroom_7", "mortar_shroom_8", "mortar_shroom_9", "mortar_shroom_10", "mortar_shroom_11" };
    if (thePlant->mIsAsleep)
    {
        // Bubba drew him asleep, so none of the gray that other sleeping plants get
        thePlant->mIsAsleep = false;
        bool aDrawn = MegaGatling_DrawPlantPicture(thePlant, g, theX, theY, "mortar_shroom_asleep");
        thePlant->mIsAsleep = true;
        return aDrawn;
    }
    int aShot = thePlant->mShootingCounter;   // the spore leaves when it gets to 1
    if (aShot > 0 && aShot <= 14)
        return MegaGatling_DrawPlantPicture(thePlant, g, theX, theY, "mortar_shroom_shoot_0");
    if (thePlant->mBoard != nullptr && thePlant->mStateCountdown > 4)
        return MegaGatling_DrawPlantPicture(thePlant, g, theX, theY, "mortar_shroom_shoot_1");
    int aCounter = static_cast<int>(thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41 + 100;
    return MegaGatling_DrawPlantPicture(thePlant, g, theX, theY, kFrames[(aCounter / 13) % 12]);
}
