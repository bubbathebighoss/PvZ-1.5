// PvZ 1.5 (v5.35): Popcorn-pult, Pumpkin-pult and Cantaloupe-pult. See CousinPults.h.
#include "CousinPults.h"
#include "Board.h"
#include "MegaGatling.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "Projectile.h"
#include "Zombie.h"
#include "Zombotany3.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "graphics/Graphics.h"
#include <cstdlib>

using namespace Sexy;

static const int LOB_TICKS = 120;       // how long Plant::Fire's lobs fly
static const int BURST_TICKS = 108;     // a cantaloupe goes off this long after it was thrown, about a tile over the lawn
static const int BURST_REACH = 120;     // 3 tiles across
static const int POP_TICKS = 60;        // how long the popped kernel flies
static const float POP_GRAVITY = 0.115f;

CousinShot CousinPults_Kind(const Plant* thePlant)
{
    if (Primal_Is(thePlant, SeedType::SEED_POPCORN_PULT))
        return COUSIN_POPCORN;
    if (Primal_Is(thePlant, SeedType::SEED_PUMPKIN_PULT))
        return COUSIN_PUMPKIN;
    if (Primal_Is(thePlant, SeedType::SEED_CANTALOUPE_PULT))
        return COUSIN_CANTALOUPE;
    return COUSIN_NONE;
}

bool CousinPults_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    static const char* kArt[] = { nullptr, "popcorn_pult_draft", "pumpkin_pult", "cantaloupe_pult" };
    CousinShot aKind = CousinPults_Kind(thePlant);
    return aKind != COUSIN_NONE && MegaGatling_DrawPlantPicture(thePlant, g, theX, theY, kArt[aKind]);
}

void CousinPults_OnFire(Plant* thePlant, Projectile* theShot)
{
    theShot->mCousin = CousinPults_Kind(thePlant);
    if (theShot->mCousin == COUSIN_CANTALOUPE)
        theShot->mVelX *= static_cast<float>(LOB_TICKS) / BURST_TICKS;   // so it's over the zombie when it goes off
}

int CousinPults_Damage(const Projectile* theShot)
{
    return theShot->mCousin == COUSIN_POPCORN ? POPCORN_DAMAGE : theShot->mCousin == COUSIN_PUMPKIN ? PUMPKIN_PULT_DAMAGE : CANTALOUPE_DAMAGE;
}

bool CousinPults_DrawShot(Projectile* theShot, Graphics* g)
{
    static const char* kArt[] = { nullptr, "popcorn_pult_shot", "pumpkin_pult_shot", "cantaloupe_pult_shot" };
    Image* aImage = ModArt_Get(kArt[theShot->mCousin]);
    if (aImage == nullptr)
        return false;   // the cousin's own shot
    bool aColorize = g->GetColorizeImages();
    g->SetColorizeImages(false);
    g->DrawImageRotated(aImage, 20 - aImage->GetWidth() / 2, 20 - aImage->GetHeight() / 2, theShot->mRotation);
    g->SetColorizeImages(aColorize);
    return true;
}

static bool InBurst(Projectile* theShot, Zombie* theZombie)
{
    if (theZombie->mDead || !theZombie->EffectedByDamage(static_cast<unsigned int>(theShot->mDamageRangeFlags)) || Zombotany3_Immune(theZombie, theShot))
        return false;
    Rect aRect = theZombie->GetZombieRect();
    float aCenter = theShot->mPosX + 30.0f;   // where Plant::Fire aims
    if (theZombie->mZombieType == ZombieType::ZOMBIE_BOSS || theZombie->mSkyDragon)
        return aRect.mX < aCenter + BURST_REACH && aRect.mX + aRect.mWidth > aCenter - BURST_REACH;   // big ones are in every lane
    return std::abs(theZombie->mRow - theShot->mRow) <= 1 && std::abs(aRect.mX + aRect.mWidth * 0.5f - aCenter) <= BURST_REACH;
}

bool CousinPults_BurstsHere(Projectile* theShot)
{
    if (theShot->mCousin != COUSIN_CANTALOUPE || theShot->mProjectileAge < BURST_TICKS || theShot->mVelZ < 0.0f)
        return false;
    for (Zombie* aZombie : theShot->mBoard->mZombies)
        if (InBurst(theShot, aZombie))
            return true;
    theShot->mVelX = 0.0f;   // nobody there: straight down, onto an enemy plant or the lawn
    return false;
}

void CousinPults_Burst(Projectile* theShot)
{
    for (Zombie* aZombie : theShot->mBoard->mZombies)
        if (InBurst(theShot, aZombie))
            aZombie->TakeDamage(theShot->GetDamage(), theShot->GetDamageFlags(aZombie));

    for (int aRow = -1; aRow <= 1; aRow++)
        for (int aCol = -1; aCol <= 1; aCol++)
            theShot->mApp->AddPvzpParticle(theShot->mPosX + 20.0f + aCol * 62.0f, theShot->mPosY + theShot->mPosZ + 25.0f + aRow * 48.0f, theShot->mRenderOrder + 1,
                aRow == 0 && aCol == 0 ? ParticleEffect::PARTICLE_MELONSPLASH : ParticleEffect::PARTICLE_STAR_SPLAT);
}

void CousinPults_PopKernel(Projectile* theShot)
{
    static const int kBeside[4][2] = { { 1, 0 }, { -1, 0 }, { 0, -1 }, { 0, 1 } };
    Board* aBoard = theShot->mBoard;
    float aFromX = theShot->mPosX;
    float aFromY = theShot->mPosY + theShot->mPosZ;

    // the tiles beside it, ones with a zombie first
    struct Spot { int mRow; float mX; Zombie* mZombie; };
    Spot aSpots[4];
    int aCount = 0;
    bool aAnyZombie = false;
    for (const auto& aBeside : kBeside)
    {
        int aRow = theShot->mRow + aBeside[1];
        float aX = aFromX + aBeside[0] * 80.0f;
        if (aRow < 0 || aRow >= LawnRows() || aBoard->mPlantRow[aRow] == PlantRowType::PLANTROW_DIRT)
            continue;
        Spot aSpot = { aRow, aX, nullptr };
        for (Zombie* aZombie : aBoard->mZombies)
        {
            if (aZombie->mDead || aZombie->mRow != aRow || aZombie->IsDeadOrDying() || !aZombie->EffectedByDamage(static_cast<unsigned int>(theShot->mDamageRangeFlags)))
                continue;
            Rect aRect = aZombie->GetZombieRect();
            if (std::abs(aRect.mX + aRect.mWidth * 0.5f - (aX + 30.0f)) <= 40.0f)
            {
                aSpot.mZombie = aZombie;
                break;
            }
        }
        if (aSpot.mZombie && !aAnyZombie)
        {
            aAnyZombie = true;
            aCount = 0;
        }
        if (aSpot.mZombie || !aAnyZombie)
            aSpots[aCount++] = aSpot;
    }
    if (aCount == 0)
        return;
    const Spot& aSpot = aSpots[Sexy::Rand(aCount)];
    float aToX = aSpot.mZombie ? aSpot.mZombie->ZombieTargetLeadX(static_cast<float>(POP_TICKS)) - 30.0f : aSpot.mX;

    Projectile* aKernel = aBoard->AddProjectile(static_cast<int>(aFromX), static_cast<int>(aFromY), theShot->mRenderOrder, aSpot.mRow, ProjectileType::PROJECTILE_KERNEL);
    aKernel->mPosY = aBoard->GetPosYBasedOnRow(aFromX, aSpot.mRow);   // on its own lane, still where the popcorn is
    aKernel->mPosZ = aFromY - aKernel->mPosY;
    aKernel->mShadowY = aKernel->mPosY + 67.0f;
    aKernel->mMotionType = ProjectileMotion::MOTION_LOBBED;
    aKernel->mVelX = (aToX - aFromX) / POP_TICKS;
    aKernel->mAccZ = POP_GRAVITY;
    aKernel->mVelZ = -aKernel->mPosZ / POP_TICKS - 0.5f * POP_GRAVITY * POP_TICKS;
    aKernel->mProjectileAge = 21;   // a younger lob hits right away, even going up (Projectile::UpdateLobMotion)
    aKernel->mDamageRangeFlags = theShot->mDamageRangeFlags;
    aKernel->mDamageMult = theShot->mDamageMult;
    aKernel->mCheatReversed = theShot->mCheatReversed;
    aKernel->mShooterCol = theShot->mShooterCol;
    aKernel->mPitShot = theShot->mPitShot;
}
