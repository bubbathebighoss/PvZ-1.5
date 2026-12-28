// PvZ 1.5 (v5.37): see Iceberg.h
#include "Iceberg.h"
#include "Board.h"
#include "Football.h"
#include "Plant.h"
#include "Primal.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"

using namespace Sexy;

namespace
{
    // a boss only stops as long as an Ice-shroom stops him: this one is free
    void Freeze(Zombie* theZombie)
    {
        bool aBoss = theZombie->mZombieType == ZombieType::ZOMBIE_BOSS || theZombie->mSkyDragon || theZombie->mGladiantuar != 0 ||
            theZombie->mPoseidon != 0 || theZombie->mFootball == FB_MECH;
        theZombie->HitIceTrap(aBoss ? 0 : ICEBERG_FREEZE_TICKS);
    }
}

bool Iceberg_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_ICEBERG);
}

void Iceberg_Update(Plant* thePlant)
{
    if (thePlant->mSandboxHypno)
        return;   // he's on the zombies' side
    Board* aBoard = thePlant->mBoard;
    Rect aPlantRect = thePlant->GetPlantRect();
    Zombie* aFirst = nullptr;
    for (Zombie* z : aBoard->mZombies)
    {
        // CanBeFrozen leaves out flyers, diggers underground, vaulters in the air, Zombonis and hypnotized zombies
        if (z->mDead || z->mRow != thePlant->mRow || !z->mHasHead || z->mIceTrapCounter > 0 || !z->CanBeFrozen() ||
            z->mZombiePhase == ZombiePhase::PHASE_POLEVAULTER_PRE_VAULT ||
            (z->mZombieType == ZombieType::ZOMBIE_BUNGEE && z->mTargetCol != thePlant->mPlantCol))
            continue;   // (one that's frozen already is left alone, so he isn't wasted)
        if (GetRectOverlap(z->GetZombieAttackRect(), aPlantRect) < 10)
            continue;   // a zombie bites from 20 on
        if (aFirst == nullptr || z->mPosX < aFirst->mPosX)
            aFirst = z;
    }
    if (aFirst == nullptr)
        return;

    LawnApp* aApp = thePlant->mApp;
    Freeze(aFirst);
    aApp->PlayFoley(FoleyType::FOLEY_FROZEN);
    aApp->AddPvzpParticle(thePlant->mX + 40.0f, thePlant->mY + 50.0f, thePlant->mRenderOrder + 1, ParticleEffect::PARTICLE_SNOWPEA_SPLAT);
    thePlant->Die();
}

void Iceberg_PlantFood(Plant* thePlant)
{
    for (Zombie* z : thePlant->mBoard->mZombies)
        if (!z->mDead && z->mX < BOARD_WIDTH)
            Freeze(z);   // chills the ones that can't be frozen
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_FROZEN);
    thePlant->mApp->AddPvzpParticle(thePlant->mX + 40.0f, thePlant->mY + 40.0f, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_ICE_TRAP);
}
