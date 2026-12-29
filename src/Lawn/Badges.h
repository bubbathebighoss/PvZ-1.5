#pragma once

// =====================================================================================
//  PvZ 1.5 badges (v2.24): the mod's own achievements, listed under the vanilla ones on
//  the Achievements screen. Kept as bits 13.. of mPurchases[71] (every save slot is used;
//  the low bits of 71 are the air zombie / dinosaur / holiday flags).
// =====================================================================================

#include <cstdint>
#include <string>

class LawnApp;
namespace Sexy { class Graphics; }

enum BadgeId
{
    BADGE_SKY_HIGH,         // beat Sky City
    BADGE_DRAGON_SLAYER,    // beat Sky 5
    BADGE_SKY_GARDENER,     // the four sky plants
    BADGE_EXTINCTION,       // beat Dino Marsh
    BADGE_PRIMAL,           // beat all 5 Jurassic Marsh levels
    BADGE_WALL_WALKER,      // travel to the Great Wall
    BADGE_OX_TAMER,         // beat Great Wall 5
    BADGE_MEGA_COLLECTOR,   // all four Mega plants
    BADGE_SNOW_DAY,         // beat the Blizzard holiday special
    BADGE_HOLIDAY_SPIRIT,   // play in December
    BADGE_SNOWBALL,         // make a giant snowball (not in Sandbox)
    BADGE_MAPMAKER,         // save a custom map
    BADGE_ROAD_TESTED,      // beat a custom map
    BADGE_CHALLENGER,       // beat a More menu challenge
    BADGE_REBEL,            // beat Rebellion
    BADGE_POWER_SNACK,      // use Plant Food on a plant (not in Sandbox)
    BADGE_FUSION,           // fuse a peashooter onto the Mega Gatling Pea (not in Sandbox)
    // v3.67 (Bubba: "make new badges"): slot 71 is full, so these are bits of mChallengeRecords[BADGE_SLOT2] (76, unused)
    BADGE_GIGA_COLLECTOR,   // win both Giga plants: the Giga Cattail and Scylla Leviathan (the Sea-shroom's Giga)
    BADGE_DEEP_DIVER,       // beat the Deep Sea challenge
    BADGE_SEA_KING,         // defeat Giga Poseidon (Deep Sea 5)
    BADGE_INTO_THE_DARK,    // find the Deep Dark Sea
    BADGE_SQUID_HUNTER,     // defeat the Squid Mech (Deep Dark Sea 5)
    BADGE_GLADIATOR,        // beat the Giga-Gladiantuar boss fight
    BADGE_TOUCHDOWN,        // beat the Football Mech boss fight
    BADGE_BRAINS_DELUXE,    // a streak of 10 in I, Zombie Endless Deluxe
    BADGE_SMASH_DELUXE,     // a streak of 10 in Vasebreaker Endless Deluxe
    BADGE_SURVIVOR_DELUXE,  // 20 flags in Survival Endless Deluxe
    BADGE_ZOMBOTANIST,      // 20 flags in Zombotany Deluxe
    // v4.55 (Bubba's Rainbow of the Night, and five more). These fill mChallengeRecords[76] up to bit 16; 17 and up are taken.
    BADGE_RAINBOW,          // a Pult-shroom in every color of the skin on the lawn at once, in a Moon level
    BADGE_SEEING_RED,       // beat 8 zombies while one blood moon is up
    BADGE_GARLIC_BREATH,    // a Vampire Zombie bites a Garlic (not in Sandbox)
    BADGE_BIG_PAYDAY,       // beat a Bigfoot Zombie before he runs off (not in Sandbox)
    BADGE_NIGHT_VISION,     // beat Lights Out! without planting a Plantern
    BADGE_TREE_HUGGER,      // beat Forest 5 without blowing up a bush
    // v5.88 (Bubba: "add new achievements"; all of these are Claude's picks). Slot 76 is full too, so from here on they are the bits of
    // PlayerInfo::mPlaceHolderPlayerStats, a word every version saves and nothing used: there are 32 bits.
    BADGE_ABRACADABRA,      // Jicamagicker makes a titan (not in Sandbox)
    BADGE_TITAN_TEAM_UP,    // fuse a titan with another one (not in Sandbox)
    BADGE_BRAIN_FREEZE,     // one Cryo Cannon shot freezes 15 zombies (not in Sandbox)
    BADGE_OUT_OF_WOODS,     // beat all 5 Forest levels
    BADGE_GIANT_LEAP,       // beat all 10 Moon levels
    BADGE_NOBODY_HOME,      // beat all 10 Abandoned Dave levels
    BADGE_MAD_SCIENTIST,    // every Zombie Lab Endless plant
    BADGE_GOD_SQUAD,        // every god
    BADGE_LAB_RAT,          // 20 flags in Zombie Lab Endless
    BADGE_TIME_SERVED,      // 10 flags in Zombie Purgatory
    BADGE_HANDYMAN,         // own every item
    BADGE_COLD_SNAP,        // beat Blizzard Survival
    BADGE_POT_SHOT,         // beat Pot Fight
    BADGE_SCIENCE_FAIR,     // beat the Fusion Lab
    BADGE_LONG_WALK,        // beat 19 Columns
    BADGE_361,              // beat 19 19 19!
    BADGE_SURROUNDED,       // beat All Out Attack
    BADGE_STORM_CHASER,     // beat Thunderstrike
    BADGE_TWO_FOR_ONE,      // beat Double Trouble
    BADGE_DAILY_DOSE,       // beat a Daily Challenge
    BADGE_CHECKMATE,        // beat the computer at Chess with every move on HARD
    BADGE_GARDEN_GUARD,     // 15 waves in Not Very Zen Garden
    BADGE_GLOVER,           // v5.89 (Bubba): use every glove in one level (not in Sandbox; eight since v5.92)
    NUM_BADGES
};

bool        Badges_Has(LawnApp* theApp, int theBadge);
// Earns a badge (saved at once). Unless quiet, a board being played shows "<name> Achievement!" as soon as no other message is up (v5.88).
bool        Badges_Give(LawnApp* theApp, int theBadge, bool theQuiet = false);
class PlayerInfo;
void        Badges_GiveAll(PlayerInfo* thePlayer);                 // Full Unlock
void        Badges_Check(LawnApp* theApp);                         // badges that follow from the save (beaten levels, plants)
std::string Badges_OnChallengeWon(LawnApp* theApp, int theChallengeType);   // " New badge: X!" for the win dialog
void        Badges_Draw(Sexy::Graphics* g, LawnApp* theApp, int theTopY);   // the list on the Achievements screen
int         Badges_ListHeight();
