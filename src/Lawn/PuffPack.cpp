// PvZ 1.5 (v4.88, Bubba): the Puff-shroom Pack. See PuffPack.h. The price, spots and sizes are Claude's guesses.
#include "PuffPack.h"
#include "AutoBattle.h"
#include "Board.h"
#include "LightningReed.h"
#include "Plant.h"
#include "Primal.h"
#include "Versus.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../PvzpLib/Reanimator.h"
#include "System/PlayerInfo.h"
#include <algorithm>

static const int PACK_SLOT = 79;
static const uint32_t PACK_BIT = 1u << 30;
static const int STEP = 2;                 // px a tick, moving over for a new one
static const float PACK_SCALE = 0.76f;     // Bubba's pictures are bigger than the game's Puff-shroom, so they shrink a little
static const float SQUEEZE_STEP = 0.08f;

bool PuffPack_Owned(LawnApp* theApp)
{
    return theApp && theApp->mPlayerInfo && (static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[PACK_SLOT]) & PACK_BIT) != 0;
}

void PuffPack_Give(uint32_t* thePurchases)
{
    thePurchases[PACK_SLOT] |= PACK_BIT;
}

static bool IsTinySeed(SeedType theSeed)
{
    switch (theSeed)
    {
    case SeedType::SEED_PUFFSHROOM:
    case SeedType::SEED_SEASHROOM:
    case SeedType::SEED_PULT_SHROOM:
    case SeedType::SEED_SPORE_SHOOTER:
    case SeedType::SEED_UNROOTED_SHROOM:
    case SeedType::SEED_STAR_SHROOM:   // v4.87
        return true;
    default:
        return false;
    }
}

bool TinyShroom_Is(const Plant* thePlant)
{
    if (thePlant == nullptr)
        return false;
    if (thePlant->mSeedType == SeedType::SEED_IMITATER)
        return IsTinySeed(thePlant->mImitaterType);   // about to turn into one
    // a Primal-style plant is what mMegaFusion says (so a Mortar-shroom, a Puff-shroom underneath, isn't one)
    if (Primal_BaseSeed(thePlant->mMegaFusion) == thePlant->mSeedType)
        return IsTinySeed(thePlant->mMegaFusion);
    return IsTinySeed(thePlant->mSeedType);
}

bool PuffPack_IsMember(const Plant* thePlant)
{
    return TinyShroom_Is(thePlant) || (thePlant && (Zaptail_Is(thePlant) ||
        (thePlant->mSeedType == SeedType::SEED_IMITATER && thePlant->mImitaterType == SeedType::SEED_ZAPTAIL)));
}

std::vector<Plant*> PuffPack_Members(Board* theBoard, int theGridX, int theGridY)
{
    std::vector<Plant*> aPack;
    for (Plant* aPlant : theBoard->mPlants)
        if (!aPlant->mDead && !aPlant->mSandboxBowling && aPlant->mPlantCol == theGridX && aPlant->mRow == theGridY &&
            !aPlant->NotOnGround() && PuffPack_IsMember(aPlant))
            aPack.push_back(aPlant);
    return aPack;
}

int TinyShroom_Count(Board* theBoard, int theGridX, int theGridY)
{
    int aCount = 0;
    for (Plant* aPlant : PuffPack_Members(theBoard, theGridX, theGridY))
        aCount += TinyShroom_Is(aPlant) ? 1 : 0;
    return aCount;
}

bool PuffPack_HasRoom(Board* theBoard, int theGridX, int theGridY, SeedType theSeedType)
{
    LawnApp* aApp = theBoard->mApp;
    bool aZaptail = theSeedType == SeedType::SEED_ZAPTAIL;
    if (!(aZaptail || IsTinySeed(theSeedType)) || !PuffPack_Owned(aApp))
        return false;
    // not where the computer (or a friend who may not own it) plants too, nor in the Zen Garden or I, Zombie
    if (Versus_Active() || AutoBattle_Active() || Cheats_IsNotZen() || aApp->IsIZombieLevel() || aApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
        return false;
    std::vector<Plant*> aPack = PuffPack_Members(theBoard, theGridX, theGridY);
    if (aPack.empty() || static_cast<int>(aPack.size()) >= PUFF_PACK_MAX)
        return false;
    for (Plant* aPlant : aPack)
        if (aPlant->mSandboxHypno || aPlant->mOnBungeeState == PlantOnBungeeState::GETTING_GRABBED_BY_BUNGEE)
            return false;
    int aTiny = 0, aZaptails = 0;
    for (Plant* aPlant : aPack)
    {
        if (TinyShroom_Is(aPlant))
            aTiny++;
        else
            aZaptails += aPlant->mZaptails;
    }
    if (aZaptail && aTiny == 0)
        return false;   // Zaptails alone on a tile still stack to 5: Zaptail_StackTarget
    // v4.91 (Bubba): 3 in all, so 1 Zaptail with 1 or 2 tiny shrooms, or 2 Zaptails with 1
    return aTiny + aZaptails < PUFF_PACK_MAX;
}

bool PuffPack_ZaptailsFit(Board* theBoard, const Plant* theMoved, int theGridX, int theGridY)
{
    if (!Zaptail_Is(theMoved))
        return true;
    int aTiny = 0, aAll = theMoved->mZaptails;
    for (Plant* aPlant : PuffPack_Members(theBoard, theGridX, theGridY))
    {
        if (aPlant == theMoved)
            continue;
        aTiny += TinyShroom_Is(aPlant) ? 1 : 0;
        aAll += TinyShroom_Is(aPlant) ? 1 : aPlant->mZaptails;
    }
    return aTiny == 0 || aAll <= PUFF_PACK_MAX;
}

Plant* PuffPack_Nearest(Plant* thePlant, int x, int y)
{
    if (!PuffPack_IsMember(thePlant) || thePlant->mBoard == nullptr)
        return thePlant;
    Plant* aBest = thePlant;
    int aBestDist = 1 << 30;
    for (Plant* aPlant : PuffPack_Members(thePlant->mBoard, thePlant->mPlantCol, thePlant->mRow))
    {
        int dx = x - (aPlant->mX + 40), dy = y - (aPlant->mY + 58);   // about the middle of a Puff-shroom
        if (dx * dx + dy * dy < aBestDist)
        {
            aBestDist = dx * dx + dy * dy;
            aBest = aPlant;
        }
    }
    return aBest;
}

Plant* PuffPack_Sleeper(Plant* thePlant)
{
    if (!PuffPack_IsMember(thePlant) || thePlant->mBoard == nullptr)
        return thePlant;
    for (Plant* aPlant : PuffPack_Members(thePlant->mBoard, thePlant->mPlantCol, thePlant->mRow))
        if (aPlant->mIsAsleep && aPlant->mWakeUpCounter == 0 && aPlant->mOnBungeeState != PlantOnBungeeState::GETTING_GRABBED_BY_BUNGEE)
            return aPlant;
    return thePlant;
}

static void MoveSpot(Plant* thePlant, int theX, int theY)
{
    int dx = std::clamp(theX - thePlant->mPackX, -STEP, STEP), dy = std::clamp(theY - thePlant->mPackY, -STEP, STEP);
    if (dx == 0 && dy == 0)
        return;
    thePlant->mPackX += dx;
    thePlant->mPackY += dy;
    thePlant->mX += dx;
    thePlant->mY += dy;
    if (Reanimation* aSleep = thePlant->mApp->ReanimationTryToGet(thePlant->mSleepingReanimID))
        aSleep->SetPosition(aSleep->mOverlayMatrix.m02 + dx, aSleep->mOverlayMatrix.m12 + dy);   // its Zs
}

void PuffPack_ResetSpot(Plant* thePlant)
{
    thePlant->mPackX = 0;
    thePlant->mPackY = 0;
}

void PuffPack_Update(Board* theBoard)
{
    // the front (right) one comes first: it is the tile's normal plant, so zombies eat it first
    static const int kSpotX[PUFF_PACK_MAX][PUFF_PACK_MAX] = { { 0, 0, 0 }, { 18, -18, 0 }, { 21, -21, 0 } };
    static const int kSpotY[PUFF_PACK_MAX][PUFF_PACK_MAX] = { { 0, 0, 0 }, { 0, 0, 0 }, { -12, -12, 8 } };
    // v4.91: 2 Zaptails are one plant with a wide picture: they stand at the back, the tiny shroom in front of them
    static const int kPairX[2] = { -9, 18 }, kPairY[2] = { -10, 8 };
    const int aCols = LawnCols(), aRows = LawnRows();   // (a lawn can be up to 25 by 25)
    std::vector<int> aCount(aCols * aRows), aNext(aCols * aRows), aPair(aCols * aRows);
    auto aCounts = [&](Plant* p) {
        return !p->mDead && !p->mSandboxBowling && !p->NotOnGround() && p->mPlantCol >= 0 && p->mPlantCol < aCols &&
            p->mRow >= 0 && p->mRow < aRows && PuffPack_IsMember(p);
    };
    auto aTile = [&](Plant* p) { return p->mPlantCol + p->mRow * aCols; };
    for (Plant* aPlant : theBoard->mPlants)
        if (aCounts(aPlant))
        {
            aCount[aTile(aPlant)]++;
            if (Zaptail_Is(aPlant) && aPlant->mZaptails > 1)
                aPair[aTile(aPlant)] = 1;
        }
    for (Plant* aPlant : theBoard->mPlants)
    {
        if (!aCounts(aPlant))
            continue;
        int aSize = std::min(aCount[aTile(aPlant)], PUFF_PACK_MAX);
        int aSlot = std::min(aNext[aTile(aPlant)]++, PUFF_PACK_MAX - 1);
        if (aSize == 2 && aPair[aTile(aPlant)])
        {
            aSlot = TinyShroom_Is(aPlant) ? 1 : 0;
            MoveSpot(aPlant, kPairX[aSlot], kPairY[aSlot]);
        }
        else
            MoveSpot(aPlant, kSpotX[aSize - 1][aSlot], kSpotY[aSize - 1][aSlot]);
        aPlant->mPackSqueeze = aSize > 1 ? std::min(1.0f, aPlant->mPackSqueeze + SQUEEZE_STEP) : std::max(0.0f, aPlant->mPackSqueeze - SQUEEZE_STEP);
        aPlant->mPackSlot = aSize > 1 ? aSlot : 0;
        if (aSize > 1 || aPlant->mPackX != 0)
            aPlant->mRenderOrder = aPlant->CalcRenderOrder();
    }
}

float PuffPack_ArtScale(const Plant* thePlant)
{
    if (thePlant->mPackSqueeze <= 0.0f)
        return 1.0f;
    return 1.0f + (PACK_SCALE - 1.0f) * thePlant->mPackSqueeze;
}
