// PvZ 1.5 (v2.79): Vasebreaker and I, Zombie on other worlds. See PuzzleWorlds.h.
#include "PuzzleWorlds.h"
#include "Board.h"
#include "Challenge.h"
#include "Plant.h"
#include "Zombie.h"
#include "SeedPacket.h"
#include "Cheats.h"
#include "../LawnApp.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include <algorithm>
#include <cstdio>

static int gPuzzleWorld = PUZZLE_WORLD_NONE;
static bool gPuzzleIZombie = false;

// Vasebreaker 9 and I, Zombie 9 are the base game modes: single stage, the widest I, Zombie line (6 columns of
// plants) and 8 zombie packets. Both are already beaten when the worlds open, so a win never unlocks anything.
static constexpr GameMode kVaseMode = GameMode::GAMEMODE_SCARY_POTTER_9;
static constexpr GameMode kIZombieMode = GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_9;
static constexpr int IZOMBIE_COLUMNS = 6;

int PuzzleWorlds_RecordSlot(bool theIZombie, int theWorld)
{
    if (theWorld == PUZZLE_WORLD_POOL)
        return PUZZLE_WORLD_RECORD + 8 + (theIZombie ? 1 : 0);   // v2.80: 88, 89
    return PUZZLE_WORLD_RECORD + (theIZombie ? NUM_PUZZLE_WORLD_LEVELS : 0) + std::clamp(theWorld, 1, 4) - 1;
}

void PuzzleWorlds_Start(LawnApp* theApp, bool theIZombie, int theWorld)
{
    Cheats_ClearModeVariants();
    gPuzzleWorld = theWorld;
    gPuzzleIZombie = theIZombie;
    theApp->PreNewGame(theIZombie ? kIZombieMode : kVaseMode, true);   // its own save file, see PuzzleWorlds_SaveTag
}

void PuzzleWorlds_ClearFlag()
{
    gPuzzleWorld = PUZZLE_WORLD_NONE;
    gPuzzleIZombie = false;
}

int PuzzleWorlds_World()
{
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    if (aApp == nullptr || gPuzzleWorld == PUZZLE_WORLD_NONE)
        return PUZZLE_WORLD_NONE;
    if (aApp->mGameMode != (gPuzzleIZombie ? kIZombieMode : kVaseMode))
        return PUZZLE_WORLD_NONE;
    return gPuzzleWorld;
}

bool PuzzleWorlds_IZombie()
{
    return PuzzleWorlds_World() != PUZZLE_WORLD_NONE && gPuzzleIZombie;
}

// v2.80: Bubba asked for custom names. Two lines each for the buttons on Puzzle page 2.
static const char* kNames[2][NUM_PUZZLE_WORLDS][2] = {
    { {}, { "Sunny", "Smash" }, { "Foggy", "Pottery" }, { "Shingle", "Shatter" }, { "Snow Globe", "Smash" }, { "Splash", "and Smash" } },
    { {}, { "Lawn", "Raid" }, { "Lost in", "the Fog" }, { "Rooftop", "Rampage" }, { "Brain", "Freeze" }, { "Brains", "Overboard" } },
};

const char* PuzzleWorlds_LevelName(bool theIZombie, int theWorld, int theLine)
{
    if (theWorld <= PUZZLE_WORLD_NONE || theWorld >= NUM_PUZZLE_WORLDS)
        return "";
    return kNames[theIZombie ? 1 : 0][theWorld][theLine & 1];
}

const char* PuzzleWorlds_WorldName(int theWorld)
{
    static const char* kWorlds[] = { "", "Day", "Fog", "Roof", "Blizzard", "Pool" };
    return theWorld > PUZZLE_WORLD_NONE && theWorld < NUM_PUZZLE_WORLDS ? kWorlds[theWorld] : "";
}

int PuzzleWorlds_ScreenWorld(int theColumn)
{
    static const int kOrder[] = { PUZZLE_WORLD_DAY, PUZZLE_WORLD_POOL, PUZZLE_WORLD_FOG, PUZZLE_WORLD_ROOF, PUZZLE_WORLD_BLIZZARD };
    return theColumn >= 0 && theColumn < NUM_PUZZLE_WORLD_LEVELS ? kOrder[theColumn] : PUZZLE_WORLD_DAY;
}

const char* PuzzleWorlds_Name()
{
    static char aName[64];
    int aWorld = PuzzleWorlds_World();
    if (aWorld == PUZZLE_WORLD_NONE)
        return nullptr;
    std::snprintf(aName, sizeof(aName), "%s %s", PuzzleWorlds_LevelName(gPuzzleIZombie, aWorld, 0), PuzzleWorlds_LevelName(gPuzzleIZombie, aWorld, 1));
    return aName;
}

const char* PuzzleWorlds_SaveTag()
{
    static const char* kVase[] = { "", "_pwvday", "_pwvfog", "_pwvroof", "_pwvblizzard", "_pwvpool" };
    static const char* kIZombie[] = { "", "_pwzday", "_pwzfog", "_pwzroof", "_pwzblizzard", "_pwzpool" };
    int aWorld = PuzzleWorlds_World();
    if (aWorld == PUZZLE_WORLD_NONE)
        return "";
    return gPuzzleIZombie ? kIZombie[aWorld] : kVase[aWorld];
}

int PuzzleWorlds_Background()
{
    switch (PuzzleWorlds_World())
    {
    case PUZZLE_WORLD_DAY:      return static_cast<int>(BackgroundType::BACKGROUND_1_DAY);
    case PUZZLE_WORLD_POOL:     return static_cast<int>(BackgroundType::BACKGROUND_3_POOL);
    case PUZZLE_WORLD_FOG:      return static_cast<int>(BackgroundType::BACKGROUND_2_NIGHT);   // 5 lanes, fog added (like Plant-o-ween)
    case PUZZLE_WORLD_ROOF:
    case PUZZLE_WORLD_BLIZZARD: return static_cast<int>(BackgroundType::BACKGROUND_5_ROOF);
    default:                    return -1;
    }
}

bool PuzzleWorlds_Fog()
{
    return PuzzleWorlds_World() == PUZZLE_WORLD_FOG;
}

int PuzzleWorlds_LeftFogColumn()
{
    // Vasebreaker: the right 4 columns of vases. I, Zombie: most of the plants (and the zombie side) are hidden.
    return PuzzleWorlds_IZombie() ? 3 : 5;
}

bool PuzzleWorlds_Blizzard()
{
    return PuzzleWorlds_World() == PUZZLE_WORLD_BLIZZARD;
}

bool PuzzleWorlds_MushroomsAwake()
{
    int aWorld = PuzzleWorlds_World();
    return aWorld == PUZZLE_WORLD_DAY || aWorld == PUZZLE_WORLD_ROOF || aWorld == PUZZLE_WORLD_BLIZZARD || aWorld == PUZZLE_WORLD_POOL;
}

static bool RoofWorld()
{
    int aWorld = PuzzleWorlds_World();
    return aWorld == PUZZLE_WORLD_ROOF || aWorld == PUZZLE_WORLD_BLIZZARD;
}

bool PuzzleWorlds_Pool()
{
    return PuzzleWorlds_World() == PUZZLE_WORLD_POOL;
}

int PuzzleWorlds_IZombieBrains()
{
    return PuzzleWorlds_IZombie() && PuzzleWorlds_World() == PUZZLE_WORLD_POOL ? 6 : 5;
}

static bool WaterRow(Board* theBoard, int theRow)
{
    return theRow >= 0 && theRow < MAX_GRID_SIZE_Y && theBoard->mPlantRow[theRow] == PlantRowType::PLANTROW_POOL;
}

// v2.80: on the Pool, only zombies that can swim go in the water lanes (Bungees drop in from above, so they're fine)
bool PuzzleWorlds_ZombieBlockedAt(Board* theBoard, int theGridX, int theGridY, int theSeedType)
{
    (void)theGridX;
    if (!PuzzleWorlds_IZombie() || PuzzleWorlds_World() != PUZZLE_WORLD_POOL || !WaterRow(theBoard, theGridY))
        return false;
    SeedType aSeed = static_cast<SeedType>(theSeedType);
    if (aSeed == SEED_ZOMBIE_BUNGEE)
        return false;
    return !Zombie::ZombieTypeCanGoInPool(Challenge::IZombieSeedTypeToZombieType(aSeed));
}

bool PuzzleWorlds_NoPots()
{
    return RoofWorld() && !gPuzzleIZombie;   // the vases hand out plants, and there's nowhere to get a pot
}

bool PuzzleWorlds_NoStartPots()
{
    return RoofWorld();   // I, Zombie plants bring their own pot (PlacePlantAt)
}

// ---- Vasebreaker ----------------------------------------------------------------------------------------------

struct VaseGrid
{
    PvzpWeightedGridArray mGrid[MAX_GRID_SIZE_X * MAX_GRID_SIZE_Y];
    int mCount = 0;
    int Free() const
    {
        int aFree = 0;
        for (int i = 0; i < mCount; i++)
            if (mGrid[i].mWeight > 0)
                aFree++;
        return aFree;
    }
};

static void Vases(Challenge* theChallenge, VaseGrid& theGrid, ScaryPotType theType, ZombieType theZombie, SeedType theSeed, int theCount)
{
    theCount = std::min(theCount, theGrid.Free());   // never ask for more vases than there are squares
    if (theCount > 0)
        theChallenge->ScaryPotterPlacePot(theType, theZombie, theSeed, theCount, theGrid.mGrid, theGrid.mCount);
}
static void SeedVases(Challenge* c, VaseGrid& g, SeedType theSeed, int theCount) { Vases(c, g, SCARYPOT_SEED, ZOMBIE_INVALID, theSeed, theCount); }
static void ZombieVases(Challenge* c, VaseGrid& g, ZombieType theZombie, int theCount) { Vases(c, g, SCARYPOT_ZOMBIE, theZombie, SEED_NONE, theCount); }

// v2.82 (Bubba: some tiles were left empty): every square left over gets a vase, Peashooters and zombies in turn
static void FillVases(Challenge* theChallenge, VaseGrid& theGrid, ZombieType theZombie)
{
    for (bool aSeed = true; theGrid.Free() > 0; aSeed = !aSeed)
    {
        if (aSeed)
            SeedVases(theChallenge, theGrid, SEED_PEASHOOTER, 1);
        else
            ZombieVases(theChallenge, theGrid, theZombie, 1);
    }
}

bool PuzzleWorlds_Populate(Challenge* theChallenge)
{
    int aWorld = PuzzleWorlds_World();
    if (aWorld == PUZZLE_WORLD_NONE || gPuzzleIZombie)
        return false;

    VaseGrid aGrid;
    for (int aGridX = 0; aGridX < MAX_GRID_SIZE_X; aGridX++)
    {
        for (int aGridY = 0; aGridY < MAX_GRID_SIZE_Y - 1; aGridY++)   // 5 lanes, like the vanilla levels
        {
            aGrid.mGrid[aGrid.mCount].mX = aGridX;
            aGrid.mGrid[aGrid.mCount].mY = aGridY;
            aGrid.mGrid[aGrid.mCount].mWeight = 1;
            aGrid.mCount++;
        }
    }
    int aEmptyCols = aWorld == PUZZLE_WORLD_FOG ? 2 : 3;
    for (int aCol = 0; aCol < aEmptyCols; aCol++)
        theChallenge->ScaryPotterDontPlaceInCol(aCol, aGrid.mGrid, aGrid.mCount);

    if (aWorld == PUZZLE_WORLD_POOL)
    {
        // v2.80: 6 lanes. The land lanes are one grid, the water squares (a vase floating on each) a second one, where
        // only zombies that swim come out. v2.81 (Bubba): no Lily Pads to start with, they come out of vases.
        Board* aBoard = theChallenge->mBoard;
        VaseGrid aLand, aWater;
        for (int aGridX = 2; aGridX < MAX_GRID_SIZE_X; aGridX++)
        {
            for (int aGridY = 0; aGridY < MAX_GRID_SIZE_Y; aGridY++)
            {
                VaseGrid& aOne = WaterRow(aBoard, aGridY) ? aWater : aLand;
                aOne.mGrid[aOne.mCount].mX = aGridX;
                aOne.mGrid[aOne.mCount].mY = aGridY;
                aOne.mGrid[aOne.mCount].mWeight = 1;
                aOne.mCount++;
            }
        }
        // water: 14 squares
        SeedVases(theChallenge, aWater, SEED_LILYPAD, 4);
        SeedVases(theChallenge, aWater, SEED_PEASHOOTER, 2);
        SeedVases(theChallenge, aWater, SEED_THREEPEATER, 1);
        SeedVases(theChallenge, aWater, SEED_TANGLEKELP, 1);
        ZombieVases(theChallenge, aWater, ZOMBIE_NORMAL, 3);
        ZombieVases(theChallenge, aWater, ZOMBIE_TRAFFIC_CONE, 1);
        ZombieVases(theChallenge, aWater, ZOMBIE_PAIL, 1);
        ZombieVases(theChallenge, aWater, ZOMBIE_FOOTBALL, 1);   // v2.81: Football Zombies swim here
        FillVases(theChallenge, aWater, ZOMBIE_NORMAL);
        // land: 28 squares
        SeedVases(theChallenge, aLand, SEED_THREEPEATER, 2);
        SeedVases(theChallenge, aLand, SEED_REPEATER, 2);
        SeedVases(theChallenge, aLand, SEED_SNOWPEA, 2);
        SeedVases(theChallenge, aLand, SEED_WALLNUT, 2);
        SeedVases(theChallenge, aLand, SEED_SQUASH, 2);
        SeedVases(theChallenge, aLand, SEED_STARFRUIT, 1);
        SeedVases(theChallenge, aLand, SEED_LILYPAD, 2);
        ZombieVases(theChallenge, aLand, ZOMBIE_NORMAL, 5);
        ZombieVases(theChallenge, aLand, ZOMBIE_TRAFFIC_CONE, 3);
        ZombieVases(theChallenge, aLand, ZOMBIE_PAIL, 2);
        ZombieVases(theChallenge, aLand, ZOMBIE_POLEVAULTER, 2);
        ZombieVases(theChallenge, aLand, ZOMBIE_FOOTBALL, 1);
        FillVases(theChallenge, aLand, ZOMBIE_NORMAL);
        theChallenge->ScaryPotterChangePotType(GRIDITEM_STATE_SCARY_POT_LEAF, 3);
        return true;
    }

    switch (aWorld)
    {
    case PUZZLE_WORLD_DAY:   // 30 squares: day plants, 29 vases
        SeedVases(theChallenge, aGrid, SEED_PEASHOOTER, 4);
        SeedVases(theChallenge, aGrid, SEED_REPEATER, 3);
        SeedVases(theChallenge, aGrid, SEED_SNOWPEA, 3);
        SeedVases(theChallenge, aGrid, SEED_WALLNUT, 2);
        SeedVases(theChallenge, aGrid, SEED_SQUASH, 2);
        SeedVases(theChallenge, aGrid, SEED_CHOMPER, 2);
        SeedVases(theChallenge, aGrid, SEED_POTATOMINE, 2);
        ZombieVases(theChallenge, aGrid, ZOMBIE_NORMAL, 6);
        ZombieVases(theChallenge, aGrid, ZOMBIE_TRAFFIC_CONE, 2);
        ZombieVases(theChallenge, aGrid, ZOMBIE_PAIL, 1);
        ZombieVases(theChallenge, aGrid, ZOMBIE_POLEVAULTER, 1);
        ZombieVases(theChallenge, aGrid, ZOMBIE_FOOTBALL, 1);
        FillVases(theChallenge, aGrid, ZOMBIE_NORMAL);
        theChallenge->ScaryPotterChangePotType(GRIDITEM_STATE_SCARY_POT_LEAF, 3);
        break;
    case PUZZLE_WORLD_FOG:   // 35 squares, the right 4 columns in fog: Planterns and a Blover to see through it
        SeedVases(theChallenge, aGrid, SEED_PUFFSHROOM, 6);
        SeedVases(theChallenge, aGrid, SEED_FUMESHROOM, 3);
        SeedVases(theChallenge, aGrid, SEED_HYPNOSHROOM, 3);
        SeedVases(theChallenge, aGrid, SEED_SCAREDYSHROOM, 2);
        SeedVases(theChallenge, aGrid, SEED_SNOWPEA, 2);
        SeedVases(theChallenge, aGrid, SEED_PLANTERN, 2);
        SeedVases(theChallenge, aGrid, SEED_BLOVER, 1);
        ZombieVases(theChallenge, aGrid, ZOMBIE_NORMAL, 7);
        ZombieVases(theChallenge, aGrid, ZOMBIE_TRAFFIC_CONE, 3);
        ZombieVases(theChallenge, aGrid, ZOMBIE_PAIL, 2);
        ZombieVases(theChallenge, aGrid, ZOMBIE_DANCER, 1);
        ZombieVases(theChallenge, aGrid, ZOMBIE_JACK_IN_THE_BOX, 1);
        ZombieVases(theChallenge, aGrid, ZOMBIE_FOOTBALL, 1);
        FillVases(theChallenge, aGrid, ZOMBIE_NORMAL);
        theChallenge->ScaryPotterChangePotType(GRIDITEM_STATE_SCARY_POT_LEAF, 3);
        break;
    case PUZZLE_WORLD_ROOF:   // 30 squares: lobbers, no pots needed
        SeedVases(theChallenge, aGrid, SEED_CABBAGEPULT, 4);
        SeedVases(theChallenge, aGrid, SEED_KERNELPULT, 3);
        SeedVases(theChallenge, aGrid, SEED_MELONPULT, 2);
        SeedVases(theChallenge, aGrid, SEED_WALLNUT, 2);
        SeedVases(theChallenge, aGrid, SEED_SQUASH, 2);
        SeedVases(theChallenge, aGrid, SEED_UMBRELLA, 1);
        SeedVases(theChallenge, aGrid, SEED_JALAPENO, 1);
        ZombieVases(theChallenge, aGrid, ZOMBIE_NORMAL, 6);
        ZombieVases(theChallenge, aGrid, ZOMBIE_TRAFFIC_CONE, 2);
        ZombieVases(theChallenge, aGrid, ZOMBIE_PAIL, 2);
        ZombieVases(theChallenge, aGrid, ZOMBIE_LADDER, 1);
        ZombieVases(theChallenge, aGrid, ZOMBIE_POGO, 1);
        ZombieVases(theChallenge, aGrid, ZOMBIE_GARGANTUAR, 1);
        FillVases(theChallenge, aGrid, ZOMBIE_NORMAL);
        theChallenge->ScaryPotterChangePotType(GRIDITEM_STATE_SCARY_POT_LEAF, 2);
        break;
    case PUZZLE_WORLD_BLIZZARD:   // 30 squares, snow falling: icy plants, a Torchwood to melt it, a Zombie Yeti
        SeedVases(theChallenge, aGrid, SEED_SNOWPEA, 4);
        SeedVases(theChallenge, aGrid, SEED_REPEATER, 3);
        SeedVases(theChallenge, aGrid, SEED_TORCHWOOD, 1);
        SeedVases(theChallenge, aGrid, SEED_MELONPULT, 1);
        SeedVases(theChallenge, aGrid, SEED_WALLNUT, 2);
        SeedVases(theChallenge, aGrid, SEED_SQUASH, 2);
        SeedVases(theChallenge, aGrid, SEED_ICESHROOM, 1);
        ZombieVases(theChallenge, aGrid, ZOMBIE_NORMAL, 6);
        ZombieVases(theChallenge, aGrid, ZOMBIE_TRAFFIC_CONE, 2);
        ZombieVases(theChallenge, aGrid, ZOMBIE_PAIL, 2);
        ZombieVases(theChallenge, aGrid, ZOMBIE_FOOTBALL, 1);
        ZombieVases(theChallenge, aGrid, ZOMBIE_YETI, 1);
        ZombieVases(theChallenge, aGrid, ZOMBIE_GARGANTUAR, 1);
        FillVases(theChallenge, aGrid, ZOMBIE_NORMAL);
        theChallenge->ScaryPotterChangePotType(GRIDITEM_STATE_SCARY_POT_LEAF, 2);
        break;
    default:
        return false;
    }
    return true;
}

// ---- I, Zombie --------------------------------------------------------------------------------------------------

// On the roof each plant gets a Flower Pot under it (the zombies have to eat that too). v2.80: on the water, a Lily Pad
// (not under Tangle Kelp or a Sea-shroom).
static SeedType BasePlant(Board* theBoard, SeedType theSeed, int theRow)
{
    if (RoofWorld())
        return SEED_FLOWERPOT;
    if (WaterRow(theBoard, theRow) && !Plant::IsAquatic(theSeed))
        return SEED_LILYPAD;
    return SEED_NONE;
}

static bool CanPlacePlantAt(Board* theBoard, SeedType theSeed, int theCol, int theRow)
{
    if (WaterRow(theBoard, theRow) && (theSeed == SEED_SPIKEWEED || theSeed == SEED_POTATOMINE))
        return false;   // these need ground, not a Lily Pad
    SeedType aBase = BasePlant(theBoard, theSeed, theRow);
    return theBoard->CanPlantAt(theCol, theRow, aBase != SEED_NONE ? aBase : theSeed) == PlantingReason::PLANTING_OK;
}

static void PlacePlantAt(Challenge* theChallenge, SeedType theSeed, int theCol, int theRow)
{
    Board* aBoard = theChallenge->mBoard;
    if (!CanPlacePlantAt(aBoard, theSeed, theCol, theRow))
        return;
    Plant* aPot = nullptr;
    SeedType aBase = BasePlant(aBoard, theSeed, theRow);
    if (aBase != SEED_NONE)
    {
        aPot = aBoard->NewPlant(theCol, theRow, aBase);
        theChallenge->IZombieSetupPlant(aPot);
    }
    if (aBoard->CanPlantAt(theCol, theRow, theSeed) != PlantingReason::PLANTING_OK)
    {
        if (aPot)
            aPot->Die();   // shouldn't happen, but never leave an empty pot behind
        return;
    }
    theChallenge->IZombieSetupPlant(aBoard->NewPlant(theCol, theRow, theSeed));
}

// Like Challenge::IZombiePlacePlants: theCount plants on random free squares left of the line (theRow -1 = any lane,
// theMaxCol = only columns below it). Wall-nuts, Tall-nuts and Torchwoods only go in the 3 columns by the line.
static void PlacePlants(Challenge* theChallenge, SeedType theSeed, int theCount, int theRow = -1, int theMaxCol = IZOMBIE_COLUMNS)
{
    Board* aBoard = theChallenge->mBoard;
    PvzpWeightedGridArray aGrid[MAX_GRID_SIZE_X * MAX_GRID_SIZE_Y];
    int aCount = 0;
    int aMinRow = theRow < 0 ? 0 : theRow, aMaxRow = theRow < 0 ? PuzzleWorlds_IZombieBrains() - 1 : theRow;
    for (int aRow = aMinRow; aRow <= aMaxRow; aRow++)
    {
        for (int aCol = 0; aCol < std::min(theMaxCol, IZOMBIE_COLUMNS); aCol++)
        {
            bool aNut = theSeed == SEED_WALLNUT || theSeed == SEED_TALLNUT || theSeed == SEED_TORCHWOOD;
            if (aNut && IZOMBIE_COLUMNS - aCol > 3)
                continue;
            if (!CanPlacePlantAt(aBoard, theSeed, aCol, aRow))
                continue;
            aGrid[aCount].mX = aCol;
            aGrid[aCount].mY = aRow;
            aGrid[aCount].mWeight = 1;
            aCount++;
        }
    }
    theCount = std::min(theCount, aCount);
    for (int i = 0; i < theCount; i++)
    {
        PvzpWeightedGridArray* aPick = PvzpPickFromWeightedGridArray(aGrid, aCount);
        PlacePlantAt(theChallenge, theSeed, aPick->mX, aPick->mY);
        aPick->mWeight = 0;
    }
}

bool PuzzleWorlds_IZombiePlants(Challenge* theChallenge)
{
    int aWorld = PuzzleWorlds_World();
    if (aWorld == PUZZLE_WORLD_NONE || !gPuzzleIZombie)
        return false;

    // v2.81: filled up like the vanilla levels (Bubba: too much empty space), about one free square per lawn
    Challenge* c = theChallenge;
    switch (aWorld)
    {
    case PUZZLE_WORLD_DAY:   // 30 squares
        PlacePlantAt(c, SEED_WALLNUT, 5, 2);
        PlacePlants(c, SEED_WALLNUT, 2);
        PlacePlants(c, SEED_SUNFLOWER, 7);
        PlacePlants(c, SEED_POTATOMINE, 3);
        PlacePlants(c, SEED_PEASHOOTER, 4);
        PlacePlants(c, SEED_REPEATER, 3);
        PlacePlants(c, SEED_SNOWPEA, 2);
        PlacePlants(c, SEED_SQUASH, 2);
        PlacePlants(c, SEED_CHOMPER, 2);
        PlacePlants(c, SEED_SPIKEWEED, 2);
        PlacePlants(c, SEED_THREEPEATER, 1);
        break;
    case PUZZLE_WORLD_FOG:   // fog from column 4 on: you can't see most of the plants. A Plantern lights a few.
        PlacePlants(c, SEED_PLANTERN, 1, -1, 3);
        PlacePlants(c, SEED_SUNFLOWER, 7);
        PlacePlants(c, SEED_PUFFSHROOM, 4);
        PlacePlants(c, SEED_FUMESHROOM, 4);
        PlacePlants(c, SEED_SCAREDYSHROOM, 3);
        PlacePlants(c, SEED_HYPNOSHROOM, 2);
        PlacePlants(c, SEED_MAGNETSHROOM, 1);
        PlacePlants(c, SEED_STARFRUIT, 2);
        PlacePlants(c, SEED_SPLITPEA, 2);
        PlacePlants(c, SEED_PEASHOOTER, 3);
        break;
    case PUZZLE_WORLD_ROOF:   // lobbers in Flower Pots, a Tall-nut and Umbrella Leaves
        PlacePlantAt(c, SEED_TALLNUT, 5, 2);
        PlacePlants(c, SEED_WALLNUT, 2);
        PlacePlants(c, SEED_SUNFLOWER, 7);
        PlacePlants(c, SEED_CABBAGEPULT, 5);
        PlacePlants(c, SEED_KERNELPULT, 4);
        PlacePlants(c, SEED_MELONPULT, 2);
        PlacePlants(c, SEED_UMBRELLA, 2);
        PlacePlants(c, SEED_SQUASH, 2);
        PlacePlants(c, SEED_GARLIC, 2);
        PlacePlants(c, SEED_PEASHOOTER, 2);
        break;
    case PUZZLE_WORLD_POOL:   // 36 squares: plants on Lily Pads in the water, Tangle Kelp waiting for swimmers
        PlacePlants(c, SEED_TANGLEKELP, 1, 2);
        PlacePlants(c, SEED_TANGLEKELP, 1, 3);
        PlacePlants(c, SEED_WALLNUT, 3);
        PlacePlants(c, SEED_SUNFLOWER, 8);
        PlacePlants(c, SEED_PEASHOOTER, 5);
        PlacePlants(c, SEED_REPEATER, 3);
        PlacePlants(c, SEED_SNOWPEA, 3);
        PlacePlants(c, SEED_THREEPEATER, 2);
        PlacePlants(c, SEED_SEASHROOM, 2);
        PlacePlants(c, SEED_STARFRUIT, 2);
        PlacePlants(c, SEED_SQUASH, 2);
        PlacePlants(c, SEED_SPIKEWEED, 2);
        break;
    case PUZZLE_WORLD_BLIZZARD:   // snow slows the plants, and your zombies pick up snowballs to throw
        PlacePlantAt(c, SEED_TORCHWOOD, 5, 2);
        PlacePlants(c, SEED_WALLNUT, 3);
        PlacePlants(c, SEED_SUNFLOWER, 7);
        PlacePlants(c, SEED_SNOWPEA, 5);
        PlacePlants(c, SEED_REPEATER, 3);
        PlacePlants(c, SEED_MELONPULT, 2);
        PlacePlants(c, SEED_CABBAGEPULT, 3);
        PlacePlants(c, SEED_SQUASH, 2);
        PlacePlants(c, SEED_PEASHOOTER, 2);
        PlacePlants(c, SEED_THREEPEATER, 1);
        break;
    default:
        return false;
    }
    PlacePlants(c, SEED_SUNFLOWER, MAX_GRID_SIZE_X * MAX_GRID_SIZE_Y);   // v2.82: Sunflowers on every square left
    return true;
}

void PuzzleWorlds_SetPackets(Board* theBoard)
{
    int aWorld = PuzzleWorlds_World();
    if (aWorld == PUZZLE_WORLD_NONE || !gPuzzleIZombie)
        return;
    static const SeedType kPackets[NUM_PUZZLE_WORLDS][8] = {
        {},
        // Day
        { SEED_ZOMBIE_IMP, SEED_ZOMBIE_TRAFFIC_CONE, SEED_ZOMBIE_POLEVAULTER, SEED_ZOMBIE_PAIL, SEED_ZOMBIE_SCREEN_DOOR,
          SEED_ZOMBIE_LADDER, SEED_ZOMBIE_FOOTBALL, SEED_ZOMBIE_GARGANTUAR },
        // Fog
        { SEED_ZOMBIE_IMP, SEED_ZOMBIE_TRAFFIC_CONE, SEED_ZOMBIE_POLEVAULTER, SEED_ZOMBIE_PAIL, SEED_ZOMBIE_DIGGER,
          SEED_ZOMBIE_LADDER, SEED_ZOMBIE_FOOTBALL, SEED_ZOMBIE_DANCER },
        // Roof
        { SEED_ZOMBIE_IMP, SEED_ZOMBIE_TRAFFIC_CONE, SEED_ZOMBIE_PAIL, SEED_ZOMBIE_BUNGEE, SEED_ZOMBIE_LADDER,
          SEED_ZOMBIE_POGO, SEED_ZOMBIE_FOOTBALL, SEED_ZOMBIE_GARGANTUAR },
        // Blizzard
        { SEED_ZOMBIE_IMP, SEED_ZOMBIE_TRAFFIC_CONE, SEED_ZOMBIE_POLEVAULTER, SEED_ZOMBIE_PAIL, SEED_ZOMBIE_SCREEN_DOOR,
          SEED_ZOMBIE_LADDER, SEED_ZOMBIE_FOOTBALL, SEED_ZOMBIE_GARGANTUAR },
        // Pool (v2.80): only Normal, Cone, Buckethead (v2.81: and Football) swim, so the rest go in the land lanes
        { SEED_ZOMBIE_NORMAL, SEED_ZOMBIE_TRAFFIC_CONE, SEED_ZOMBIE_PAIL, SEED_ZOMBIE_IMP, SEED_ZOMBIE_POLEVAULTER,
          SEED_ZOMBIE_BUNGEE, SEED_ZOMBIE_FOOTBALL, SEED_ZOMBIE_LADDER },
    };
    int aNum = std::min(theBoard->mSeedBank->mNumPackets, 8);
    for (int i = 0; i < aNum; i++)
        theBoard->mSeedBank->mSeedPackets[i].SetPacketType(kPackets[aWorld][i]);
}
