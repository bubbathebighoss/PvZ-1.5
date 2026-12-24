// PvZ 1.5 (v4.34, Bubba): Daily Challenge and Random Run. See Daily.h.
#include "Daily.h"
#include "Board.h"
#include "LawnMower.h"
#include "SeedPacket.h"
#include "Zombie.h"
#include "System/PlayerInfo.h"
#include "System/ReanimationLawn.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include "widget/Widget.h"
#include "widget/WidgetManager.h"
#include "Widget/GameSelector.h"
#include "FileSystem.h"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <format>
#include <map>
#include <string>
#include <vector>

using namespace Sexy;

#include "Cheats.h"   // after the namespace, like the other mod files that use its Graphics*
#include "PlantFood.h"

namespace
{
    enum { WORLD_DAY, WORLD_NIGHT, WORLD_POOL, WORLD_FOG, WORLD_ROOF, NUM_WORLDS };
    const char* kWorldNames[NUM_WORLDS] = { "Day", "Night", "Pool", "Fog", "Roof" };

    // Own random numbers (not std::rand or <random>'s distributions), so the same seed gives the same
    // setup on every computer and compiler.
    struct Rng
    {
        uint32_t mState;
        uint32_t Next()
        {
            mState += 0x9E3779B9u;
            uint32_t z = mState;
            z = (z ^ (z >> 16)) * 0x85EBCA6Bu;
            z = (z ^ (z >> 13)) * 0xC2B2AE35u;
            return z ^ (z >> 16);
        }
        int Pick(int n) { return n <= 1 ? 0 : static_cast<int>(Next() % static_cast<uint32_t>(n)); }
        template <class T> T From(const std::vector<T>& theList) { return theList[Pick(static_cast<int>(theList.size()))]; }
    };

    struct Setup
    {
        int                     mWorld = WORLD_DAY;
        std::vector<SeedType>   mSeeds;
        std::vector<ZombieType> mZombies;   // besides the Basic and Flag Zombies
        int Level() const { return mWorld * 10 + 8; }   // Adventure x-8 of the world: a plain level everywhere
        bool Has(SeedType s) const { return std::find(mSeeds.begin(), mSeeds.end(), s) != mSeeds.end(); }
    };

    bool Night(int w) { return w == WORLD_NIGHT || w == WORLD_FOG; }
    bool Water(int w) { return w == WORLD_POOL || w == WORLD_FOG; }

    void Add(Setup& s, SeedType theSeed)
    {
        if (static_cast<int>(s.mSeeds.size()) < DAILY_SEEDS && !s.Has(theSeed))
            s.mSeeds.push_back(theSeed);
    }

    // Every day must be fair: a way to make sun, Lily Pads on water maps, pots on the roof, something that
    // stops each zombie kind that's in it (Balloon, Digger, Gargantuar are only picked when the plants can).
    // v4.35: old days can be played again (DailyWidget's < >), so a day must always come out the same.
    // Don't change what MakeSetup / DateSeed / Rng / Daily_ZombiePoints make for a date that has passed;
    // to change how days are made, only do it for dates after the version that changes it.
    Setup MakeSetup(uint32_t theSeed)
    {
        Rng r{ theSeed };
        r.Next();
        Setup s;
        s.mWorld = r.Pick(NUM_WORLDS);
        int w = s.mWorld;

        Add(s, Night(w) ? SEED_SUNSHROOM : SEED_SUNFLOWER);
        if (Water(w))
            Add(s, SEED_LILYPAD);
        if (w == WORLD_ROOF)
            Add(s, SEED_FLOWERPOT);
        if (w == WORLD_NIGHT)
            Add(s, SEED_GRAVEBUSTER);   // the graves would block tiles
        if (w == WORLD_FOG)
            Add(s, r.Pick(2) ? SEED_PLANTERN : SEED_BLOVER);

        // attackers: the first one cheap, so there's always something to start with
        if (w == WORLD_ROOF)
        {
            // straight shots hit the roof's slope, so only lobbers
            Add(s, r.Pick(2) ? SEED_CABBAGEPULT : SEED_KERNELPULT);
            Add(s, SEED_CABBAGEPULT);
            Add(s, SEED_KERNELPULT);
            Add(s, SEED_MELONPULT);
        }
        else
        {
            std::vector<SeedType> aCheap = { SEED_PEASHOOTER, SEED_CABBAGEPULT, SEED_KERNELPULT, SEED_CACTUS, SEED_SPLITPEA };
            std::vector<SeedType> aAll = { SEED_PEASHOOTER, SEED_SNOWPEA, SEED_REPEATER, SEED_THREEPEATER, SEED_SPLITPEA,
                SEED_STARFRUIT, SEED_CACTUS, SEED_CABBAGEPULT, SEED_KERNELPULT, SEED_MELONPULT };
            if (Night(w))
            {
                aCheap.push_back(SEED_PUFFSHROOM);
                aCheap.push_back(SEED_FUMESHROOM);
                aAll.push_back(SEED_PUFFSHROOM);
                aAll.push_back(SEED_FUMESHROOM);
                aAll.push_back(SEED_SCAREDYSHROOM);
            }
            if (w == WORLD_FOG)
                aAll.push_back(SEED_SEASHROOM);   // a mushroom, so not on the day Pool
            int aWant = static_cast<int>(s.mSeeds.size()) + 3;
            Add(s, r.From(aCheap));
            for (int aTries = 0; aTries < 40 && static_cast<int>(s.mSeeds.size()) < aWant; aTries++)
                Add(s, r.From(aAll));
        }

        // a wall and a quick answer
        Add(s, r.From(std::vector<SeedType>{ SEED_WALLNUT, SEED_WALLNUT, SEED_TALLNUT, SEED_PUMPKINSHELL }));
        std::vector<SeedType> aInstant = { SEED_CHERRYBOMB, SEED_SQUASH, SEED_JALAPENO, SEED_CHOMPER };
        if (w != WORLD_ROOF)
            aInstant.push_back(SEED_POTATOMINE);
        if (Night(w))
        {
            aInstant.push_back(SEED_DOOMSHROOM);
            aInstant.push_back(SEED_ICESHROOM);
        }
        Add(s, r.From(aInstant));

        // fill up the bank
        std::vector<SeedType> aExtras = { SEED_GARLIC, SEED_UMBRELLA, SEED_BLOVER, SEED_CHERRYBOMB, SEED_SQUASH, SEED_JALAPENO, SEED_WALLNUT, SEED_TALLNUT };
        if (w != WORLD_ROOF)
        {
            aExtras.push_back(SEED_SPIKEWEED);
            aExtras.push_back(SEED_POTATOMINE);
        }
        if (s.Has(SEED_PEASHOOTER) || s.Has(SEED_REPEATER) || s.Has(SEED_THREEPEATER) || s.Has(SEED_SPLITPEA))
            aExtras.push_back(SEED_TORCHWOOD);
        if (Night(w))
        {
            aExtras.push_back(SEED_MAGNETSHROOM);
            aExtras.push_back(SEED_PUFFSHROOM);
        }
        if (Water(w))
            aExtras.push_back(SEED_TANGLEKELP);
        for (int aTries = 0; aTries < 80 && static_cast<int>(s.mSeeds.size()) < DAILY_SEEDS; aTries++)
            Add(s, r.From(aExtras));

        // zombies: 4 to 6 kinds besides the Basic and Flag Zombies
        std::vector<ZombieType> aPool = { ZOMBIE_TRAFFIC_CONE, ZOMBIE_PAIL, ZOMBIE_POLEVAULTER, ZOMBIE_NEWSPAPER, ZOMBIE_DOOR,
            ZOMBIE_FOOTBALL, ZOMBIE_JACK_IN_THE_BOX, ZOMBIE_LADDER, ZOMBIE_POGO, ZOMBIE_BUNGEE, ZOMBIE_CATAPULT };
        if (w != WORLD_ROOF)
        {
            aPool.push_back(ZOMBIE_DANCER);
            aPool.push_back(ZOMBIE_ZAMBONI);
            if (s.Has(SEED_SPLITPEA) || s.Has(SEED_STARFRUIT) || s.Has(SEED_MAGNETSHROOM) || s.Has(SEED_POTATOMINE))
                aPool.push_back(ZOMBIE_DIGGER);
        }
        if (s.Has(SEED_CACTUS) || s.Has(SEED_BLOVER))
            aPool.push_back(ZOMBIE_BALLOON);
        if (s.Has(SEED_CHERRYBOMB) || s.Has(SEED_JALAPENO) || s.Has(SEED_DOOMSHROOM) || s.Has(SEED_MELONPULT))
            aPool.push_back(ZOMBIE_GARGANTUAR);
        if (Water(w))
        {
            aPool.push_back(ZOMBIE_SNORKEL);
            aPool.push_back(ZOMBIE_DOLPHIN_RIDER);
        }
        // always a Conehead or a Buckethead, so the early waves aren't all Basics
        s.mZombies.push_back(r.Pick(3) ? ZOMBIE_TRAFFIC_CONE : ZOMBIE_PAIL);
        int aKinds = 4 + r.Pick(3);
        for (int aTries = 0; aTries < 80 && static_cast<int>(s.mZombies.size()) < aKinds; aTries++)
        {
            ZombieType z = r.From(aPool);
            if (std::find(s.mZombies.begin(), s.mZombies.end(), z) == s.mZombies.end())
                s.mZombies.push_back(z);
        }
        return s;
    }

    const char* ZombieName(ZombieType z)
    {
        switch (z)
        {
        case ZOMBIE_TRAFFIC_CONE:    return "Conehead";
        case ZOMBIE_PAIL:            return "Buckethead";
        case ZOMBIE_POLEVAULTER:     return "Pole Vaulting";
        case ZOMBIE_NEWSPAPER:       return "Newspaper";
        case ZOMBIE_DOOR:            return "Screen Door";
        case ZOMBIE_FOOTBALL:        return "Football";
        case ZOMBIE_DANCER:          return "Dancing";
        case ZOMBIE_SNORKEL:         return "Snorkel";
        case ZOMBIE_ZAMBONI:         return "Zomboni";
        case ZOMBIE_DOLPHIN_RIDER:   return "Dolphin Rider";
        case ZOMBIE_JACK_IN_THE_BOX: return "Jack-in-the-Box";
        case ZOMBIE_BALLOON:         return "Balloon";
        case ZOMBIE_DIGGER:          return "Digger";
        case ZOMBIE_POGO:            return "Pogo";
        case ZOMBIE_BUNGEE:          return "Bungee";
        case ZOMBIE_LADDER:          return "Ladder";
        case ZOMBIE_CATAPULT:        return "Catapult";
        case ZOMBIE_GARGANTUAR:      return "Gargantuar";
        default:                     return "Zombie";
        }
    }

    // ---- dates -------------------------------------------------------------------------------
    int TodayDate()
    {
        std::time_t aNow = std::time(nullptr);
        std::tm* aTm = std::localtime(&aNow);
        if (aTm == nullptr)
            return 20260101;
        return (aTm->tm_year + 1900) * 10000 + (aTm->tm_mon + 1) * 100 + aTm->tm_mday;
    }

    int DaysFromCivil(int theDate)
    {
        int y = theDate / 10000, m = theDate / 100 % 100, d = theDate % 100;
        y -= m <= 2;
        int era = (y >= 0 ? y : y - 399) / 400;
        int yoe = y - era * 400;
        int doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
        int doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
        return era * 146097 + doe - 719468;
    }

    int CivilFromDays(int z)
    {
        z += 719468;
        int era = (z >= 0 ? z : z - 146096) / 146097;
        int doe = z - era * 146097;
        int yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
        int y = yoe + era * 400;
        int doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
        int mp = (5 * doy + 2) / 153;
        int d = doy - (153 * mp + 2) / 5 + 1;
        int m = mp + (mp < 10 ? 3 : -9);
        return (y + (m <= 2)) * 10000 + m * 100 + d;
    }

    uint32_t DateSeed(int theDate)
    {
        return static_cast<uint32_t>(theDate) * 2654435761u ^ 0xDA11Bu;
    }

    std::string DateText(int theDate)
    {
        static const char* kMonths[12] = { "January", "February", "March", "April", "May", "June", "July", "August",
            "September", "October", "November", "December" };
        int m = std::clamp(theDate / 100 % 100, 1, 12);
        return std::format("{} {}, {}", kMonths[m - 1], theDate % 100, theDate / 10000);
    }

    // ---- this run ------------------------------------------------------------------------------
    bool     gRandom = false;
    uint32_t gSeed = 0;
    int      gRunDate = 0;    // the day a Daily Challenge run counts for (kept if it goes past midnight)
    bool     gOldDay = false; // v4.35: replaying a day before today (best for that day only, no streak)
    int      gScore = 0;
    Setup    gSetup;

    // ---- saved scores: "D <yyyymmdd> <best>" per day played, "R <best>" for Random Run ---------
    std::map<int, int> gDays;
    int         gRandomBest = 0;
    std::string gLoadedFor;

    std::filesystem::path ToPath(const std::string& theUtf8)
    {
        return std::filesystem::path(std::u8string(theUtf8.begin(), theUtf8.end()));
    }

    std::string Folder() { return GetAppDataPath("userdata/pvz15_daily"); }

    std::string FileFor(LawnApp* theApp)
    {
        std::string aName;
        for (char c : theApp->mPlayerInfo->mName)
            aName += (isalnum(static_cast<unsigned char>(c)) || c == ' ') ? c : '_';
        return Folder() + "/" + (aName.empty() ? std::string("player") : aName) + ".txt";
    }

    bool Load(LawnApp* theApp)
    {
        if (theApp == nullptr || theApp->mPlayerInfo == nullptr)
            return false;
        std::string aFile = FileFor(theApp);
        if (gLoadedFor == aFile)
            return true;
        gLoadedFor = aFile;
        gDays.clear();
        gRandomBest = 0;
        FILE* aFP = OpenDiskFile(ToPath(aFile), "rb");
        if (aFP == nullptr)
            return true;
        char aLine[128];
        while (fgets(aLine, sizeof(aLine), aFP))
        {
            int a = 0, b = 0;
            if (aLine[0] == 'D' && sscanf(aLine + 1, "%d %d", &a, &b) == 2)
                gDays[a] = std::max(gDays[a], b);
            else if (aLine[0] == 'R' && sscanf(aLine + 1, "%d", &a) == 1)
                gRandomBest = std::max(gRandomBest, a);
        }
        fclose(aFP);
        return true;
    }

    void Save()
    {
        if (gLoadedFor.empty())
            return;
        MkDir(Folder());
        FILE* aFP = OpenDiskFile(ToPath(gLoadedFor), "wb");
        if (aFP == nullptr)
            return;
        for (const auto& [aDate, aBest] : gDays)
            fprintf(aFP, "D %d %d\n", aDate, aBest);
        fprintf(aFP, "R %d\n", gRandomBest);
        fclose(aFP);
        InvalidateFileCache();
    }

    int BestOn(LawnApp* theApp, int theDate)
    {
        if (!Load(theApp))
            return 0;
        auto it = gDays.find(theDate);
        return it == gDays.end() ? 0 : it->second;
    }

    bool Played(int theDate) { return gDays.count(theDate) > 0; }

    // days in a row with a Daily Challenge played, up to today (or up to yesterday, if today isn't played yet)
    int Streak(LawnApp* theApp)
    {
        if (!Load(theApp))
            return 0;
        int aDay = DaysFromCivil(TodayDate());
        if (!Played(CivilFromDays(aDay)))
            aDay--;
        int aCount = 0;
        while (Played(CivilFromDays(aDay)))
        {
            aCount++;
            aDay--;
        }
        return aCount;
    }

    void AddScore(int thePoints)
    {
        gScore += thePoints;
        if (gScore <= 0 || gLoadedFor.empty())
            return;
        if (gRandom)
        {
            if (gScore > gRandomBest)
            {
                gRandomBest = gScore;
                Save();
            }
        }
        else if (gScore > gDays[gRunDate])
        {
            gDays[gRunDate] = gScore;
            Save();
        }
    }

    void Begin(LawnApp* theApp, bool theRandom, uint32_t theSeed)
    {
        gRandom = theRandom;
        gSeed = theSeed;
        gRunDate = TodayDate();
        gOldDay = false;
        gSetup = MakeSetup(theSeed);
        Load(theApp);
        Cheats_StartDaily(theApp, gSetup.Level());
    }
}

// ============================================================================================
//  The DAILY panel
// ============================================================================================

class DailyWidget;
static DailyWidget* gDailyMenu = nullptr;

static void CloseMenu(LawnApp* theApp);

class DailyWidget : public Widget
{
public:
    LawnApp* mApp;
    int      mDate;
    Setup    mSetup;

    explicit DailyWidget(LawnApp* theApp) : mApp(theApp)
    {
        mWantsFocus = true;
        mDate = TodayDate();
        mSetup = MakeSetup(DateSeed(mDate));
    }

    static Rect PlayRect() { return Rect(430, 520, 200, 52); }
    static Rect PrevRect() { return Rect(150, 88, 60, 34); }   // v4.35: spots are guesses
    static Rect NextRect() { return Rect(590, 88, 60, 34); }

    // v4.35: the days that can be picked: every day tried on the day itself (saved in gDays when it was
    // started), plus today. Never a day after today.
    std::vector<int> Days() const
    {
        std::vector<int> aList;
        int aToday = TodayDate();
        if (Load(mApp))
            for (const auto& [aDate, aBest] : gDays)
                if (aDate < aToday)
                    aList.push_back(aDate);
        aList.push_back(aToday);
        return aList;
    }

    void Step(int theDir)
    {
        std::vector<int> aList = Days();
        auto it = std::find(aList.begin(), aList.end(), mDate);
        int i = it == aList.end() ? static_cast<int>(aList.size()) - 1 : static_cast<int>(it - aList.begin());
        int j = std::clamp(i + theDir, 0, static_cast<int>(aList.size()) - 1);
        if (j == i)
        {
            mApp->PlaySample(SOUND_BUZZER);
            return;
        }
        mApp->PlaySample(SOUND_TAP);
        mDate = aList[j];
        mSetup = MakeSetup(DateSeed(mDate));
    }

    bool IsToday() const { return mDate >= TodayDate(); }

    void DrawArrow(Graphics* g, const Rect& r, const char* theText, bool theOn)
    {
        g->SetColor(!theOn ? Color(70, 80, 95) : Over(r) ? Color(170, 115, 60) : Color(130, 85, 40));
        g->FillRect(r);
        g->SetColor(Color(60, 35, 15));
        g->DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
        PvzpDrawString(g, theText, r.mX + r.mWidth / 2, r.mY + r.mHeight / 2 + 8, FONT_HOUSEOFTERROR20,
            theOn ? Color(255, 240, 200) : Color(140, 140, 150), DS_ALIGN_CENTER);
    }
    static Rect BackRect() { return Rect(170, 520, 200, 52); }

    bool Over(const Rect& r) const
    {
        return r.Contains(mApp->mWidgetManager->mLastMouseX, mApp->mWidgetManager->mLastMouseY);
    }

    void DrawBox(Graphics* g, const Rect& r, const char* theText)
    {
        g->SetColor(Over(r) ? Color(170, 115, 60) : Color(130, 85, 40));
        g->FillRect(r);
        g->SetColor(Color(60, 35, 15));
        g->DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
        g->DrawRect(r.mX + 1, r.mY + 1, r.mWidth - 3, r.mHeight - 3);
        PvzpDrawString(g, theText, r.mX + r.mWidth / 2, r.mY + r.mHeight / 2 + 8, FONT_HOUSEOFTERROR20, Color(255, 240, 200), DS_ALIGN_CENTER);
    }

    void Draw(Graphics* g) override
    {
        g->SetColor(Color(25, 38, 60));
        g->FillRect(0, 0, mWidth, mHeight);
        g->SetColor(Color(40, 60, 90));
        g->FillRect(40, 30, 720, 470);
        PvzpDrawString(g, "DAILY CHALLENGE", 400, 78, FONT_HOUSEOFTERROR28, Color(255, 225, 80), DS_ALIGN_CENTER);
        PvzpDrawString(g, IsToday() ? DateText(mDate) : DateText(mDate) + " (old day)", 400, 110, FONT_BRIANNETOD16,
            IsToday() ? Color(220, 235, 255) : Color(255, 200, 150), DS_ALIGN_CENTER);
        std::vector<int> aDays = Days();
        DrawArrow(g, PrevRect(), "<", aDays.front() < mDate);
        DrawArrow(g, NextRect(), ">", !IsToday());
        PvzpDrawString(g, std::format("{} map: {}", IsToday() ? "Today's" : "That day's", kWorldNames[mSetup.mWorld]), 400, 146, FONT_HOUSEOFTERROR16,
            Color(200, 255, 170), DS_ALIGN_CENTER);

        PvzpDrawString(g, "Your plants", 400, 182, FONT_BRIANNETOD16, Color(255, 240, 200), DS_ALIGN_CENTER);
        int aCount = static_cast<int>(mSetup.mSeeds.size());
        int aX0 = 400 - aCount * 76 / 2;
        for (int i = 0; i < aCount; i++)
        {
            Graphics aIcon(*g);
            aIcon.mScaleX = aIcon.mScaleY = 0.75f;
            g->SetColor(Color(70, 95, 130));
            g->FillRect(aX0 + i * 76 + 4, 192, 68, 68);
            mApp->mReanimatorCache->DrawCachedPlant(&aIcon, aX0 + i * 76 + 8, 194, mSetup.mSeeds[i], DrawVariation::VARIATION_NORMAL);
        }

        PvzpDrawString(g, "Zombies coming", 400, 296, FONT_BRIANNETOD16, Color(255, 240, 200), DS_ALIGN_CENTER);
        std::string aList = "Zombie, Flag Zombie";
        for (ZombieType z : mSetup.mZombies)
            aList += std::string(", ") + ZombieName(z);
        PvzpDrawString(g, aList, 400, 322, FONT_BRIANNETOD12, Color(230, 210, 255), DS_ALIGN_CENTER);

        PvzpDrawString(g, "Score: 10 a zombie (more for big ones), +500 for winning, +150 for each mower left.", 400, 362,
            FONT_BRIANNETOD12, Color(220, 235, 255), DS_ALIGN_CENTER);
        PvzpDrawString(g, IsToday() ? "Play as often as you like. Everyone gets the same day. < replays days you tried."
                                    : "An old day: beat your best for that day. It doesn't change your streak.", 400, 382,
            FONT_BRIANNETOD12, Color(220, 235, 255), DS_ALIGN_CENTER);
        int aBest = BestOn(mApp, mDate);
        int aStreak = Streak(mApp);
        PvzpDrawString(g, std::format("{}: {}", IsToday() ? "Best today" : "Best that day", aBest), 400, 424, FONT_HOUSEOFTERROR20, Color(255, 225, 80), DS_ALIGN_CENTER);
        PvzpDrawString(g, aStreak == 1 ? std::string("Streak: 1 day") : std::format("Streak: {} days in a row", aStreak), 400, 458,
            FONT_BRIANNETOD16, Color(255, 200, 120), DS_ALIGN_CENTER);

        DrawBox(g, BackRect(), "BACK");
        DrawBox(g, PlayRect(), "PLAY");
    }

    void Update() override
    {
        Widget::Update();
        MarkDirty();
    }

    using Widget::MouseDown;
    void MouseDown(int x, int y, int theBtnNum, int theClickCount) override
    {
        (void)theClickCount;
        if (theBtnNum != 0)
            return;
        if (BackRect().Contains(x, y))
        {
            mApp->PlaySample(SOUND_TAP);
            CloseMenu(mApp);
            return;
        }
        if (PrevRect().Contains(x, y))
        {
            Step(-1);
            return;
        }
        if (NextRect().Contains(x, y))
        {
            Step(1);
            return;
        }
        if (PlayRect().Contains(x, y))
        {
            LawnApp* aApp = mApp;
            int aToday = TodayDate();
            int aDate = mDate;
            if (aDate > aToday || (aDate < aToday && !(Load(aApp) && Played(aDate))))
                aDate = aToday;   // the panel was left open over midnight: play the new today
            uint32_t aSeed = DateSeed(aDate);
            aApp->PlaySample(SOUND_GRAVEBUTTON);
            CloseMenu(aApp);   // deletes this widget
            gRandom = false;
            gSeed = aSeed;
            gRunDate = aDate;
            gOldDay = aDate < aToday;
            gSetup = MakeSetup(aSeed);
            Load(aApp);
            Cheats_QueueDaily(gSetup.Level());
        }
    }

    void KeyDown(KeyCode theKey) override
    {
        if (theKey == KEYCODE_ESCAPE)
            CloseMenu(mApp);
        else if (theKey == KEYCODE_LEFT)
            Step(-1);
        else if (theKey == KEYCODE_RIGHT)
            Step(1);
    }
};

static void CloseMenu(LawnApp* theApp)
{
    if (gDailyMenu == nullptr)
        return;
    DailyWidget* aMenu = gDailyMenu;
    gDailyMenu = nullptr;
    theApp->mWidgetManager->RemoveWidget(aMenu);
    theApp->SafeDeleteWidget(aMenu);
    if (theApp->mGameSelector)
        theApp->mWidgetManager->SetFocus(theApp->mGameSelector.get());
}

void Daily_OpenMenu(LawnApp* theApp)
{
    if (gDailyMenu || theApp->mPlayerInfo == nullptr)
        return;
    gDailyMenu = new DailyWidget(theApp);
    gDailyMenu->Resize(0, 0, BOARD_WIDTH, BOARD_HEIGHT);
    theApp->mWidgetManager->AddWidget(gDailyMenu);
    theApp->mWidgetManager->BringToFront(gDailyMenu);
    theApp->mWidgetManager->SetFocus(gDailyMenu);
}

// ============================================================================================
//  The level
// ============================================================================================

bool Daily_Active()
{
    return Cheats_IsDaily();
}

bool Daily_IsRandom()
{
    return Daily_Active() && gRandom;
}

void Daily_StartRandom(LawnApp* theApp)
{
    uint32_t aSeed = static_cast<uint32_t>(std::time(nullptr)) * 747796405u + static_cast<uint32_t>(std::clock()) * 2891336453u + gSeed;
    Begin(theApp, true, aSeed);
}

bool Daily_PlayedToday(LawnApp* theApp)
{
    return Load(theApp) && Played(TodayDate());
}

int Daily_RandomBest(LawnApp* theApp)
{
    return Load(theApp) ? gRandomBest : 0;
}

void Daily_SetPackets(Board* theBoard)
{
    if (!Daily_Active())
        return;
    if (gSetup.mSeeds.empty())
        gSetup = MakeSetup(gSeed);
    int aCount = std::min(DAILY_SEEDS, static_cast<int>(gSetup.mSeeds.size()));
    theBoard->mSeedBank->mNumPackets = aCount;
    for (int i = 0; i < aCount; i++)
        theBoard->mSeedBank->mSeedPackets[i].SetPacketType(gSetup.mSeeds[i]);
    theBoard->mSeedBank->UpdateWidth();
}

void Daily_OnInitLevel(Board* theBoard)
{
    if (!Daily_Active())
        return;
    gScore = 0;
    theBoard->mSunMoney = std::max(theBoard->mSunMoney, 150);   // the same start for everyone (a guess)
    if (!gRandom && Load(theBoard->mApp) && !Played(gRunDate))
    {
        gDays[gRunDate] = 0;   // today counts for the streak
        Save();
    }
}

void Daily_PickZombies(Board* theBoard)
{
    std::fill(std::begin(theBoard->mZombieAllowed), std::end(theBoard->mZombieAllowed), false);
    theBoard->mZombieAllowed[ZOMBIE_NORMAL] = true;
    theBoard->mZombieAllowed[ZOMBIE_FLAG] = true;
    for (ZombieType z : gSetup.mZombies)
        theBoard->mZombieAllowed[z] = true;
    if (Water(gSetup.mWorld))
        theBoard->mZombieAllowed[ZOMBIE_DUCKY_TUBE] = true;
}

int Daily_ZombiePoints(int theWave)
{
    return theWave * 2 / 5 + 1;   // like Adventure after it's finished, for everyone
}

void Daily_ZombieKilled(Zombie* theZombie)
{
    if (!Daily_Active() || theZombie->mMindControlled || theZombie->mBoard == nullptr ||
        theZombie->mBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    AddScore(10 * std::max(1, GetZombieDefinition(theZombie->mZombieType).mZombieValue));
}

std::string Daily_Won(LawnApp* theApp, Board* theBoard)
{
    int aMowers = 0;
    if (theBoard)
        for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
            if (theBoard->FindLawnMowerInRow(aRow))
                aMowers++;
    AddScore(500 + 150 * aMowers);
    if (gRandom)
        return std::format("You beat Random Run #{}! Score: {}. Best Random Run: {}.", gSeed % 100000, gScore, gRandomBest);
    if (gOldDay)
        return std::format("You beat the Daily Challenge for {}! Score: {}. Best that day: {}.", DateText(gRunDate), gScore,
            BestOn(theApp, gRunDate));
    return std::format("You beat the Daily Challenge for {}! Score: {}. Best today: {}. Streak: {} day{}.",
        DateText(gRunDate), gScore, BestOn(theApp, gRunDate), Streak(theApp), Streak(theApp) == 1 ? "" : "s");
}

void Daily_LevelName(std::string& theName)
{
    if (!Daily_Active())
        return;
    if (gRandom)
        theName = std::format("Random Run #{} - Score: {}", gSeed % 100000, gScore);
    else if (gOldDay)
        theName = std::format("Daily Challenge {} - Score: {} (best {})", DateText(gRunDate), gScore,
            gDays.count(gRunDate) ? gDays[gRunDate] : 0);
    else
        theName = std::format("Daily Challenge - Score: {} (best today {})", gScore, gDays.count(gRunDate) ? gDays[gRunDate] : 0);
}
