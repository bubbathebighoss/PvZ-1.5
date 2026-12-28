// PvZ 1.5 (v2.84): the Giga-Gladiantuar boss fight. See Gladiantuar.h for the rules.
#include "Gladiantuar.h"
#include "JuggerNut.h"
#include "AbandonedDave.h"
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "Moon.h"
#include "Cheats.h"
#include "SandboxTiles.h"
#include "ModArt.h"
#include "GridItem.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/Reanimator.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpParticle.h"
#include "System/ReanimationLawn.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include <algorithm>
#include <vector>
#include <cmath>
#include <string>

using namespace Sexy;

static int GladMaxHP() { return Cheats_IsDoubleTrouble() ? 10000 : 15000; }   // v2.85: less in Double Trouble (Dr. Zomboss is there too)
static const int   GLAD_ROOF_ROW = 2;            // v2.86: the middle row (lane 3) is roof (it was column 5 in v2.84-2.85)
static float gGladStandX = 0.0f;   // v2.91: where he was put down outside his own fights (0: not set)
static float GladStandX()
{
    if (Cheats_IsDoubleTrouble())
        return 540.0f;
    return !Cheats_IsGladiantuar() && gGladStandX > 0.0f ? gGladStandX : 680.0f;
}   // where he stands (v2.85: in front of Dr. Zomboss)
static const float GLAD_AWAY_X = 940.0f;        // off the right edge of the lawn
static const int   GLAD_ARRIVE_TICKS = 600;     // setup time before he comes
static const int   GLAD_ROAR_TICKS = 1000;      // 10 seconds of red, fast zombies
static const float GLAD_ROAR_SPEED = 1.5f;
static const int   GLAD_HAND_HP = 350;
static const int   GLAD_HAND_STEAL = 800;       // ticks before a hand pulls its plant under
static const int   GLAD_TALLNUT_DAMAGE = 1500;
static const float GLAD_WAVE_SPEED = 7.0f;
static const int   GLAD_VASE_TICKS = 70;
static const float GLAD_SCALE = 1.3f;

enum GladAction
{
    ACT_ENTER,     // walking in from the right
    ACT_IDLE,
    ACT_SPAWN,     // calling up Basic zombies
    ACT_VASE,      // throwing a vase
    ACT_SLAM,      // two axe slams, each sends a shockwave
    ACT_ROAR,
    ACT_LANE,      // jumping to another lane
    ACT_HANDS,     // phase 2: zombie hands
    ACT_GARGS,     // v2.90: a hand comes up out of the ground and a Gargantuar climbs out (Bubba's art)
    ACT_LEAVE,     // half health: leaps off the lawn
    ACT_AWAY,      // his army attacks
    ACT_RETURN,    // leaps back in, phase 2
};

struct GladWave
{
    int     mRow = 0;
    float   mX = 0.0f;
    std::vector<Plant*> mHit;   // plants already knocked by this wave (so a plant pushed back isn't hit again)
};
struct GladVase
{
    float   mFromX = 0.0f, mFromY = 0.0f;
    int     mCol = 0, mRow = 0;
    int     mAge = 0;
    ZombieType mType = ZombieType::ZOMBIE_NORMAL;
};

static Board*                   gGladBoard = nullptr;
static bool                     gGladSpawned = false;
static int                      gGladDelay = 0;
static int                      gGladRoar = 0;
static int                      gGladAwaySpawns = 0;
static int                      gGladSlamWait = 0;       // v2.88: ticks until he may slam again (Bubba: he slammed too much)
static const int                GLAD_SLAM_COOLDOWN = 2000;
// v2.90: a hand rising out of the ground where he calls up a Gargantuar
struct GladSummon
{
    int     mCol = 0, mRow = 0;
    int     mAge = 0;
    ZombieType mType = ZombieType::ZOMBIE_GARGANTUAR;
};
static const int                GLAD_SUMMON_RISE = 50;     // the hand comes up
static const int                GLAD_SUMMON_SPAWN = 80;    // the Gargantuar climbs out
static const int                GLAD_SUMMON_END = 140;     // the hand sinks back
static const int                GLAD_GARG_COOLDOWN = 2500;
static int                      gGladGargWait = 0;
static std::vector<GladSummon>  gGladSummons;
static std::vector<GladWave>    gGladWaves;
static std::vector<GladVase>    gGladVases;

bool Gladiantuar_Active()
{
    return Cheats_IsGladiantuar() || Cheats_IsDoubleTrouble();
}

static void ResetState(Board* theBoard)
{
    gGladBoard = theBoard;
    gGladSpawned = false;
    gGladStandX = 0.0f;
    gGladDelay = 0;
    gGladRoar = 0;
    gGladAwaySpawns = 0;
    gGladSlamWait = GLAD_SLAM_COOLDOWN;   // not right away either
    gGladGargWait = GLAD_GARG_COOLDOWN;
    gGladSummons.clear();
    gGladWaves.clear();
    gGladVases.clear();
}

void Gladiantuar_OnInitLevel(Board* theBoard)
{
    if (theBoard == nullptr)
        return;
    ResetState(theBoard);   // (a new board can be made at the old one's address; v2.91: any board, he can be in Sandbox)
    if (!Gladiantuar_Active())
        return;
    if (!Cheats_IsGladiantuar())
        return;   // Double Trouble is Dr. Zomboss's own roof
    // v2.87: it's at night (2-9), but the night's gravestones go (no waves come out of them anyway)
    for (GridItem* aItem : theBoard->mGridItems)
        if (!aItem->mDead && aItem->mGridItemType == GridItemType::GRIDITEM_GRAVESTONE)
            aItem->GridItemDie();
    // the middle lane is roof (Sandbox's Roof tile: plants need a Flower Pot), and it starts with pots on it
    SandboxTiles_SetQuiet(true);
    for (int c = 0; c < 9; c++)
        SandboxTiles_Apply(theBoard, c, GLAD_ROOF_ROW, TILE_TOOL_ROOF);
    SandboxTiles_SetQuiet(false);
    for (int c = 0; c < 8; c++)   // (not under his feet in column 9)
        theBoard->AddPlant(c, GLAD_ROOF_ROW, SeedType::SEED_FLOWERPOT, SeedType::SEED_NONE);
}

static Zombie* FindBoss(Board* theBoard)
{
    for (Zombie* aZombie : theBoard->mZombies)
        if (!aZombie->mDead && aZombie->mGladiantuar == GLAD_BOSS)
            return aZombie;
    return nullptr;
}

static bool IsMinion(Zombie* theZombie)
{
    return !theZombie->mDead && !theZombie->IsDeadOrDying() && theZombie->mGladiantuar == GLAD_NONE && !theZombie->mMindControlled;
}

// v2.91: a random lane zombies can walk in (Sandbox lawns can have pools, dirt rows or 6 rows), not theNot
static int RandRow(Board* theBoard, int theNot = -1)
{
    std::vector<int> aRows;
    for (int r = 0; r < 6; r++)
        if (r != theNot && theBoard->RowCanHaveZombies(r) && theBoard->mPlantRow[r] != PlantRowType::PLANTROW_POOL &&
            theBoard->mPlantRow[r] != PlantRowType::PLANTROW_DIRT)
            aRows.push_back(r);
    if (aRows.empty())
        return theNot >= 0 ? theNot : 2;
    return aRows[Sexy::Rand(static_cast<int>(aRows.size()))];
}

static void RefreshAllSpeeds(Board* theBoard)
{
    for (Zombie* aZombie : theBoard->mZombies)
        if (!aZombie->mDead && aZombie->mGladiantuar == GLAD_NONE)
            aZombie->UpdateAnimSpeed();
}

// ---- the boss's animations ------------------------------------------------------------
static void PlayIdle(Zombie* theBoss)
{
    Reanimation* aBody = theBoss->mApp->ReanimationTryToGet(theBoss->mBodyReanimID);
    if (aBody == nullptr)
        return;
    if (aBody->TrackExists("anim_idle"))
        theBoss->PlayZombieReanim("anim_idle", ReanimLoopType::REANIM_LOOP, 20, 10.0f);
    else
        theBoss->PlayZombieReanim("anim_walk", ReanimLoopType::REANIM_LOOP, 20, 3.0f);
}

static void PlayWalk(Zombie* theBoss)
{
    theBoss->PlayZombieReanim("anim_walk", ReanimLoopType::REANIM_LOOP, 20, 12.0f);
}

static void StartIdle(Zombie* theBoss)
{
    theBoss->mGladAction = ACT_IDLE;
    theBoss->mGladTimer = theBoss->mGladPhase >= 2 ? 330 + Sexy::Rand(170) : 430 + Sexy::Rand(220);
    PlayIdle(theBoss);
}

static void Gladiantuar_MakeBoss(Zombie* theZombie)
{
    theZombie->mGladiantuar = GLAD_BOSS;
    theZombie->mGladPhase = 1;
    theZombie->mGladAction = ACT_ENTER;
    theZombie->mGladTimer = 0;
    theZombie->mGladCount = 0;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = GladMaxHP();
    theZombie->mScaleZombie = GLAD_SCALE;
    theZombie->mHasObject = false;   // no Imp on his back to throw
    theZombie->ReanimShowPrefix("Zombie_imp", RENDER_GROUP_HIDDEN);
    theZombie->mPosX = 820.0f;
    theZombie->mX = static_cast<int>(theZombie->mPosX);
    PlayWalk(theZombie);
}

// ---- the attacks ------------------------------------------------------------------------
static void SpawnRising(Board* theBoard, ZombieType theType, int theCol, int theRow)
{
    Zombie* aZombie = theBoard->AddZombieInRow(theType, theRow, Zombie::ZOMBIE_WAVE_DEBUG);
    if (aZombie == nullptr)
        return;
    aZombie->RiseFromGrave(theCol, theRow);
}

static void DoSpawn(Zombie* theBoss)
{
    Board* aBoard = theBoss->mBoard;
    bool aPhase2 = theBoss->mGladPhase >= 2;
    int aCount = aPhase2 ? 4 + Sexy::Rand(2) : 3 + Sexy::Rand(2);
    for (int i = 0; i < aCount; i++)
    {
        ZombieType aType = aPhase2 ? (Sexy::Rand(2) ? ZombieType::ZOMBIE_TRAFFIC_CONE : ZombieType::ZOMBIE_PAIL) :
            (Sexy::Rand(2) ? ZombieType::ZOMBIE_NORMAL : ZombieType::ZOMBIE_TRAFFIC_CONE);
        SpawnRising(aBoard, aType, (Cheats_IsDoubleTrouble() ? 5 : 7) + Sexy::Rand(2), RandRow(aBoard));
    }
    aBoard->mApp->PlayFoley(FoleyType::FOLEY_GRAVESTONE_RUMBLE);
}

static ZombieType PickSpecial(bool thePhase2)
{
    static const ZombieType kTypes[] = {
        ZombieType::ZOMBIE_POLEVAULTER, ZombieType::ZOMBIE_NEWSPAPER, ZombieType::ZOMBIE_DANCER, ZombieType::ZOMBIE_POGO,
        ZombieType::ZOMBIE_LADDER, ZombieType::ZOMBIE_CATAPULT,   // phase 2 adds these
    };
    return kTypes[Sexy::Rand(thePhase2 ? 6 : 4)];
}

static void ThrowVase(Zombie* theBoss)
{
    GladVase aVase;
    aVase.mFromX = theBoss->mPosX + 40.0f;
    aVase.mFromY = theBoss->mPosY - 60.0f;
    aVase.mCol = (Cheats_IsDoubleTrouble() ? 2 : 3) + Sexy::Rand(4);   // columns 4..7 (3..6 in Double Trouble)
    aVase.mRow = RandRow(theBoss->mBoard);
    aVase.mType = PickSpecial(theBoss->mGladPhase >= 2);
    gGladVases.push_back(aVase);
    theBoss->mApp->PlayFoley(FoleyType::FOLEY_SWING);
}

static void LandVase(Board* theBoard, const GladVase& theVase)
{
    int aX = theBoard->GridToPixelX(theVase.mCol, theVase.mRow);
    int aY = theBoard->GridToPixelY(theVase.mCol, theVase.mRow);
    if (Zombie* aZombie = theBoard->AddZombieInRow(theVase.mType, theVase.mRow, Zombie::ZOMBIE_WAVE_DEBUG))
    {
        aZombie->mPosX = static_cast<float>(aX);
        aZombie->mX = aX;
    }
    theBoard->mApp->PlaySample(SOUND_BONK);
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_VASE_BREAKING);
    theBoard->mApp->AddPvzpParticle(aX + 20, aY, static_cast<int>(RenderLayer::RENDER_LAYER_GROUND), ParticleEffect::PARTICLE_VASE_SHATTER_ZOMBIE);
}

static void StartWave(Zombie* theBoss)
{
    GladWave aWave;
    aWave.mRow = theBoss->mRow;
    aWave.mX = theBoss->mPosX + 30.0f;
    gGladWaves.push_back(aWave);
    theBoss->mApp->PlayFoley(FoleyType::FOLEY_THUMP);
    theBoss->mApp->PlaySample(SOUND_GARGANTUAR_THUMP);
    theBoss->mBoard->ShakeBoard(0, 5);
}

static void PlantsOnTile(Board* theBoard, int theCol, int theRow, std::vector<Plant*>& thePlants)
{
    thePlants.clear();
    for (Plant* aPlant : theBoard->mPlants)
        if (!aPlant->mDead && aPlant->mPlantCol == theCol && aPlant->mRow == theRow && !aPlant->NotOnGround())
            thePlants.push_back(aPlant);
}

static void ThrowOut(Board* theBoard, Plant* thePlant)
{
    theBoard->mApp->AddPvzpParticle(thePlant->mX + 40, thePlant->mY + 60, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_PLANTING);
    thePlant->Die();
}

// The shockwave reaches a tile: knock what's there one tile toward the house, or off the lawn if there's no room
static void WaveHitTile(Board* theBoard, GladWave& theWave, int theCol)
{
    int aRow = theWave.mRow;
    std::vector<Plant*> aStack;
    PlantsOnTile(theBoard, theCol, aRow, aStack);
    aStack.erase(std::remove_if(aStack.begin(), aStack.end(), [&](Plant* p) {
        return std::find(theWave.mHit.begin(), theWave.mHit.end(), p) != theWave.mHit.end(); }), aStack.end());
    if (aStack.empty())
        return;
    bool aHasPot = false;
    for (Plant* aPlant : aStack)
    {
        if (aPlant->mSeedType == SeedType::SEED_SPIKEWEED || aPlant->mSeedType == SeedType::SEED_SPIKEROCK)
            return;   // the wave goes right under them
        if (aPlant->mSeedType == SeedType::SEED_FLOWERPOT)
            aHasPot = true;
    }
    for (Plant* aPlant : aStack)
    {
        if (aPlant->mSeedType == SeedType::SEED_TALLNUT)
        {
            // a Tall-nut holds its ground and takes the hit
            aPlant->mPlantHealth -= GLAD_TALLNUT_DAMAGE;
            aPlant->mEatenFlashCountdown = std::max(aPlant->mEatenFlashCountdown, 25);
            theBoard->mApp->PlayFoley(FoleyType::FOLEY_BONK);
            if (aPlant->mPlantHealth <= 0)
                aPlant->Die();
            theWave.mHit.insert(theWave.mHit.end(), aStack.begin(), aStack.end());
            return;
        }
        if (JuggerNut_Shields(aPlant))   // v5.70: so does a Jugger-nut
        {
            for (Plant* p : aStack)
                JuggerNut_Clank(p);
            theWave.mHit.insert(theWave.mHit.end(), aStack.begin(), aStack.end());
            return;
        }
    }
    int aTo = theCol - 1;
    bool aRoom = aTo >= 0;
    if (aRoom)
    {
        std::vector<Plant*> aThere;
        PlantsOnTile(theBoard, aTo, aRow, aThere);
        if (!aThere.empty() || theBoard->GetGridItemAt(GridItemType::GRIDITEM_GRAVESTONE, aTo, aRow) != nullptr ||
            theBoard->GetGridItemAt(GridItemType::GRIDITEM_CRATER, aTo, aRow) != nullptr)
            aRoom = false;
        if ((theBoard->StageHasRoof() || (aRow == GLAD_ROOF_ROW && Cheats_IsGladiantuar())) && !aHasPot)
            aRoom = false;   // nothing to stand on up on the roof
    }
    for (Plant* aPlant : aStack)
    {
        theWave.mHit.push_back(aPlant);
        if (!aRoom)
        {
            ThrowOut(theBoard, aPlant);
            continue;
        }
        aPlant->mPlantCol = aTo;
        aPlant->mX -= 80;
        aPlant->mRenderOrder = aPlant->CalcRenderOrder();
    }
    theBoard->mApp->PlayFoley(aRoom ? FoleyType::FOLEY_THUMP : FoleyType::FOLEY_PLANT);
}

static void UpdateWaves(Board* theBoard)
{
    for (size_t i = 0; i < gGladWaves.size();)
    {
        GladWave& aWave = gGladWaves[i];
        float aOldX = aWave.mX;
        aWave.mX -= GLAD_WAVE_SPEED;
        for (int c = LawnCols() - 1; c >= 0; c--)
        {
            float aCenter = static_cast<float>(theBoard->GridToPixelX(c, aWave.mRow) + 40);
            if (aOldX > aCenter && aWave.mX <= aCenter)
                WaveHitTile(theBoard, aWave, c);
        }
        if (theBoard->mMainCounter % 6 == 0)
            theBoard->mApp->AddPvzpParticle(aWave.mX, static_cast<float>(theBoard->GridToPixelY(theBoard->PixelToGridXKeepOnBoard(static_cast<int>(aWave.mX), 300), aWave.mRow) + 85),
                Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, aWave.mRow, 0), ParticleEffect::PARTICLE_DUST_SQUASH);
        if (aWave.mX < -60.0f)
            gGladWaves.erase(gGladWaves.begin() + i);
        else
            i++;
    }
}

static void DoRoar(Zombie* theBoss)
{
    gGladRoar = GLAD_ROAR_TICKS;
    theBoss->mApp->PlayFoley(FoleyType::FOLEY_LOW_GROAN);
    theBoss->mApp->PlaySample(SOUND_LOWGROAN);
    theBoss->mBoard->ShakeBoard(4, 2);
    RefreshAllSpeeds(theBoss->mBoard);
}

static void DoHands(Zombie* theBoss)
{
    Board* aBoard = theBoss->mBoard;
    // tiles with a plant and no hand yet
    std::vector<std::pair<int, int>> aTiles;
    for (Plant* aPlant : aBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->NotOnGround())
            continue;
        std::pair<int, int> aTile(aPlant->mPlantCol, aPlant->mRow);
        if (std::find(aTiles.begin(), aTiles.end(), aTile) == aTiles.end())
            aTiles.push_back(aTile);
    }
    for (Zombie* aZombie : aBoard->mZombies)
    {
        if (aZombie->mDead || aZombie->mGladiantuar != GLAD_HAND)
            continue;
        aTiles.erase(std::remove(aTiles.begin(), aTiles.end(), std::pair<int, int>(aZombie->mGladCount, aZombie->mRow)), aTiles.end());
    }
    int aCount = theBoss->mBodyHealth < GladMaxHP() / 4 ? 3 : 2;
    for (int i = 0; i < aCount && !aTiles.empty(); i++)
    {
        int k = Sexy::Rand(static_cast<int>(aTiles.size()));
        int aCol = aTiles[k].first, aRow = aTiles[k].second;
        aTiles.erase(aTiles.begin() + k);
        Zombie* aHand = aBoard->AddZombieInRow(ZombieType::ZOMBIE_NORMAL, aRow, Zombie::ZOMBIE_WAVE_DEBUG);
        if (aHand == nullptr)
            continue;
        aHand->mGladiantuar = GLAD_HAND;
        aHand->mGladCount = aCol;    // the tile it holds
        aHand->mGladTimer = 0;       // age
        aHand->mBodyHealth = aHand->mBodyMaxHealth = GLAD_HAND_HP;
        aHand->mPosX = static_cast<float>(aBoard->GridToPixelX(aCol, aRow) - 25);
        aHand->mPosY = aHand->GetPosYBasedOnRow(aRow);
        aHand->mX = static_cast<int>(aHand->mPosX);
        aHand->mY = static_cast<int>(aHand->mPosY);
        aHand->mRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_ZOMBIE, aRow, 2);
        aBoard->mApp->AddPvzpParticle(aHand->mPosX + 60, aHand->mPosY + 110, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, aRow, 0),
            ParticleEffect::PARTICLE_ZOMBIE_RISE);
    }
    aBoard->mApp->PlayFoley(FoleyType::FOLEY_DIRT_RISE);
}

static void DoGargs(Zombie* theBoss)
{
    int aCount = theBoss->mGladPhase >= 2 ? 2 : 1;
    int aFirstCol = Cheats_IsDoubleTrouble() ? 5 : 6;
    int aUsedRow = -1;
    for (int i = 0; i < aCount; i++)
    {
        GladSummon aSummon;
        aSummon.mCol = aFirstCol + Sexy::Rand(2);
        aSummon.mRow = RandRow(theBoss->mBoard, aUsedRow);
        aUsedRow = aSummon.mRow;
        gGladSummons.push_back(aSummon);
    }
    theBoss->mApp->PlayFoley(FoleyType::FOLEY_DIRT_RISE);
    theBoss->mApp->PlaySample(SOUND_LOWGROAN);
}

static void UpdateSummons(Board* theBoard)
{
    for (size_t i = 0; i < gGladSummons.size();)
    {
        GladSummon& aSummon = gGladSummons[i];
        aSummon.mAge++;
        if (aSummon.mAge == 1)
            theBoard->mApp->AddPvzpParticle(static_cast<float>(theBoard->GridToPixelX(aSummon.mCol, aSummon.mRow) + 40),
                static_cast<float>(theBoard->GridToPixelY(aSummon.mCol, aSummon.mRow) + 85),
                Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, aSummon.mRow, 0), ParticleEffect::PARTICLE_ZOMBIE_RISE);
        if (aSummon.mAge == GLAD_SUMMON_SPAWN)
            SpawnRising(theBoard, aSummon.mType, aSummon.mCol, aSummon.mRow);
        if (aSummon.mAge >= GLAD_SUMMON_END)
            gGladSummons.erase(gGladSummons.begin() + i);
        else
            i++;
    }
}

static void PickAttack(Zombie* theBoss)
{
    bool aPhase2 = theBoss->mGladPhase >= 2;
    // weights: spawn, vase, slam, roar, lane, hands, Gargantuars
    int aWeights[7] = { 3, 3, gGladSlamWait > 0 ? 0 : 1, gGladRoar > 0 ? 0 : 2, 2, aPhase2 ? 3 : 0, gGladGargWait > 0 ? 0 : 1 };   // v2.88: slams are rare
    int aTotal = 0;
    for (int w : aWeights)
        aTotal += w;
    int aPick = Sexy::Rand(aTotal), aAction = 0;
    while (aPick >= aWeights[aAction])
        aPick -= aWeights[aAction++];
    static const int kActions[7] = { ACT_SPAWN, ACT_VASE, ACT_SLAM, ACT_ROAR, ACT_LANE, ACT_HANDS, ACT_GARGS };
    theBoss->mGladAction = kActions[aAction];
    theBoss->mGladTimer = 0;
    theBoss->mGladCount = 0;
    switch (theBoss->mGladAction)
    {
    case ACT_VASE:
        theBoss->PlayZombieReanim("anim_throw", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 24.0f);
        break;
    case ACT_SLAM:
        theBoss->PlayZombieReanim("anim_smash", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 16.0f);
        gGladSlamWait = GLAD_SLAM_COOLDOWN;
        break;
    case ACT_LANE:
    {
        int aRow = RandRow(theBoss->mBoard, theBoss->mRow);   // v2.91 (it was any other of 5 lanes)
        theBoss->mGladCount = aRow;   // target lane
        theBoss->mGladFromY = theBoss->mPosY;
        theBoss->mApp->PlayFoley(FoleyType::FOLEY_SWING);
        break;
    }
    default:
        break;
    }
}

// ---- the boss's own update ------------------------------------------------------------
static void UpdateBoss(Zombie* theBoss)
{
    Board* aBoard = theBoss->mBoard;
    Reanimation* aBody = theBoss->mApp->ReanimationTryToGet(theBoss->mBodyReanimID);
    theBoss->mGladTimer++;
    switch (theBoss->mGladAction)
    {
    case ACT_ENTER:
        theBoss->mPosX -= 0.5f;
        if (theBoss->mPosX <= GladStandX())
        {
            theBoss->mPosX = GladStandX();
            StartIdle(theBoss);
        }
        break;
    case ACT_IDLE:
        theBoss->mGladTimer -= 2;   // (counts down)
        if (theBoss->mGladTimer <= 0)
            PickAttack(theBoss);
        break;
    case ACT_SPAWN:
        if (theBoss->mGladTimer == 1)
        {
            theBoss->mApp->PlayFoley(FoleyType::FOLEY_LOW_GROAN);
            aBoard->ShakeBoard(2, 2);
        }
        if (theBoss->mGladTimer == 40)
            DoSpawn(theBoss);
        if (theBoss->mGladTimer >= 120)
            StartIdle(theBoss);
        break;
    case ACT_VASE:
        if (aBody && aBody->ShouldTriggerTimedEvent(0.74f))
            ThrowVase(theBoss);
        if ((aBody == nullptr || aBody->mLoopCount > 0) || theBoss->mGladTimer > 200)
            StartIdle(theBoss);
        break;
    case ACT_SLAM:
        if (aBody && aBody->ShouldTriggerTimedEvent(0.64f))
            StartWave(theBoss);
        if (aBody == nullptr || aBody->mLoopCount > 0 || theBoss->mGladTimer > 240)
        {
            if (++theBoss->mGladCount < 1 && aBody)   // v2.88: one slam (it was two)
            {
                theBoss->mGladTimer = 0;   // the second slam
                theBoss->PlayZombieReanim("anim_smash", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 10, 16.0f);
            }
            else
                StartIdle(theBoss);
        }
        break;
    case ACT_ROAR:
        if (theBoss->mGladTimer == 20)
            DoRoar(theBoss);
        theBoss->mPosX = GladStandX() + ((theBoss->mGladTimer / 2) % 2 ? 1.5f : -1.5f) * (theBoss->mGladTimer < 90 ? 1.0f : 0.0f);
        if (theBoss->mGladTimer >= 100)
        {
            theBoss->mPosX = GladStandX();
            StartIdle(theBoss);
        }
        break;
    case ACT_LANE:
    {
        const int kJump = 70;
        float t = std::min(1.0f, theBoss->mGladTimer / static_cast<float>(kJump));
        float aToY = theBoss->GetPosYBasedOnRow(theBoss->mGladCount);
        theBoss->mPosY = theBoss->mGladFromY + (aToY - theBoss->mGladFromY) * t;
        theBoss->mAltitude = sinf(t * 3.14159f) * 110.0f;
        if (theBoss->mGladTimer >= kJump / 2 && theBoss->mRow != theBoss->mGladCount)
            theBoss->SetRow(theBoss->mGladCount);   // halfway: now he's in the new lane
        if (theBoss->mGladTimer >= kJump)
        {
            theBoss->mAltitude = 0.0f;
            theBoss->mPosY = aToY;
            theBoss->mApp->PlayFoley(FoleyType::FOLEY_THUMP);
            aBoard->ShakeBoard(0, 4);
            StartIdle(theBoss);
        }
        break;
    }
    case ACT_HANDS:
        if (theBoss->mGladTimer == 20)
            DoHands(theBoss);
        if (theBoss->mGladTimer >= 60)
            StartIdle(theBoss);
        break;
    case ACT_GARGS:
        if (theBoss->mGladTimer == 20)
        {
            DoGargs(theBoss);
            gGladGargWait = GLAD_GARG_COOLDOWN;
        }
        if (theBoss->mGladTimer >= 100)
            StartIdle(theBoss);
        break;
    case ACT_LEAVE:
    {
        const int kJump = 80;
        float t = std::min(1.0f, theBoss->mGladTimer / static_cast<float>(kJump));
        theBoss->mPosX = GladStandX() + (GLAD_AWAY_X - GladStandX()) * t;
        theBoss->mAltitude = sinf(t * 3.14159f) * 140.0f;
        if (theBoss->mGladTimer >= kJump)
        {
            theBoss->mAltitude = 0.0f;
            theBoss->mGladAction = ACT_AWAY;
            theBoss->mGladTimer = 0;
            gGladAwaySpawns = 0;
        }
        break;
    }
    case ACT_AWAY:
    {
        // a huge wave of his special zombies, two at a time
        if (gGladAwaySpawns < 16 && theBoss->mGladTimer % 50 == 1)
        {
            for (int k = 0; k < 2; k++, gGladAwaySpawns++)
                aBoard->AddZombieInRow(PickSpecial(false), RandRow(aBoard), Zombie::ZOMBIE_WAVE_DEBUG);
        }
        int aLeft = 0;
        for (Zombie* aZombie : aBoard->mZombies)
            if (IsMinion(aZombie))
                aLeft++;
        if ((theBoss->mGladTimer > 1500 && aLeft <= 3) || theBoss->mGladTimer > 3000)
        {
            theBoss->mGladAction = ACT_RETURN;
            theBoss->mGladTimer = 0;
            int aRow = RandRow(aBoard);
            theBoss->SetRow(aRow);
            theBoss->mPosY = theBoss->GetPosYBasedOnRow(aRow);
            aBoard->DisplayAdvice("The Giga-Gladiantuar is back, and he's angrier!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
            theBoss->mApp->PlaySample(SOUND_LOWGROAN);
        }
        break;
    }
    case ACT_RETURN:
    {
        const int kJump = 80;
        float t = std::min(1.0f, theBoss->mGladTimer / static_cast<float>(kJump));
        theBoss->mPosX = GLAD_AWAY_X + (GladStandX() - GLAD_AWAY_X) * t;
        theBoss->mAltitude = sinf(t * 3.14159f) * 140.0f;
        if (theBoss->mGladTimer >= kJump)
        {
            theBoss->mAltitude = 0.0f;
            theBoss->mPosX = GladStandX();
            theBoss->mGladPhase = 2;
            theBoss->mApp->PlayFoley(FoleyType::FOLEY_THUMP);
            aBoard->ShakeBoard(0, 6);
            StartIdle(theBoss);
        }
        break;
    }
    default:
        StartIdle(theBoss);
        break;
    }
    theBoss->mX = static_cast<int>(theBoss->mPosX);
    theBoss->mY = static_cast<int>(theBoss->mPosY);
    if (theBoss->mJustGotShotCounter > 0)
        theBoss->mJustGotShotCounter--;
    // v2.88: snow, butter and ice wear off (the normal update that counts them down is skipped)
    if (theBoss->mChilledCounter > 0)
        theBoss->mChilledCounter--;
    if (theBoss->mButteredCounter > 0)
        theBoss->mButteredCounter--;
    if (theBoss->mIceTrapCounter > 0)
        theBoss->mIceTrapCounter--;
}

static void UpdateHand(Zombie* theHand)
{
    Board* aBoard = theHand->mBoard;
    theHand->mGladTimer++;
    if (theHand->mJustGotShotCounter > 0)
        theHand->mJustGotShotCounter--;
    std::vector<Plant*> aStack;
    PlantsOnTile(aBoard, theHand->mGladCount, theHand->mRow, aStack);
    if (aStack.empty() && theHand->mGladTimer > 60)
    {
        theHand->DieNoLoot();   // nothing left to steal
        return;
    }
    if (theHand->mGladTimer >= GLAD_HAND_STEAL)
    {
        // pulls the plant (and its pot) underground
        for (Plant* aPlant : aStack)
            aPlant->Die();
        aBoard->mApp->AddPvzpParticle(theHand->mPosX + 60, theHand->mPosY + 110, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, theHand->mRow, 0),
            ParticleEffect::PARTICLE_ZOMBIE_RISE);
        aBoard->mApp->PlayFoley(FoleyType::FOLEY_GRAVESTONE_RUMBLE);
        theHand->DieNoLoot();
    }
}

bool Gladiantuar_UpdateZombie(Zombie* theZombie)
{
    if (theZombie->mGladiantuar == GLAD_NONE || theZombie->mGladiantuar == GLAD_PLAIN || theZombie->mBoard == nullptr || theZombie->IsDeadOrDying())
        return false;   // (v2.92: the plain Gladiantuar walks and smashes like a Gargantuar)
    if (theZombie->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return true;
    if (theZombie->mGladiantuar == GLAD_BOSS)
        UpdateBoss(theZombie);
    else if (theZombie->mGladiantuar == GLAD_HAND)
        UpdateHand(theZombie);
    return true;
}

static bool ZombossAlive(Board* theBoard)
{
    for (Zombie* aZombie : theBoard->mZombies)
        if (!aZombie->mDead && aZombie->mZombieType == ZombieType::ZOMBIE_BOSS && aZombie->mBodyHealth > 0 && !aZombie->IsDeadOrDying())
            return true;
    return false;
}

static bool GladiantuarAlive(Board* theBoard)
{
    Zombie* aBoss = FindBoss(theBoard);
    return aBoss != nullptr && aBoss->mBodyHealth > 0 && !aBoss->IsDeadOrDying();
}

bool Gladiantuar_HoldsLevelAward(Zombie* theZombie)
{
    // v2.85 Double Trouble: Dr. Zomboss going down doesn't win while the Giga-Gladiantuar still stands
    return Cheats_IsDoubleTrouble() && theZombie->mZombieType == ZombieType::ZOMBIE_BOSS && theZombie->mBoard &&
        (GladiantuarAlive(theZombie->mBoard) || (!gGladSpawned && gGladBoard == theZombie->mBoard));   // (or he hasn't even come yet)
}

bool Gladiantuar_GivesLevelAward(Zombie* theZombie)
{
    // ...and the Giga-Gladiantuar going down wins once Dr. Zomboss is gone
    return Cheats_IsDoubleTrouble() && theZombie->mGladiantuar == GLAD_BOSS && theZombie->mBoard && !ZombossAlive(theZombie->mBoard);
}

void Gladiantuar_ZombossDied(Board* theBoard)
{
    if (Cheats_IsDoubleTrouble() && theBoard && GladiantuarAlive(theBoard))
        theBoard->DisplayAdvice("Dr. Zomboss is down! Now beat the Giga-Gladiantuar!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
}

static void BossDefeated(Zombie* theBoss)
{
    Board* aBoard = theBoss->mBoard;
    gGladWaves.clear();
    gGladVases.clear();
    gGladSummons.clear();
    gGladRoar = 0;
    if (Cheats_IsDoubleTrouble())
    {
        // v2.85: Dr. Zomboss's level ends when the last boss falls (Gladiantuar_GivesLevelAward)
        if (ZombossAlive(aBoard))
        {
            for (Zombie* aZombie : aBoard->mZombies)
                if (!aZombie->mDead && aZombie->mGladiantuar == GLAD_HAND)
                    aZombie->DieNoLoot();
            aBoard->DisplayAdvice("The Giga-Gladiantuar is down! Now beat Dr. Zomboss!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        }
        theBoss->mApp->PlayFoley(FoleyType::FOLEY_GARGANTUDEATH);
        return;
    }
    if (!Gladiantuar_Active())
    {
        // v2.91: Sandbox / Map Editor / custom maps: just him and his hands
        for (Zombie* aZombie : aBoard->mZombies)
            if (!aZombie->mDead && aZombie->mGladiantuar == GLAD_HAND)
                aZombie->DieNoLoot();
        theBoss->mApp->PlayFoley(FoleyType::FOLEY_GARGANTUDEATH);
        return;
    }
    Cheats_SetDragonDefeated();   // no more zombies: the level ends once the last one is gone
    aBoard->mCurrentWave = aBoard->mNumWaves;
    for (Zombie* aZombie : aBoard->mZombies)
        if (aZombie != theBoss && !aZombie->mDead && !aZombie->IsDeadOrDying())
            aZombie->DieNoLoot();
    theBoss->mApp->PlayFoley(FoleyType::FOLEY_GARGANTUDEATH);
}

bool Gladiantuar_TakeDamage(Zombie* theZombie, int& theDamage)
{
    if (theZombie->mGladiantuar == GLAD_NONE)
        return false;
    if (theZombie->mGladiantuar == GLAD_PLAIN)
    {
        // v2.92: the helmet takes the hit first; what's left goes to his body the normal way
        if (theZombie->mGladCount <= 0 || theZombie->IsDeadOrDying())
            return false;
        int aTaken = std::min(theZombie->mGladCount, theDamage);
        theZombie->mGladCount -= aTaken;
        theDamage -= aTaken;
        theZombie->mJustGotShotCounter = 25;
        if (theZombie->mGladCount <= 0)
        {
            theZombie->mGladCount = 0;
            theZombie->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);   // the helmet breaks
        }
        return theDamage <= 0;
    }
    if (theZombie->IsDeadOrDying())
        return true;
    if (theZombie->mGladiantuar == GLAD_HAND)
    {
        theZombie->mBodyHealth -= theDamage;
        theZombie->mJustGotShotCounter = 25;
        if (theZombie->mBodyHealth <= 0)
        {
            theZombie->mApp->AddPvzpParticle(theZombie->mPosX + 60, theZombie->mPosY + 110,
                Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, theZombie->mRow, 0), ParticleEffect::PARTICLE_ZOMBIE_RISE);
            theZombie->mApp->PlayFoley(FoleyType::FOLEY_LIMBS_POP);
            theZombie->DieNoLoot();
        }
        return true;
    }
    // the boss
    int aAction = theZombie->mGladAction;
    if (aAction == ACT_LEAVE || aAction == ACT_AWAY || aAction == ACT_RETURN)
        return true;   // off the lawn: can't be hurt
    theZombie->mBodyHealth -= theDamage;
    theZombie->mJustGotShotCounter = 25;
    if (theZombie->mBodyHealth <= 0)
    {
        theZombie->mBodyHealth = 0;
        theZombie->mAltitude = 0.0f;
        BossDefeated(theZombie);
        theZombie->PlayDeathAnim(0U);
        theZombie->DropLoot();
        return true;
    }
    if (theZombie->mGladPhase == 1 && theZombie->mBodyHealth <= GladMaxHP() / 2 && aAction != ACT_LANE)
    {
        // half health: he calls his army and leaves for a while; you get 500 sun
        theZombie->mGladAction = ACT_LEAVE;
        theZombie->mGladTimer = 0;
        theZombie->mAltitude = 0.0f;
        theZombie->mPosY = theZombie->GetPosYBasedOnRow(theZombie->mRow);
        PlayWalk(theZombie);
        theZombie->mBoard->mSunMoney += 500;
        theZombie->mApp->PlaySample(SOUND_HUGE_WAVE);
        theZombie->mBoard->DisplayAdvice("The Giga-Gladiantuar calls his army! You got 500 extra sun!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    }
    return true;
}

bool Gladiantuar_Immovable(Zombie* theZombie)
{
    return theZombie != nullptr && theZombie->mGladiantuar != GLAD_NONE;
}

// v2.91: put him on any lawn from the Sandbox bar, the Map Editor or a custom map. He stands where he's put
// (at most x 700), already fighting, in theRow. One at a time.
Zombie* Gladiantuar_SpawnAnywhere(Board* theBoard, int theRow, int theX)
{
    if (theBoard == nullptr || FindBoss(theBoard) != nullptr)
        return nullptr;
    if (!theBoard->RowCanHaveZombies(theRow) || theBoard->mPlantRow[theRow] == PlantRowType::PLANTROW_POOL)
        theRow = RandRow(theBoard);
    if (gGladBoard != theBoard)
        ResetState(theBoard);
    Zombie* aBoss = theBoard->AddZombieInRow(ZombieType::ZOMBIE_REDEYE_GARGANTUAR, theRow, Zombie::ZOMBIE_WAVE_DEBUG);
    if (aBoss == nullptr)
        return nullptr;
    Gladiantuar_MakeBoss(aBoss);
    gGladSpawned = true;
    gGladStandX = std::clamp(static_cast<float>(theX - 60), 300.0f, 700.0f + LawnExtra());
    aBoss->mPosX = gGladStandX;
    aBoss->mX = static_cast<int>(aBoss->mPosX);
    StartIdle(aBoss);
    return aBoss;
}

// ---- the board's update ----------------------------------------------------------------
void Gladiantuar_UpdateBoard(Board* theBoard)
{
    if (theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    bool aFight = Gladiantuar_Active();
    if (!aFight && gGladBoard != theBoard && FindBoss(theBoard) == nullptr)
        return;   // v2.91: elsewhere (Sandbox, custom maps) only once someone put him on the lawn
    if (gGladBoard != theBoard)
        ResetState(theBoard);
    Zombie* aBoss = FindBoss(theBoard);
    if (aBoss)
        gGladSpawned = true;   // (a loaded game already has him)
    if (aFight && !gGladSpawned && !Cheats_DragonDefeated() && ++gGladDelay >= GLAD_ARRIVE_TICKS)
    {
        if (Zombie* aNew = theBoard->AddZombieInRow(ZombieType::ZOMBIE_REDEYE_GARGANTUAR, 2, Zombie::ZOMBIE_WAVE_DEBUG))
        {
            gGladSpawned = true;
            Gladiantuar_MakeBoss(aNew);
            theBoard->mApp->PlaySample(SOUND_HUGE_WAVE);
            theBoard->DisplayAdvice("The Giga-Gladiantuar is here! Watch out for his slams, vases and roars!",
                MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        }
    }
    if (gGladSlamWait > 0)
        gGladSlamWait--;
    if (gGladGargWait > 0)
        gGladGargWait--;
    UpdateSummons(theBoard);
    if (gGladRoar > 0 && --gGladRoar == 0)
        RefreshAllSpeeds(theBoard);
    else if (gGladRoar > 0 && theBoard->mMainCounter % 50 == 0)
        RefreshAllSpeeds(theBoard);   // zombies that came in during the roar
    UpdateWaves(theBoard);
    for (size_t i = 0; i < gGladVases.size();)
    {
        if (++gGladVases[i].mAge >= GLAD_VASE_TICKS)
        {
            LandVase(theBoard, gGladVases[i]);
            gGladVases.erase(gGladVases.begin() + i);
        }
        else
            i++;
    }
}

float Gladiantuar_SpeedScale(Zombie* theZombie)
{
    if (AbandonedDave_Polluted())
        return 0.75f;   // v5.10 (Bubba): the polluted sea is bad for zombies too
    if (theZombie->mLumeLit || theZombie->mGladiantuar != GLAD_NONE || theZombie->mMindControlled)   // v4.46: no roar in a Lume-shroom's light
        return 1.0f;
    bool aRoar = gGladRoar > 0 && theZombie->mBoard == gGladBoard;
    return aRoar || theZombie->mBloodRage > 0 || Moon_BloodMoonUp(theZombie->mBoard) ? GLAD_ROAR_SPEED : 1.0f;   // v4.60: or lived through a Blood Orange; v4.49 (Bubba): the Moon's blood moon does the same
}

int Gladiantuar_EatDamage(Zombie* theZombie, int theDamage)
{
    float aScale = Gladiantuar_SpeedScale(theZombie);
    return aScale > 1.0f ? theDamage * 3 / 2 : aScale < 1.0f ? theDamage * 3 / 4 : theDamage;
}

bool Gladiantuar_Tint(Zombie* theZombie, Color& theOverride, Color& theAdditive, bool& theEnableAdditive)
{
    if (theZombie->mGladiantuar == GLAD_PLAIN && theZombie->mZombiePhase != ZombiePhase::PHASE_ZOMBIE_BURNED &&
        theOverride.mRed == 255 && theOverride.mGreen == 255 && theOverride.mBlue == 255)
    {
        // v2.92: no art for the plain Gladiantuar yet: a gladiator's bronze while the helmet is on, a lighter tan after
        theOverride = theZombie->mGladCount > 0 ? Color(235, 175, 105, theOverride.mAlpha) : Color(245, 215, 175, theOverride.mAlpha);
        return true;
    }
    if (Gladiantuar_SpeedScale(theZombie) <= 1.0f || theZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_BURNED)
        return false;
    // the Blood Moon glow: red, pulsing
    int aPulse = std::abs(static_cast<int>(theZombie->mZombieAge % 60) - 30);   // 0..30 and back
    theOverride = Color(255, 150, 150, theOverride.mAlpha);
    Color aRed(255, 30, 20, 70 + aPulse * 3);
    theAdditive = theEnableAdditive ? ColorAdd(aRed, theAdditive) : aRed;
    theEnableAdditive = true;
    return true;
}

// ---- drawing ---------------------------------------------------------------------------
static void FillOval(Graphics* g, float theCX, float theCY, float theRX, float theRY, const Color& theColor)
{
    g->SetColor(theColor);
    int aTop = static_cast<int>(theCY - theRY), aBottom = static_cast<int>(theCY + theRY);
    for (int y = aTop; y <= aBottom; y++)
    {
        float t = (y - theCY) / theRY;
        float aHalf = theRX * sqrtf(std::max(0.0f, 1.0f - t * t));
        g->FillRect(static_cast<int>(theCX - aHalf), y, static_cast<int>(aHalf * 2.0f) + 1, 1);
    }
}

// Bubba's hand art (mod-art/gladiantuar_hand.png), coming up out of the ground: only the part above ground shows.
// theCX / theGround: the middle of the tile and the ground line; theRise 0..1.
static const float GLAD_HAND_SCALE = 0.6f;
static void DrawHandArt(Graphics* g, float theCX, float theGround, float theRise, bool theFlash)
{
    Image* aImage = ModArt_Get("gladiantuar_hand");
    if (aImage == nullptr || theRise <= 0.0f)
        return;
    float aW = aImage->GetWidth() * GLAD_HAND_SCALE, aH = aImage->GetHeight() * GLAD_HAND_SCALE;
    int aSrcH = std::max(1, static_cast<int>(aImage->GetHeight() * theRise));
    Rect aSrc(0, 0, aImage->GetWidth(), aSrcH);
    Rect aDest(static_cast<int>(theCX - aW / 2), static_cast<int>(theGround - aH * theRise), static_cast<int>(aW), static_cast<int>(aSrcH * GLAD_HAND_SCALE));
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    aG.DrawImage(aImage, aDest, aSrc);
    if (theFlash)
    {
        aG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
        aG.SetColorizeImages(true);
        aG.SetColor(Color(255, 255, 255, 90));
        aG.DrawImage(aImage, aDest, aSrc);
    }
}

// A plant-stealing zombie hand. g is at the zombie's position.
void Gladiantuar_DrawHand(Zombie* theZombie, Graphics* g)
{
    float aCX = 65.0f, aGround = 116.0f;
    float aRise = std::min(1.0f, theZombie->mGladTimer / 50.0f);   // comes up over half a second
    DrawHandArt(g, aCX, aGround, aRise, theZombie->mJustGotShotCounter > 0);
    // how long until it pulls the plant under
    Graphics aG(*g);
    float aLeft = 1.0f - std::min(1.0f, theZombie->mGladTimer / static_cast<float>(GLAD_HAND_STEAL));
    aG.SetColor(Color(0, 0, 0, 150));
    aG.FillRect(static_cast<int>(aCX - 21), static_cast<int>(aGround + 6), 42, 6);
    aG.SetColor(Color(230, 60, 50));
    aG.FillRect(static_cast<int>(aCX - 20), static_cast<int>(aGround + 7), static_cast<int>(40 * aLeft), 4);
}

// v2.90: Bubba's picture of him (mod-art/gladiantuar_body.png) in place of the Gargantuar. g is at the zombie's position.
static const float GLAD_ART_SCALE = 0.72f;
bool Gladiantuar_DrawBoss(Zombie* theZombie, Graphics* g)
{
    Image* aImage = ModArt_Get("gladiantuar_body");
    if (aImage == nullptr)
        return false;   // falls back to the red-eyed Gargantuar
    float aW = aImage->GetWidth() * GLAD_ART_SCALE, aH = aImage->GetHeight() * GLAD_ART_SCALE;
    float x = 45.0f - aW / 2.0f;    // the middle of a Gargantuar's hit box
    float y = 122.0f - aH - theZombie->mAltitude;
    int t = theZombie->mGladTimer;
    int aAlpha = 255;
    switch (theZombie->mGladAction)
    {
    case ACT_SLAM:   // lifts the axe, then brings it down
        y += t < 25 ? -0.5f * t : std::max(0.0f, -12.0f + 2.0f * (t - 25));
        break;
    case ACT_VASE:   // leans back, then forward
        x += t < 30 ? 0.3f * t : std::max(0.0f, 9.0f - 0.6f * (t - 30));
        break;
    case ACT_SPAWN:
    case ACT_HANDS:
    case ACT_GARGS:  // raises up as he calls
        y -= t < 20 ? 0.4f * t : std::max(0.0f, 8.0f - 0.2f * (t - 20));
        break;
    case ACT_IDLE:
        y += sinf(theZombie->mZombieAge * 0.05f) * 2.0f;   // breathing
        break;
    default:
        break;
    }
    if (theZombie->IsDeadOrDying())
    {
        // he topples back and fades
        Reanimation* aBody = theZombie->mApp->ReanimationTryToGet(theZombie->mBodyReanimID);
        float aDone = aBody ? std::clamp(aBody->mAnimTime, 0.0f, 1.0f) : 1.0f;
        x += aDone * 30.0f;
        y += aDone * 20.0f;
        aAlpha = static_cast<int>(255 * (1.0f - aDone));
    }
    Rect aDest(static_cast<int>(x), static_cast<int>(y), static_cast<int>(aW), static_cast<int>(aH));
    Rect aSrc(0, 0, aImage->GetWidth(), aImage->GetHeight());
    Graphics aG(*g);
    bool aChilled = theZombie->mChilledCounter > 0 || theZombie->mIceTrapCounter > 0;
    aG.SetColorizeImages(aChilled || aAlpha < 255);
    aG.SetColor(aChilled ? Color(140, 140, 255, aAlpha) : Color(255, 255, 255, aAlpha));
    aG.DrawImage(aImage, aDest, aSrc);
    if (aAlpha < 255)
        return true;
    aG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
    aG.SetColorizeImages(true);
    if (theZombie->mJustGotShotCounter > 0)
    {
        aG.SetColor(Color(255, 255, 255, theZombie->mJustGotShotCounter * 4));
        aG.DrawImage(aImage, aDest, aSrc);
    }
    if (gGladRoar > 0)
    {
        int aPulse = std::abs(static_cast<int>(theZombie->mZombieAge % 60) - 30);
        aG.SetColor(Color(255, 30, 20, 40 + aPulse * 2));   // his roar glows too
        aG.DrawImage(aImage, aDest, aSrc);
    }
    return true;
}

// the small Almanac picture, fit into a theSize square
void Gladiantuar_DrawPortrait(Graphics* g, int x, int y, int theSize)
{
    Image* aImage = ModArt_Get("gladiantuar_body");
    if (aImage == nullptr)
        return;
    float aScale = std::min(theSize / static_cast<float>(aImage->GetWidth()), theSize / static_cast<float>(aImage->GetHeight()));
    int aW = static_cast<int>(aImage->GetWidth() * aScale), aH = static_cast<int>(aImage->GetHeight() * aScale);
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    aG.DrawImage(aImage, Rect(x + (theSize - aW) / 2, y + (theSize - aH), aW, aH), Rect(0, 0, aImage->GetWidth(), aImage->GetHeight()));
}

void Gladiantuar_DrawOverlay(Board* theBoard, Graphics* g)
{
    if (theBoard != gGladBoard)
        return;
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    // shockwaves: a ripple of dirt running down the lane
    for (const GladWave& aWave : gGladWaves)
    {
        int aY = theBoard->GridToPixelY(theBoard->PixelToGridXKeepOnBoard(static_cast<int>(aWave.mX), 300), aWave.mRow);   // (the roof slopes)
        for (int k = 0; k < 4; k++)
        {
            int aX = static_cast<int>(aWave.mX) + k * 14;
            int aH = 34 - k * 8;
            aG.SetColor(Color(120, 85, 50, 220 - k * 50));
            aG.FillRect(aX, aY + 98 - aH, 12, aH);
            aG.SetColor(Color(160, 120, 75, 200 - k * 45));
            aG.FillRect(aX + 2, aY + 98 - aH, 8, 5);
        }
    }
    // v2.90: hands calling up Gargantuars
    for (const GladSummon& aSummon : gGladSummons)
    {
        float aRise = aSummon.mAge < GLAD_SUMMON_RISE ? aSummon.mAge / static_cast<float>(GLAD_SUMMON_RISE) :
            aSummon.mAge < GLAD_SUMMON_SPAWN ? 1.0f : 1.0f - (aSummon.mAge - GLAD_SUMMON_SPAWN) / static_cast<float>(GLAD_SUMMON_END - GLAD_SUMMON_SPAWN);
        DrawHandArt(&aG, static_cast<float>(theBoard->GridToPixelX(aSummon.mCol, aSummon.mRow) + 40),
            static_cast<float>(theBoard->GridToPixelY(aSummon.mCol, aSummon.mRow) + 92), aRise, false);
    }
    // flying vases
    for (const GladVase& aVase : gGladVases)
    {
        float t = aVase.mAge / static_cast<float>(GLAD_VASE_TICKS);
        float aToX = static_cast<float>(theBoard->GridToPixelX(aVase.mCol, aVase.mRow) - 5);
        float aToY = static_cast<float>(theBoard->GridToPixelY(aVase.mCol, aVase.mRow) - 15);
        float x = aVase.mFromX + (aToX - aVase.mFromX) * t;
        float y = aVase.mFromY + (aToY - aVase.mFromY) * t - sinf(t * 3.14159f) * 160.0f;
        if (IMAGE_SCARY_POT)
            aG.DrawImageCel(IMAGE_SCARY_POT, static_cast<int>(x), static_cast<int>(y), 0, 0);
    }
    // the health bar
    Zombie* aBoss = FindBoss(theBoard);
    if (aBoss == nullptr || aBoss->IsDeadOrDying())
        return;
    aG.mTransX += LawnCam();   // v4.80: the bar stays at the top of the screen
    aG.mTransY += LawnCamY();
    int aBarX = 250, aBarY = 8, aBarW = 300;
    aG.SetColor(Color(0, 0, 0, 200));
    aG.FillRect(aBarX - 2, aBarY - 2, aBarW + 4, 18);
    aG.SetColor(Color(70, 20, 20));
    aG.FillRect(aBarX, aBarY, aBarW, 14);
    aG.SetColor(gGladRoar > 0 ? Color(255, 60, 40) : Color(200, 40, 40));
    aG.FillRect(aBarX, aBarY, aBarW * std::max(0, aBoss->mBodyHealth) / GladMaxHP(), 14);
    aG.SetColor(Color(255, 255, 255, 160));
    aG.FillRect(aBarX + aBarW / 2, aBarY, 1, 14);   // the half-way mark
    const char* aName = aBoss->mGladAction == ACT_AWAY ? "GIGA-GLADIANTUAR (his army attacks!)" : "GIGA-GLADIANTUAR";
    PvzpDrawString(&aG, aName, 400, aBarY + 30, FONT_BRIANNETOD16, Color(255, 230, 200), DS_ALIGN_CENTER);
}

void Gladiantuar_DrawIcon(Graphics* g, int x, int y)
{
    // day grass with a roof stripe down the middle and a red-eyed giant with a pole
    g->SetColor(Color(90, 170, 60));
    g->FillRect(x + 2, y + 2, 52, 54);
    g->SetColor(Color(150, 75, 55));
    g->FillRect(x + 20, y + 2, 14, 54);
    g->SetColor(Color(120, 55, 40));
    for (int k = 0; k < 4; k++)
        g->FillRect(x + 20, y + 8 + k * 13, 14, 2);
    FillOval(g, x + 38.0f, y + 32.0f, 12.0f, 18.0f, Color(120, 130, 110));   // body
    FillOval(g, x + 38.0f, y + 14.0f, 8.0f, 7.0f, Color(150, 160, 135));    // head
    g->SetColor(Color(255, 40, 30));
    g->FillRect(x + 34, y + 12, 3, 3);
    g->FillRect(x + 40, y + 12, 3, 3);
    g->SetColor(Color(110, 80, 50));
    g->FillRect(x + 48, y + 6, 4, 46);   // the pole
}

// ---- v2.92: the plain Gladiantuar (Gargantuar's Feast) ------------------------------------
static const int GLAD_PLAIN_HP = 3000;
static const int GLAD_PLAIN_HELMET = 3000;
static const int GLAD_PLAIN_CRATER_TICKS = 9000;   // the crater his axe leaves (a Doom-shroom's lasts 18000)

bool Gladiantuar_IsPlain(const Zombie* theZombie)
{
    return theZombie != nullptr && theZombie->mGladiantuar == GLAD_PLAIN;
}

void Gladiantuar_MakePlain(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mGladiantuar = GLAD_PLAIN;
    theZombie->mGladPhase = 0;
    theZombie->mGladAction = 0;
    theZombie->mGladTimer = 0;
    theZombie->mGladCount = GLAD_PLAIN_HELMET;   // the helmet
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = GLAD_PLAIN_HP;
    theZombie->mHasObject = false;   // no Imp to throw
    theZombie->ReanimShowPrefix("Zombie_imp", RENDER_GROUP_HIDDEN);
    theZombie->ReanimShowTrack("Zombie_gargantuar_whiterope", RENDER_GROUP_HIDDEN);
}

bool Gladiantuar_PlainSmash(Zombie* theZombie, Plant* thePlant)
{
    if (!Gladiantuar_IsPlain(theZombie) || thePlant == nullptr || theZombie->mBoard == nullptr)
        return false;
    Board* aBoard = theZombie->mBoard;
    int aCol = thePlant->mPlantCol, aRow = thePlant->mRow;
    for (int dy = -1; dy <= 1; dy++)
        for (int dx = -1; dx <= 1; dx++)
        {
            int c = aCol + dx, r = aRow + dy;
            if (c < 0 || c >= LawnCols() || r < 0 || r >= LawnRows())
                continue;
            theZombie->SquishAllInSquare(c, r, ZombieAttackType::ATTACKTYPE_CHEW);
        }
    // a crater in the middle (not on water or where something already stands in the ground)
    if (!JuggerNut_Shields(thePlant) && aBoard->mPlantRow[aRow] != PlantRowType::PLANTROW_POOL && aBoard->GetCraterAt(aCol, aRow) == nullptr &&
        aBoard->GetGraveStoneAt(aCol, aRow) == nullptr)
    {
        if (GridItem* aCrater = aBoard->AddACrater(aCol, aRow))
            aCrater->mGridItemCounter = GLAD_PLAIN_CRATER_TICKS;
    }
    aBoard->ShakeBoard(3, -4);
    return true;
}

bool Gladiantuar_MagnetCanSteal(Zombie* theZombie)
{
    return Gladiantuar_IsPlain(theZombie) && theZombie->mGladCount > 0 && !theZombie->IsDeadOrDying();
}

bool Gladiantuar_MagnetSteal(Zombie* theZombie)
{
    if (!Gladiantuar_MagnetCanSteal(theZombie))
        return false;
    theZombie->mGladCount = 0;   // half his health gone
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);
    return true;
}

// Bubba's art for him (v2.92): his body without the helmet, and the helmet in 3 stages as it wears down
static const float GLAD_PLAIN_ART_SCALE = 0.85f;
static const float GLAD_PLAIN_HELMET_X = 44.0f, GLAD_PLAIN_HELMET_Y = -16.0f, GLAD_PLAIN_HELMET_SCALE = 0.78f;   // in the body picture's pixels
bool Gladiantuar_DrawPlain(Zombie* theZombie, Graphics* g)
{
    Image* aImage = ModArt_Get("gladiantuar_plain_body");
    if (aImage == nullptr)
        return false;   // falls back to the tinted Gargantuar
    float aS = GLAD_PLAIN_ART_SCALE;
    float aW = aImage->GetWidth() * aS, aH = aImage->GetHeight() * aS;
    float x = 45.0f - aW / 2.0f;
    float y = 122.0f - aH - theZombie->mAltitude;
    float aTilt = 0.0f;
    int aAlpha = 255;
    Reanimation* aBody = theZombie->mApp->ReanimationTryToGet(theZombie->mBodyReanimID);
    if (theZombie->IsDeadOrDying())
    {
        float aDone = aBody ? std::clamp(aBody->mAnimTime, 0.0f, 1.0f) : 1.0f;
        x += aDone * 30.0f;
        y += aDone * 20.0f;
        aAlpha = static_cast<int>(255 * (1.0f - aDone));
    }
    else if (theZombie->mZombiePhase == ZombiePhase::PHASE_GARGANTUAR_SMASHING && aBody)
    {
        // lifts the axe (leans back and up), then brings it down at 0.64 like the Gargantuar's smash
        float t = aBody->mAnimTime;
        aTilt = t < 0.55f ? t / 0.55f : std::max(0.0f, 1.0f - (t - 0.55f) / 0.1f);
        x += aTilt * 8.0f;
        y -= aTilt * 14.0f;
    }
    else if (!theZombie->IsImmobilizied())
        y += std::abs(sinf(theZombie->mZombieAge * 0.06f)) * -3.0f;   // a heavy step
    Graphics aG(*g);
    aG.SetColorizeImages(aAlpha < 255);
    aG.SetColor(Color(255, 255, 255, aAlpha));
    Rect aDest(static_cast<int>(x), static_cast<int>(y), static_cast<int>(aW), static_cast<int>(aH));
    Rect aSrc(0, 0, aImage->GetWidth(), aImage->GetHeight());
    aG.DrawImage(aImage, aDest, aSrc);
    Image* aHelmet = nullptr;
    Rect aHelmetDest;
    if (theZombie->mGladCount > 0)
    {
        int aStage = theZombie->mGladCount > GLAD_PLAIN_HELMET * 2 / 3 ? 1 : theZombie->mGladCount > GLAD_PLAIN_HELMET / 3 ? 2 : 3;
        aHelmet = ModArt_Get(aStage == 1 ? "gladiantuar_helmet_1" : aStage == 2 ? "gladiantuar_helmet_2" : "gladiantuar_helmet_3");
        if (aHelmet)
        {
            float aHS = aS * GLAD_PLAIN_HELMET_SCALE;
            aHelmetDest = Rect(static_cast<int>(x + GLAD_PLAIN_HELMET_X * aS), static_cast<int>(y + GLAD_PLAIN_HELMET_Y * aS),
                static_cast<int>(aHelmet->GetWidth() * aHS), static_cast<int>(aHelmet->GetHeight() * aHS));
            aG.DrawImage(aHelmet, aHelmetDest, Rect(0, 0, aHelmet->GetWidth(), aHelmet->GetHeight()));
        }
    }
    if (aAlpha < 255 || theZombie->mJustGotShotCounter <= 0)
        return true;
    aG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
    aG.SetColorizeImages(true);
    aG.SetColor(Color(255, 255, 255, theZombie->mJustGotShotCounter * 4));
    aG.DrawImage(aImage, aDest, aSrc);
    if (aHelmet)
        aG.DrawImage(aHelmet, aHelmetDest, Rect(0, 0, aHelmet->GetWidth(), aHelmet->GetHeight()));
    return true;
}

// v2.93: the plain Gladiantuar with his helmet on, fitted in a theSize box (Sandbox bar, I, Zombie packets)
void Gladiantuar_DrawPlainPortrait(Graphics* g, int x, int y, int theSize)
{
    Image* aBody = ModArt_Get("gladiantuar_plain_body");
    Image* aHelmet = ModArt_Get("gladiantuar_helmet_1");
    if (aBody == nullptr)
        return;
    float aTop = aHelmet ? GLAD_PLAIN_HELMET_Y : 0.0f;   // the helmet sticks out above his head
    float aFullH = aBody->GetHeight() - aTop;
    float aScale = std::min(theSize / static_cast<float>(aBody->GetWidth()), theSize / aFullH);
    float aX = x + (theSize - aBody->GetWidth() * aScale) / 2.0f;
    float aY = y + theSize - aFullH * aScale - aTop * aScale;
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    aG.DrawImage(aBody, Rect(static_cast<int>(aX), static_cast<int>(aY), static_cast<int>(aBody->GetWidth() * aScale), static_cast<int>(aBody->GetHeight() * aScale)),
        Rect(0, 0, aBody->GetWidth(), aBody->GetHeight()));
    if (aHelmet)
    {
        float aHS = aScale * GLAD_PLAIN_HELMET_SCALE;
        aG.DrawImage(aHelmet, Rect(static_cast<int>(aX + GLAD_PLAIN_HELMET_X * aScale), static_cast<int>(aY + GLAD_PLAIN_HELMET_Y * aScale),
            static_cast<int>(aHelmet->GetWidth() * aHS), static_cast<int>(aHelmet->GetHeight() * aHS)), Rect(0, 0, aHelmet->GetWidth(), aHelmet->GetHeight()));
    }
}
