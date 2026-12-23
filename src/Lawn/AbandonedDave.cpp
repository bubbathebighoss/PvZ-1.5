#include "AbandonedDave.h"
#include "Board.h"
#include "Cheats.h"
#include "CursorObject.h"
#include "GridItem.h"
#include "ModArt.h"
#include "Plant.h"
#include "ShovelTools.h"
#include "Zombie.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpParticle.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include <algorithm>
#include <cmath>
#include <iterator>
#include <utility>
#include <vector>

using namespace Sexy;

// Bubba's list is what's special about each level; the names, numbers and zombies are Claude's picks.
static const DaveLevelDef kLevels[NUM_DAVE_LEVELS] = {
    { "Overgrown Yard",    "Vines grow over the lawn! Only the Shovel cuts them.",  9,  20, 150, 3, 1800, 12 },
    { "Nobody Home",       "Night, no vines, and even more zombies.",               19, 20, 210, 0, 0,    0 },
    { "Concrete Pool",     "The pool is full of concrete. Bring Flower Pots!",      29, 20, 130, 4, 1600, 14 },
    { "Can't See a Thing", "The fog is REAL BAD.",                                  39, 20, 110, 0, 0,    0 },
    { "Falling Apart",     "Vines everywhere, fog, and holes in the roof.",         48, 20, 110, 8, 1000, 18 },
    { "Bigger Blood Moon", "Bigger, longer blood moons, thick fog and vines.",      47, 30, 115, 4, 1500, 12 },
    { "Storm of Vines",    "Lightning, vines and 3 times the zombies!",             9,  20, 300, 3, 1600, 12 },
    { "Dirty Sea",         "Polluted: everything is weaker. Plant on the algae.",   29, 20, 125, 0, 0,    0 },
    { "Shocking Pool",     "Lightning over the pool at night.",                     39, 20, 140, 0, 0,    0 },
    { "Last Light",        "Lightning over the pool at night, in the fog.",         39, 30, 150, 0, 0,    0 },
};

static const int VINE_GROW_TICKS = 200;        // from a sprout to full size
static const int VINE_SHOVEL_RECHARGE = 1000;  // 10 seconds
static const int NUM_HOLES = 7;                // level 5's missing roof tiles
static const int HOLE_FIRST_COL = 3;           // behind them are the starting Flower Pots
static const int ALGAE_PER_LANE = 3;
static const int CONCRETE_ROW = 2;             // and the one below it: the pool's lanes
static const int CONCRETE_POTS = 3;            // columns of Flower Pots to start with
static const int LATE_HINT = 900;              // the lightning's own hint comes first

// Not saved with the board: challenges have no saved games
static bool gHole[MAX_LAWN_COLS][MAX_LAWN_ROWS];
static bool gAlgae[MAX_LAWN_COLS][MAX_LAWN_ROWS];
static int  gVineCountDown = 0;
static bool gHintShown = false;

const DaveLevelDef& AbandonedDave_Def(int theLevel)
{
    return kLevels[std::clamp(theLevel, 1, NUM_DAVE_LEVELS) - 1];
}

static int Level() { return Cheats_DaveLevel(); }

int AbandonedDave_Background()
{
    switch (Level())
    {
    case 1: case 7:            return static_cast<int>(BackgroundType::BACKGROUND_1_DAY);
    case 2:                    return static_cast<int>(BackgroundType::BACKGROUND_2_NIGHT);
    case 3: case 8:            return static_cast<int>(BackgroundType::BACKGROUND_3_POOL);
    case 4: case 9: case 10:   return static_cast<int>(BackgroundType::BACKGROUND_4_FOG);
    case 5:                    return static_cast<int>(BackgroundType::BACKGROUND_5_ROOF);
    case 6:                    return static_cast<int>(BackgroundType::BACKGROUND_6_BOSS);
    default:                   return -1;
    }
}

void AbandonedDave_PickZombies(Board* theBoard)
{
    using enum ZombieType;
    static const std::vector<ZombieType> kZombies[NUM_DAVE_LEVELS] = {
        { ZOMBIE_POLEVAULTER, ZOMBIE_PAIL, ZOMBIE_NEWSPAPER },
        { ZOMBIE_PAIL, ZOMBIE_NEWSPAPER, ZOMBIE_DOOR, ZOMBIE_FOOTBALL },
        { ZOMBIE_POLEVAULTER, ZOMBIE_PAIL, ZOMBIE_DOOR, ZOMBIE_JACK_IN_THE_BOX },
        { ZOMBIE_PAIL, ZOMBIE_DOOR, ZOMBIE_FOOTBALL, ZOMBIE_SNORKEL },
        { ZOMBIE_PAIL, ZOMBIE_DOOR, ZOMBIE_BUNGEE, ZOMBIE_LADDER },
        { ZOMBIE_PAIL, ZOMBIE_NEWSPAPER, ZOMBIE_DOOR, ZOMBIE_FOOTBALL, ZOMBIE_LADDER, ZOMBIE_CATAPULT },
        { ZOMBIE_POLEVAULTER, ZOMBIE_PAIL, ZOMBIE_NEWSPAPER, ZOMBIE_DOOR, ZOMBIE_FOOTBALL },
        { ZOMBIE_PAIL, ZOMBIE_SNORKEL, ZOMBIE_DOLPHIN_RIDER, ZOMBIE_FOOTBALL },   // only swimmers: every lane is sea
        { ZOMBIE_PAIL, ZOMBIE_DOOR, ZOMBIE_FOOTBALL, ZOMBIE_SNORKEL, ZOMBIE_DOLPHIN_RIDER },
        { ZOMBIE_PAIL, ZOMBIE_DOOR, ZOMBIE_FOOTBALL, ZOMBIE_SNORKEL, ZOMBIE_DOLPHIN_RIDER, ZOMBIE_JACK_IN_THE_BOX, ZOMBIE_GARGANTUAR },
    };
    std::fill(std::begin(theBoard->mZombieAllowed), std::end(theBoard->mZombieAllowed), false);
    for (ZombieType aType : { ZOMBIE_NORMAL, ZOMBIE_FLAG, ZOMBIE_TRAFFIC_CONE })
        theBoard->mZombieAllowed[aType] = true;
    for (ZombieType aType : kZombies[Level() - 1])
        theBoard->mZombieAllowed[aType] = true;
}

// ---- small rules -------------------------------------------------------------------------------------------------------
int AbandonedDave_FogRule()
{
    switch (Level())
    {
    case 0:                             return -1;
    case 4: case 5: case 6: case 10:    return 1;
    default:                            return 0;
    }
}

int AbandonedDave_LeftFogColumn()
{
    switch (Level())
    {
    case 4:  return 1;    // Bubba: "REAL BAD"
    case 5:  return 6;    // Bubba: "The fog is not that bad in roof though"
    case 6:  return 3;    // Bubba: "worse fog"
    default: return 4;    // like the last Fog levels
    }
}

int AbandonedDave_FogClear(int theSize)
{
    return Level() == 4 ? std::min(theSize, 4) / 2 + theSize % 2 : theSize;   // a Plantern 4 -> 2, a Torchwood 1
}

int AbandonedDave_BlownFogTime(int theTicks) { return Level() == 4 ? theTicks * 6 / 10 : theTicks; }

bool AbandonedDave_Lightning() { return Level() == 7 || Level() == 9 || Level() == 10; }
bool AbandonedDave_BigMoon()   { return Level() == 6; }
bool AbandonedDave_Polluted()  { return Level() == 8; }
bool AbandonedDave_NoPool()    { return Level() == 3; }

bool AbandonedDave_Concrete(int, int theRow)
{
    return Level() == 3 && (theRow == CONCRETE_ROW || theRow == CONCRETE_ROW + 1);
}

bool AbandonedDave_Algae(int theCol, int theRow)
{
    return Level() == 8 && gAlgae[theCol][theRow];
}

static bool Hole(int theCol, int theRow) { return Level() == 5 && gHole[theCol][theRow]; }

static bool HasPlant(Board* theBoard, int theCol, int theRow)
{
    for (Plant* aPlant : theBoard->mPlants)
        if (!aPlant->mDead && aPlant->mRow == theRow && aPlant->mPlantCol == theCol)
            return true;
    return false;
}

bool AbandonedDave_HoleBlocks(Board* theBoard, int theCol, int theRow, SeedType theSeedType)
{
    if (!Hole(theCol, theRow) || HasPlant(theBoard, theCol, theRow))
        return false;   // whoever is there already flies, so a Coffee Bean or something in a Sky Pot is fine
    switch (theSeedType)
    {
    case SeedType::SEED_SKYSHOOTER:
    case SeedType::SEED_SOLAR_PEA:
    case SeedType::SEED_SPINAPPLE:
    case SeedType::SEED_GHOST_PEPPER:
    case SeedType::SEED_BLOOD_ORANGE:
    case SeedType::SEED_SKY_POT:
        return false;
    default:
        return true;
    }
}

// ---- vines -------------------------------------------------------------------------------------------------------------
GridItem* AbandonedDave_VineAt(Board* theBoard, int theCol, int theRow)
{
    return theBoard->GetGridItemAt(GridItemType::GRIDITEM_VINE, theCol, theRow);
}

static bool VineCanGrow(Board* theBoard, int theCol, int theRow)
{
    if (theCol < 0 || theCol >= LawnCols() || theRow < 0 || theRow >= LawnRows() ||
        theBoard->mPlantRow[theRow] == PlantRowType::PLANTROW_DIRT || theBoard->IsPoolSquare(theCol, theRow) ||
        Hole(theCol, theRow) || HasPlant(theBoard, theCol, theRow))
        return false;
    for (GridItem* aItem : theBoard->mGridItems)
        if (!aItem->mDead && aItem->mGridX == theCol && aItem->mGridY == theRow)
            return false;
    return true;
}

static void AddVine(Board* theBoard, int theCol, int theRow, int theAge)
{
    GridItem* aVine = theBoard->mGridItems.DataArrayAlloc();
    aVine->mGridItemType = GridItemType::GRIDITEM_VINE;
    aVine->mGridX = theCol;
    aVine->mGridY = theRow;
    aVine->mGridItemCounter = theAge;
    aVine->mRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_GRAVE_STONE, theRow, 3);
}

static int CountVines(Board* theBoard)
{
    int aCount = 0;
    for (GridItem* aItem : theBoard->mGridItems)
        aCount += !aItem->mDead && aItem->mGridItemType == GridItemType::GRIDITEM_VINE;
    return aCount;
}

// The next one creeps onto a tile beside a grown vine; with none left (or none that can), it comes up anywhere
static void GrowVine(Board* theBoard)
{
    std::vector<std::pair<int, int>> aBeside, aAnywhere;
    for (int aCol = 0; aCol < LawnCols(); aCol++)
        for (int aRow = 0; aRow < LawnRows(); aRow++)
        {
            if (!VineCanGrow(theBoard, aCol, aRow))
                continue;
            aAnywhere.push_back({ aCol, aRow });
            for (auto [dx, dy] : { std::pair(-1, 0), std::pair(1, 0), std::pair(0, -1), std::pair(0, 1) })
                if (AbandonedDave_VineAt(theBoard, aCol + dx, aRow + dy))
                {
                    aBeside.push_back({ aCol, aRow });
                    break;
                }
        }
    const auto& aTiles = aBeside.empty() ? aAnywhere : aBeside;
    if (aTiles.empty())
        return;
    auto [aCol, aRow] = aTiles[Rand(static_cast<int>(aTiles.size()))];
    AddVine(theBoard, aCol, aRow, 0);
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_GRASSSTEP);
}

void AbandonedDave_DrawVine(GridItem* theVine, Graphics* g)
{
    Board* aBoard = theVine->mBoard;
    int aCol = theVine->mGridX, aRow = theVine->mGridY;
    float aGrown = std::min(1.0f, 0.15f + 0.85f * theVine->mGridItemCounter / VINE_GROW_TICKS);
    float aSway = 1.0f + 0.025f * std::sin((aBoard->mMainCounter % 100000) * 0.03f + aCol * 1.7f + aRow * 2.3f);
    float aCenter = aBoard->GridToPixelX(aCol, aRow) + 40.0f;
    float aBottom = aBoard->GridToPixelY(aCol, aRow) + (aBoard->StageHas6Rows() || aBoard->StageHasRoof() ? 90.0f : 98.0f);
    static const char* kNames[] = { "dave_vine_0", "dave_vine_1", "dave_vine_2" };
    Image* aImage = ModArt_Get(kNames[(aCol * 5 + aRow * 7) % 3]);
    if (aImage == nullptr)
    {
        g->SetColor(Color(50, 100, 35));
        g->FillRect(static_cast<int>(aCenter) - 35, static_cast<int>(aBottom) - 60, 70, 55);
        return;
    }
    float aWide = aGrown * 0.88f, aTall = aGrown * aSway * 0.88f;
    if (aBoard->StageIsNight() || AbandonedDave_Lightning())
    {
        g->SetColorizeImages(true);
        g->SetColor(Color(165, 175, 205));
    }
    PvzpDrawImageScaledF(g, aImage, aCenter - aImage->GetWidth() * aWide / 2.0f, aBottom - aImage->GetHeight() * aTall, aWide, aTall);
    g->SetColorizeImages(false);
}

bool AbandonedDave_ShovelClick(Board* theBoard, int x, int y)
{
    if (Level() <= 0)
        return false;
    int aCol = theBoard->PixelToGridX(x, y), aRow = theBoard->PixelToGridY(x, y);
    GridItem* aVine = aCol >= 0 && aRow >= 0 ? AbandonedDave_VineAt(theBoard, aCol, aRow) : nullptr;
    if (aVine == nullptr)
        return false;
    if (!ShovelTools_IsPlainShovel(theBoard))
    {
        if (theBoard->ZombieHitTest(x, y))
            return false;   // the Butter or the Deluxe Glove is after a zombie walking past it
        theBoard->DisplayAdvice("Only the Shovel cuts vines. Right click its slot to swap back.", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        theBoard->mApp->PlaySample(SOUND_BUZZER);
        theBoard->ClearCursor();
        return true;
    }
    aVine->GridItemDie();
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_USE_SHOVEL);
    theBoard->mApp->AddPvzpParticle(theBoard->GridToPixelX(aCol, aRow) + 40.0f, theBoard->GridToPixelY(aCol, aRow) + 75.0f,
        Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, aRow, 0), ParticleEffect::PARTICLE_PLANTING);
    ShovelTools_UsedShovel(theBoard, VINE_SHOVEL_RECHARGE);
    theBoard->ClearCursor();
    return true;
}

// ---- the board ---------------------------------------------------------------------------------------------------------
static void MakeHoles()
{
    int aLeft = NUM_HOLES;
    int aPerLane[MAX_GRID_SIZE_Y] = {};
    for (int aTry = 0; aTry < 500 && aLeft > 0; aTry++)
    {
        int aCol = HOLE_FIRST_COL + Rand(MAX_GRID_SIZE_X - HOLE_FIRST_COL), aRow = Rand(5);
        if (gHole[aCol][aRow] || aPerLane[aRow] >= 2)
            continue;
        gHole[aCol][aRow] = true;
        aPerLane[aRow]++;
        aLeft--;
    }
}

void AbandonedDave_OnInitLevel(Board* theBoard)
{
    std::fill(&gHole[0][0], &gHole[0][0] + MAX_LAWN_COLS * MAX_LAWN_ROWS, false);
    std::fill(&gAlgae[0][0], &gAlgae[0][0] + MAX_LAWN_COLS * MAX_LAWN_ROWS, false);
    gHintShown = false;
    int aLevel = Level();
    if (aLevel <= 0)
        return;
    if (aLevel == 3)
    {
        for (int aRow = CONCRETE_ROW; aRow <= CONCRETE_ROW + 1; aRow++)
        {
            theBoard->mPlantRow[aRow] = PlantRowType::PLANTROW_NORMAL;
            for (int aCol = 0; aCol < LawnCols(); aCol++)
                theBoard->mGridSquareType[aCol][aRow] = GridSquareType::GRIDSQUARE_GRASS;
            for (int aCol = 0; aCol < CONCRETE_POTS; aCol++)
                theBoard->NewPlant(aCol, aRow, SeedType::SEED_FLOWERPOT, SeedType::SEED_NONE);
        }
    }
    else if (aLevel == 5)
        MakeHoles();
    else if (aLevel == 8)
        for (int aRow = 0; aRow < LawnRows(); aRow++)
            for (int aPut = 0; aPut < ALGAE_PER_LANE;)
            {
                int aCol = Rand(7);   // not right where the zombies come in
                aPut += gAlgae[aCol][aRow] ? 0 : 1;
                gAlgae[aCol][aRow] = true;
            }
    const DaveLevelDef& aDef = AbandonedDave_Def(aLevel);
    gVineCountDown = aDef.mVineEvery;
    for (int aTry = 0, aLeft = aDef.mVines; aTry < 500 && aLeft > 0; aTry++)
    {
        // on the roof the pots aren't down yet: keep clear of their columns
        int aFirst = theBoard->StageHasRoof() ? 3 : 1;
        int aCol = aFirst + Rand(MAX_GRID_SIZE_X - aFirst), aRow = Rand(LawnRows());
        if (!VineCanGrow(theBoard, aCol, aRow))
            continue;
        AddVine(theBoard, aCol, aRow, VINE_GROW_TICKS);
        aLeft--;
    }
}

static const char* LevelHint(int theLevel)
{
    switch (theLevel)
    {
    case 1:  return "Vines are taking over! Only your Shovel can cut one, and then it needs 10 seconds.";
    case 2:  return "It's too quiet here... A LOT of zombies are coming!";
    case 3:  return "Somebody filled the pool with concrete! Plants on it need a Flower Pot.";
    case 4:  return "You can't see a thing! Bring Planterns, but they don't reach as far in this fog.";
    case 5:  return "Watch your step! Only plants that fly can go over the holes.";
    case 6:  return "The blood moon is bigger here, and it stays up longer!";
    case 7:  return "3 times the zombies! Cut the vines with your Shovel.";
    case 8:  return "The sea is polluted! Everybody is slower, but you can plant right on the algae.";
    default: return nullptr;
    }
}

void AbandonedDave_Update(Board* theBoard)
{
    int aLevel = Level();
    if (aLevel <= 0 || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    if (!gHintShown && (!AbandonedDave_Lightning() || theBoard->mMainCounter >= LATE_HINT))
    {
        gHintShown = true;
        if (const char* aHint = LevelHint(aLevel))
            theBoard->DisplayAdvice(aHint, MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
    }
    const DaveLevelDef& aDef = AbandonedDave_Def(aLevel);
    if (aDef.mVines == 0)
        return;
    for (GridItem* aItem : theBoard->mGridItems)
        if (!aItem->mDead && aItem->mGridItemType == GridItemType::GRIDITEM_VINE && aItem->mGridItemCounter < VINE_GROW_TICKS)
            aItem->mGridItemCounter++;
    if (--gVineCountDown > 0)
        return;
    gVineCountDown = aDef.mVineEvery + Rand(aDef.mVineEvery / 4);
    if (!theBoard->HasLevelAwardDropped() && CountVines(theBoard) < aDef.mVineMax)
        GrowVine(theBoard);
}

// ---- the lawn, drawn shapes --------------------------------------------------------------------------------------------
static int Noise(int theSeed) { return (theSeed * 7919 + 104729) % 10007; }

static void DrawCrack(Graphics* g, int theX, int theY, int theSeed, int theSteps)
{
    int x = theX, y = theY;
    for (int i = 0; i < theSteps; i++)
    {
        int aRight = 3 + Noise(theSeed + i) % 6, aDown = Noise(theSeed * 3 + i) % 5 - 2;
        g->FillRect(x, y, aRight + 1, 2);
        if (aDown != 0)
            g->FillRect(x + aRight, std::min(y, y + aDown), 2, std::abs(aDown) + 1);
        x += aRight;
        y += aDown;
    }
}

static void DrawConcrete(Board* theBoard, Graphics* g)
{
    // over the whole pool, rim to rim
    int aTop = theBoard->GridToPixelY(0, CONCRETE_ROW), aLeft = 34, aWidth = 740, aHeight = 170;
    g->SetColor(Color(150, 150, 146));
    g->FillRect(aLeft, aTop, aWidth, aHeight);
    for (int i = 0; i < 260; i++)
    {
        int aShade = 132 + Noise(i) % 40;
        g->SetColor(Color(aShade, aShade, aShade - 4));
        g->FillRect(aLeft + Noise(i * 3 + 1) % (aWidth - 6), aTop + Noise(i * 5 + 2) % (aHeight - 4), 2 + i % 4, 2 + i % 3);
    }
    for (int aRow = 0; aRow < 2; aRow++)
        for (int aCol = 0; aCol < LawnCols(); aCol++)
        {
            int x = theBoard->GridToPixelX(aCol, CONCRETE_ROW + aRow), y = aTop + aRow * 85;
            if ((aCol + aRow) % 2 == 0)
            {
                g->SetColor(Color(0, 0, 0, 16));
                g->FillRect(x, y, 80, 85);
            }
            g->SetColor(Color(112, 112, 108));   // the joints between the slabs
            g->FillRect(x, y, 2, 85);
            g->FillRect(x, y, 80, 2);
            if (Noise(aCol * 11 + aRow * 5) % 3 == 0)
            {
                g->SetColor(Color(84, 84, 82));
                DrawCrack(g, x + 14, y + 20 + Noise(aCol + aRow * 9) % 40, aCol * 13 + aRow * 31, 9);
            }
        }
    g->SetColor(Color(0, 0, 0, 60));
    g->FillRect(aLeft, aTop, aWidth, 4);
    g->SetColor(Color(255, 255, 255, 60));
    g->FillRect(aLeft, aTop + aHeight - 3, aWidth, 3);
}

static void DrawHole(Board* theBoard, Graphics* g, int theCol, int theRow)
{
    // strips, so the hole follows the slant of the roof; its edges are ragged like broken shingles
    int aLeft = theBoard->GridToPixelX(theCol, theRow);
    const int STRIP = 4;
    for (int i = 0; i < 80 / STRIP; i++)
    {
        int x = aLeft + i * STRIP;
        int aY = static_cast<int>(theBoard->GetPosYBasedOnRow(static_cast<float>(x), theRow));
        int aEdge = i == 0 || i == 80 / STRIP - 1 ? 16 : 0;
        int aTop = aY + 14 + Noise(theCol * 31 + theRow * 17 + i / 2) % 8 + aEdge;
        int aBottom = aY + 92 - Noise(theCol * 7 + theRow * 41 + i / 3) % 8 - aEdge;
        g->SetColor(Color(70, 38, 22));             // the broken rim
        g->FillRect(x, aTop - 4, STRIP, aBottom - aTop + 7);
        g->SetColor(Color(24, 15, 13));             // the dark attic
        g->FillRect(x, aTop, STRIP, aBottom - aTop);
        for (int aBeam : { 24, 60 })                // two beams the zombies walk on
        {
            int aBeamY = aY + aBeam;
            if (aBeamY < aTop || aBeamY + 9 > aBottom)
                continue;
            g->SetColor(Color(104, 68, 38));
            g->FillRect(x, aBeamY, STRIP, 9);
            g->SetColor(Color(138, 94, 54));
            g->FillRect(x, aBeamY, STRIP, 3);
        }
    }
}

static void DrawAlgae(Board* theBoard, Graphics* g)
{
    // the filth first: brown patches, oil and trash floating by
    int aTime = theBoard->mMainCounter % 1000000;
    for (int i = 0; i < 22; i++)
    {
        int x = (Noise(i * 7) + aTime / 6) % 1000 - 100, y = 90 + Noise(i * 13 + 4) % 480;
        int w = 60 + Noise(i) % 90;
        g->SetColor(i % 3 == 0 ? Color(30, 20, 45, 60) : Color(80, 66, 20, 55));
        for (int k = 0; k < 5; k++)
            g->FillRect(x + std::abs(k - 2) * 12, y + k * 5, w - std::abs(k - 2) * 24, 5);
    }
    for (int i = 0; i < 9; i++)
    {
        int x = (Noise(i * 17 + 5) + aTime / 5) % 960 - 60;
        int y = 110 + Noise(i * 23 + 8) % 430 + static_cast<int>(std::sin(aTime * 0.03f + i) * 3.0f);
        g->SetColor(i % 2 ? Color(150, 60, 50) : Color(150, 155, 150));   // cans
        g->FillRect(x, y, 16, 9);
        g->SetColor(i % 2 ? Color(200, 110, 95) : Color(200, 205, 200));
        g->FillRect(x, y, 16, 3);
        g->SetColor(Color(90, 92, 90));
        g->FillRect(x + 14, y, 2, 9);
    }
    Image* aImage = ModArt_Get("dave_algae");
    for (int aCol = 0; aCol < LawnCols(); aCol++)
        for (int aRow = 0; aRow < LawnRows(); aRow++)
        {
            if (!gAlgae[aCol][aRow])
                continue;
            float x = theBoard->GridToPixelX(aCol, aRow) - 4.0f;
            float y = theBoard->GridToPixelY(aCol, aRow) + 34.0f + std::sin(aTime * 0.025f + aCol * 1.3f + aRow) * 2.0f;
            if (aImage)
                g->DrawImageF(aImage, x, y);
            else
            {
                g->SetColor(Color(66, 132, 44));
                g->FillRect(static_cast<int>(x) + 4, static_cast<int>(y) + 8, 80, 44);
            }
        }
}

// Nobody has mowed here for a long time: a washed-out lawn with dead weeds
static void DrawNeglect(Board* theBoard, Graphics* g)
{
    g->SetColor(theBoard->StageIsNight() ? Color(40, 36, 30, 36) : Color(120, 92, 40, 44));
    g->FillRect(-BOARD_OFFSET, 0, 1400 + BOARD_OFFSET, 600);
    if (theBoard->StageHasRoof())
        return;
    for (int i = 0; i < 46; i++)
    {
        int aCol = Noise(i * 5) % LawnCols(), aRow = Noise(i * 11 + 3) % LawnRows();
        if (theBoard->mPlantRow[aRow] != PlantRowType::PLANTROW_NORMAL || AbandonedDave_Concrete(aCol, aRow))
            continue;
        int x = theBoard->GridToPixelX(aCol, aRow) + 6 + Noise(i * 17) % 64, y = theBoard->GridToPixelY(aCol, aRow) + 24 + Noise(i * 19) % 60;
        for (int k = 0; k < 5; k++)
        {
            int aTall = 7 + Noise(i * 3 + k) % 9;
            g->SetColor(k % 2 ? Color(150, 126, 58) : Color(112, 104, 44));
            for (int s = 0; s < aTall; s++)
                g->FillRect(x + k * 3 + (k - 2) * s / 6, y - s, 2, 1);
        }
    }
}

void AbandonedDave_DrawGround(Board* theBoard, Graphics* g)
{
    if (Level() <= 0)
        return;
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    if (AbandonedDave_Polluted())
    {
        DrawAlgae(theBoard, &aG);
        return;
    }
    DrawNeglect(theBoard, &aG);
    if (AbandonedDave_NoPool())
        DrawConcrete(theBoard, &aG);
    for (int aCol = 0; aCol < LawnCols(); aCol++)
        for (int aRow = 0; aRow < LawnRows(); aRow++)
            if (Hole(aCol, aRow))
                DrawHole(theBoard, &aG, aCol, aRow);
}
