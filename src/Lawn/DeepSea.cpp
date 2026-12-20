// PvZ 1.5 (v3.09): the Deep Sea's lawn and rules. See DeepSea.h.
#include "DeepSea.h"
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "Coin.h"
#include "Cheats.h"
#include "../LawnApp.h"
#include "../GameConstants.h"
#include "graphics/Graphics.h"
#include <cmath>
#include <cstdlib>

using namespace Sexy;

static int gCattailKills = 0;

bool DeepSea_Active()
{
    return Cheats_IsDeepSea();
}

void DeepSea_OnInitLevel(Board* theBoard)
{
    if (!DeepSea_Active())
        return;
    gCattailKills = 0;
    for (int y = 0; y < MAX_GRID_SIZE_Y; y++)
        theBoard->mPlantRow[y] = PlantRowType::PLANTROW_POOL;
    for (int x = 0; x < MAX_GRID_SIZE_X; x++)
        for (int y = 0; y < MAX_GRID_SIZE_Y; y++)
            theBoard->mGridSquareType[x][y] = GridSquareType::GRIDSQUARE_POOL;
}

void DeepSea_DrawWater(Board* theBoard, Graphics* g)
{
    if (!DeepSea_Active())
        return;
    // The pool lawn picture has grass in lanes 1, 2, 5 and 6: paint them over with deep water (drawn shapes, no art),
    // then darken the whole lawn a little for the deep
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    int aTime = theBoard->mMainCounter;
    for (int y = 0; y < MAX_GRID_SIZE_Y; y++)
    {
        int aX = theBoard->GridToPixelX(0, y) - 4;
        int aY = theBoard->GridToPixelY(0, y) + 2;
        if (y != 2 && y != 3)
        {
            aG.SetColor(Color(28, 92, 160));
            aG.FillRect(aX, aY, BOARD_WIDTH - aX, 85);
            aG.SetColor(Color(22, 74, 140));
            aG.FillRect(aX, aY + 60, BOARD_WIDTH - aX, 25);
        }
        aG.SetColor(Color(120, 190, 240, 150));   // moving wave lines
        for (int w = 0; w < 4; w++)
        {
            int aWaveX = aX + ((w * 197 + y * 61 + aTime / 3) % (BOARD_WIDTH - aX));
            int aWaveY = aY + 14 + w * 18 + static_cast<int>(std::sin((aTime + w * 40 + y * 25) * 0.03f) * 3.0f);
            aG.FillRect(aWaveX, aWaveY, 46, 2);
        }
    }
    aG.SetColor(Color(0, 20, 60, 60));
    aG.FillRect(0, 0, BOARD_WIDTH, BOARD_HEIGHT);
}

bool DeepSea_SeaShroomAwake(Plant* thePlant)
{
    return DeepSea_Active() && thePlant->mSeedType == SeedType::SEED_SEASHROOM;   // happy in the sea: never sleeps
}

int DeepSea_LaunchTime(Plant* thePlant, int theTicks)
{
    if (!DeepSea_Active())
        return theTicks;
    if (thePlant->mSeedType == SeedType::SEED_SEASHROOM)
        return std::max(1, theTicks * 3 / 5);   // shoots faster
    if (!Plant::IsAquatic(thePlant->mSeedType))
        return theTicks * 3 / 2;                // the catch: land plants are slower out here
    return theTicks;
}

bool DeepSea_ScaredyScared()
{
    return DeepSea_Active();
}

void DeepSea_CattailKill(Board* theBoard, Zombie* theZombie)
{
    if (!DeepSea_Active() || theBoard == nullptr)
        return;
    gCattailKills++;
    if (gCattailKills % 5 != 0)
        return;
    // every 5 Cattail kills: a Lily Pad packet where the zombie went down
    int aX = std::clamp(static_cast<int>(theZombie->mPosX) + 30, 40, BOARD_WIDTH - 80);
    int aY = std::clamp(static_cast<int>(theZombie->mPosY) + 30, 80, BOARD_HEIGHT - 120);
    if (Coin* aCoin = theBoard->AddCoin(aX, aY, CoinType::COIN_USABLE_SEED_PACKET, CoinMotion::COIN_MOTION_FROM_PLANT))
        aCoin->mUsableSeedType = SeedType::SEED_LILYPAD;
}

bool DeepSea_KelpSecondGrab(Plant* theKelp)
{
    return DeepSea_Active() && theKelp->mKelpGrabs < 2;
}

Zombie* DeepSea_KelpPartner(Plant* theKelp, Zombie* theFirst)
{
    if (!DeepSea_Active() || theFirst == nullptr || theKelp->mKelpGrabs >= 2)
        return nullptr;
    Board* aBoard = theKelp->mBoard;
    Zombie* aBest = nullptr;
    float aBestDist = 70.0f;   // close enough to wrap up together
    for (Zombie* aZombie : aBoard->mZombies)
    {
        if (aZombie == theFirst || aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mMindControlled || aZombie->mRow != theKelp->mRow ||
            !aZombie->mInPool || aZombie->IsFlying() || aZombie->mZombieType == ZombieType::ZOMBIE_BOSS ||
            aZombie->mZombieHeight != ZombieHeight::HEIGHT_ZOMBIE_NORMAL)
            continue;
        float aDist = std::abs(aZombie->mPosX - theFirst->mPosX);
        if (aDist < aBestDist)
        {
            aBestDist = aDist;
            aBest = aZombie;
        }
    }
    return aBest;
}
