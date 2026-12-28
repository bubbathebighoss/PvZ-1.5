// PvZ 1.5 (v4.66): the Bowling Bulb. See BowlingBulb.h. Numbers but the 200 and 450 sun are guesses.
#include "BowlingBulb.h"
#include "Board.h"
#include "Cheats.h"
#include "ModArt.h"
#include "Plant.h"
#include "Primal.h"
#include "Projectile.h"
#include "Zombie.h"
#include "Zombotany3.h"
#include "../ConstEnums.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../Resources.h"
#include "graphics/Graphics.h"
#include "misc/SexyMatrix.h"
#include <algorithm>
#include <cmath>
#include <iterator>

using namespace Sexy;

struct BowlingBall
{
    const char* mArt;
    float mRadius;
    int mDamage;     // when it's just been rolled
};
static const int NUM_BALLS = 3, NUM_MEGA_BALLS = 7;
static const int BALL_YELLOW = 3, BALL_TEAL = 4, BALL_PINK = 10;   // Projectile::mBowlBall
static const BowlingBall kBalls[NUM_BALLS + NUM_MEGA_BALLS] = {
    { "bowling_ball_red", 15.0f, 20 }, { "bowling_ball_blue", 20.0f, 40 }, { "bowling_ball_yellow", 27.0f, 80 },
    // v4.68: the Mega Bowling Bulb's
    { "mega_ball_teal", 14.0f, 20 }, { "mega_ball_blue", 17.0f, 40 }, { "mega_ball_orange", 20.0f, 60 }, { "mega_ball_red", 23.0f, 90 },
    { "mega_ball_purple", 26.0f, 120 }, { "mega_ball_green", 29.0f, 160 }, { "mega_ball_pink", 33.0f, 220 },
};

static const float ROLL_SPEED = 2.6f;          // a pea does 3.33
static const float FLAT_ROOF_SPEED = 4.4f;     // where the roof isn't slanted
static const float SPEED_UP = 0.03f;           // a tick, until it's there
static const float DOUBLE_TICKS = 200.0f;      // it has double damage after 2 seconds of rolling, triple after 4...
static const float MAX_POWER = 4.0f;           // ...and that's the most
static const int FOOD_AGE = 600;               // Plant Food balls start as if they had rolled this long: at full strength
static const float MIDDLE = 20.0f;             // of the 40 x 40 shot
static const float GROUND = 80.0f;             // from the top of a tile to where a ball touches the ground

bool BowlingBulb_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_BOWLING_BULB);
}

bool BowlingBulb_Any(const Plant* thePlant)
{
    return BowlingBulb_Is(thePlant) || Primal_Is(thePlant, SeedType::SEED_MEGA_BOWLING_BULB);
}

static const BowlingBall& Def(const Projectile* theBall)
{
    return kBalls[std::clamp(theBall->mBowlBall, 1, NUM_BALLS + NUM_MEGA_BALLS) - 1];
}

static float Power(const Projectile* theBall)
{
    return std::min(1.0f + theBall->mProjectileAge / DOUBLE_TICKS, MAX_POWER);
}

static float Direction(const Projectile* theBall)
{
    return (theBall->mMotionType == ProjectileMotion::MOTION_BACKWARDS) != theBall->mCheatReversed ? -1.0f : 1.0f;
}

// 1 = the slanted part of a roof, going up; 2 = the flat part of a roof; 0 = anywhere else
static int RoofPart(const Projectile* theBall)
{
    Board* aBoard = theBall->mBoard;
    if (!aBoard->StageHasRoof())
        return 0;
    float aSlope = aBoard->GetPosYBasedOnRow(theBall->mPosX + MIDDLE + 1.0f, theBall->mRow) - aBoard->GetPosYBasedOnRow(theBall->mPosX + MIDDLE, theBall->mRow);
    if (aSlope == 0.0f)
        return 2;
    return aSlope * Direction(theBall) < 0.0f ? 1 : 0;
}

// Where its lane (or the spot between two lanes) is, on the screen
static void SitOnGround(Projectile* theBall)
{
    Board* aBoard = theBall->mBoard;
    int aLast = LawnLanes(aBoard->StageHas6Rows()) - 1;
    int aLow = std::clamp(static_cast<int>(std::floor(theBall->mBowlRow)), 0, aLast);
    int aHigh = std::min(aLow + 1, aLast);
    float aPart = std::clamp(theBall->mBowlRow - aLow, 0.0f, 1.0f);
    float aX = theBall->mPosX + MIDDLE;
    float aTop = aBoard->GetPosYBasedOnRow(aX, aLow) * (1.0f - aPart) + aBoard->GetPosYBasedOnRow(aX, aHigh) * aPart;
    theBall->mPosY = aTop + GROUND - Def(theBall).mRadius - MIDDLE;
    theBall->mShadowY = aTop + 67.0f;
    theBall->mX = static_cast<int>(theBall->mPosX);
    theBall->mY = static_cast<int>(theBall->mPosY);
}

static void MakeBall(Projectile* theProjectile, int theBall)
{
    // a star underneath: Torchwoods, lava and pea-proof zombies don't treat it as a pea
    theProjectile->mProjectileType = ProjectileType::PROJECTILE_STAR;
    theProjectile->mMotionType = ProjectileMotion::MOTION_STRAIGHT;
    theProjectile->mBowlBall = theBall;
    theProjectile->mBowlRow = static_cast<float>(theProjectile->mRow);
    theProjectile->mBowlDir = 0;
    theProjectile->mBowlSpeed = ROLL_SPEED;
    theProjectile->mRotation = 0.0f;
    theProjectile->mRotationSpeed = 0.0f;   // it turns as fast as it rolls
    SitOnGround(theProjectile);
}

void BowlingBulb_Shot(Plant* thePlant, Projectile* theProjectile)
{
    if (theProjectile->mProjectileType != ProjectileType::PROJECTILE_PEA)
        return;
    bool aMega = !BowlingBulb_Is(thePlant);
    int aCount = aMega ? NUM_MEGA_BALLS : NUM_BALLS;
    int aNext = std::clamp(thePlant->mBowlNext, 0, aCount - 1);
    MakeBall(theProjectile, (aMega ? BALL_TEAL : 1) + aNext);
    thePlant->mBowlNext = (aNext + 1) % aCount;
    thePlant->mApp->PlaySample(SOUND_BOWLING);
}

static bool LaneOpen(const Board* theBoard, int theRow)
{
    int aRows = LawnLanes(const_cast<Board*>(theBoard)->StageHas6Rows());
    return theRow >= 0 && theRow < aRows && theBoard->mPlantRow[theRow] != PlantRowType::PLANTROW_DIRT;
}

// v4.68 (Bubba): "sending out their strongest ball, and 2 of the teal one", the teal ones in the lanes beside his. All of them
// at full strength already.
void BowlingBulb_PlantFood(Plant* thePlant)
{
    Board* aBoard = thePlant->mBoard;
    for (int i = -1; i <= 1; i++)
    {
        int aRow = LaneOpen(aBoard, thePlant->mRow + i) ? thePlant->mRow + i : thePlant->mRow;
        Projectile* aBall = aBoard->AddProjectile(thePlant->mX + 20, thePlant->mY, thePlant->mRenderOrder - 1, aRow, ProjectileType::PROJECTILE_PEA);
        aBall->mDamageRangeFlags = thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);
        Cheats_OnFire(thePlant, aBall);   // turned around with a backward plant
        MakeBall(aBall, i != 0 ? BALL_TEAL : BowlingBulb_Is(thePlant) ? BALL_YELLOW : BALL_PINK);
        if (i != 0 && aRow == thePlant->mRow)
            aBall->mPosX += Direction(aBall) * 70.0f;   // no lane there: it rolls ahead in his
        aBall->mProjectileAge = FOOD_AGE;
        SitOnGround(aBall);
    }
    thePlant->mApp->PlaySample(SOUND_BOWLING);
}

int BowlingBulb_Damage(const Projectile* theBall)
{
    float aDamage = Def(theBall).mDamage * Power(theBall) * std::max(theBall->mDamageMult, 1);
    if (RoofPart(theBall) == 1)
        aDamage *= 0.5f;   // (Bubba) uphill
    return static_cast<int>(aDamage);
}

static bool CanHit(const Projectile* theBall, Zombie* theZombie)
{
    if (theZombie->mDead || !theZombie->EffectedByDamage(static_cast<unsigned int>(theBall->mDamageRangeFlags)))
        return false;
    if (theZombie->mRow != theBall->mRow && theZombie->mZombieType != ZombieType::ZOMBIE_BOSS && !theZombie->mSkyDragon)
        return false;
    if (theZombie->mZombiePhase == ZombiePhase::PHASE_SNORKEL_WALKING_IN_POOL)
        return false;
    return GetRectOverlap(const_cast<Projectile*>(theBall)->GetProjectileRect(), theZombie->GetZombieRect()) >= 0;
}

// Off a zombie into the next lane, like in Wall-nut Bowling: as many times as it finds one (v4.68; 3 in v4.66)
static void Bounce(Projectile* theBall)
{
    bool aUp = LaneOpen(theBall->mBoard, theBall->mRow - 1), aDown = LaneOpen(theBall->mBoard, theBall->mRow + 1);
    if (!aUp && !aDown)
        theBall->mBowlDir = 0;   // only one lane: straight on
    else if (!aUp || !aDown)
        theBall->mBowlDir = aUp ? -1 : 1;
    else
        theBall->mBowlDir = theBall->mBowlDir != 0 ? -theBall->mBowlDir : (Sexy::Rand(2) ? 1 : -1);
}

void BowlingBulb_UpdateBall(Projectile* theBall)
{
    Board* aBoard = theBall->mBoard;
    float aDir = Direction(theBall);
    float aSpeed = RoofPart(theBall) == 2 ? FLAT_ROOF_SPEED : ROLL_SPEED;
    theBall->mBowlSpeed += std::clamp(aSpeed - theBall->mBowlSpeed, -SPEED_UP, SPEED_UP);
    theBall->mPosX += aDir * theBall->mBowlSpeed;
    theBall->mRotation -= aDir * theBall->mBowlSpeed / Def(theBall).mRadius;

    if (std::fabs(theBall->mBowlRow - theBall->mRow) > 0.6f)
        theBall->mBowlRow = static_cast<float>(theBall->mRow);   // a Sandbox portal put it in another lane
    if (theBall->mBowlDir != 0)
    {
        float aRow = theBall->mBowlRow + theBall->mBowlDir * theBall->mBowlSpeed / 100.0f;
        bool aPastMiddle = (aRow - theBall->mRow) * theBall->mBowlDir > 0.0f;
        if (aPastMiddle && !LaneOpen(aBoard, theBall->mRow + theBall->mBowlDir))
        {
            theBall->mBowlDir = -theBall->mBowlDir;   // the edge of the lawn
            aRow = static_cast<float>(theBall->mRow);
        }
        theBall->mBowlRow = aRow;
        theBall->mRow = static_cast<int>(std::lround(aRow));
    }
    SitOnGround(theBall);

    if (theBall->mPosX > LawnRight() || theBall->mPosX + theBall->mWidth < 0.0f)
    {
        Cheats_ProjectileLeftLawn(theBall);   // Rebellion: it hurts the other side
        theBall->Die();
        return;
    }

    for (Zombie* aZombie : aBoard->mZombies)
    {
        if (!CanHit(theBall, aZombie))
            continue;
        // (mBoomSeen and mBoomHits are the Bloom-o-rang's: who was hit already, and how many)
        ZombieID aID = aBoard->ZombieGetID(aZombie);
        if (std::find(std::begin(theBall->mBoomSeen), std::end(theBall->mBoomSeen), aID) != std::end(theBall->mBoomSeen))
            continue;
        theBall->mBoomSeen[theBall->mBoomHits % Projectile::BOOM_SEEN_MAX] = aID;
        theBall->mBoomHits++;
        theBall->mApp->PlayFoley(FoleyType::FOLEY_BOWLINGIMPACT);
        if (!Zombotany3_Immune(aZombie, theBall))
            aZombie->TakeDamage(theBall->GetDamage(), theBall->GetDamageFlags(aZombie));
        Bounce(theBall);
        return;
    }

    if (Plant* aEnemy = Cheats_ProjectileEnemyPlant(theBall))
    {
        aEnemy->mPlantHealth -= theBall->GetDamage();   // the other side's plant (or, in Friendly Fire, yours)
        aEnemy->mEatenFlashCountdown = std::max(aEnemy->mEatenFlashCountdown, 25);
        theBall->mApp->PlayFoley(FoleyType::FOLEY_BOWLINGIMPACT);
        theBall->Die();
    }
}

void BowlingBulb_DrawBall(const Projectile* theBall, Graphics* g)
{
    Image* aImage = ModArt_Get(Def(theBall).mArt);
    if (aImage == nullptr)
        return;
    float aScale = 1.0f + 0.1f * (Power(theBall) - 1.0f);   // a bit bigger as it gets stronger
    float aLift = Def(theBall).mRadius * (aScale - 1.0f);   // (its bottom stays on the ground)
    SexyTransform2D aTransform;
    // (v4.70: less LawnCam(), since this doesn't go through g's own scrolling. Without it the balls left their shadows in 19 Columns)
    PvzpScaleRotateTransformMatrix(aTransform, theBall->mPosX + MIDDLE + theBall->mBoard->mX - LawnCam(), theBall->mPosY + MIDDLE - aLift + theBall->mBoard->mY - LawnCamY(), theBall->mRotation, aScale, aScale);
    PvzpBltMatrix(g, aImage, aTransform, g->mClipRect, Color::White, g->mDrawMode, Rect(0, 0, aImage->GetWidth(), aImage->GetHeight()));
}
