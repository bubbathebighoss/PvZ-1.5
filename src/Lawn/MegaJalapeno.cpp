#include "MegaJalapeno.h"
#include "Blizzard.h"
#include "Board.h"
#include "Forest.h"
#include "GridItem.h"
#include "LightsOut.h"
#include "Lumberjack.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/Reanimator.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include <cmath>
#include <cstdlib>

using namespace Sexy;

bool MegaJalapeno_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_MEGA_JALAPENO);
}

bool MegaJalapeno_InColumn(const Plant* thePlant, int thePixelX)
{
    int aLeft = thePlant->mBoard->GridToPixelX(thePlant->mPlantCol, thePlant->mRow);
    return MegaJalapeno_Is(thePlant) && thePixelX >= aLeft && thePixelX < aLeft + 80;
}

// Two flames on one tile. They go in free spots of the lane's own flame list, so Board::UpdateFwoosh puts them out.
static void FlameTile(Board* theBoard, int theCol, int theRow)
{
    int aMade = 0;
    for (ReanimationID& aID : theBoard->mFwooshID[theRow])
    {
        if (theBoard->mApp->ReanimationTryToGet(aID))
            continue;
        float aPosX = theBoard->GridToPixelX(theCol, theRow) - 8.0f + aMade * 38.0f;
        float aPosY = theBoard->GetPosYBasedOnRow(aPosX + 10.0f, theRow) - 10.0f;
        Reanimation* aFire = theBoard->mApp->AddReanimation(aPosX, aPosY, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, theRow, 1), ReanimationType::REANIM_JALAPENO_FIRE);
        aFire->SetFramesForLayer("anim_flame");
        aFire->mLoopType = ReanimLoopType::REANIM_LOOP_FULL_LAST_FRAME;
        aFire->mAnimRate *= RandRangeFloat(0.7f, 1.3f);
        aFire->OverrideScale(RandRangeFloat(0.9f, 1.1f) * (Sexy::Rand(2) ? 1.0f : -1.0f), 1.0f);
        aID = theBoard->mApp->ReanimationGetID(aFire);
        if (++aMade == 2)
            break;
    }
    theBoard->mFwooshCountDown = 100;
}

void MegaJalapeno_Explode(Plant* thePlant)
{
    Board* aBoard = thePlant->mBoard;
    LawnApp* aApp = thePlant->mApp;
    int aSpread = thePlant->mPlantFoodPowered ? 1 : 0;
    auto aRowBurns = [&](int theRow) { return std::abs(theRow - thePlant->mRow) <= aSpread; };
    auto aColBurns = [&](int theCol) { return std::abs(theCol - thePlant->mPlantCol) <= aSpread; };
    int aLeft = aBoard->GridToPixelX(thePlant->mPlantCol, thePlant->mRow) - aSpread * 80;
    int aRight = aLeft + (1 + aSpread * 2) * 80;

    aApp->PlayFoley(FoleyType::FOLEY_JALAPENO_IGNITE);
    aApp->PlayFoley(FoleyType::FOLEY_JUICY);
    aBoard->ShakeBoard(5, -6);

    // the rows first: DoFwoosh fills a lane's whole flame list
    for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
    {
        if (!aRowBurns(aRow) || !aBoard->RowCanHaveZombies(aRow))
            continue;
        aBoard->DoFwoosh(aRow);   // also bushes, logs, snow and Lights Out!
        aBoard->mIceTimer[aRow] = 20;
    }
    for (int aCol = 0; aCol < MAX_GRID_SIZE_X; aCol++)
    {
        if (!aColBurns(aCol))
            continue;
        LightsOut_FlashColumn(aCol);
        for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
        {
            if (aRowBurns(aRow) || !aBoard->RowCanHaveZombies(aRow))
                continue;
            FlameTile(aBoard, aCol, aRow);
            Forest_BurnRow(aBoard, aRow, aCol);
            Lumberjack_BurnRow(aBoard, aRow, aCol);
            Blizzard_ClearSnow(aCol, aRow);
            if (aBoard->mIceTimer[aRow] > 20 && aBoard->mIceMinX[aRow] < aRight)
                aBoard->mIceTimer[aRow] = 20;   // a Zomboni's ice melts if it reaches into the column
        }
    }

    // like Plant::BurnRow, but each zombie burns once, also where the row and the column cross
    int aDamageRangeFlags = thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);
    for (Zombie* aZombie : aBoard->mZombies)
    {
        if (aZombie->mDead)
            continue;
        bool aHit = aZombie->mZombieType == ZombieType::ZOMBIE_BOSS || aZombie->mSkyDragon || aRowBurns(aZombie->mRow);
        if (!aHit)
        {
            Rect aRect = aZombie->GetZombieRect();
            aHit = aRect.mX < aRight - 10 && aRect.mX + aRect.mWidth > aLeft + 10;
        }
        if (aHit && aZombie->EffectedByDamage(aDamageRangeFlags))
        {
            aZombie->RemoveColdEffects();
            aZombie->ApplyBurn();
        }
    }
    for (GridItem* aItem : aBoard->mGridItems)
        if (!aItem->mDead && aItem->mGridItemType == GridItemType::GRIDITEM_LADDER && (aRowBurns(aItem->mGridY) || aColBurns(aItem->mGridX)))
            aItem->GridItemDie();

    // Dr. Zomboss's ice ball
    if (Zombie* aBoss = aBoard->GetBossZombie())
    {
        Reanimation* aBall = aApp->ReanimationTryToGet(aBoss->mBossFireBallReanimID);
        float aBallX = aBall ? aBall->mOverlayMatrix.m02 + 75.0f : -1000.0f;
        if (aRowBurns(aBoss->mFireballRow) || (aBallX >= aLeft && aBallX < aRight))
            aBoss->BossDestroyIceballInRow();
    }
}

void MegaJalapeno_DrawFire(Graphics* g, float theX, float theY, float theScale, int theCounter)
{
    Image* aFire = ModArt_Get("mega_jalapeno_fire");
    if (aFire == nullptr)
        return;
    float aSize = (1.0f + 0.05f * sinf(theCounter * 0.09f)) * theScale;
    ModArt_DrawScaled(g, "mega_jalapeno_fire", theX + 40.0f * theScale - aFire->GetWidth() * aSize / 2.0f,
        theY + 36.0f * theScale - aFire->GetHeight() * aSize / 2.0f, aSize);
}
