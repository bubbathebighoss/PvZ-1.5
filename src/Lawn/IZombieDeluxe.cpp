// PvZ 1.5 (v2.93): I, Zombie Endless Deluxe. See IZombieDeluxe.h.
#include "IZombieDeluxe.h"
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "Cheats.h"
#include "Challenge.h"
#include "PuzzleWorlds.h"
#include "Football.h"
#include "SeedPacket.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "System/PlayerInfo.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include <algorithm>
#include <format>
#include <iterator>

using namespace Sexy;

static bool gIZDeluxe = false;
static std::vector<int> gIZDPicks;     // Sandbox entries, in packet order
static int gIZDHover = -1;             // the entry under the mouse on the picker
static const int IZD_MARIGOLD_CHANCE = 12;   // 1 in this many Puff-shrooms is a Marigold
static const int IZD_MARIGOLD_COINS = 8;

static void DefaultPicks()
{
    if (!gIZDPicks.empty())
        return;
    // the vanilla I, Zombie Endless packets to start with
    gIZDPicks = { ZombieType::ZOMBIE_IMP, ZombieType::ZOMBIE_TRAFFIC_CONE, ZombieType::ZOMBIE_POLEVAULTER, ZombieType::ZOMBIE_PAIL,
        ZombieType::ZOMBIE_BUNGEE, ZombieType::ZOMBIE_DIGGER, ZombieType::ZOMBIE_LADDER, ZombieType::ZOMBIE_FOOTBALL, ZombieType::ZOMBIE_DANCER };
}

bool IZDeluxe_Active()
{
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    return gIZDeluxe && aApp && aApp->mGameMode == GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_ENDLESS;
}

void IZDeluxe_ClearFlag()
{
    gIZDeluxe = false;
}

bool IZDeluxe_Open(LawnApp* theApp)
{
    return theApp->HasBeatenChallenge(GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_9);
}

void IZDeluxe_Start(LawnApp* theApp)
{
    Cheats_ClearModeVariants();
    gIZDeluxe = true;
    PuzzleWorlds_SetDeluxe(true, PuzzleWorlds_RandomDeluxeWorld());   // v2.97: every round on a random world
    theApp->PreNewGame(GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_ENDLESS, true);   // its own save file, see IZDeluxe_SaveTag
}

const char* IZDeluxe_SaveTag()
{
    return IZDeluxe_Active() ? "_izdeluxe" : "";
}

// ---- packets ---------------------------------------------------------------------------------------
bool IZDeluxe_IsSeed(SeedType theSeed)
{
    return theSeed >= SeedType::SEED_ZOMBIE_DELUXE_FIRST && theSeed <= SeedType::SEED_ZOMBIE_DELUXE_LAST;
}

static int SeedEntry(SeedType theSeed)
{
    return static_cast<int>(theSeed) - static_cast<int>(SeedType::SEED_ZOMBIE_DELUXE_FIRST);
}

static SeedType EntrySeed(int theEntry)
{
    SeedType aVanilla = Cheats_ZombieEntryVanillaSeed(theEntry);
    if (aVanilla != SeedType::SEED_NONE)
        return aVanilla;
    return static_cast<SeedType>(static_cast<int>(SeedType::SEED_ZOMBIE_DELUXE_FIRST) + theEntry);
}

ZombieType IZDeluxe_BaseType(SeedType theSeed)
{
    return Cheats_ZombieEntryBaseType(SeedEntry(theSeed));
}

int IZDeluxe_Cost(SeedType theSeed)
{
    return Cheats_ZombieEntryCost(SeedEntry(theSeed));
}

std::string IZDeluxe_SeedName(SeedType theSeed)
{
    return Cheats_ZombieEntryName(SeedEntry(theSeed));
}

bool IZDeluxe_DrawSeed(Graphics* g, SeedType theSeed, float x, float y)
{
    if (!IZDeluxe_IsSeed(theSeed))
        return false;
    // a cached zombie drawn at (x, y) with scale s covers about (35s..150s, 30s..140s); fit the icon box there
    float aS = g->mScaleX;
    Cheats_DrawZombieEntryIcon(g, static_cast<LawnApp*>(gSexyAppBase), SeedEntry(theSeed), x + 30.0f * aS, y + 25.0f * aS, 115.0f * aS);
    return true;
}

void IZDeluxe_SetPackets(Board* theBoard)
{
    if (!IZDeluxe_Active())
        return;
    DefaultPicks();
    int aNum = theBoard->mSeedBank->mNumPackets;
    for (int i = 0; i < aNum; i++)
        theBoard->mSeedBank->mSeedPackets[i].SetPacketType(i < static_cast<int>(gIZDPicks.size()) ? EntrySeed(gIZDPicks[i]) : SeedType::SEED_NONE);
}

bool IZDeluxe_Place(Board* theBoard, SeedType theSeed, int theGridX, int theGridY)
{
    if (!IZDeluxe_IsSeed(theSeed))
        return false;
    Cheats_SpawnZombieEntry(theBoard, SeedEntry(theSeed), theGridY, theBoard->GridToPixelX(theGridX, theGridY) - 30.0f);
    return true;
}

// ---- the Marigold easter egg -----------------------------------------------------------------------
SeedType IZDeluxe_SwapPlant(SeedType theSeed)
{
    if (IZDeluxe_Active() && theSeed == SeedType::SEED_PUFFSHROOM && Sexy::Rand(IZD_MARIGOLD_CHANCE) == 0)
        return SeedType::SEED_MARIGOLD;
    return theSeed;
}

void IZDeluxe_PlantEaten(Plant* thePlant)
{
    if (!IZDeluxe_Active() || thePlant == nullptr || thePlant->mSeedType != SeedType::SEED_MARIGOLD)
        return;
    for (int i = 0; i < IZD_MARIGOLD_COINS; i++)
        thePlant->mBoard->AddCoin(thePlant->mX + Sexy::Rand(30), thePlant->mY + Sexy::Rand(20), CoinType::COIN_SILVER, CoinMotion::COIN_MOTION_COIN);
}

// ---- the picker (Puzzle page 3) --------------------------------------------------------------------
static const int IZD_CELL = 54;
static const int IZD_COLS = 13;
static Rect PickRect(int i) { return Rect(400 - IZ_DELUXE_MAX_PICKS * 62 / 2 + i * 62, 130, 58, 66); }
// v3.51 (Bubba: "make a scroll bar"): the grid shows IZD_ROWS rows at a time; the wheel, the bar's arrows, a click on its
// track or a drag of its thumb scrolls it (gIZDScroll = first row shown)
static const int IZD_ROWS = 4;
static const int IZD_GRID_Y = 222;
static int gIZDScroll = 0;
static bool gIZDDragging = false;
static int gIZDDragOffset = 0;
static int TotalRows() { return (static_cast<int>(Cheats_DeluxeZombieEntries().size()) + IZD_COLS - 1) / IZD_COLS; }
static int MaxScroll() { return std::max(0, TotalRows() - IZD_ROWS); }
static void ClampScroll() { gIZDScroll = std::clamp(gIZDScroll, 0, MaxScroll()); }
static Rect GridRect(int i)
{
    int aRow = i / IZD_COLS - gIZDScroll;
    if (aRow < 0 || aRow >= IZD_ROWS)
        return Rect(-1000, -1000, 0, 0);   // scrolled out of view
    return Rect(400 - IZD_COLS * IZD_CELL / 2 + (i % IZD_COLS) * IZD_CELL, IZD_GRID_Y + aRow * (IZD_CELL + 4), IZD_CELL - 4, IZD_CELL);
}
static const int IZD_BAR_W = 18;
static Rect BarRect() { return Rect(400 + IZD_COLS * IZD_CELL / 2 + 4, IZD_GRID_Y, IZD_BAR_W, IZD_ROWS * (IZD_CELL + 4) - 4); }
static Rect BarUpRect() { Rect r = BarRect(); return Rect(r.mX, r.mY, r.mWidth, IZD_BAR_W); }
static Rect BarDownRect() { Rect r = BarRect(); return Rect(r.mX, r.mY + r.mHeight - IZD_BAR_W, r.mWidth, IZD_BAR_W); }
static Rect BarTrackRect() { Rect r = BarRect(); return Rect(r.mX, r.mY + IZD_BAR_W, r.mWidth, r.mHeight - 2 * IZD_BAR_W); }
static Rect ThumbRect()
{
    Rect aTrack = BarTrackRect();
    int aTotal = std::max(1, TotalRows());
    int aH = std::max(20, aTrack.mHeight * IZD_ROWS / aTotal);
    int aMax = MaxScroll();
    int aY = aTrack.mY + (aMax > 0 ? (aTrack.mHeight - aH) * gIZDScroll / aMax : 0);
    return Rect(aTrack.mX + 2, aY, aTrack.mWidth - 4, aH);
}
static void ScrollToThumbY(int theThumbTop)
{
    Rect aTrack = BarTrackRect();
    Rect aThumb = ThumbRect();
    int aRoom = aTrack.mHeight - aThumb.mHeight;
    int aMax = MaxScroll();
    if (aRoom <= 0 || aMax <= 0)
        return;
    gIZDScroll = ((theThumbTop - aTrack.mY) * aMax + aRoom / 2) / aRoom;
    ClampScroll();
}
static void DrawArrowBox(Graphics* g, const Rect& r, bool theUp, bool theHover, bool theOn)
{
    g->SetColor(!theOn ? Color(70, 60, 50) : theHover ? Color(170, 130, 80) : Color(120, 90, 55));
    g->FillRect(r);
    g->SetColor(Color(40, 25, 10));
    g->DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
    int cx = r.mX + r.mWidth / 2, cy = r.mY + r.mHeight / 2;
    g->SetColor(theOn ? Color(255, 240, 180) : Color(130, 120, 110));
    for (int k = 0; k < 5; k++)   // a small triangle
    {
        int aY = theUp ? cy - 2 + k : cy + 2 - k;
        g->FillRect(cx - k, aY, k * 2 + 1, 1);
    }
}
static void DrawScrollBar(Graphics* g, int theMouseX, int theMouseY)
{
    if (MaxScroll() <= 0)
        return;
    Rect aTrack = BarTrackRect();
    g->SetColor(Color(55, 40, 25));
    g->FillRect(aTrack);
    g->SetColor(Color(30, 20, 10));
    g->DrawRect(aTrack.mX, aTrack.mY, aTrack.mWidth - 1, aTrack.mHeight - 1);
    Rect aThumb = ThumbRect();
    bool aOver = gIZDDragging || aThumb.Contains(theMouseX, theMouseY);
    g->SetColor(aOver ? Color(200, 160, 100) : Color(150, 115, 70));
    g->FillRect(aThumb);
    g->SetColor(Color(40, 25, 10));
    g->DrawRect(aThumb.mX, aThumb.mY, aThumb.mWidth - 1, aThumb.mHeight - 1);
    DrawArrowBox(g, BarUpRect(), true, BarUpRect().Contains(theMouseX, theMouseY), gIZDScroll > 0);
    DrawArrowBox(g, BarDownRect(), false, BarDownRect().Contains(theMouseX, theMouseY), gIZDScroll < MaxScroll());
}
// true if the click was on the bar
static bool BarClick(LawnApp* theApp, int x, int y)
{
    if (MaxScroll() <= 0 || !BarRect().Contains(x, y))
        return false;
    if (BarUpRect().Contains(x, y))
        gIZDScroll--;
    else if (BarDownRect().Contains(x, y))
        gIZDScroll++;
    else
    {
        Rect aThumb = ThumbRect();
        if (aThumb.Contains(x, y))
        {
            gIZDDragging = true;
            gIZDDragOffset = y - aThumb.mY;
            return true;
        }
        gIZDScroll += y < aThumb.mY ? -IZD_ROWS : IZD_ROWS;   // a page at a time, like a normal scroll bar
    }
    ClampScroll();
    theApp->PlaySample(SOUND_TAP);
    return true;
}

void IZDeluxe_PickerWheel(int theDelta)
{
    if (theDelta == 0)
        return;
    gIZDScroll += theDelta > 0 ? -1 : 1;
    ClampScroll();
}

void IZDeluxe_PickerDrag(int x, int y)
{
    (void)x;
    if (gIZDDragging)
        ScrollToThumbY(y - gIZDDragOffset);
}

void IZDeluxe_PickerUp()
{
    gIZDDragging = false;
}
static Rect StartRect() { return Rect(330, 492, 140, 40); }

// ---- v3.01 (Bubba): pre-made teams, one click fills the picks ----
struct IZDPreset { const char* mName; std::vector<int> mEntries; };
static const std::vector<IZDPreset>& Presets()
{
    using Z = ZombieType;
    static const std::vector<IZDPreset> kPresets = {
        { "Classic",   { Z::ZOMBIE_IMP, Z::ZOMBIE_TRAFFIC_CONE, Z::ZOMBIE_POLEVAULTER, Z::ZOMBIE_PAIL, Z::ZOMBIE_BUNGEE, Z::ZOMBIE_DIGGER,
                         Z::ZOMBIE_LADDER, Z::ZOMBIE_FOOTBALL, Z::ZOMBIE_DANCER } },
        { "Rush",      { Z::ZOMBIE_IMP, Z::ZOMBIE_POLEVAULTER, Z::ZOMBIE_FOOTBALL, Cheats_FootballEntry(FB_ALLSTAR), Z::ZOMBIE_POGO,
                         Z::ZOMBIE_JACK_IN_THE_BOX, Z::ZOMBIE_DIGGER, Z::ZOMBIE_LADDER, Cheats_FootballEntry(FB_ALLSTAR_IMP) } },
        { "Tank",      { Z::ZOMBIE_PAIL, Z::ZOMBIE_DOOR, Z::ZOMBIE_FOOTBALL, Cheats_FootballEntry(FB_GIGA), Z::ZOMBIE_GARGANTUAR,
                         Z::ZOMBIE_REDEYE_GARGANTUAR, Z::ZOMBIE_WALLNUT_HEAD, Z::ZOMBIE_TALLNUT_HEAD, Z::ZOMBIE_LADDER } },
        { "Sky",       { Z::ZOMBIE_BUNGEE, Z::ZOMBIE_BALLOON, Z::ZOMBIE_CATAPULT, Z::ZOMBIE_POGO, Z::ZOMBIE_DIGGER, Z::ZOMBIE_IMP,
                         Z::ZOMBIE_POLEVAULTER, Z::ZOMBIE_LADDER, Z::ZOMBIE_PAIL } },
        { "Football",  { Z::ZOMBIE_FOOTBALL, Cheats_FootballEntry(FB_ALLSTAR), Cheats_FootballEntry(FB_GIGA), Cheats_FootballEntry(FB_BLITZER),
                         Cheats_FootballEntry(FB_ALLSTAR_IMP), Cheats_FootballEntry(FB_BLITZER_IMP), Cheats_FootballEntry(FB_GARG),
                         Z::ZOMBIE_IMP, Z::ZOMBIE_POLEVAULTER } },
        { "Zombotany", { Z::ZOMBIE_PEA_HEAD, Z::ZOMBIE_WALLNUT_HEAD, Z::ZOMBIE_JALAPENO_HEAD, Z::ZOMBIE_GATLING_HEAD, Z::ZOMBIE_SQUASH_HEAD,
                         Z::ZOMBIE_TALLNUT_HEAD, Z::ZOMBIE_IMP, Z::ZOMBIE_TRAFFIC_CONE, Z::ZOMBIE_PAIL } },
    };
    return kPresets;
}
// three left of PLAY, three right of it
static Rect PresetRect(int i) { return Rect(i < 3 ? 22 + i * 102 : 478 + (i - 3) * 102, 497, 96, 30); }

static void UsePreset(LawnApp* theApp, int thePreset)
{
    std::vector<int> aEntries = Cheats_DeluxeZombieEntries();
    gIZDPicks.clear();
    for (int aEntry : Presets()[thePreset].mEntries)
    {
        if (static_cast<int>(gIZDPicks.size()) >= IZ_DELUXE_MAX_PICKS)
            break;
        // only zombies on the picker that you've unlocked
        if (std::find(aEntries.begin(), aEntries.end(), aEntry) == aEntries.end() || Cheats_ZombieEntryLocked(theApp, aEntry))
            continue;
        if (std::find(gIZDPicks.begin(), gIZDPicks.end(), aEntry) == gIZDPicks.end())
            gIZDPicks.push_back(aEntry);
    }
}

static void DrawCell(Graphics* g, LawnApp* theApp, const Rect& theRect, int theEntry, bool theHover, bool thePicked, bool theLocked)
{
    g->SetColor(thePicked ? Color(120, 170, 90) : theHover ? Color(150, 120, 80) : Color(95, 75, 50));
    g->FillRect(theRect);
    g->SetColor(Color(40, 25, 10));
    g->DrawRect(theRect.mX, theRect.mY, theRect.mWidth - 1, theRect.mHeight - 1);
    if (theEntry < 0)
        return;
    Graphics aG(*g);
    aG.ClipRect(theRect.mX + 1, theRect.mY + 1, theRect.mWidth - 2, theRect.mHeight - 2);
    if (theLocked)
    {
        PvzpDrawString(&aG, "?", theRect.mX + theRect.mWidth / 2, theRect.mY + 36, FONT_HOUSEOFTERROR28, Color(160, 160, 160), DS_ALIGN_CENTER);
        return;
    }
    Cheats_DrawZombieEntryIcon(&aG, theApp, theEntry, static_cast<float>(theRect.mX + 1), static_cast<float>(theRect.mY + 1), static_cast<float>(theRect.mWidth - 4));
    std::string aCost = std::format("{}", Cheats_ZombieEntryCost(theEntry));
    PvzpDrawString(&aG, aCost, theRect.mX + theRect.mWidth / 2 + 1, theRect.mY + theRect.mHeight - 3, FONT_BRIANNETOD12, Color(0, 0, 0), DS_ALIGN_CENTER);
    PvzpDrawString(&aG, aCost, theRect.mX + theRect.mWidth / 2, theRect.mY + theRect.mHeight - 4, FONT_BRIANNETOD12, Color(255, 240, 160), DS_ALIGN_CENTER);
}

void IZDeluxe_DrawPicker(Graphics* g, LawnApp* theApp, int theMouseX, int theMouseY)
{
    DefaultPicks();
    bool aOpen = IZDeluxe_Open(theApp);
    PvzpDrawString(g, "I, Zombie Endless Deluxe", 400, 108, FONT_HOUSEOFTERROR20, Color(255, 240, 0), DS_ALIGN_CENTER);
    if (!aOpen)
    {
        PvzpDrawString(g, "Beat I, Zombie 9 to open this", 400, 300, FONT_BRIANNETOD16, Color(255, 240, 0), DS_ALIGN_CENTER);
        return;
    }
    gIZDHover = -1;
    for (int i = 0; i < IZ_DELUXE_MAX_PICKS; i++)
    {
        Rect aRect = PickRect(i);
        int aEntry = i < static_cast<int>(gIZDPicks.size()) ? gIZDPicks[i] : -1;
        bool aOver = aRect.Contains(theMouseX, theMouseY);
        if (aOver && aEntry >= 0)
            gIZDHover = aEntry;
        DrawCell(g, theApp, aRect, aEntry, aOver && aEntry >= 0, false, false);
    }
    PvzpDrawString(g, std::format("Your zombies ({}/{}): click one to take it out. Pick more below.", gIZDPicks.size(), IZ_DELUXE_MAX_PICKS),
        400, 214, FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
    ClampScroll();
    std::vector<int> aEntries = Cheats_DeluxeZombieEntries();
    for (int i = 0; i < static_cast<int>(aEntries.size()); i++)
    {
        Rect aRect = GridRect(i);
        if (aRect.mX < 0)
            continue;   // v3.51: scrolled out of view
        bool aLocked = Cheats_ZombieEntryLocked(theApp, aEntries[i]);
        bool aPicked = std::find(gIZDPicks.begin(), gIZDPicks.end(), aEntries[i]) != gIZDPicks.end();
        bool aOver = aRect.Contains(theMouseX, theMouseY);
        if (aOver)
            gIZDHover = aLocked ? -2 : aEntries[i];
        DrawCell(g, theApp, aRect, aEntries[i], aOver && !aLocked, aPicked, aLocked);
    }
    DrawScrollBar(g, theMouseX, theMouseY);   // v3.51
    std::string aName = gIZDHover == -2 ? "??? (meet it first to unlock it)" : gIZDHover >= 0 ? Cheats_ZombieEntryName(gIZDHover) : "";
    if (!aName.empty())
        PvzpDrawString(g, aName, 400, 484, FONT_BRIANNETOD16, Color(255, 255, 255), DS_ALIGN_CENTER);
    Rect aStart = StartRect();
    bool aCan = !gIZDPicks.empty();
    g->SetColor(!aCan ? Color(90, 80, 70) : aStart.Contains(theMouseX, theMouseY) ? Color(170, 115, 60) : Color(130, 85, 40));
    g->FillRect(aStart);
    g->SetColor(Color(60, 35, 15));
    g->DrawRect(aStart.mX, aStart.mY, aStart.mWidth - 1, aStart.mHeight - 1);
    PvzpDrawString(g, "PLAY!", aStart.mX + aStart.mWidth / 2, aStart.mY + 29, FONT_HOUSEOFTERROR20, aCan ? Color(255, 240, 200) : Color(150, 140, 130), DS_ALIGN_CENTER);
    // v3.01: the pre-made teams
    for (int i = 0; i < static_cast<int>(Presets().size()); i++)
    {
        Rect aRect = PresetRect(i);
        bool aOver = aRect.Contains(theMouseX, theMouseY);
        g->SetColor(aOver ? Color(90, 120, 170) : Color(60, 85, 130));
        g->FillRect(aRect);
        g->SetColor(Color(20, 30, 60));
        g->DrawRect(aRect.mX, aRect.mY, aRect.mWidth - 1, aRect.mHeight - 1);
        PvzpDrawString(g, Presets()[i].mName, aRect.mX + aRect.mWidth / 2, aRect.mY + 20, FONT_BRIANNETOD12, Color(255, 255, 255), DS_ALIGN_CENTER);
    }
    PvzpDrawString(g, "Ready-made teams:", 172, 492, FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
    uint32_t aBest = PuzzleWorlds_DeluxeBest(theApp, true);
    std::string aFooter = "Every round is on a random world!";
    if (aBest > 0)
        aFooter += std::format("   Best streak: {}", aBest);
    PvzpDrawString(g, aFooter, 150, 548, FONT_BRIANNETOD12, Color(255, 240, 0), DS_ALIGN_CENTER);
}

int IZDeluxe_PickerClick(LawnApp* theApp, int x, int y)
{
    DefaultPicks();
    if (!IZDeluxe_Open(theApp))
        return 0;
    for (int i = 0; i < static_cast<int>(gIZDPicks.size()); i++)
    {
        if (PickRect(i).Contains(x, y))
        {
            gIZDPicks.erase(gIZDPicks.begin() + i);
            theApp->PlaySample(SOUND_TAP);
            return 0;
        }
    }
    if (BarClick(theApp, x, y))
        return 0;   // v3.51
    std::vector<int> aEntries = Cheats_DeluxeZombieEntries();
    for (int i = 0; i < static_cast<int>(aEntries.size()); i++)
    {
        if (!GridRect(i).Contains(x, y))
            continue;
        int aEntry = aEntries[i];
        auto aIt = std::find(gIZDPicks.begin(), gIZDPicks.end(), aEntry);
        if (Cheats_ZombieEntryLocked(theApp, aEntry))
            theApp->PlaySample(SOUND_BUZZER);
        else if (aIt != gIZDPicks.end())
        {
            gIZDPicks.erase(aIt);
            theApp->PlaySample(SOUND_TAP);
        }
        else if (static_cast<int>(gIZDPicks.size()) >= IZ_DELUXE_MAX_PICKS)
            theApp->PlaySample(SOUND_BUZZER);
        else
        {
            gIZDPicks.push_back(aEntry);
            theApp->PlaySample(SOUND_SEEDLIFT);
        }
        return 0;
    }
    for (int i = 0; i < static_cast<int>(Presets().size()); i++)
    {
        if (PresetRect(i).Contains(x, y))
        {
            UsePreset(theApp, i);   // v3.01
            theApp->PlaySample(SOUND_SEEDLIFT);
            return 0;
        }
    }
    if (StartRect().Contains(x, y))
    {
        if (gIZDPicks.empty())
        {
            theApp->PlaySample(SOUND_BUZZER);
            return 0;
        }
        return 1;
    }
    return 0;
}

// ---- Bubba's plant layouts (v2.93, from his DLC Edition screenshots) ------------------------------
// 6 columns (the red line is after column 6), 5 rows. Plants the mod doesn't have are swapped for close ones:
// Bee Shooter -> Repeater, Archer stump -> Split Pea, the tall red plant -> Tall-nut, the blue flower -> Sunflower,
// the purple tulip -> Hypno-shroom, Bonk Choy -> Chomper, the spring carrot -> Potato Mine, the spiky green plant
// -> Cactus, the wheel -> Wall-nut, the dark side-cap mushrooms -> Puff-shroom.
struct IZDLayout { const char* mName; bool mAtStart; const char* mRows[5]; };
static const IZDLayout kLayouts[] = {
    { "Composite", true,  { "osLscp", "sP^^RW", "pfstzn", "qmhpCT", "szUxkW" } },
    { "Control",   true,  { "PsTssP", "^PnCnt", "smknss", "UkhhC^", "skPG^s" } },
    { "Explosive", true,  { "s^fqfp", "sozozf", "psoqqf", "s^z^oz", "poqp^f" } },
    { "Support",   true,  { "fsf^os", "sCxcso", "UpzosT", "pzCNsm", "sCc^hW" } },
    { "Scaredy",   false, { "SSSSSp", "SSpsSS", "sSsSsS", "spsSsS", "SpsSpS" } },
    { "Jungler",   false, { "RLRcch", "cpRNsR", "qssCpN", "UsLzsL", "RqCzps" } },
    { "Prickly",   false, { "pxC^px", "^xWpG^", "WsxG^^", "sCxCC^", "psUs^x" } },
    { "Pult",      false, { "ccpkkc", "spppkM", "kkpMcc", "kccssp", "pppppc" } },
    { "Shroom",    false, { "gSpuSh", "ppuhhu", "fpuSpf", "fgumfS", "mppgpS" } },
    { "Hypno",     false, { "sksphn", "xkhpnh", "hxxGNs", "nnoksN", "kopNos" } },
};

static SeedType LayoutSeed(char c)
{
    switch (c)
    {
    case 's': return SeedType::SEED_SUNFLOWER;
    case 'S': return SeedType::SEED_SCAREDYSHROOM;
    case 'p': return SeedType::SEED_PUFFSHROOM;
    case 'f': return SeedType::SEED_FUMESHROOM;
    case 'g': return SeedType::SEED_GLOOMSHROOM;
    case 'u': return SeedType::SEED_SUNSHROOM;
    case 'h': return SeedType::SEED_HYPNOSHROOM;
    case 'm': return SeedType::SEED_MAGNETSHROOM;
    case 'P': return SeedType::SEED_PEASHOOTER;
    case 'R': return SeedType::SEED_REPEATER;
    case 'L': return SeedType::SEED_SPLITPEA;
    case 'T': return SeedType::SEED_THREEPEATER;
    case 'n': return SeedType::SEED_SNOWPEA;
    case 'k': return SeedType::SEED_KERNELPULT;
    case 'c': return SeedType::SEED_CABBAGEPULT;
    case 'M': return SeedType::SEED_MELONPULT;
    case 'x': return SeedType::SEED_STARFRUIT;
    case 'C': return SeedType::SEED_CACTUS;
    case '^': return SeedType::SEED_SPIKEWEED;
    case 'o': return SeedType::SEED_POTATOMINE;
    case 'q': return SeedType::SEED_SQUASH;
    case 'z': return SeedType::SEED_CHOMPER;
    case 'W': return SeedType::SEED_WALLNUT;
    case 'N': return SeedType::SEED_TALLNUT;
    case 't': return SeedType::SEED_TORCHWOOD;
    case 'U': return SeedType::SEED_UMBRELLA;
    case 'G': return SeedType::SEED_GARLIC;
    default:  return SeedType::SEED_NONE;
    }
}

bool IZDeluxe_Plants(Challenge* theChallenge)
{
    if (!IZDeluxe_Active())
        return false;
    // Bubba: only Composite, Control, Explosive and Support at the very start; any layout after that
    std::vector<int> aChoices;
    for (int i = 0; i < static_cast<int>(std::size(kLayouts)); i++)
        if (kLayouts[i].mAtStart || theChallenge->mSurvivalStage > 0)
            aChoices.push_back(i);
    const IZDLayout& aLayout = kLayouts[aChoices[Sexy::Rand(static_cast<int>(aChoices.size()))]];
    Board* aBoard = theChallenge->mBoard;
    bool aWorld = PuzzleWorlds_World() != PUZZLE_WORLD_NONE;   // v2.96: Day, Fog, Roof, Blizzard or Pool
    int aRows = PuzzleWorlds_IZombieBrains();                   // 6 on the Pool: the last lane copies one of the 5
    int aExtraRow = Sexy::Rand(5);
    for (int aRow = 0; aRow < aRows; aRow++)
    {
        const char* aLine = aLayout.mRows[aRow < 5 ? aRow : aExtraRow];
        for (int aCol = 0; aCol < 6; aCol++)
        {
            SeedType aSeed = IZDeluxe_SwapPlant(LayoutSeed(aLine[aCol]));
            if (aSeed == SeedType::SEED_NONE)
                continue;
            if (aWorld)
            {
                // a Flower Pot under it on the roof, a Lily Pad on the water; a Sunflower where it can't go (Spikeweed on a pot)
                if (!PuzzleWorlds_PlacePlant(theChallenge, aSeed, aCol, aRow))
                    PuzzleWorlds_PlacePlant(theChallenge, SeedType::SEED_SUNFLOWER, aCol, aRow);
            }
            else if (Plant* aPlant = aBoard->NewPlant(aCol, aRow, aSeed, SeedType::SEED_NONE))
                theChallenge->IZombieSetupPlant(aPlant);
        }
    }
    return true;
}
