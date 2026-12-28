// PvZ 1.5 (v4.62): the Bird Feeder. See BirdFeeder.h.
#include "BirdFeeder.h"
#include "Board.h"
#include "Plant.h"
#include "Primal.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include <cmath>

bool BirdFeeder_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_BIRD_FEEDER);
}

Plant* BirdFeeder_For(Zombie* theCrow)
{
    Board* aBoard = theCrow->mBoard;
    if (aBoard == nullptr)
        return nullptr;
    float aX = theCrow->mPosX + 57.0f, aY = theCrow->mCrowY;   // the middle of the crow (Scarecrow.cpp)
    float aHalfHigh = aBoard->StageHas6Rows() ? 2.5f * 85.0f : 2.5f * 100.0f;
    Plant* aBest = nullptr;
    float aNear = 0.0f;
    for (Plant* aPlant : aBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->mSquished || aPlant->mSandboxHypno || !BirdFeeder_Is(aPlant))
            continue;
        float aDX = std::fabs(aX - aPlant->mX - 40.0f), aDY = std::fabs(aY - aPlant->mY - 40.0f);
        if (aPlant->mStateCountdown <= 0 && (aDX > 2.5f * 80.0f || aDY > aHalfHigh))   // the 5x5; with Plant Food the whole lawn
            continue;
        if (aBest == nullptr || aDX + aDY < aNear)
        {
            aBest = aPlant;
            aNear = aDX + aDY;
        }
    }
    return aBest;
}

void BirdFeeder_PlantFood(Plant* thePlant)
{
    thePlant->mStateCountdown = BIRD_FEEDER_CALL;
}
