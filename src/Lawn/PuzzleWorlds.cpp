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
#include <format>
#include <vector>
#include <iterator>
#include "widget/WidgetManager.h"
#include <string>
#include "IZombieDeluxe.h"
#include "GridItem.h"
#include "Gladiantuar.h"
#include "../Resources.h"
#include "System/PlayerInfo.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"

static int gPuzzleWorld = PUZZLE_WORLD_NONE;
static bool gPuzzleIZombie = false;
static bool gPuzzleDeluxe = false;   // v2.96: a Deluxe endless mode (I, Zombie or Vasebreaker) on gPuzzleWorld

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
    gPuzzleDeluxe = false;
}

int PuzzleWorlds_World()
{
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    if (aApp == nullptr || gPuzzleWorld == PUZZLE_WORLD_NONE)
        return PUZZLE_WORLD_NONE;
    if (gPuzzleDeluxe)   // v2.96
    {
        if (gPuzzleIZombie ? !IZDeluxe_Active() : !VaseDeluxe_Active())
            return PUZZLE_WORLD_NONE;
        return gPuzzleWorld;
    }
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
    if (gPuzzleDeluxe && (gPuzzleIZombie ? IZDeluxe_Active() : VaseDeluxe_Active()))
    {
        // v2.96: "I, Zombie Endless Deluxe: Day"
        const char* aMode = gPuzzleIZombie ? "I, Zombie Endless Deluxe" : "Vasebreaker Endless Deluxe";
        if (gPuzzleWorld == PUZZLE_WORLD_NONE)
            std::snprintf(aName, sizeof(aName), "%s", aMode);
        else
            std::snprintf(aName, sizeof(aName), "%s: %s", aMode, PuzzleWorlds_WorldName(gPuzzleWorld));
        return aName;
    }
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
    if (gPuzzleDeluxe)
    {
        // v2.96: the Deluxe modes' own saves (I, Zombie Deluxe on Night keeps IZDeluxe_SaveTag's "_izdeluxe")
        // v2.97: one save each (the world changes every round and is saved with the board, BOARD_FIELD_PUZZLE_WORLD)
        if (gPuzzleIZombie)
            return "";   // IZDeluxe_SaveTag's "_izdeluxe"
        return VaseDeluxe_Active() ? "_vbdeluxe" : "";
    }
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
    if (LawnTall())
        return LawnRows();   // v4.80: an I, Zombie custom map with more lanes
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
    PuzzleWorlds_PlacePlant(theChallenge, theSeed, theCol, theRow);
}

bool PuzzleWorlds_PlacePlant(Challenge* theChallenge, SeedType theSeed, int theCol, int theRow)
{
    Board* aBoard = theChallenge->mBoard;
    if (!CanPlacePlantAt(aBoard, theSeed, theCol, theRow))
        return false;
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
        return false;
    }
    theChallenge->IZombieSetupPlant(aBoard->NewPlant(theCol, theRow, theSeed));
    return true;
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

// ---- v2.96: the Deluxe endless modes on every world ----------------------------------------------------------------

using namespace Sexy;

static const int GARG_POT_MARK = 9;   // GridItem::mSunCount of a Gargantuar vase (only sun vases use it otherwise)

void PuzzleWorlds_SetDeluxe(bool theIZombie, int theWorld)
{
    gPuzzleDeluxe = true;
    gPuzzleIZombie = theIZombie;
    gPuzzleWorld = std::clamp(theWorld, 0, NUM_PUZZLE_WORLDS - 1);
}

int PuzzleWorlds_RandomDeluxeWorld()
{
    return Sexy::Rand(NUM_PUZZLE_WORLDS);   // Night (PUZZLE_WORLD_NONE) or any of the 5 others
}

bool PuzzleWorlds_DeluxeNextWorld()
{
    if (!gPuzzleDeluxe || (gPuzzleIZombie ? !IZDeluxe_Active() : !VaseDeluxe_Active()))
        return false;
    int aWorld = PuzzleWorlds_RandomDeluxeWorld();
    if (aWorld == gPuzzleWorld)
        aWorld = PuzzleWorlds_RandomDeluxeWorld();   // a new one more often than not
    gPuzzleWorld = aWorld;
    return true;
}

int PuzzleWorlds_DeluxeSavedWorld()
{
    return gPuzzleDeluxe ? gPuzzleWorld : -1;
}

void PuzzleWorlds_DeluxeLoadedWorld(int theWorld)
{
    if (gPuzzleDeluxe && theWorld >= 0 && theWorld < NUM_PUZZLE_WORLDS)
        gPuzzleWorld = theWorld;
}

uint32_t PuzzleWorlds_DeluxeBest(LawnApp* theApp, bool theIZombie)
{
    if (theApp == nullptr || theApp->mPlayerInfo == nullptr)
        return 0;
    return theApp->mPlayerInfo->mChallengeRecords[theIZombie ? IZ_DELUXE_RECORD : VASE_DELUXE_RECORD];
}

bool PuzzleWorlds_DeluxeSaveStreak(LawnApp* theApp, uint32_t theStreak)
{
    if (!VaseDeluxe_Active())
        return false;   // I, Zombie Deluxe goes through GetCurrentChallengeIndex (IZ_DELUXE_RECORD)
    if (theApp->mPlayerInfo && theStreak > theApp->mPlayerInfo->mChallengeRecords[VASE_DELUXE_RECORD])
    {
        theApp->mPlayerInfo->mChallengeRecords[VASE_DELUXE_RECORD] = theStreak;
        theApp->WriteCurrentUserConfig();
    }
    return true;
}

bool VaseDeluxe_Active()
{
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    return gPuzzleDeluxe && !gPuzzleIZombie && aApp && aApp->mGameMode == GameMode::GAMEMODE_SCARY_POTTER_ENDLESS;
}

bool VaseDeluxe_Open(LawnApp* theApp)
{
    return theApp->HasBeatenChallenge(GameMode::GAMEMODE_SCARY_POTTER_9);
}

void VaseDeluxe_Start(LawnApp* theApp)
{
    Cheats_ClearModeVariants();
    PuzzleWorlds_SetDeluxe(false, PuzzleWorlds_RandomDeluxeWorld());   // v2.97: the first round's world
    theApp->PreNewGame(GameMode::GAMEMODE_SCARY_POTTER_ENDLESS, true);   // its own save file, see PuzzleWorlds_SaveTag
}

bool VaseDeluxe_IsGargPot(const GridItem* thePot)
{
    return thePot && thePot->mGridItemType == GRIDITEM_SCARY_POT && thePot->mScaryPotType == SCARYPOT_ZOMBIE && thePot->mSunCount == GARG_POT_MARK;
}

static void MakeGargPot(GridItem* thePot)
{
    thePot->mZombieType = ZOMBIE_GARGANTUAR;   // drawn inside it; which of the 3 comes out is picked when it breaks
    thePot->mSunCount = GARG_POT_MARK;
    thePot->mGridItemState = GRIDITEM_STATE_SCARY_POT_ZOMBIE;   // v3.53: drawn bigger and red-bronze (GridItem::DrawScaryPot), not like a zombie vase
}

// v2.98 (Bubba: "the garg vases spawn too much"): 1 a round, 2 from the 10th round on (was 1 + round/2, up to 4)
// v3.53 (Bubba: "garg vases shouldnt apper till like 3 and even then make them weird" = rare): none in rounds 1-2,
// then a 1 in 3 chance of one in a round (1 in 2 from round 10), never two
static const int GARG_POT_FIRST_STAGE = 2;   // round 3
static int GargPotsWanted(int theStage)
{
    if (theStage < GARG_POT_FIRST_STAGE)
        return 0;
    return Sexy::Rand(theStage >= 9 ? 2 : 3) == 0 ? 1 : 0;
}

void VaseDeluxe_AfterPopulate(Challenge* theChallenge)
{
    if (!VaseDeluxe_Active())
        return;
    Board* aBoard = theChallenge->mBoard;
    int aStage = theChallenge->mSurvivalStage;
    std::vector<GridItem*> aZombiePots;
    int aGargs = 0;
    int aWant = GargPotsWanted(aStage);   // v3.53: rolled once a round
    for (GridItem* aPot : aBoard->mGridItems)
    {
        if (aPot->mDead || aPot->mGridItemType != GRIDITEM_SCARY_POT || aPot->mScaryPotType != SCARYPOT_ZOMBIE)
            continue;
        if (aPot->mZombieType == ZOMBIE_GARGANTUAR && aGargs < aWant)
        {
            MakeGargPot(aPot);
            aGargs++;
        }
        else
        {
            if (aPot->mZombieType == ZOMBIE_GARGANTUAR)
            {
                // v2.98 (Bubba: too many): the extra ones become Buckethead vases
                aPot->mZombieType = ZOMBIE_PAIL;
                aPot->mGridItemState = GRIDITEM_STATE_SCARY_POT_QUESTION;
            }
            aZombiePots.push_back(aPot);
        }
    }
    // the worlds' vases are one fixed set, so make them harder each streak (Night already does that itself)
    if (gPuzzleWorld != PUZZLE_WORLD_NONE)
    {
        int aUpgrades = std::min(aStage, 10);
        for (GridItem* aPot : aZombiePots)
        {
            if (aUpgrades <= 0)
                break;
            if (aPot->mZombieType == ZOMBIE_NORMAL)
            {
                aPot->mZombieType = aUpgrades % 2 ? ZOMBIE_PAIL : ZOMBIE_TRAFFIC_CONE;
                aUpgrades--;
            }
        }
    }
    // Gargantuar vases (only on land: they can't swim)
    while (aGargs < aWant)
    {
        std::vector<GridItem*> aLand;
        for (GridItem* aPot : aZombiePots)
            if (!aPot->mDead && !VaseDeluxe_IsGargPot(aPot) && !WaterRow(aBoard, aPot->mGridY))
                aLand.push_back(aPot);
        if (aLand.empty())
            break;
        MakeGargPot(aLand[Sexy::Rand(static_cast<int>(aLand.size()))]);
        aGargs++;
    }
}

static void GiveSun(Board* theBoard, int theX, int theY, int theAmount)
{
    for (int i = 0; theAmount >= 25; i++)
    {
        bool aLarge = theAmount >= 50;
        theBoard->AddCoin(theX + 12 * (i % 5) - 20, theY - 10 * (i / 5), aLarge ? COIN_LARGESUN : COIN_SUN, COIN_MOTION_FROM_PLANT);
        theAmount -= aLarge ? 50 : 25;
    }
}

bool VaseDeluxe_PotOpened(Challenge* theChallenge, GridItem* thePot)
{
    if (!VaseDeluxe_Active())
        return false;
    Board* aBoard = theChallenge->mBoard;
    int aX = aBoard->GridToPixelX(thePot->mGridX, thePot->mGridY);
    int aY = aBoard->GridToPixelY(thePot->mGridX, thePot->mGridY);
    bool aGarg = VaseDeluxe_IsGargPot(thePot);
    if (thePot->mScaryPotType == SCARYPOT_SEED)
        GiveSun(aBoard, aX + 20, aY, VASE_DELUXE_SUN_PLANT);
    else if (thePot->mScaryPotType == SCARYPOT_ZOMBIE)
        GiveSun(aBoard, aX + 20, aY, aGarg ? VASE_DELUXE_SUN_GARG : VASE_DELUXE_SUN_ZOMBIE);
    if (!aGarg)
        return false;
    // Bubba: a Gargantuar, a Giga-Gargantuar or a Gladiantuar
    int aPick = Sexy::Rand(3);
    Zombie* aZombie = aBoard->AddZombieInRow(aPick == 1 ? ZOMBIE_REDEYE_GARGANTUAR : ZOMBIE_GARGANTUAR, thePot->mGridY, 0);
    if (aZombie)
    {
        aZombie->mPosX = static_cast<float>(aX);
        if (aPick == 2)
            Gladiantuar_MakePlain(aZombie);
    }
    return true;
}

// ---- the plant vase you can buy (top left) ----
// v2.97 (Bubba): plant vase 150 sun; zombie and Gargantuar vases are free (you get their sun when you break them)
enum { BUY_PLANT, BUY_ZOMBIE, BUY_GARG, NUM_BUY };
static Rect BuyRect(int theKind) { return Rect(112 + theKind * 166, 10, 160, 40); }
static int BuyCost(int theKind) { return theKind == BUY_PLANT ? VASE_DELUXE_PLANT_VASE_COST : 0; }

static ZombieType BoughtZombie(bool theWater)
{
    static const ZombieType kWater[] = { ZOMBIE_NORMAL, ZOMBIE_TRAFFIC_CONE, ZOMBIE_PAIL };
    static const ZombieType kLand[] = { ZOMBIE_NORMAL, ZOMBIE_NORMAL, ZOMBIE_TRAFFIC_CONE, ZOMBIE_TRAFFIC_CONE, ZOMBIE_PAIL, ZOMBIE_POLEVAULTER, ZOMBIE_FOOTBALL };
    return theWater ? kWater[Sexy::Rand(3)] : kLand[Sexy::Rand(static_cast<int>(std::size(kLand)))];
}

static SeedType BoughtSeed(bool theWater)
{
    if (theWater)
        return Sexy::Rand(3) == 0 ? SEED_TANGLEKELP : SEED_LILYPAD;
    static const SeedType kNight[] = { SEED_PEASHOOTER, SEED_REPEATER, SEED_SNOWPEA, SEED_THREEPEATER, SEED_SQUASH, SEED_WALLNUT, SEED_POTATOMINE };
    static const SeedType kDay[] = { SEED_PEASHOOTER, SEED_REPEATER, SEED_SNOWPEA, SEED_SQUASH, SEED_WALLNUT, SEED_CHOMPER, SEED_POTATOMINE };
    static const SeedType kFog[] = { SEED_PUFFSHROOM, SEED_FUMESHROOM, SEED_HYPNOSHROOM, SEED_SCAREDYSHROOM, SEED_SNOWPEA, SEED_PLANTERN };
    static const SeedType kRoof[] = { SEED_CABBAGEPULT, SEED_KERNELPULT, SEED_MELONPULT, SEED_WALLNUT, SEED_SQUASH, SEED_UMBRELLA };
    static const SeedType kSnow[] = { SEED_SNOWPEA, SEED_REPEATER, SEED_MELONPULT, SEED_TORCHWOOD, SEED_WALLNUT, SEED_SQUASH };
    static const SeedType kPool[] = { SEED_PEASHOOTER, SEED_REPEATER, SEED_THREEPEATER, SEED_SNOWPEA, SEED_SQUASH, SEED_WALLNUT, SEED_LILYPAD };
    switch (gPuzzleWorld)
    {
    case PUZZLE_WORLD_DAY:      return kDay[Sexy::Rand(static_cast<int>(std::size(kDay)))];
    case PUZZLE_WORLD_FOG:      return kFog[Sexy::Rand(static_cast<int>(std::size(kFog)))];
    case PUZZLE_WORLD_ROOF:     return kRoof[Sexy::Rand(static_cast<int>(std::size(kRoof)))];
    case PUZZLE_WORLD_BLIZZARD: return kSnow[Sexy::Rand(static_cast<int>(std::size(kSnow)))];
    case PUZZLE_WORLD_POOL:     return kPool[Sexy::Rand(static_cast<int>(std::size(kPool)))];
    default:                    return kNight[Sexy::Rand(static_cast<int>(std::size(kNight)))];
    }
}

static bool BuyVase(Board* theBoard, int theKind)
{
    Challenge* aChallenge = theBoard->mChallenge.get();
    PvzpWeightedGridArray aGrid[MAX_GRID_SIZE_X * MAX_GRID_SIZE_Y];
    int aCount = 0;
    int aRows = theBoard->StageHas6Rows() ? MAX_GRID_SIZE_Y : MAX_GRID_SIZE_Y - 1;
    for (int aGridX = 0; aGridX < MAX_GRID_SIZE_X; aGridX++)
    {
        for (int aGridY = 0; aGridY < aRows; aGridY++)
        {
            if (theBoard->GetScaryPotAt(aGridX, aGridY) || theBoard->GetCraterAt(aGridX, aGridY) ||
                theBoard->GetTopPlantAt(aGridX, aGridY, TOPPLANT_ANY))
                continue;
            if (theKind == BUY_GARG && WaterRow(theBoard, aGridY))
                continue;   // Gargantuars can't swim
            if (theKind != BUY_PLANT && aGridX < 2)
                continue;   // zombies don't start right on top of your plants' side
            aGrid[aCount].mX = aGridX;
            aGrid[aCount].mY = aGridY;
            aGrid[aCount].mWeight = 1;
            aCount++;
        }
    }
    if (aCount == 0)
        return false;
    PvzpWeightedGridArray aOne = *PvzpPickFromWeightedGridArray(aGrid, aCount);
    aOne.mWeight = 1;
    bool aWater = WaterRow(theBoard, aOne.mY);
    if (theKind == BUY_PLANT)
        aChallenge->ScaryPotterPlacePot(SCARYPOT_SEED, ZOMBIE_INVALID, BoughtSeed(aWater), 1, &aOne, 1);
    else
        aChallenge->ScaryPotterPlacePot(SCARYPOT_ZOMBIE, theKind == BUY_GARG ? ZOMBIE_GARGANTUAR : BoughtZombie(aWater), SEED_NONE, 1, &aOne, 1);
    if (GridItem* aPot = theBoard->GetScaryPotAt(aOne.mX, aOne.mY))
    {
        if (theKind == BUY_PLANT)
            aPot->mGridItemState = GRIDITEM_STATE_SCARY_POT_LEAF;   // you know it's a plant
        else if (theKind == BUY_GARG)
            MakeGargPot(aPot);
    }
    aChallenge->mScaryPotterPots = aChallenge->ScaryPotterCountPots();
    return true;
}

void VaseDeluxe_Draw(Board* theBoard, Graphics* g)
{
    if (!VaseDeluxe_Active() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    g->SetColor(Color(60, 40, 20, 210));
    g->FillRect(8, 6, 106 + NUM_BUY * 166, 48);
    g->SetColor(Color(25, 15, 5));
    g->DrawRect(8, 6, 105 + NUM_BUY * 166, 47);
    bool aFlash = theBoard->mOutOfMoneyCounter > 0 && theBoard->mOutOfMoneyCounter % 20 < 10;
    PvzpDrawString(g, "SUN", 56, 25, FONT_BRIANNETOD12, Color(255, 230, 120), DS_ALIGN_CENTER);
    PvzpDrawString(g, std::to_string(std::max(theBoard->mSunMoney, 0)), 56, 46, FONT_CONTINUUMBOLD14, aFlash ? Color(255, 60, 60) : Color(255, 255, 255), DS_ALIGN_CENTER);
    int aMouseX = theBoard->mApp->mWidgetManager ? theBoard->mApp->mWidgetManager->mLastMouseX - theBoard->mX : -1;
    int aMouseY = theBoard->mApp->mWidgetManager ? theBoard->mApp->mWidgetManager->mLastMouseY - theBoard->mY : -1;
    static const char* kNames[NUM_BUY] = { "Buy a plant vase", "Add a zombie vase", "Add a Gargantuar vase" };
    static const Color kColors[NUM_BUY] = { Color(80, 130, 50), Color(110, 90, 70), Color(120, 50, 50) };
    for (int i = 0; i < NUM_BUY; i++)
    {
        Rect aBuy = BuyRect(i);
        bool aCan = theBoard->mSunMoney >= BuyCost(i);
        Color aColor = kColors[i];
        if (aBuy.Contains(aMouseX, aMouseY))
            aColor = Color(std::min(aColor.mRed + 40, 255), std::min(aColor.mGreen + 40, 255), std::min(aColor.mBlue + 30, 255));
        g->SetColor(!aCan ? Color(90, 80, 70) : aColor);
        g->FillRect(aBuy);
        g->SetColor(Color(25, 15, 5));
        g->DrawRect(aBuy.mX, aBuy.mY, aBuy.mWidth - 1, aBuy.mHeight - 1);
        PvzpDrawString(g, kNames[i], aBuy.mX + aBuy.mWidth / 2, aBuy.mY + 17, FONT_BRIANNETOD12, aCan ? Color(255, 255, 230) : Color(170, 160, 150), DS_ALIGN_CENTER);
        std::string aCost = i == BUY_PLANT ? std::format("{} sun", BuyCost(i)) :
            std::format("free, +{} sun", i == BUY_GARG ? VASE_DELUXE_SUN_GARG : VASE_DELUXE_SUN_ZOMBIE);
        PvzpDrawString(g, aCost, aBuy.mX + aBuy.mWidth / 2, aBuy.mY + 34, FONT_BRIANNETOD12, aCan ? Color(255, 240, 120) : Color(170, 160, 150), DS_ALIGN_CENTER);
    }
}

bool VaseDeluxe_MouseDown(Board* theBoard, int x, int y)
{
    if (!VaseDeluxe_Active() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return false;
    int aKind = -1;
    for (int i = 0; i < NUM_BUY; i++)
        if (BuyRect(i).Contains(x, y))
            aKind = i;
    if (aKind < 0)
        return false;
    LawnApp* aApp = theBoard->mApp;
    if (theBoard->mNextSurvivalStageCounter > 0)
        return true;   // between rounds
    int aCost = BuyCost(aKind);
    if (aCost > 0 && !theBoard->CanTakeSunMoney(aCost))
    {
        aApp->PlaySample(SOUND_BUZZER);
        theBoard->mOutOfMoneyCounter = 70;
        return true;
    }
    if (!BuyVase(theBoard, aKind))
    {
        aApp->PlaySample(SOUND_BUZZER);
        theBoard->DisplayAdvice("There's no free square for another vase!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        return true;
    }
    if (aCost > 0)
        theBoard->TakeSunMoney(aCost);
    aApp->PlaySample(SOUND_SEEDLIFT);
    return true;
}

// ---- Puzzle page 4 ----
static Rect VasePlayRect() { return Rect(330, 300, 140, 40); }

void VaseDeluxe_DrawPage(Graphics* g, LawnApp* theApp, int theMouseX, int theMouseY)
{
    PvzpDrawString(g, "Vasebreaker Endless Deluxe", 400, 108, FONT_HOUSEOFTERROR20, Color(255, 240, 0), DS_ALIGN_CENTER);
    if (!VaseDeluxe_Open(theApp))
    {
        PvzpDrawString(g, "Beat Vasebreaker 9 to open this", 400, 300, FONT_BRIANNETOD16, Color(255, 240, 0), DS_ALIGN_CENTER);
        return;
    }
    PvzpDrawString(g, "Break every vase, again and again. Every round is on a random world: Night, Day, Pool, Fog, Roof or Blizzard!", 400, 160,
        FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
    PvzpDrawString(g, "The big dark vases hold a Gargantuar, a Giga-Gargantuar or a Gladiantuar.", 400, 185, FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
    PvzpDrawString(g, std::format("Vases give sun: plant vase {}, zombie vase {}, Gargantuar vase {}. Buy a plant vase for {} sun;",
        VASE_DELUXE_SUN_PLANT, VASE_DELUXE_SUN_ZOMBIE, VASE_DELUXE_SUN_GARG, VASE_DELUXE_PLANT_VASE_COST), 400, 210, FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
    PvzpDrawString(g, "adding zombie and Gargantuar vases is free, and you get their sun when you break them.", 400, 230, FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
    Rect aPlay = VasePlayRect();
    g->SetColor(aPlay.Contains(theMouseX, theMouseY) ? Color(170, 115, 60) : Color(130, 85, 40));
    g->FillRect(aPlay);
    g->SetColor(Color(60, 35, 15));
    g->DrawRect(aPlay.mX, aPlay.mY, aPlay.mWidth - 1, aPlay.mHeight - 1);
    PvzpDrawString(g, "PLAY!", aPlay.mX + aPlay.mWidth / 2, aPlay.mY + 29, FONT_HOUSEOFTERROR20, Color(255, 240, 200), DS_ALIGN_CENTER);
    uint32_t aBest = PuzzleWorlds_DeluxeBest(theApp, false);
    if (aBest > 0)
        PvzpDrawString(g, std::format("Best streak: {}", aBest), 400, 372, FONT_BRIANNETOD12, Color(255, 240, 0), DS_ALIGN_CENTER);
}

bool VaseDeluxe_PageClick(LawnApp* theApp, int x, int y)
{
    if (!VasePlayRect().Contains(x, y))
        return false;
    if (!VaseDeluxe_Open(theApp))
    {
        theApp->PlaySample(SOUND_BUZZER);
        return false;
    }
    return true;
}
