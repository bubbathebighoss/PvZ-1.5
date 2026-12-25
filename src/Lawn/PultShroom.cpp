// PvZ 1.5 (v4.55): the Pult-shroom. See PultShroom.h. Bubba gave no numbers: the range, arc and speed are Claude's picks.
#include "PultShroom.h"
#include "Board.h"
#include "Cheats.h"
#include "CursorObject.h"
#include "ModArt.h"
#include "MortarShroom.h"
#include "Plant.h"
#include "Primal.h"
#include "PuffPack.h"
#include "Projectile.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include <algorithm>

using namespace Sexy;

static const float GRAVITY = 0.115f;      // the other lobbed shots' too
static const int SWING_BACK_TICKS = 14;   // his cap comes back down after a throw (mStateCountdown)

bool PultShroom_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_PULT_SHROOM);
}

bool UnrootedShroom_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_UNROOTED_SHROOM);
}

bool PultShroom_Lobs(const Plant* thePlant)
{
    return PultShroom_Is(thePlant) || UnrootedShroom_Is(thePlant) || MortarShroom_Is(thePlant);
}

int PultShroom_LobTicks(const Plant* thePlant)
{
    return PultShroom_Is(thePlant) ? PULT_SHROOM_LOB_TICKS : 120;
}

void PultShroom_Lob(Plant* thePlant, Projectile* thePuff, Zombie* theTarget, float theReach)
{
    int aTicks = PultShroom_LobTicks(thePlant);
    float aRangeX = theReach, aRangeY = 0.0f;   // nobody left: to the end of his reach
    if (theTarget != nullptr)
    {
        Rect aRect = theTarget->GetZombieRect();
        aRangeX = theTarget->ZombieTargetLeadX(aTicks * 50.0f / 120.0f) - thePuff->mPosX - 30.0f;
        aRangeY = aRect.mY - thePuff->mPosY;
        if (theTarget->mZombiePhase == ZombiePhase::PHASE_DOLPHIN_RIDING ||
            (theTarget->mZombieType == ZombieType::ZOMBIE_POGO && theTarget->mHasObject))
            aRangeX -= 40.0f;
        else if (theTarget->mZombiePhase == ZombiePhase::PHASE_SNORKEL_WALKING_IN_POOL)
            aRangeX -= 27.0f;
        if (theTarget->mZombieType == ZombieType::ZOMBIE_BOSS || theTarget->mSkyDragon)
            aRangeY = thePlant->mBoard->GridToPixelY(8, thePlant->mRow) - thePuff->mPosY;
    }
    aRangeX = std::max(aRangeX, 25.0f);
    thePuff->mMotionType = ProjectileMotion::MOTION_LOBBED;
    thePuff->mVelX = aRangeX / aTicks;
    thePuff->mVelY = 0.0f;
    thePuff->mVelZ = aRangeY / aTicks - GRAVITY * aTicks / 2.0f;
    thePuff->mAccZ = GRAVITY;
    thePlant->mStateCountdown = SWING_BACK_TICKS;
}

static const char* SkinArt(int theColor, int theFrame)
{
    static const char* kSkin[NUM_PULT_COLORS][7] = {
        { "pult_skin_0_0", "pult_skin_0_1", "pult_skin_0_2", "pult_skin_0_3", "pult_skin_0_4", "pult_skin_0_5", "pult_skin_0_6" },
        { "pult_skin_1_0", "pult_skin_1_1", "pult_skin_1_2", "pult_skin_1_3", "pult_skin_1_4", "pult_skin_1_5", "pult_skin_1_6" },
        { "pult_skin_2_0", "pult_skin_2_1", "pult_skin_2_2", "pult_skin_2_3", "pult_skin_2_4", "pult_skin_2_5", "pult_skin_2_6" },
        { "pult_skin_3_0", "pult_skin_3_1", "pult_skin_3_2", "pult_skin_3_3", "pult_skin_3_4", "pult_skin_3_5", "pult_skin_3_6" },
        { "pult_skin_4_0", "pult_skin_4_1", "pult_skin_4_2", "pult_skin_4_3", "pult_skin_4_4", "pult_skin_4_5", "pult_skin_4_6" } };
    return kSkin[std::clamp(theColor, 0, NUM_PULT_COLORS - 1)][theFrame];
}

bool PultShroom_RightClick(Board* theBoard, int x, int y)
{
    LawnApp* aApp = theBoard->mApp;
    if (aApp->mGameScene != GameScenes::SCENE_PLAYING || !Cheats_PultSkinOn(aApp) ||
        theBoard->mCursorObject->mCursorType != CursorType::CURSOR_TYPE_NORMAL)
        return false;   // with something in hand a right click puts it down
    int aCol = theBoard->PixelToGridX(x, y), aRow = theBoard->PixelToGridY(x, y);
    for (Plant* aPlant : theBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->mPlantCol != aCol || aPlant->mRow != aRow || !PultShroom_Is(aPlant))
            continue;
        if (Plant* aNear = PuffPack_Nearest(aPlant, x, y); PultShroom_Is(aNear))
            aPlant = aNear;   // v4.88: the one clicked, with more of them on the tile
        aPlant->mPultColor = (aPlant->mPultColor + 1) % NUM_PULT_COLORS;
        aApp->PlaySample(SOUND_TAP);
        return true;
    }
    return false;
}

bool PultShroom_AllColors(Board* theBoard)
{
    if (!Cheats_PultSkinOn(theBoard->mApp))
        return false;
    int aSeen = 0;
    for (Plant* aPlant : theBoard->mPlants)
        if (!aPlant->mDead && PultShroom_Is(aPlant))
            aSeen |= 1 << std::clamp(aPlant->mPultColor, 0, NUM_PULT_COLORS - 1);
    return aSeen == (1 << NUM_PULT_COLORS) - 1;
}

const char* PultShroom_Art(const Plant* thePlant)
{
    bool aSkin = Cheats_PultSkinOn(thePlant->mApp);
    static const char* kFrames[12] = { "pult_shroom_0", "pult_shroom_1", "pult_shroom_2", "pult_shroom_3", "pult_shroom_4", "pult_shroom_5",
        "pult_shroom_6", "pult_shroom_7", "pult_shroom_8", "pult_shroom_9", "pult_shroom_10", "pult_shroom_11" };
    static const char* kThrow[3] = { "pult_shroom_throw_0", "pult_shroom_throw_1", "pult_shroom_throw_2" };
    if (thePlant->mIsAsleep)
        return aSkin ? SkinArt(thePlant->mPultColor, 0) : kFrames[0];
    int aShot = thePlant->mShootingCounter;   // the puff leaves when it gets to 1
    if (aShot > 0 && aShot <= 12)
    {
        int aPose = aShot > 8 ? 0 : aShot > 4 ? 1 : 2;
        return aSkin ? SkinArt(thePlant->mPultColor, 4 + aPose) : kThrow[aPose];
    }
    if (thePlant->mBoard != nullptr && thePlant->mStateCountdown > 0)
    {
        int aPose = thePlant->mStateCountdown > 9 ? 2 : thePlant->mStateCountdown > 4 ? 1 : 0;
        return aSkin ? SkinArt(thePlant->mPultColor, 4 + aPose) : kThrow[aPose];
    }
    // his gif takes about 1.5 s a round; not all of them in step
    int aCounter = static_cast<int>(thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41 + 100;
    if (aSkin)
    {
        static const int kNod[6] = { 0, 1, 2, 3, 2, 1 };
        return SkinArt(thePlant->mPultColor, kNod[(aCounter / 26) % 6]);
    }
    return kFrames[(aCounter / 13) % 12];
}
