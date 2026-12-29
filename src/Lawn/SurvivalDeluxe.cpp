// PvZ 1.5 (v3.03): Survival Endless Deluxe. See SurvivalDeluxe.h.
#include "ArmorTitans.h"   // PvZ 1.5 (v5.67)
#include "SurvivalDeluxe.h"
#include "ArmorPumpkin.h"   // PvZ 1.5 (v5.96)
#include "GatlingTurret.h"
#include "JuggerNut.h"
#include "Primal.h"   // v3.10: Earth Pad
#include "Board.h"
#include "Challenge.h"
#include "Plant.h"
#include "Zombie.h"
#include "GridItem.h"
#include "LawnMower.h"
#include "Cheats.h"
#include "Football.h"
#include "Gladiantuar.h"
#include "Zombotany3.h"
#include "CustomMaps.h"
#include "../LawnApp.h"
#include "../GameConstants.h"
#include "System/PlayerInfo.h"
#include "misc/MTRand.h"
#include <algorithm>
#include <vector>

static bool gSDActive = false;
static int gSDVersion = SD_VERSION_NORMAL;
static int gSDWorld = SD_WORLD_DAY;

static LawnApp* App() { return static_cast<LawnApp*>(gSexyAppBase); }

bool SurvivalDeluxe_Active()
{
    LawnApp* aApp = App();
    return gSDActive && aApp && aApp->mGameMode == GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_3;
}

bool SurvivalDeluxe_Rules()
{
    return SurvivalDeluxe_Active() || Cheats_SandboxDeluxePlanting() || CustomMaps_DeluxeRules();
}

void SurvivalDeluxe_ClearFlag()
{
    gSDActive = false;
}

bool SurvivalDeluxe_Open(LawnApp* theApp)
{
    return theApp->HasBeatenChallenge(GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_5);   // beat Roof survival
}

static const int* VersionWorlds(int theVersion, int& theCount)
{
    static const int kNormal[] = { SD_WORLD_DAY, SD_WORLD_NIGHT, SD_WORLD_POOL, SD_WORLD_FOG, SD_WORLD_ROOF, SD_WORLD_BLIZZARD };
    static const int k5Lanes[] = { SD_WORLD_DAY, SD_WORLD_NIGHT, SD_WORLD_ROOF, SD_WORLD_BLIZZARD };
    static const int k6Lanes[] = { SD_WORLD_FOG, SD_WORLD_POOL };
    if (theVersion == SD_VERSION_5_LANES)
    {
        theCount = 4;
        return k5Lanes;
    }
    if (theVersion == SD_VERSION_6_LANES)
    {
        theCount = 2;
        return k6Lanes;
    }
    theCount = 6;
    return kNormal;
}

static int RandomWorld(int theNotThis)
{
    int aCount = 0;
    const int* aWorlds = VersionWorlds(gSDVersion, aCount);
    int aWorld = aWorlds[Sexy::Rand(aCount)];
    if (aWorld == theNotThis)
        aWorld = aWorlds[Sexy::Rand(aCount)];   // a new world more often than not (Bubba: "every round it changes")
    if (aWorld == theNotThis && aCount > 1)
        aWorld = aWorlds[Sexy::Rand(aCount)];
    return aWorld;
}

void SurvivalDeluxe_Start(LawnApp* theApp, int theVersion)
{
    Cheats_ClearModeVariants();
    gSDActive = true;
    gSDVersion = std::clamp(theVersion, 0, NUM_SD_VERSIONS - 1);
    gSDWorld = RandomWorld(-1);   // the first round's world (a saved game puts its own back)
    theApp->PreNewGame(GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_3, true);
}

int SurvivalDeluxe_Version()
{
    return gSDVersion;
}

const char* SurvivalDeluxe_VersionName(int theVersion)
{
    static const char* kNames[] = { "Normal", "5 Lanes", "6 Lanes" };
    return kNames[std::clamp(theVersion, 0, NUM_SD_VERSIONS - 1)];
}

const char* SurvivalDeluxe_SaveTag()
{
    static const char* kTags[] = { "_sdeluxe0", "_sdeluxe1", "_sdeluxe2" };
    return SurvivalDeluxe_Active() ? kTags[gSDVersion] : "";
}

const char* SurvivalDeluxe_Name()
{
    if (!SurvivalDeluxe_Active())
        return nullptr;
    static const char* kNames[NUM_SD_VERSIONS][NUM_SD_WORLDS] = {
        { "Endless Deluxe: Day", "Endless Deluxe: Night", "Endless Deluxe: Pool", "Endless Deluxe: Fog", "Endless Deluxe: Roof", "Endless Deluxe: Blizzard" },
        { "Endless Deluxe 5: Day", "Endless Deluxe 5: Night", "Endless Deluxe 5: Pool", "Endless Deluxe 5: Fog", "Endless Deluxe 5: Roof", "Endless Deluxe 5: Blizzard" },
        { "Endless Deluxe 6: Day", "Endless Deluxe 6: Night", "Endless Deluxe 6: Pool", "Endless Deluxe 6: Fog", "Endless Deluxe 6: Roof", "Endless Deluxe 6: Blizzard" },
    };
    return kNames[gSDVersion][std::clamp(gSDWorld, 0, NUM_SD_WORLDS - 1)];
}

static BackgroundType WorldBackground(int theWorld)
{
    switch (theWorld)
    {
    case SD_WORLD_NIGHT: return BackgroundType::BACKGROUND_2_NIGHT;
    case SD_WORLD_POOL:  return BackgroundType::BACKGROUND_3_POOL;
    case SD_WORLD_FOG:   return BackgroundType::BACKGROUND_4_FOG;
    case SD_WORLD_ROOF:
    case SD_WORLD_BLIZZARD: return BackgroundType::BACKGROUND_5_ROOF;
    default:             return BackgroundType::BACKGROUND_1_DAY;
    }
}

int SurvivalDeluxe_Background()
{
    return SurvivalDeluxe_Active() ? static_cast<int>(WorldBackground(gSDWorld)) : -1;
}

bool SurvivalDeluxe_Blizzard()
{
    return SurvivalDeluxe_Active() && gSDWorld == SD_WORLD_BLIZZARD;
}

int SurvivalDeluxe_SavedWorld()
{
    return SurvivalDeluxe_Active() ? gSDWorld : -1;
}

void SurvivalDeluxe_LoadedWorld(int theWorld)
{
    if (SurvivalDeluxe_Active() && theWorld >= 0 && theWorld < NUM_SD_WORLDS)
        gSDWorld = theWorld;
}

// ---- zombies -----------------------------------------------------------------------------------------------------
void SurvivalDeluxe_PickZombies(Board* theBoard)
{
    if (!SurvivalDeluxe_Active())
        return;
    // v3.04 (Bubba: "make it not spawn early weird zombies ... make stuff out of survival kind of rare"): the zombies
    // the normal survival picked stay (round 1 is Basic, Conehead and Buckethead; each round adds a few more Survival
    // zombies). From round 4 the zombies Survival never has (Zombotany heads, the Zombie Yeti) can join, rarely.
    if (theBoard->mChallenge->mSurvivalStage < 3)
        return;
    for (int i = 0; i < ZombieType::NUM_ZOMBIE_TYPES; i++)
    {
        ZombieType aType = static_cast<ZombieType>(i);
        if (theBoard->mZombieAllowed[i] || !(Zombie::IsZombotany(aType) || aType == ZombieType::ZOMBIE_YETI))
            continue;
        if (Sexy::Rand(100) < 12)
            theBoard->mZombieAllowed[i] = true;
    }
}

void SurvivalDeluxe_OnZombieInit(Zombie* theZombie)
{
    if (!SurvivalDeluxe_Active() || theZombie->mBoard == nullptr || Football_RandomSuppressed() ||
        theZombie->mFootball != FB_NONE || theZombie->mZombotany3 != ZT3_NONE || theZombie->mRally != 0)
        return;
    if (theZombie->mBoard->mChallenge->mSurvivalStage < 2)
        return;   // v3.04: the first two rounds are plain Survival zombies
    int aRoll = Sexy::Rand(100);   // v3.04: the mod's zombies are rare
    switch (theZombie->mZombieType)
    {
    case ZombieType::ZOMBIE_FLAG:
        if (aRoll < 8)
            Cheats_MakeRally(theZombie);
        break;
    case ZombieType::ZOMBIE_FOOTBALL:
        if (aRoll < 8)
            Football_Make(theZombie, FB_ALLSTAR);
        else if (aRoll < 12)
            Football_Make(theZombie, FB_GIGA);
        else if (aRoll < 16)
            Football_Make(theZombie, FB_BLITZER);
        break;
    case ZombieType::ZOMBIE_IMP:
        if (aRoll < 6)
            Football_Make(theZombie, FB_ALLSTAR_IMP);
        else if (aRoll < 10)
            Football_Make(theZombie, FB_BLITZER_IMP);
        else if (aRoll < 16)
            Zombotany3_Make(theZombie, ZT3_PUFF);
        break;
    case ZombieType::ZOMBIE_GARGANTUAR:
        if (aRoll < 6)
            Gladiantuar_MakePlain(theZombie);
        else if (aRoll < 12)
            Football_Make(theZombie, FB_GARG);
        break;
    case ZombieType::ZOMBIE_PEA_HEAD:
        if (aRoll < 12)
            Zombotany3_Make(theZombie, ZT3_UMBRELLA);
        break;
    default:
        break;
    }
}

// ---- between rounds ----------------------------------------------------------------------------------------------
namespace
{
struct SavedPlant
{
    SeedType mSeed;
    SeedType mImitater;
    int mCol;
    int mRow;
    int mHealth;
    bool mAwake;   // v3.06: woken by a Coffee Bean, stays awake on every world
    // v3.84 (Bubba: his Scylla Leviathan was gone on the next world): what she was fed and fused with comes along too
    int mMaxHealth = 0;
    int mGigaLily = 0, mGigaShroom = 0, mGigaCattail = 0, mScyllaFuse = 0, mKraken = 0, mElecShots = 0, mMoonBathSuns = 0;
    bool mLeafMask = false;
    int mChardLeaves = 3;   // v4.39
    int mBlovers = 2, mBlowRest = 0;   // v4.94
    int mPultColor = 0;     // v4.55
    int mZaptails = 1;      // v4.65
    int mBowlNext = 0;      // v4.66
    int mRustTicks = 0, mGrabWait = 0, mCopperHealth = 0;   // v5.11
    int mTankHeads[16] = {};   // v5.25
};

static bool IsCattailLike(SeedType theSeed)
{
    return theSeed == SeedType::SEED_CATTAIL || theSeed == SeedType::SEED_ELECTRIC_CATTAIL || theSeed == SeedType::SEED_GIGA_CATTAIL || theSeed == SeedType::SEED_SCYLLA;
}

static void RestoreExtras(Plant* thePlant, const SavedPlant& theSaved)
{
    thePlant->mGigaLily = theSaved.mGigaLily;
    thePlant->mGigaShroom = theSaved.mGigaShroom;
    thePlant->mGigaCattail = theSaved.mGigaCattail;
    thePlant->mScyllaFuse = theSaved.mScyllaFuse;
    thePlant->mKraken = theSaved.mKraken;
    thePlant->mElecShots = theSaved.mElecShots;
    thePlant->mMoonBathSuns = theSaved.mMoonBathSuns;
    thePlant->mLeafMask = theSaved.mLeafMask;
    thePlant->mChardLeaves = theSaved.mChardLeaves;   // v4.39
    thePlant->mBlovers = theSaved.mBlovers;           // v4.94
    thePlant->mBlowRest = theSaved.mBlowRest;
    thePlant->mPultColor = theSaved.mPultColor;       // v4.55
    thePlant->mZaptails = theSaved.mZaptails;         // v4.65
    thePlant->mBowlNext = theSaved.mBowlNext;         // v4.66
    thePlant->mRustTicks = theSaved.mRustTicks;       // v5.11
    thePlant->mGrabWait = theSaved.mGrabWait;
    std::copy(std::begin(theSaved.mTankHeads), std::end(theSaved.mTankHeads), thePlant->mTankHeads);   // v5.25
    thePlant->mCopperHealth = theSaved.mCopperHealth; // v5.18
    if (theSaved.mKraken || theSaved.mGigaLily || theSaved.mGigaShroom || theSaved.mGigaCattail || theSaved.mCopperHealth)
        thePlant->mPlantMaxHealth = std::max(1, theSaved.mMaxHealth);   // fed health (or a Kraken-shroom's 300)
}
}

static int Refund(const SavedPlant& thePlant)
{
    if (thePlant.mSeed == SeedType::SEED_FLOWERPOT || thePlant.mSeed == SeedType::SEED_LILYPAD)
        return 0;   // the roof and the water hand them out free
    return Plant::GetCost(thePlant.mSeed, thePlant.mImitater) * std::max(thePlant.mZaptails, 1);   // (v4.65: each Zaptail)
}

// The squares a plant covers (a Cob Cannon has two)
static int Width(SeedType theSeed)
{
    return theSeed == SeedType::SEED_COBCANNON || Titan_IsSeed(theSeed) ? 2 : 1;
}

static bool AddBases(Board* theBoard, const SavedPlant& thePlant, std::vector<Plant*>& theAdded)
{
    for (int i = 0; i < Width(thePlant.mSeed); i++)
    {
        int aCol = thePlant.mCol + i;
        if (aCol >= MAX_GRID_SIZE_X)
            return false;
        if (theBoard->mGridSquareType[aCol][thePlant.mRow] == GridSquareType::GRIDSQUARE_POOL)
        {
            if (theBoard->GetTopPlantAt(aCol, thePlant.mRow, PlantPriority::TOPPLANT_ONLY_UNDER_PLANT) == nullptr)
                theAdded.push_back(theBoard->NewPlant(aCol, thePlant.mRow, SeedType::SEED_LILYPAD));   // free
        }
        else if (theBoard->StageHasRoof())
        {
            if (theBoard->GetFlowerPotAt(aCol, thePlant.mRow) == nullptr &&
                !Primal_Is(theBoard->GetTopPlantAt(aCol, thePlant.mRow, PlantPriority::TOPPLANT_ONLY_UNDER_PLANT), SeedType::SEED_EARTH_PAD))   // v3.10: an Earth Pad holds it
                theAdded.push_back(theBoard->NewPlant(aCol, thePlant.mRow, SeedType::SEED_FLOWERPOT));   // free
        }
    }
    return true;
}

static bool Replant(Board* theBoard, const SavedPlant& thePlant)
{
    SeedType aSeed = thePlant.mSeed;
    int aCol = thePlant.mCol, aRow = thePlant.mRow;
    if (aCol < 0 || aCol >= MAX_GRID_SIZE_X || aRow < 0 || aRow >= MAX_GRID_SIZE_Y || theBoard->mPlantRow[aRow] == PlantRowType::PLANTROW_DIRT)
        return false;
    if (aSeed == SeedType::SEED_GRAVEBUSTER)
        return false;   // the graves are gone
    if (aSeed == SeedType::SEED_FLOWERPOT || aSeed == SeedType::SEED_LILYPAD || aSeed == SeedType::SEED_EARTH_PAD || aSeed == SeedType::SEED_WATER_POT || aSeed == SeedType::SEED_METAL_POT || aSeed == SeedType::SEED_GLUE_LILY)
    {
        // v3.06: a pot you put down stays on land (and is never refunded: the roof gives them free)
        if (theBoard->CanPlantAt(aCol, aRow, aSeed) == PlantingReason::PLANTING_OK)
            theBoard->NewPlant(aCol, aRow, aSeed, thePlant.mImitater);
        return true;
    }
    bool aWater = theBoard->mGridSquareType[aCol][aRow] == GridSquareType::GRIDSQUARE_POOL;
    if (aSeed == SeedType::SEED_TANGLEKELP || aSeed == SeedType::SEED_SEASHROOM)
    {
        if (!aWater || theBoard->CanPlantAt(aCol, aRow, aSeed) != PlantingReason::PLANTING_OK)
            return false;
        Plant* aWater = theBoard->NewPlant(aCol, aRow, aSeed, thePlant.mImitater);
        aWater->mPlantHealth = std::max(1, std::min(thePlant.mHealth, aWater->mPlantMaxHealth));
        aWater->mCoffeeAwake = thePlant.mAwake;
        if (thePlant.mAwake && aWater->mIsAsleep)
            aWater->SetSleeping(false);   // a Sea-shroom
        return true;
    }
    if (IsCattailLike(aSeed) && !aWater)
    {
        // a Cattail needs its Lily Pad. v3.84: planting one in a Water Pot used up the Lily Pad in it, so on land she
        // used to be refunded (Bubba's vanished Scylla Leviathan); put a free Lily Pad back in the Water Pot instead.
        Plant* aPot = theBoard->GetFlowerPotAt(aCol, aRow);
        if (!Primal_Is(aPot, SeedType::SEED_WATER_POT))
            return false;
        if (theBoard->CanPlantAt(aCol, aRow, SeedType::SEED_LILYPAD) == PlantingReason::PLANTING_OK)
            theBoard->NewPlant(aCol, aRow, SeedType::SEED_LILYPAD);   // free
        if (theBoard->CanPlantAt(aCol, aRow, aSeed) != PlantingReason::PLANTING_OK)
            return false;
    }
    std::vector<Plant*> aBases;
    if (aSeed != SeedType::SEED_COCOON_SHROOM && !AddBases(theBoard, thePlant, aBases))   // (v4.77: he needs no free Lily Pad or Flower Pot)
        return false;
    // An upgrade (Gatling Pea, Cattail, Cob Cannon...) comes back as itself, without its plant under it
    if (!Plant::IsUpgrade(aSeed) && theBoard->CanPlantAt(aCol, aRow, aSeed) != PlantingReason::PLANTING_OK)
    {
        for (Plant* aBase : aBases)
            aBase->Die();
        return false;
    }
    Plant* aPlant = theBoard->NewPlant(aCol, aRow, aSeed, thePlant.mImitater);
    if (aPlant)
    {
        aPlant->mPlantHealth = std::max(1, std::min(thePlant.mHealth, aPlant->mPlantMaxHealth));
        RestoreExtras(aPlant, thePlant);
        aPlant->mPlantHealth = std::max(1, std::min(thePlant.mHealth, aPlant->mPlantMaxHealth));
        JuggerNut_SyncHealth(aPlant);   // v5.28
        if (aSeed != SeedType::SEED_COCOON_SHROOM || thePlant.mAwake)   // v4.79: else Cocoon_Setup has set it
            aPlant->mCoffeeAwake = thePlant.mAwake;
        if (thePlant.mAwake && aPlant->mIsAsleep)
            aPlant->SetSleeping(false);   // Bubba: a coffee'd plant is awake for the rest of the game
    }
    return true;
}

static int Order(Board* theBoard, const SavedPlant& thePlant)
{
    SeedType theSeed = thePlant.mSeed;
    bool aPot = theSeed == SeedType::SEED_FLOWERPOT || theSeed == SeedType::SEED_WATER_POT || theSeed == SeedType::SEED_METAL_POT || theSeed == SeedType::SEED_EARTH_PAD;
    bool aLily = theSeed == SeedType::SEED_LILYPAD || theSeed == SeedType::SEED_GLUE_LILY;
    if (aPot || aLily)
    {
        // v3.06: under the plant (v3.07: Lily Pads too). v3.84 (Bubba: Water Pots came back as plain pots): a Lily Pad in a
        // Water Pot could be put down first, which kept the Water Pot off its tile (and the roof then gave a plain pot).
        // On land the pot goes first and the Lily Pad in it; on water the Lily Pad first and a pot floats on it.
        bool aWater = thePlant.mCol >= 0 && thePlant.mCol < MAX_GRID_SIZE_X && thePlant.mRow >= 0 && thePlant.mRow < MAX_GRID_SIZE_Y &&
            theBoard->mGridSquareType[thePlant.mCol][thePlant.mRow] == GridSquareType::GRIDSQUARE_POOL;
        return aPot != aWater ? -2 : -1;
    }
    if (theSeed == SeedType::SEED_PUMPKINSHELL || ArmorPumpkin_IsSeed(theSeed) || ArmorTitans_IsSeed(theSeed))
        return 1;   // around the plant that's already back
    return 0;
}

void SurvivalDeluxe_NewRound(Board* theBoard)
{
    if (!SurvivalDeluxe_Active() || theBoard == nullptr)
        return;
    LawnApp* aApp = theBoard->mApp;
    bool aOld6 = theBoard->StageHas6Rows();

    // what's on the lawn now: the plants, Flower Pots and Lily Pads (any missing ones come back free where needed)
    std::vector<SavedPlant> aPlants;
    std::vector<Plant*> aOldPlants;
    for (Plant* aPlant : theBoard->mPlants)
    {
        if (aPlant->mDead)
            continue;
        aOldPlants.push_back(aPlant);
        SeedType aSeed = aPlant->mSeedType;
        if (Primal_BaseSeed(aPlant->mMegaFusion) == aSeed)
            aSeed = aPlant->mMegaFusion;   // v3.10: an Earth Pad (or a Primal plant) comes back as itself
        if (aPlant->mCocoon)
            aSeed = SeedType::SEED_COCOON_SHROOM;   // v4.77: adapts to the next world
        if (aSeed == SeedType::SEED_INSTANT_COFFEE ||   // v3.06: Flower Pots stay (on land); v3.07: Lily Pads too
            !aPlant->IsOnBoard())
            continue;
        SavedPlant aSaved = { aSeed, aPlant->mImitaterType, aPlant->mPlantCol, aPlant->mRow, aPlant->mPlantHealth, aPlant->mCoffeeAwake };
        if (aPlant->mCocoon && aPlant->mSeedType != SeedType::SEED_SEASHROOM)
            aSaved.mAwake = false;   // v4.79: awake because he's a cocoon, not from coffee: a Sea-shroom next, he sleeps by day
        aSaved.mMaxHealth = aPlant->mPlantMaxHealth;
        aSaved.mGigaLily = aPlant->mGigaLily;
        aSaved.mGigaShroom = aPlant->mGigaShroom;
        aSaved.mGigaCattail = aPlant->mGigaCattail;
        aSaved.mScyllaFuse = aPlant->mScyllaFuse;
        aSaved.mKraken = aPlant->mKraken;
        aSaved.mElecShots = aPlant->mElecShots;
        aSaved.mMoonBathSuns = aPlant->mMoonBathSuns;
        aSaved.mLeafMask = aPlant->mLeafMask;
        aSaved.mChardLeaves = aPlant->mChardLeaves;   // v4.39
        aSaved.mBlovers = aPlant->mBlovers;           // v4.94
        aSaved.mBlowRest = aPlant->mBlowRest;
        aSaved.mPultColor = aPlant->mPultColor;       // v4.55
        aSaved.mZaptails = aPlant->mZaptails;         // v4.65
        aSaved.mBowlNext = aPlant->mBowlNext;         // v4.66
        aSaved.mRustTicks = aPlant->mRustTicks;       // v5.11
        aSaved.mGrabWait = aPlant->mGrabWait;
        std::copy(std::begin(aPlant->mTankHeads), std::end(aPlant->mTankHeads), aSaved.mTankHeads);   // v5.25
        aSaved.mCopperHealth = aPlant->mCopperHealth;
        aPlants.push_back(aSaved);
    }
    bool aMower[MAX_GRID_SIZE_Y] = { false };
    std::vector<LawnMower*> aOldMowers;
    for (LawnMower* aLawnMower : theBoard->mLawnMowers)
    {
        if (aLawnMower->mDead)
            continue;
        aOldMowers.push_back(aLawnMower);
        if (aLawnMower->mRow >= 0 && aLawnMower->mRow < MAX_GRID_SIZE_Y && aLawnMower->mMowerState != LawnMowerState::MOWER_TRIGGERED)
            aMower[aLawnMower->mRow] = true;
    }

    for (Plant* aPlant : aOldPlants)
        aPlant->Die();
    for (LawnMower* aLawnMower : aOldMowers)
        aLawnMower->Die();
    std::vector<GridItem*> aOldItems;
    for (GridItem* aGridItem : theBoard->mGridItems)
    {
        if (!aGridItem->mDead && (aGridItem->mGridItemType == GridItemType::GRIDITEM_GRAVESTONE ||
            aGridItem->mGridItemType == GridItemType::GRIDITEM_CRATER || aGridItem->mGridItemType == GridItemType::GRIDITEM_LADDER ||
            aGridItem->mGridItemType == GridItemType::GRIDITEM_LOG || aGridItem->mGridItemType == GridItemType::GRIDITEM_SCARECROW))
            aOldItems.push_back(aGridItem);
    }
    for (GridItem* aGridItem : aOldItems)
        aGridItem->GridItemDie();

    // the new world
    gSDWorld = RandomWorld(gSDWorld);
    theBoard->SetLawnWorld(WorldBackground(gSDWorld));
    bool aNew6 = theBoard->StageHas6Rows();

    int aRefund = 0;
    std::vector<SavedPlant> aPlace;
    for (const SavedPlant& aPlant : aPlants)
    {
        if (aOld6 && !aNew6 && aPlant.mRow == 5)
        {
            aRefund += Refund(aPlant);   // Bubba: "from 6 to 5 you get your bottom lane refunded"
            continue;
        }
        aPlace.push_back(aPlant);
        if (!aOld6 && aNew6 && aPlant.mRow == 0)
        {
            SavedPlant aCopy = aPlant;   // Bubba: "from 5 to 6 your top lane is copied to your bottom lane"
            aCopy.mRow = 5;
            aCopy.mHealth = 1 << 30;     // a new plant, full health
            aPlace.push_back(aCopy);
        }
    }
    std::stable_sort(aPlace.begin(), aPlace.end(), [theBoard](const SavedPlant& a, const SavedPlant& b) { return Order(theBoard, a) < Order(theBoard, b); });
    for (const SavedPlant& aPlant : aPlace)
    {
        if (!Replant(theBoard, aPlant))
            aRefund += aPlant.mRow == 5 && !aOld6 ? 0 : Refund(aPlant);   // a plant that can't stay on this world (a copy gives nothing)
    }
    if (aRefund > 0)
        theBoard->AddSunMoney(aRefund);
    // v3.83 (Bubba: "all of my earth pads got replaced" by Lily Pads on the next world): a replanted Earth Pad is a Lily Pad
    // body that only gets its brown when the plant updates, and nothing updates while you pick plants for the new world.
    // Color every replanted plant now so they look like themselves at once.
    for (Plant* aPlant : theBoard->mPlants)
        if (!aPlant->mDead)
            aPlant->UpdateReanimColor();

    // the lawn mowers that were left (the new bottom lane gets one if the top lane had one)
    if (!theBoard->StageHasRoof() || aApp->mPlayerInfo->mPurchases[StoreItem::STORE_ITEM_ROOF_CLEANER])
    {
        for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
        {
            bool aHad = !aOld6 && aNew6 && aRow == 5 ? aMower[0] : aMower[aRow];
            if (!aHad || theBoard->mPlantRow[aRow] == PlantRowType::PLANTROW_DIRT)
                continue;
            LawnMower* aLawnMower = theBoard->mLawnMowers.DataArrayAlloc();
            aLawnMower->LawnMowerInitialize(aRow);
        }
    }

    // a Night round starts with its graves, like Night Endless
    if (theBoard->StageHasGraveStones())
    {
        MTRand aRNG(Sexy::Rand(1 << 30));
        theBoard->AddGraveStones(5, 1, aRNG);
        theBoard->AddGraveStones(6, 1, aRNG);
        theBoard->AddGraveStones(7, 2, aRNG);
        theBoard->AddGraveStones(8, 2, aRNG);
    }
}
