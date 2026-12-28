// PvZ 1.5: the mod's badges (see Badges.h)
#include "Badges.h"
#include "Board.h"
#include "Cheats.h"
#include "AbandonedDave.h"
#include "Daily.h"
#include "Gods.h"
#include "LightsOut.h"
#include "MessageWidget.h"
#include "PotFight.h"
#include "Purgatory.h"
#include "ShovelTools.h"
#include "ZombieLab.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "System/PlayerInfo.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include "misc/Rect.h"
#include <format>
#include <vector>

using namespace Sexy;

static const int BADGE_SLOT = 71;
static const int BADGE_FIRST_BIT = 13;
static const int BADGE_SLOT2_FIRST = BADGE_GIGA_COLLECTOR;   // v3.67: the first badge kept in mChallengeRecords[BADGE_SLOT2]
static const int BADGE_SLOT2 = 76;                                  // an mChallengeRecords slot no game mode uses

static const int BADGE_SLOT3_FIRST = BADGE_ABRACADABRA;      // v5.88: from here on in mPlaceHolderPlayerStats

struct BadgeDef
{
    const char* mName;
    const char* mDesc;
    const char* mMark;      // drawn on the medal
    Color       mColor;
};

static const BadgeDef kBadges[NUM_BADGES] = {
    { "Sky High",          "Defend the airship in Sky City.",                                 "SC", Color(120, 190, 255) },
    { "Dragon Slayer",     "Defeat the Zombot Dark Dragon in Sky 5.",                         "D",  Color(150, 90, 200) },
    { "Sky Gardener",      "Win the Skyshooter, Spinapple, Moon Bean and Sky Pot.",           "SG", Color(110, 210, 230) },
    { "Extinction Event",  "Beat Dino Marsh.",                                                "DM", Color(150, 200, 90) },
    { "Primal Instinct",   "Beat all 5 Jurassic Marsh levels.",                               "JM", Color(210, 160, 70) },
    { "Wall Walker",       "Travel to the Great Wall.",                                       "GW", Color(200, 70, 50) },
    { "Ox Tamer",          "Defeat the Ox-Demon King on Great Wall 5.",                       "OX", Color(230, 120, 40) },
    { "Mega Collector",    "Buy all four Mega plants from Crazy Dave.",                       "M",  Color(90, 90, 100) },
    { "Snow Day",          "Beat the Blizzard holiday special.",                              "SD", Color(230, 240, 255) },
    { "Holiday Spirit",    "Play during December.",                                           "HS", Color(220, 50, 60) },
    { "Snowball Fight",    "Roll an ice ball over snow to make a giant snowball.",            "SB", Color(190, 215, 255) },
    { "Mapmaker",          "Save a map in the Map Editor.",                                   "MM", Color(170, 130, 80) },
    { "Road Tested",       "Beat a map in the Map Player.",                                   "RT", Color(120, 170, 90) },
    { "Up for a Challenge", "Beat a level in any More menu challenge.",                       "C",  Color(240, 200, 70) },
    { "Rebel Rouser",      "Beat the Rebellion challenge.",                                   "R",  Color(220, 110, 240) },
    { "Power Snack",       "Feed Plant Food to a plant.",                                     "PF", Color(80, 200, 80) },
    { "Fusion Power",      "Fuse a peashooter onto the Mega Gatling Pea.",                    "F",  Color(60, 160, 60) },
    // v3.67
    { "Giga Collector",    "Win both Giga plants: the Giga Cattail and Scylla Leviathan.",    "G",  Color(90, 220, 140) },
    { "Deep Diver",        "Beat the Deep Sea challenge.",                                    "DS", Color(60, 140, 230) },
    { "Sea King",          "Defeat Giga Poseidon in Deep Sea 5.",                             "P",  Color(70, 110, 220) },
    { "Into the Dark",     "Find the secret Deep Dark Sea.",                                  "?",  Color(90, 60, 140) },
    { "Squid Hunter",      "Defeat the Squid Mech in Deep Dark Sea 5.",                       "SQ", Color(60, 60, 80) },
    { "Gladiator",         "Beat the Giga-Gladiantuar boss fight.",                           "GG", Color(200, 160, 90) },
    { "Touchdown",         "Beat the Football Mech boss fight.",                              "FM", Color(160, 110, 60) },
    { "Brains Deluxe",     "Get a streak of 10 in I, Zombie Endless Deluxe.",                 "IZ", Color(200, 90, 90) },
    { "Smash Deluxe",      "Get a streak of 10 in Vasebreaker Endless Deluxe.",               "VB", Color(200, 150, 90) },
    { "Survivor Deluxe",   "Survive 20 flags in Survival Endless Deluxe.",                    "SV", Color(130, 200, 90) },
    { "Zombotanist",       "Survive 20 flags in Zombotany Deluxe.",                           "ZT", Color(100, 180, 60) },
    // v4.55
    { "Rainbow of the Night", "Have a Pult-shroom in all 5 skin colors on the lawn at once in a Moon level.", "RN", Color(200, 120, 230) },
    { "Seeing Red",        "Beat 8 zombies during one blood moon.",                           "BM", Color(220, 40, 40) },
    { "Garlic Breath",     "Turn a Vampire Zombie to ash with a Garlic.",                     "GB", Color(235, 230, 200) },
    { "Big Payday",        "Beat a Bigfoot Zombie before he runs off.",                       "BF", Color(170, 120, 80) },
    { "Night Vision",      "Beat Lights Out! without planting a Plantern.",                   "LO", Color(120, 130, 190) },
    { "Tree Hugger",       "Beat Forest 5 without blowing up a bush.",                        "TH", Color(80, 170, 70) },
    // v5.88
    { "Abracadabra",      "Make a titan with a Jicamagicker trick.",                         "AB", Color(170, 110, 210) },
    { "Titan Team-Up",     "Fuse a titan with another one.",                                  "T",  Color(230, 150, 50) },
    { "Brain Freeze",      "Freeze 15 zombies with one Cryo Cannon shot.",                    "CC", Color(140, 220, 255) },
    { "Out of the Woods",  "Beat all 5 Forest levels.",                                       "FO", Color(60, 140, 60) },
    { "One Giant Leap",    "Beat all 10 Moon levels.",                                        "MO", Color(210, 210, 220) },
    { "Nobody Home",       "Beat all 10 Abandoned Dave levels.",                              "AD", Color(150, 125, 95) },
    { "Mad Scientist",     "Win every plant in Zombie Lab Endless.",                          "MS", Color(130, 230, 90) },
    { "God Squad",         "Win every god in The Gods.",                                      "GS", Color(255, 215, 90) },
    { "Lab Rat",           "Survive 20 flags in Zombie Lab Endless.",                         "LR", Color(170, 180, 190) },
    { "Time Served",       "Survive 10 flags in Zombie Purgatory.",                           "ZP", Color(220, 100, 60) },
    { "Handyman",          "Own every item from Crazy Dave's TOOLS pages.",                   "HM", Color(200, 140, 80) },
    { "Cold Snap",         "Beat Blizzard Survival.",                                         "CS", Color(200, 230, 255) },
    { "Pot Shot",          "Beat Pot Fight.",                                                 "PS", Color(200, 110, 70) },
    { "Science Fair",      "Beat the Fusion Lab.",                                            "SF", Color(90, 200, 190) },
    { "The Long Walk",     "Beat 19 Columns.",                                                "19", Color(160, 200, 80) },
    { "361 Tiles",         "Beat 19 19 19!",                                                  "361", Color(230, 90, 140) },
    { "Surrounded",        "Beat All Out Attack.",                                            "AO", Color(230, 80, 60) },
    { "Storm Chaser",      "Beat Thunderstrike.",                                             "ST", Color(245, 225, 80) },
    { "Two for One",       "Beat Double Trouble.",                                            "2",  Color(190, 100, 200) },
    { "Daily Dose",        "Beat a Daily Challenge.",                                         "DD", Color(255, 170, 90) },
    { "Checkmate",         "Win a game of Chess on HARD.",                                    "K",  Color(240, 235, 220) },
    { "Garden Guard",      "Hold out for 15 waves in Not Very Zen Garden.",                   "NZ", Color(110, 200, 120) },
    { "Glover",            "Use all six gloves in one level.",                                "GL", Color(235, 130, 110) },   // v5.89
};
static_assert(BADGE_SLOT3_FIRST - BADGE_GIGA_COLLECTOR <= 17, "bits 17 and up of slot 76 are the Moon levels");
static_assert(NUM_BADGES - BADGE_SLOT3_FIRST <= 32, "mPlaceHolderPlayerStats is one word");
static_assert(sizeof(kBadges) / sizeof(kBadges[0]) == NUM_BADGES, "a name for every badge");

static bool HasBit(const PlayerInfo* thePlayer, int theBadge)
{
    if (theBadge >= BADGE_SLOT3_FIRST)
        return (static_cast<uint32_t>(thePlayer->mPlaceHolderPlayerStats) >> (theBadge - BADGE_SLOT3_FIRST) & 1u) != 0;
    if (theBadge >= BADGE_SLOT2_FIRST)
        return (thePlayer->mChallengeRecords[BADGE_SLOT2] >> (theBadge - BADGE_SLOT2_FIRST) & 1u) != 0;
    return (thePlayer->mPurchases[BADGE_SLOT] >> (BADGE_FIRST_BIT + theBadge) & 1u) != 0;
}

static void SetBit(PlayerInfo* thePlayer, int theBadge)
{
    if (theBadge >= BADGE_SLOT3_FIRST)
        thePlayer->mPlaceHolderPlayerStats = static_cast<int32_t>(static_cast<uint32_t>(thePlayer->mPlaceHolderPlayerStats) | 1u << (theBadge - BADGE_SLOT3_FIRST));
    else if (theBadge >= BADGE_SLOT2_FIRST)
        thePlayer->mChallengeRecords[BADGE_SLOT2] |= 1u << (theBadge - BADGE_SLOT2_FIRST);
    else
        thePlayer->mPurchases[BADGE_SLOT] |= 1u << (BADGE_FIRST_BIT + theBadge);
}

// v5.88: the "<name> Achievement!" messages still to be shown, one after the other, so they don't wipe out "You unlocked the
// TANK MAW!" (or get wiped out by it)
static std::vector<int> gToShow;
static int gShowWait = 0;
static const int SHOW_WAIT_MAX = 1000;   // a message that stays up doesn't hold them back forever

static void ShowNext(LawnApp* theApp)
{
    if (gToShow.empty())
        return;
    Board* aBoard = theApp->mBoard;
    if (aBoard == nullptr || theApp->mGameScene != GameScenes::SCENE_PLAYING)
    {
        gToShow.clear();
        gShowWait = 0;
        return;
    }
    if (aBoard->mAdvice->IsBeingDisplayed() && ++gShowWait < SHOW_WAIT_MAX)
        return;
    gShowWait = 0;
    aBoard->DisplayAdvice(std::format("{} Achievement!", kBadges[gToShow.front()].mName), MESSAGE_STYLE_ACHIEVEMENT, AdviceType::ADVICE_NONE);
    theApp->PlaySample(SOUND_ACHIEVEMENT);
    gToShow.erase(gToShow.begin());
}

bool Badges_Has(LawnApp* theApp, int theBadge)
{
    return theApp && theApp->mPlayerInfo && theBadge >= 0 && theBadge < NUM_BADGES && HasBit(theApp->mPlayerInfo, theBadge);
}

bool Badges_Give(LawnApp* theApp, int theBadge, bool theQuiet)
{
    if (theApp == nullptr || theApp->mPlayerInfo == nullptr || theBadge < 0 || theBadge >= NUM_BADGES || Badges_Has(theApp, theBadge))
        return false;
    SetBit(theApp->mPlayerInfo, theBadge);
    theApp->mPlayerInfo->SaveDetails();
    if (!theQuiet && theApp->mBoard && theApp->mGameScene == GameScenes::SCENE_PLAYING)
        gToShow.push_back(theBadge);   // v5.88: ShowNext puts it on the lawn
    return true;
}

void Badges_GiveAll(PlayerInfo* thePlayer)
{
    for (int i = 0; i < NUM_BADGES; i++)
        SetBit(thePlayer, i);
}

static bool CheckState(LawnApp* theApp, bool theQuiet, std::string* theNew)
{
    PlayerInfo* p = theApp->mPlayerInfo;
    if (p == nullptr)
        return false;
    const uint32_t* s = p->mPurchases;
    bool aConds[NUM_BADGES] = {};
    aConds[BADGE_SKY_HIGH] = s[65] != 0;
    aConds[BADGE_DRAGON_SLAYER] = s[67] >= 5;
    aConds[BADGE_SKY_GARDENER] = s[66] && s[68] && s[69] && s[70];
    aConds[BADGE_EXTINCTION] = s[75] != 0;
    aConds[BADGE_PRIMAL] = (s[76] & 255u) >= 5;
    aConds[BADGE_WALL_WALKER] = (s[78] & 1) != 0;
    aConds[BADGE_OX_TAMER] = (s[79] & 255u) >= 5;
    aConds[BADGE_MEGA_COLLECTOR] = s[72] && s[73] && s[74] && s[77];
    aConds[BADGE_HOLIDAY_SPIRIT] = (s[71] & 4096) != 0;
    // v3.67
    const uint32_t* r = p->mChallengeRecords;
    aConds[BADGE_GIGA_COLLECTOR] = Cheats_GigaCattailUnlocked(theApp) && Cheats_ScyllaUnlocked(theApp);
    aConds[BADGE_DEEP_DIVER] = (s[78] & (1u << 16)) != 0;
    aConds[BADGE_SEA_KING] = Cheats_GigaCattailUnlocked(theApp);   // Deep Sea 5 beaten
    aConds[BADGE_INTO_THE_DARK] = (s[78] & (1u << 25)) != 0;
    aConds[BADGE_SQUID_HUNTER] = Cheats_ScyllaUnlocked(theApp);     // Deep Dark Sea 5 beaten
    aConds[BADGE_BRAINS_DELUXE] = r[79] >= 10;
    aConds[BADGE_SMASH_DELUXE] = r[78] >= 10;
    aConds[BADGE_SURVIVOR_DELUXE] = r[72] >= 20 || r[73] >= 20 || r[74] >= 20;
    aConds[BADGE_ZOMBOTANIST] = r[75] >= 20;
    // v5.88
    aConds[BADGE_OUT_OF_WOODS] = Cheats_MegaJalapenoUnlocked(theApp);   // Forest 5 beaten
    aConds[BADGE_GIANT_LEAP] = Cheats_MoonLevelsBeaten(theApp) >= 10;
    aConds[BADGE_NOBODY_HOME] = Cheats_DaveLevelsBeaten(theApp) >= NUM_DAVE_LEVELS;
    aConds[BADGE_MAD_SCIENTIST] = Gods_OwnsAll(false);
    aConds[BADGE_GOD_SQUAD] = Gods_OwnsAll(true);
    aConds[BADGE_LAB_RAT] = r[ZOMBIE_LAB_ENDLESS_RECORD] >= 20;
    aConds[BADGE_TIME_SERVED] = r[PURGATORY_RECORD] >= 10;
    aConds[BADGE_HANDYMAN] = true;
    for (int i = SHOVEL_TOOL_SHOVEL + 1; i < NUM_SHOVEL_TOOLS; i++)
        aConds[BADGE_HANDYMAN] = aConds[BADGE_HANDYMAN] && ShovelTools_Owned(theApp, i);
    aConds[BADGE_COLD_SNAP] = r[BLIZZARD_SURVIVAL_RECORD] >= SURVIVAL_NORMAL_FLAGS;
    aConds[BADGE_POT_SHOT] = PotFight_Beaten(theApp);
    bool aAny = false;
    for (int i = 0; i < NUM_BADGES; i++)
    {
        if (aConds[i] && Badges_Give(theApp, i, theQuiet))
        {
            aAny = true;
            if (theNew)
                *theNew += std::format(" New achievement: {}!", kBadges[i].mName);
        }
    }
    return aAny;
}

void Badges_Check(LawnApp* theApp)
{
    ShowNext(theApp);
    static int sTimer = 0;
    if (++sTimer < 50)
        return;
    sTimer = 0;
    if (theApp->mPlayerInfo == nullptr || Cheats_IsFullUnlockProfile(theApp->mPlayerInfo))
        return;
    CheckState(theApp, false, nullptr);
}

std::string Badges_OnChallengeWon(LawnApp* theApp, int theChallengeType)
{
    std::string aNew;
    if (theApp->mPlayerInfo == nullptr)
        return aNew;
    CheckState(theApp, true, &aNew);   // the win may have just opened something (Sky City, a level...)
    if (Board* aBoard = theApp->mBoard)   // v4.55
    {
        if (LightsOut_Active() && !(aBoard->mModFlags & BOARD_PLANTERN_PLANTED) && Badges_Give(theApp, BADGE_NIGHT_VISION, true))
            aNew += std::format(" New achievement: {}!", kBadges[BADGE_NIGHT_VISION].mName);
        if (Cheats_ForestLevel() == 5 && !(aBoard->mModFlags & BOARD_BUSH_BURNED) && Badges_Give(theApp, BADGE_TREE_HUGGER, true))
            aNew += std::format(" New achievement: {}!", kBadges[BADGE_TREE_HUGGER].mName);
    }
    int aBadge = -1, aSecond = -1;
    switch (theChallengeType)   // v5.88
    {
    case CHALLENGE_FUSION_LAB:      aSecond = BADGE_SCIENCE_FAIR; break;
    case CHALLENGE_LONG_LAWN:       aSecond = BADGE_LONG_WALK; break;
    case CHALLENGE_LONG_BOTH:       aSecond = BADGE_361; break;
    case CHALLENGE_ALL_OUT:         aSecond = BADGE_SURROUNDED; break;
    case CHALLENGE_THUNDERSTRIKE:   aSecond = BADGE_STORM_CHASER; break;
    case CHALLENGE_DOUBLE_TROUBLE:  aSecond = BADGE_TWO_FOR_ONE; break;
    case CHALLENGE_DAILY:           aSecond = Daily_IsRandom() ? -1 : BADGE_DAILY_DOSE; break;
    default: break;
    }
    if (theChallengeType == CHALLENGE_HOLIDAY_BLIZZARD)
        aBadge = BADGE_SNOW_DAY;
    else if (theChallengeType == CHALLENGE_CUSTOM_MAP)
        aBadge = BADGE_ROAD_TESTED;
    else if (theChallengeType == CHALLENGE_GLADIANTUAR)
        aBadge = BADGE_GLADIATOR;    // v3.67
    else if (theChallengeType == CHALLENGE_FOOTBALL_MECH)
        aBadge = BADGE_TOUCHDOWN;    // v3.67
    else if ((theChallengeType >= CHALLENGE_FRIENDLY_FIRE && theChallengeType <= CHALLENGE_MIRROR) || theChallengeType == CHALLENGE_BORDERLINE || theChallengeType == CHALLENGE_DOUBLE_TROUBLE || theChallengeType == CHALLENGE_GARG_FEAST || theChallengeType == CHALLENGE_FOOTBALL_MATCH || theChallengeType == CHALLENGE_FOURTH_OF_JULY || theChallengeType == CHALLENGE_ZOMBIE_LAB)   // v2.99: Football Match; v2.83: Borderline too (v2.85: and Double Trouble, v2.92: Gargantuar's Feast)
    {
        aBadge = BADGE_CHALLENGER;
        if (theChallengeType == CHALLENGE_REBELLION)
            aSecond = BADGE_REBEL;
    }
    for (int b : { aBadge, aSecond })
        if (b >= 0 && Badges_Give(theApp, b, true))
            aNew += std::format(" New achievement: {}!", kBadges[b].mName);
    return aNew;
}

// ---- the list on the Achievements screen, laid out like the vanilla one ----

static const int ROW_H = 57;

int Badges_ListHeight()
{
    return ((NUM_BADGES + 1) / 2) * ROW_H;
}

static void DrawMedal(Graphics* g, int x, int y, const BadgeDef& theBadge, bool theEarned)
{
    int a = theEarned ? 255 : 60;
    // ribbon
    g->SetColor(Color(200, 40, 40, a));
    g->FillRect(x + 16, y, 9, 20);
    g->SetColor(Color(40, 80, 200, a));
    g->FillRect(x + 31, y, 9, 20);
    // a round medal: rows of a circle, radius 18, centered at (28, 34)
    Color aRim(150, 110, 30, a);
    Color aFace = theEarned ? theBadge.mColor : Color(120, 120, 120, a);
    for (int dy = -19; dy <= 19; dy++)
    {
        int aHalf = static_cast<int>(sqrtf(static_cast<float>(19 * 19 - dy * dy)));
        g->SetColor(aRim);
        g->FillRect(x + 28 - aHalf, y + 34 + dy, aHalf * 2, 1);
        if (dy > -17 && dy < 17)
        {
            int aIn = static_cast<int>(sqrtf(static_cast<float>(16 * 16 - dy * dy)));
            g->SetColor(aFace);
            g->FillRect(x + 28 - aIn, y + 34 + dy, aIn * 2, 1);
        }
    }
    PvzpDrawString(g, theBadge.mMark, x + 28, y + 41, FONT_HOUSEOFTERROR16, theEarned ? Color(40, 30, 20) : Color(70, 70, 70, a), DS_ALIGN_CENTER);
}

void Badges_Draw(Graphics* g, LawnApp* theApp, int theTopY)
{
    // v2.25: they carry on the vanilla list (same rows, same fonts), right after the 20th
    for (int i = 0; i < NUM_BADGES; i++)
    {
        bool aHas = Badges_Has(theApp, i);
        int aX = i % 2 == 0 ? 120 : 410;
        int aY = theTopY + ROW_H * (i / 2);
        DrawMedal(g, aX, aY, kBadges[i], aHas);
        int aTextX = aX + 70, aTextY = aY + 16;
        g->SetFont(FONT_DWARVENTODCRAFT15);
        g->SetColor(Color(21, 175, 0));
        g->DrawString(kBadges[i].mName, aTextX, aTextY);
        g->SetFont(FONT_DWARVENTODCRAFT12);
        g->SetColor(Color(255, 255, 255));
        g->WriteWordWrapped(Rect(aTextX, aTextY + 3, 212, 60), kBadges[i].mDesc, 12);
    }
}
