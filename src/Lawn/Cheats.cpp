#include "PultShroom.h"   // v4.55
#include "GigaDancer.h"
#include "OddHats.h"
#include "TestZombie.h"
#include "PotFight.h"
#include "ShovelTools.h"   // PvZ 1.5 (v3.78)
#include "GloveShot.h"     // PvZ 1.5 (v5.90)
#include <cctype>    // v3.54
#include <cstring>
#include "Gladiantuar.h"
#include "KernelTitans.h"
#include "JuggerNut.h"
#include "CabbageCannon.h"   // PvZ 1.5 (v5.83)
#include "Football.h"   // PvZ 1.5 (v2.99)
#include "Board.h"
#include "ModArt.h"
#include "SandboxTiles.h"   // PvZ 1.5: the Sandbox TILES tab
#include "CustomMaps.h"     // PvZ 1.5: the Map Editor and Map Player
#include "Blizzard.h"       // PvZ 1.5: Blizzard weather, slowed plants
#include <vector>
#include "Plant.h"
#include "Zombie.h"
#include "Cheats.h"
#include "Gloves.h"
#include "System/Music.h"
#include "TankMaw.h"
#include "GatlingTurret.h"
#include "AbandonedDave.h"
#include "LongLawn.h"
#include "DeepSea.h"   // v3.13: Surfboard Zombie
#include "Leaderboard.h"   // v3.76: Deep Dark Sea Endless's leaderboard
#include "DinoMarsh.h"
#include "GreatWallImage.h"
#include "HolidayImage.h"
#include "PlantoweenImage.h"   // PvZ 1.5 (v2.27)
#include "FoodFightImage.h"    // PvZ 1.5 (v2.31)
#include "ZombieLabImage.h"    // PvZ 1.5 (v3.92)
#include "MainMenu.h"          // PvZ 1.5 (v5.29)
#include "ForestImage.h"       // PvZ 1.5 (v4.36)
#include "Forest.h"
#include "Moon.h"
#include "LightsOut.h"
#include "Thunderstrike.h" // v4.92
#include "LeafBlower.h"
#include "Lumberjack.h"   // v4.42
#include "MegaJalapeno.h"   // v4.48
#include "BloodOrange.h"   // v4.60
#include "LightningReed.h" // v4.62
#include "Bigfoot.h"      // v4.45
#include "Hunter.h"       // v4.47
#include "Vampire.h"      // v4.50
#include "Skeleton.h"     // v4.58
#include "PhantomKnight.h"
#include "Scarecrow.h"    // v4.61
#include "ZombieMaker.h"       // PvZ 1.5 (v3.96)
#include "ZombieLab.h"    // PvZ 1.5 (v3.93)
#include "Gods.h"        // v4.01
#include "Purgatory.h"   // PvZ 1.5 (v4.17)
#include "DebugPlants.h" // v4.95
#include "Street.h"   // PvZ 1.5 (v2.48): Crazy Dave's Street
#include "Chess.h"    // PvZ 1.5 (v3.18)
#include "AutoBattle.h"   // PvZ 1.5 (v4.13)
#include "Versus.h"
#include "VersusTeams.h"   // v4.57       // PvZ 1.5 (v4.29)
#include "Zombotany3.h"
#include "Paintbrush.h"   // v3.85
#include "Daily.h"
#include "SandboxStats.h"   // v4.52
#include "JackBalloon.h"   // v3.89
#include "Chrono.h"        // v3.91
#include "ZombotanyDeluxe.h"   // PvZ 1.5 (v3.32)   // PvZ 1.5 (v2.76)
#include "PuzzleWorlds.h"   // PvZ 1.5 (v2.79)
#include "IZombieDeluxe.h"   // PvZ 1.5 (v2.93)
#include "Badges.h"   // PvZ 1.5 (v2.24): the mod's badges   // PvZ 1.5 (v2.22): the Blizzard holiday picture
#include <ctime>
#include "graphics/GLImage.h"
#include <fstream>
#include <memory>
#include "Cutscene.h"
#include "PlantFood.h"
#include "SeedPacket.h"
#include "Projectile.h"
#include "GridItem.h"
#include "../PvzpLib/Reanimator.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpParticle.h"
#include "../PvzpLib/EffectSystem.h"
#include "Widget/GameButton.h"
#include "CursorObject.h"
#include "System/PlayerInfo.h"
#include "System/ProfileMgr.h"
#include "System/ReanimationLawn.h"
#include "Widget/GameSelector.h"
#include "Widget/SeedChooserScreen.h"
#include "FileSystem.h"
#include "misc/Buffer.h"
#include <sstream>
#include <map>
#include "widget/Widget.h"
#include "widget/Dialog.h"
#include "Widget/ChallengeScreen.h"
#include "Widget/AchievementsScreen.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include "../PvzpLib/PvzpStringFile.h"
#include "widget/WidgetManager.h"
#include <algorithm>
#include <cmath>
#include "SurvivalDeluxe.h"   // v3.03
#include "NotZen.h"   // PvZ 1.5 (v5.47)
#include <format>
#include <vector>

using namespace Sexy;

// =====================================================================================
//  Full Unlock
// =====================================================================================

static const int CHEATS_DIALOG_ID = 20101;

bool Cheats_IsFullUnlockProfile(PlayerInfo* thePlayer)
{
    return thePlayer && thePlayer->mPurchases[CHEATS_FULL_UNLOCK_INDEX] == CHEATS_FULL_UNLOCK_MARK;
}

bool Cheats_CanFullUnlock(LawnApp* theApp)
{
    // Once you're on the clone, Full Unlock is gone
    return theApp->mPlayerInfo && !Cheats_IsFullUnlockProfile(theApp->mPlayerInfo);
}

bool Cheats_ConfirmFullUnlock(LawnApp* theApp)
{
    int aResult = theApp->LawnMessageBox(
        CHEATS_DIALOG_ID,
        "FULL UNLOCK",
        "WHEN YOU USE THIS YOUR SAVE FILE IS CLONED. YOU CAN SWITCH OVER ANY TIME.",
        "Clone It",
        "Cancel",
        2);
    return aResult == 1000;
}

static void AddPottedPlant(PlayerInfo* thePlayer, SeedType theSeedType, GardenType theGarden, int theX, int theY)
{
    if (thePlayer->mNumPottedPlants >= MAX_POTTED_PLANTS)
        return;

    PottedPlant* aPlant = &thePlayer->mPottedPlant[thePlayer->mNumPottedPlants++];
    aPlant->InitializePottedPlant(theSeedType);
    aPlant->mWhichZenGarden = theGarden;
    aPlant->mX = theX;
    aPlant->mY = theY;
    aPlant->mPlantAge = PottedPlantAge::PLANTAGE_FULL;
    aPlant->mPlantNeed = PottedPlantNeed::PLANTNEED_NONE;
}

// PvZ 1.5 (v2.28): just the mod's unlocks (plants, levels, flags, badges). Full Unlock runs it once when it makes the
// profile; Cheats_UpdateApp runs it again whenever a full-unlock profile is loaded, so one made by an older version
// gets whatever was added since (like the Ghost Pepper). Only ORs flags and fills in counts, so it's safe to repeat;
// it leaves the skins' on/off switches, coins, the Zen Garden and the consumables alone.
// v2.38: Full Unlock fills the gardens with full-grown plants, one of each of the 40 normal plants:
// mushrooms in the Mushroom Garden (8 spots, exactly the 8 mushrooms), Lily Pad, Tangle Kelp and Sea-shroom
// in the Aquarium, the other 29 in the Zen Garden (32 spots). A plant the profile already has anywhere is
// skipped, and it's done once (slot 78 bit 4096), so plants sold afterwards don't come back.
// v2.39: first, repeats in the gardens are taken out (one of each seed stays): Full Unlock used to fill every
// spot with 32 Melon-pults, 8 Magnet-shrooms and 8 Sea-shrooms, so v2.38 found no room (bit 2048 was that try).
static const uint32_t ZEN_FILLED_BIT = 4096;
// PvZ 1.5 (v4.10, Bubba: "watered is for zen garden"): once the Fire Pea is earned, one grown Fire Pea is put in the
// Zen Garden (main garden, first free spot), once per profile: mChallengeRecords[76] bit 31.
static const uint32_t FIRE_PEA_GARDEN_BIT = 1u << 31;
static void GiveFirePeaToGarden(LawnApp* theApp)
{
    PlayerInfo* aPlayer = theApp->mPlayerInfo;
    if (aPlayer == nullptr || (aPlayer->mChallengeRecords[76] & FIRE_PEA_GARDEN_BIT) || !Gods_Owns(SeedType::SEED_FIRE_PEA))
        return;
    if (theApp->mBoard && theApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
        return;   // not while the garden is open (it would come back when it closes)
    for (int i = 0; i < aPlayer->mNumPottedPlants; i++)
        if (aPlayer->mPottedPlant[i].mSeedType == SeedType::SEED_FIRE_PEA)
        {
            aPlayer->mChallengeRecords[76] |= FIRE_PEA_GARDEN_BIT;
            return;
        }
    if (aPlayer->mNumPottedPlants >= MAX_POTTED_PLANTS)
        return;   // no room yet: tried again later
    for (int y = 0; y < 4; y++)
        for (int x = 0; x < 8; x++)
        {
            bool aTaken = false;
            for (int i = 0; i < aPlayer->mNumPottedPlants; i++)
            {
                const PottedPlant& aPot = aPlayer->mPottedPlant[i];
                if (aPot.mWhichZenGarden == GardenType::GARDEN_MAIN && aPot.mX == x && aPot.mY == y)
                    aTaken = true;
            }
            if (aTaken)
                continue;
            PottedPlant& aPot = aPlayer->mPottedPlant[aPlayer->mNumPottedPlants++];
            aPot.InitializePottedPlant(SeedType::SEED_FIRE_PEA);
            aPot.mWhichZenGarden = GardenType::GARDEN_MAIN;
            aPot.mX = x;
            aPot.mY = y;
            aPot.mPlantAge = PottedPlantAge::PLANTAGE_FULL;
            aPlayer->mChallengeRecords[76] |= FIRE_PEA_GARDEN_BIT;
            aPlayer->SaveDetails();
            return;
        }
}

static void FillZenGardens(PlayerInfo* thePlayer)
{
    if (thePlayer->mPurchases[78] & ZEN_FILLED_BIT)
        return;
    thePlayer->mPurchases[78] |= ZEN_FILLED_BIT | 2048;
    {
        bool aSeen[SeedType::NUM_SEEDS_IN_CHOOSER + 2] = {};
        int aKept = 0;
        for (int i = 0; i < thePlayer->mNumPottedPlants; i++)
        {
            PottedPlant aPot = thePlayer->mPottedPlant[i];
            int aSeed = aPot.mSeedType;
            bool aInGarden = aPot.mWhichZenGarden != GardenType::GARDEN_WHEELBARROW;
            if (aInGarden && aSeed >= 0 && aSeed < static_cast<int>(std::size(aSeen)))
            {
                if (aSeen[aSeed])
                    continue;   // a repeat: taken out to make room
                aSeen[aSeed] = true;
            }
            thePlayer->mPottedPlant[aKept++] = aPot;
        }
        thePlayer->mNumPottedPlants = aKept;
    }
    for (int s = SeedType::SEED_PEASHOOTER; s <= SeedType::SEED_MELONPULT; s++)
    {
        SeedType aSeed = static_cast<SeedType>(s);
        bool aHave = false;
        for (int i = 0; i < thePlayer->mNumPottedPlants; i++)
            if (thePlayer->mPottedPlant[i].mSeedType == aSeed)
                aHave = true;
        if (aHave || thePlayer->mNumPottedPlants >= MAX_POTTED_PLANTS)
            continue;
        GardenType aGarden = Plant::IsAquatic(aSeed) ? GardenType::GARDEN_AQUARIUM :
            Plant::IsNocturnal(aSeed) ? GardenType::GARDEN_MUSHROOM : GardenType::GARDEN_MAIN;
        int aRows = aGarden == GardenType::GARDEN_MAIN ? 4 : 1;   // the Mushroom Garden and Aquarium have 8 spots in one row
        int aSpotX = -1, aSpotY = -1;
        for (int y = 0; y < aRows && aSpotX < 0; y++)
            for (int x = 0; x < 8 && aSpotX < 0; x++)
            {
                bool aTaken = false;
                for (int i = 0; i < thePlayer->mNumPottedPlants; i++)
                {
                    const PottedPlant& aPot = thePlayer->mPottedPlant[i];
                    if (aPot.mWhichZenGarden == aGarden && aPot.mX == x && aPot.mY == y)
                        aTaken = true;
                }
                if (!aTaken)
                {
                    aSpotX = x;
                    aSpotY = y;
                }
            }
        if (aSpotX < 0)
            continue;   // that garden is full
        PottedPlant& aPot = thePlayer->mPottedPlant[thePlayer->mNumPottedPlants++];
        aPot.InitializePottedPlant(aSeed);
        aPot.mWhichZenGarden = aGarden;
        aPot.mX = aSpotX;
        aPot.mY = aSpotY;
        aPot.mPlantAge = PottedPlantAge::PLANTAGE_FULL;
    }
}

// PvZ 1.5 (v4.36, Bubba): the Forest, a tab of Extra Levels: 5 levels, in order, the first one always open.
// mChallengeRecords[76] bits 20-22: how many are beaten (its other bits are badges, the Lab plants and the gods).
static const int NUM_FOREST_LEVELS = 5;
static const int FOREST_SLOT = 76;
static const int FOREST_LEVELS_SHIFT = 20;
static const int kForestAdventure[NUM_FOREST_LEVELS] = { 4, 6, 7, 8, 9 };   // day levels: flat, no pool
static const char* kForestNames[NUM_FOREST_LEVELS] = { "Edge of the Woods", "Rustling Leaves", "Tangled Trail", "Lights Out!", "Heart of the Forest" };
static const char* kForestInfo[NUM_FOREST_LEVELS] = {
    "3 bushes that plants can't see through. Watch for Leaf Blowers!",
    "5 bushes, plus Pole Vaulters, Bucketheads and Lumberjacks.",
    "6 bushes, plus Newspaper and Screen Door Zombies.",
    "Pitch black! Your mouse is the light. Plants on a belt.",
    "10 bushes, Hunters, Dancers, Jack-in-the-Boxes and Ladders." };
static const char* kForestReward[NUM_FOREST_LEVELS] = { "BEESHOOTER", "CHARD GUARD", "BONK CHOY", "LUME-SHROOM", "MEGA JALAPENO" };
static int ForestLevelsBeaten(const PlayerInfo* thePlayer)
{
    return thePlayer ? std::min(NUM_FOREST_LEVELS, static_cast<int>((static_cast<uint32_t>(thePlayer->mChallengeRecords[FOREST_SLOT]) >> FOREST_LEVELS_SHIFT) & 7u)) : 0;
}
static void SetForestLevelsBeaten(PlayerInfo* thePlayer, int theCount)
{
    uint32_t aValue = static_cast<uint32_t>(thePlayer->mChallengeRecords[FOREST_SLOT]);
    aValue = (aValue & ~(7u << FOREST_LEVELS_SHIFT)) | (static_cast<uint32_t>(std::clamp(theCount, 0, NUM_FOREST_LEVELS)) << FOREST_LEVELS_SHIFT);
    thePlayer->mChallengeRecords[FOREST_SLOT] = aValue;
}
bool Cheats_BeeshooterUnlocked(LawnApp* theApp)
{
    return theApp && ForestLevelsBeaten(theApp->mPlayerInfo) >= 1;
}
bool Cheats_ChardGuardUnlocked(LawnApp* theApp)
{
    return theApp && ForestLevelsBeaten(theApp->mPlayerInfo) >= 2;   // v4.39
}
bool Cheats_BonkChoyUnlocked(LawnApp* theApp)
{
    return theApp && ForestLevelsBeaten(theApp->mPlayerInfo) >= 3;   // v4.43
}
bool Cheats_LumeShroomUnlocked(LawnApp* theApp)
{
    return theApp && ForestLevelsBeaten(theApp->mPlayerInfo) >= 4;   // v4.46
}
bool Cheats_MegaJalapenoUnlocked(LawnApp* theApp)
{
    return theApp && ForestLevelsBeaten(theApp->mPlayerInfo) >= 5;   // v4.48
}

// PvZ 1.5 (v4.49, Bubba): the Moon, the next tab: 5 night roof levels on the game's own Moon backdrop, in order, the
// first one always open. mChallengeRecords[76] bits 17-19: how many are beaten. v4.65: 10 levels.
static const int NUM_MOON_LEVELS = 10;   // v4.65 (Bubba): was 5
static const int NUM_FIRST_MOON_LEVELS = 5;   // counted in MOON_SLOT; the ones after them in mPurchases[79] bits 14-16, that slot is full
static const int MOON_SLOT = 76;
static const int MOON_LEVELS_SHIFT = 17;
static const int MOON_MORE_SLOT = 79;
static const int MOON_MORE_SHIFT = 14;
static const int kMoonAdventure[NUM_MOON_LEVELS] = { 41, 42, 43, 46, 48, 44, 47, 46, 47, 48 };   // roof levels: 5, 4, then 3 columns of Flower Pots
static const int kMoonWaves[NUM_MOON_LEVELS] = { 10, 20, 20, 20, 30, 30, 30, 30, 30, 40 };       // a huge wave every 10 (a guess)
static const int kMoonPoints[NUM_MOON_LEVELS] = { 100, 100, 100, 100, 100, 115, 125, 140, 155, 170 };   // v4.65: % of the usual zombies (a guess)
static const char* kMoonNames[NUM_MOON_LEVELS] = { "Moon Landing", "Moonlight", "Dark Side", "Red Rising", "Blood Moon",
    "Crater Field", "Heavy Steps", "Red Midnight", "Eclipse", "Zomboss Moon" };
static const char* kMoonInfo[NUM_MOON_LEVELS] = {
    "Night on the roof. Watch the sky in the huge wave!",
    "2 huge waves, plus Bucketheads, Newspapers and Skeletons.",
    "The blood moon comes twice! Plus Screen Doors and Bungees.",
    "Plus Football, Ladder and Scarecrow Zombies.",
    "3 huge waves, 3 blood moons in each! Plus Phantom Knights.",
    "Bigger waves, plus Pogo Zombies and Imps.",
    "Plus Gargantuars. They get fast in the red light too!",
    "4 blood moons in every huge wave.",
    "Plus Giga-gargantuars.",
    "A tougher Dr. Zomboss! Bring an Ice-shroom and a Jalapeno." };
static const char* kMoonReward[NUM_MOON_LEVELS] = { "PULT-SHROOM", "MORTAR-SHROOM", "BLOOD ORANGE", "LIGHTNING REED", "VOLT-SHROOM",
    "UNROOTED-SHROOM", "ZAPTAIL", "BOWLING BULB", "", "MEGA BOWLING BULB in the shop" };   // v4.55, v4.56, v4.60, v4.62, v4.63, v4.65, v4.66, v4.68 (9: Bubba hasn't picked a prize yet)
// v5.10 (Bubba): Abandoned Dave, 10 levels in order, the first one always open (AbandonedDave.cpp). How many are beaten:
// mPurchases[76] bits 8-11 (its low byte is Jurassic Marsh's)
static const int DAVE_SLOT = 76;
static const int DAVE_SHIFT = 8;
static const uint32_t JICAMA_AND_TITANS = 524287u << 13;   // v5.45: 31 is the Armor Pumpkin; v5.40: 29 and 30 are the Force-shroom and Angler-shroom (28 is the Juggerboard).   // v5.38: 26 and 27 are the Peanut Titan and Chompizilla.   // v5.37: 25 is the Iceberg Lettuce.   // v5.35: 22 to 24 are the cousin pults.   v5.21: in the same slot, Jicamagicker (kLabPlants in Gods.cpp; v5.31: bit 18 is the Marigold Sprout there, v5.32: 19 the Goo-shroom, v5.33: 20 the Goo Peashooter) and every titan (GatlingTurret.cpp; v5.28: it only had the turret, so Full Unlock took the others away again)
static const uint32_t ACID_MOVED = 1u << 12;   // v5.20: in the same slot, this profile has been checked for an Acid-shroom won in Pot Fight
static int DaveLevelsBeaten(const PlayerInfo* thePlayer)
{
    return thePlayer ? std::min(NUM_DAVE_LEVELS, static_cast<int>((static_cast<uint32_t>(thePlayer->mPurchases[DAVE_SLOT]) >> DAVE_SHIFT) & 15u)) : 0;
}

static int MoonLevelsBeaten(const PlayerInfo* thePlayer)
{
    if (thePlayer == nullptr)
        return 0;
    int aFirst = std::min(NUM_FIRST_MOON_LEVELS, static_cast<int>((static_cast<uint32_t>(thePlayer->mChallengeRecords[MOON_SLOT]) >> MOON_LEVELS_SHIFT) & 7u));
    if (aFirst < NUM_FIRST_MOON_LEVELS)
        return aFirst;
    return std::min(NUM_MOON_LEVELS, aFirst + static_cast<int>((static_cast<uint32_t>(thePlayer->mPurchases[MOON_MORE_SLOT]) >> MOON_MORE_SHIFT) & 7u));
}
static void SetMoonLevelsBeaten(PlayerInfo* thePlayer, int theCount)
{
    theCount = std::clamp(theCount, 0, NUM_MOON_LEVELS);
    uint32_t aValue = static_cast<uint32_t>(thePlayer->mChallengeRecords[MOON_SLOT]);
    aValue = (aValue & ~(7u << MOON_LEVELS_SHIFT)) | (static_cast<uint32_t>(std::min(theCount, NUM_FIRST_MOON_LEVELS)) << MOON_LEVELS_SHIFT);
    thePlayer->mChallengeRecords[MOON_SLOT] = aValue;
    uint32_t aMore = static_cast<uint32_t>(thePlayer->mPurchases[MOON_MORE_SLOT]);
    aMore = (aMore & ~(7u << MOON_MORE_SHIFT)) | (static_cast<uint32_t>(std::max(theCount - NUM_FIRST_MOON_LEVELS, 0)) << MOON_MORE_SHIFT);
    thePlayer->mPurchases[MOON_MORE_SLOT] = aMore;
}

bool Cheats_BloomORangUnlocked(LawnApp* theApp)
{
    return theApp && Gods_Owns(SeedType::SEED_BLOOM_O_RANG);   // v4.55 (Bubba): a Zombie Lab Endless reward, like the Fire Pea
}

bool Cheats_PultShroomUnlocked(LawnApp* theApp)
{
    return theApp && MoonLevelsBeaten(theApp->mPlayerInfo) >= 1;   // v4.55
}

bool Cheats_MortarShroomUnlocked(LawnApp* theApp)
{
    return theApp && MoonLevelsBeaten(theApp->mPlayerInfo) >= 2;   // v4.56 (Bubba)
}

// v4.66 had the Bowling Bulb on Moon 3 and the Blood Orange on Moon 8; v4.68 (Bubba) swapped them back. In mPurchases[79], see below:
static const uint32_t SEEN_V466 = 1u << 17;       // v4.66 set this on every profile it loaded (18: it had the Blood Orange already)
static const uint32_t BULB_MOVED = 1u << 20;      // this profile has been checked...
static const uint32_t BULB_KEPT = 1u << 21;       // ...and won the Bowling Bulb on Moon 3 in v4.66, so it keeps him

static bool KeptBowlingBulb(const PlayerInfo* thePlayer)
{
    return thePlayer != nullptr && (static_cast<uint32_t>(thePlayer->mPurchases[79]) & BULB_KEPT) != 0;
}

bool Cheats_BowlingBulbUnlocked(LawnApp* theApp)
{
    return theApp && (MoonLevelsBeaten(theApp->mPlayerInfo) >= 8 || KeptBowlingBulb(theApp->mPlayerInfo));   // v4.66, v4.68 (Bubba)
}

static const uint32_t MEGA_BOWLING_BOUGHT = 1u << 19;   // v4.68: in mPurchases[79] too
static const uint32_t STAR_SHROOM_WON = 1u << 24;       // in mPurchases[79] too: won by beating All Out Attack in v4.87 to v4.89, and still kept

static const uint32_t BLOVEPEATER_WON = 1u << 27;       // v4.94: in mPurchases[79] too

static const uint32_t COPPER_REED_WON = 1u << 26;       // v5.11: in mPurchases[79] too (v5.19: won in Zombie Lab Endless, kLabPlants in Gods.cpp; in Thunderstrike before, and still kept)

bool Cheats_CopperReedUnlocked(LawnApp* theApp)
{
    return theApp && theApp->mPlayerInfo && (static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[79]) & COPPER_REED_WON) != 0;
}

bool Cheats_BlovepeaterUnlocked(LawnApp* theApp)
{
    return theApp && theApp->mPlayerInfo && (static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[79]) & BLOVEPEATER_WON) != 0;
}

bool Cheats_StarShroomUnlocked(LawnApp* theApp)
{
    return theApp && theApp->mPlayerInfo && (MoonLevelsBeaten(theApp->mPlayerInfo) >= 9 ||   // v4.90 (Bubba)
        (static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[79]) & STAR_SHROOM_WON) != 0);
}

bool Cheats_MegaBowlingUnlocked(LawnApp* theApp)
{
    return theApp && theApp->mPlayerInfo && (static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[79]) & MEGA_BOWLING_BOUGHT) != 0;
}

void Cheats_MegaBowlingBought(LawnApp* theApp)
{
    if (theApp && theApp->mPlayerInfo)
        theApp->mPlayerInfo->mPurchases[79] |= MEGA_BOWLING_BOUGHT;
}

static const uint32_t MORTAR_ZAPPER_BOUGHT = 1u << 28;   // v4.93: in mPurchases[79] too

bool Cheats_MortarZapperUnlocked(LawnApp* theApp)
{
    return theApp && theApp->mPlayerInfo && (static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[79]) & MORTAR_ZAPPER_BOUGHT) != 0;
}

void Cheats_MortarZapperBought(LawnApp* theApp)
{
    if (theApp && theApp->mPlayerInfo)
        theApp->mPlayerInfo->mPurchases[79] |= MORTAR_ZAPPER_BOUGHT;
}

static const uint32_t FILA_MINT_BOUGHT = 1u << 6;   // v5.56: in mPurchases[49], behind the Electric Currant's bit (Gods.cpp)

bool Cheats_FilaMintUnlocked(LawnApp* theApp)
{
    return theApp && theApp->mPlayerInfo && (static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[49]) & FILA_MINT_BOUGHT) != 0;
}

void Cheats_FilaMintBought(LawnApp* theApp)
{
    if (theApp && theApp->mPlayerInfo)
        theApp->mPlayerInfo->mPurchases[49] |= FILA_MINT_BOUGHT;
}

bool Cheats_BloodOrangeUnlocked(LawnApp* theApp)
{
    return theApp && MoonLevelsBeaten(theApp->mPlayerInfo) >= 3;   // v4.60
}

bool Cheats_LightningReedUnlocked(LawnApp* theApp)
{
    return theApp && MoonLevelsBeaten(theApp->mPlayerInfo) >= 4;   // v4.62 (Bubba)
}

bool Cheats_BirdFeederUnlocked(LawnApp* theApp)
{
    return theApp && Gods_Owns(SeedType::SEED_BIRD_FEEDER);   // v4.62 (Bubba): a Zombie Lab Endless reward
}

bool Cheats_VoltShroomUnlocked(LawnApp* theApp)
{
    return theApp && MoonLevelsBeaten(theApp->mPlayerInfo) >= 5;   // v4.63 (Bubba)
}

bool Cheats_UnrootedShroomUnlocked(LawnApp* theApp)
{
    return theApp && MoonLevelsBeaten(theApp->mPlayerInfo) >= 6;   // v4.65 (Bubba)
}

bool Cheats_ZaptailUnlocked(LawnApp* theApp)
{
    return theApp && MoonLevelsBeaten(theApp->mPlayerInfo) >= 7;   // v4.65
}

int Cheats_MoonLevelsBeaten(LawnApp* theApp)
{
    return theApp ? MoonLevelsBeaten(theApp->mPlayerInfo) : 0;
}

int Cheats_DaveLevelsBeaten(LawnApp* theApp)
{
    return theApp ? DaveLevelsBeaten(theApp->mPlayerInfo) : 0;
}

static const uint32_t MEGA_MAGNET_BOUGHT = 1u << 13;   // v4.63: in mPurchases[79], see below

bool Cheats_MegaMagnetUnlocked(LawnApp* theApp)
{
    return theApp && theApp->mPlayerInfo && (static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[79]) & MEGA_MAGNET_BOUGHT) != 0;
}

void Cheats_MegaMagnetBought(LawnApp* theApp)
{
    if (theApp && theApp->mPlayerInfo)
        theApp->mPlayerInfo->mPurchases[79] |= MEGA_MAGNET_BOUGHT;
}

// v4.55: mPurchases[79] holds the Great Wall levels beaten in its low byte; these are the bits above it
static const uint32_t PULT_SKIN = 1u << 8, PULT_SKIN_ON = 1u << 9, PULT_HINT_ALMANAC = 1u << 10, PULT_HINT_ARROW = 1u << 11;
static const uint32_t BLOOM_MOVED = 1u << 12;   // a profile that won the Bloom-o-rang on Moon 1 (v4.51-4.54) has kept her

static void ApplyFullUnlockMod(PlayerInfo* thePlayer)
{
    SetForestLevelsBeaten(thePlayer, NUM_FOREST_LEVELS);   // v4.36
    SetMoonLevelsBeaten(thePlayer, NUM_MOON_LEVELS);       // v4.49
    Gods_FullUnlock(thePlayer);   // v4.01: every god and Lab plant
    uint32_t* aBuy = thePlayer->mPurchases;
    FillZenGardens(thePlayer);   // v2.38
    aBuy[71] |= 4096 | (1u << 30) | (1u << 31);   // the holiday specials and the Ghost Pepper
    aBuy[PURCHASE_AIR_ZOMBIES_SEEN] |= AIR_SEEN_CLOAK | AIR_SEEN_ATTACKER | AIR_SEEN_CARRIER | AIR_SEEN_DRAGON |
        (0x1Fu << 4) | (1u << 10) | (1u << 11);
    Badges_GiveAll(thePlayer);
    Street_FullUnlock(aBuy);   // v2.54/2.55: 999 of each Crazy Dave's Street thing
    for (int i = STORE_ITEM_PLANT_COLDSLAW_PULT; i <= STORE_ITEM_PLANT_HURRIKALE; i++)
        aBuy[i] = std::max<uint32_t>(aBuy[i], 1);
    for (int aSlot : { 65, 75, (int)STORE_ITEM_PLANT_SKYSHOOTER, (int)STORE_ITEM_PLANT_SPINAPPLE, (int)STORE_ITEM_PLANT_MOON_BEAN,
                       (int)STORE_ITEM_PLANT_SKY_POT, (int)STORE_ITEM_PLANT_MEGA_GATLING, (int)STORE_ITEM_PLANT_MEGA_DOOM,
                       (int)STORE_ITEM_PLANT_MEGA_THREEPEATER, (int)STORE_ITEM_PLANT_MEGA_CHOMPER })
        aBuy[aSlot] = std::max<uint32_t>(aBuy[aSlot], 1);
    aBuy[67] = 5;
    aBuy[76] = 5 | (static_cast<uint32_t>(NUM_DAVE_LEVELS) << DAVE_SHIFT) | ACID_MOVED | JICAMA_AND_TITANS;   // v5.10: + Abandoned Dave
    aBuy[48] |= 1;                         // v5.96: the Crown Pumpkin (ArmorPumpkin.cpp)
    aBuy[47] |= (63u << 17) | (3u << 30);  // v5.94: the Kernel Nut and Kernel Maw; v5.83: the Cryo and Pyro Cannon (CobTitans.cpp); v5.84: the Butter Pumpkin and his skin; v5.85: the Kernel Pea
    aBuy[48] |= 7u << 1;   // v5.97: the Brutter-shroom, Cabbage Kernel and Kernel Cannon (CobTitans.cpp)
    aBuy[49] |= 255 | (31u << 8) | (31u << 13) | (3u << 23) | (63u << 26);   // v5.83: the Cabbage Pumpkin and his skin, and the six in CabbageCannon.cpp;   // v5.42: the Melon Cannon and his four fusions (MelonCannon.cpp); v5.56: Electric Currant, Fila-mint; v5.64: Electric Pea; v5.58: ArmorTitans.cpp
   
    if ((aBuy[79] & PULT_SKIN) == 0)
        aBuy[79] |= PULT_SKIN_ON;   // v4.55: a newly won skin starts switched on
    aBuy[79] = (aBuy[79] & ~255u) | 5 | PULT_SKIN | MEGA_MAGNET_BOUGHT | MEGA_BOWLING_BOUGHT | MORTAR_ZAPPER_BOUGHT | BLOVEPEATER_WON | POT_FIGHT_WON | COPPER_REED_WON;
    if ((aBuy[78] & 32) == 0)
        aBuy[78] |= 64;   // a newly won Snow Pea skin starts switched on
    aBuy[78] |= (1u << 25) | (5u << 26);   // v3.54: the Deep Dark Sea and its 5 levels
    ShovelTools_FullUnlock(aBuy);   // v3.78: every item
    aBuy[78] |= (1u << 15) | (1u << 16) | (5u << 17);   // v3.10: the 4th of July, the Deep Sea and its 5 levels
    aBuy[78] |= 1 | 2 | 4 | 32 | 512 | 1024 | 8192 | 16384;   // 8192: the April Fools holiday (v2.63), 16384: the Applejack Shooter (v2.64)   // the Great Wall, its Flower Pot skin, the Snow Pea skin, the Food Fight holiday (v2.31) and the Cornucopia-pult (v2.32)
    for (int i = 0; i < static_cast<int>(SeedType::NUM_SEEDS_IN_CHOOSER); i++)
        PlantFood_SetSoldCount(thePlayer, static_cast<SeedType>(i), PLANTFOOD_SALES_TO_BOOST);
}

static void ApplyFullUnlock(LawnApp* theApp, PlayerInfo* thePlayer)
{
    SetForestLevelsBeaten(thePlayer, NUM_FOREST_LEVELS);   // v4.36
    SetMoonLevelsBeaten(thePlayer, NUM_MOON_LEVELS);       // v4.49
    // Adventure + modes
    thePlayer->mFinishedAdventure = std::max<uint32_t>(thePlayer->mFinishedAdventure, 1);
    thePlayer->mHasUnlockedMinigames = 1;
    thePlayer->mHasUnlockedPuzzleMode = 1;
    thePlayer->mHasUnlockedSurvivalMode = 1;
    thePlayer->mHasNewMiniGame = 0;
    thePlayer->mHasNewScaryPotter = 0;
    thePlayer->mHasNewIZombie = 0;
    thePlayer->mHasNewSurvival = 0;
    thePlayer->mNeedsMessageOnGameSelector = 0;
    thePlayer->mNeedsMagicTacoReward = 0;
    thePlayer->mHasSeenUpsell = 1;
    thePlayer->mHasSeenStinky = 1;
    thePlayer->mPurchases[78] |= 1u << 15;   // v3.03: the 4th of July holiday special
    thePlayer->mPurchases[78] |= (1u << 25) | (5u << 26);   // v3.54: the Deep Dark Sea
    thePlayer->mPurchases[78] |= (1u << 16) | (5u << 17);   // v3.09: the Deep Sea and its 5 levels (DEEP_SEA_BEATEN_BIT, DEEP_SEA_LEVELS_SHIFT)
    thePlayer->mPurchases[71] |= 4096 | (1u << 30) | (1u << 31);   // PvZ 1.5: the holiday specials (Blizzard v2.22, Plant-o-ween v2.27) and the Ghost Pepper (v2.28)
    Badges_GiveAll(thePlayer);   // v2.24: and every badge, like the vanilla achievements

    // Every minigame, puzzle and survival trophy
    for (int i = 0; i < NUM_CHALLENGE_MODES && i < 100; i++)
    {
        GameMode aMode = static_cast<GameMode>(static_cast<int>(GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_1) + i);
        uint32_t& aRecord = thePlayer->mChallengeRecords[i];
        if (aMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
            aRecord = std::max<uint32_t>(aRecord, 1000);  // full-grown Tree of Wisdom
        else if (aMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || aMode == GameMode::GAMEMODE_UPSELL || aMode == GameMode::GAMEMODE_INTRO)
            continue;
        else if (LawnApp::IsSurvivalNormal(aMode))
            aRecord = std::max<uint32_t>(aRecord, SURVIVAL_NORMAL_FLAGS);
        else if (LawnApp::IsSurvivalHard(aMode))
            aRecord = std::max<uint32_t>(aRecord, SURVIVAL_HARD_FLAGS);
        else if (LawnApp::IsSurvivalEndless(aMode) || LawnApp::IsEndlessScaryPotter(aMode) || LawnApp::IsEndlessIZombie(aMode))
            continue;
        else
            aRecord = std::max<uint32_t>(aRecord, 1);
    }

    thePlayer->mChallengeRecords[BLIZZARD_SURVIVAL_RECORD] = std::max<uint32_t>(thePlayer->mChallengeRecords[BLIZZARD_SURVIVAL_RECORD], SURVIVAL_NORMAL_FLAGS);   // v2.71: the Blizzard trophy

    // All achievements
    for (int i = 0; i < MAX_ACHIEVEMENTS; i++)
    {
        thePlayer->mEarnedAchievements[i] = true;
        thePlayer->mShownAchievements[i] = true;
    }

    // Everything bought from Crazy Dave
    uint32_t* aBuy = thePlayer->mPurchases;
    for (int i = STORE_ITEM_PLANT_GATLINGPEA; i <= STORE_ITEM_PLANT_IMITATER; i++)
        aBuy[i] = 1;
    for (int i = STORE_ITEM_PLANT_COLDSLAW_PULT; i <= STORE_ITEM_PLANT_HURRIKALE; i++)
        aBuy[i] = 1;   // PvZ 1.5: Coldslaw-pult, every Power Mint, Macadamia Nut and Hurrikale
    aBuy[65] = 1;      // PvZ 1.5: Sky City counts as beaten (Sky map and jetpacks in Sandbox)
    aBuy[75] = 1;      // PvZ 1.5: Dino Marsh counts as beaten (Jurassic Marsh, Marsh map in Sandbox)
    aBuy[STORE_ITEM_PLANT_SKYSHOOTER] = 1;
    aBuy[67] = 5;      // PvZ 1.5: every Extra Level beaten
    aBuy[STORE_ITEM_PLANT_SPINAPPLE] = 1;
    aBuy[STORE_ITEM_PLANT_MOON_BEAN] = 1;
    aBuy[STORE_ITEM_PLANT_SKY_POT] = 1;
    aBuy[PURCHASE_AIR_ZOMBIES_SEEN] |= AIR_SEEN_CLOAK | AIR_SEEN_ATTACKER | AIR_SEEN_CARRIER | AIR_SEEN_DRAGON |
        (0x1Fu << 4) | (1u << 10) | (1u << 11);   // PvZ 1.5: the five dinosaurs, the Bully Zombie and the Brontosaurus stomp
    aBuy[STORE_ITEM_PLANT_MEGA_GATLING] = 1;
    aBuy[STORE_ITEM_PLANT_MEGA_DOOM] = 1;
    aBuy[STORE_ITEM_PLANT_MEGA_THREEPEATER] = 1;
    aBuy[76] = 5 | (static_cast<uint32_t>(NUM_DAVE_LEVELS) << DAVE_SHIFT) | ACID_MOVED | JICAMA_AND_TITANS;   // v5.10: + Abandoned Dave
    aBuy[48] |= 1;                         // v5.96: the Crown Pumpkin (ArmorPumpkin.cpp)
    aBuy[47] |= (63u << 17) | (3u << 30);  // v5.94: the Kernel Nut and Kernel Maw; v5.83: the Cryo and Pyro Cannon (CobTitans.cpp); v5.84: the Butter Pumpkin and his skin; v5.85: the Kernel Pea
    aBuy[48] |= 7u << 1;   // v5.97: the Brutter-shroom, Cabbage Kernel and Kernel Cannon (CobTitans.cpp)
    aBuy[49] |= 255 | (31u << 8) | (31u << 13) | (3u << 23) | (63u << 26);   // v5.83: the Cabbage Pumpkin and his skin, and the six in CabbageCannon.cpp;   // v5.42: the Melon Cannon and his four fusions (MelonCannon.cpp); v5.56: Electric Currant, Fila-mint; v5.64: Electric Pea; v5.58: ArmorTitans.cpp
         // PvZ 1.5: every Jurassic Marsh level beaten (the Primal plants)
    aBuy[78] |= 1 | 2 | 4 | 32 | 64 | (1u << 15) | (1u << 16) | (5u << 17) | (1u << 25) | (5u << 26);   // v3.54: + the Deep Dark Sea   // PvZ 1.5: (v3.10: |=, it wiped the 4th of July and Deep Sea bits) the Great Wall open, its Flower Pot skin (on), and the ice Snow Pea skin (on)
    aBuy[79] = (aBuy[79] & ~255u) | 5 | MEGA_MAGNET_BOUGHT | MEGA_BOWLING_BOUGHT | MORTAR_ZAPPER_BOUGHT | BLOVEPEATER_WON | POT_FIGHT_WON | COPPER_REED_WON;      // every Great Wall level beaten
    ShovelTools_FullUnlock(aBuy);   // v3.78: every item
    aBuy[STORE_ITEM_PLANT_MEGA_CHOMPER] = 1;
    aBuy[STORE_ITEM_BONUS_LAWN_MOWER] = 2;
    aBuy[STORE_ITEM_GOLD_WATERINGCAN] = 1;
    aBuy[STORE_ITEM_FERTILIZER] = PURCHASE_COUNT_OFFSET + 20;
    aBuy[STORE_ITEM_BUG_SPRAY] = PURCHASE_COUNT_OFFSET + 20;
    aBuy[STORE_ITEM_PHONOGRAPH] = 1;
    aBuy[STORE_ITEM_GARDENING_GLOVE] = 1;
    aBuy[STORE_ITEM_MUSHROOM_GARDEN] = 1;
    aBuy[STORE_ITEM_WHEEL_BARROW] = 1;
    aBuy[STORE_ITEM_STINKY_THE_SNAIL] = 1;
    aBuy[STORE_ITEM_PACKET_UPGRADE] = 4;
    aBuy[STORE_ITEM_POOL_CLEANER] = 1;
    aBuy[STORE_ITEM_ROOF_CLEANER] = 1;
    aBuy[STORE_ITEM_RAKE] = 3;
    aBuy[STORE_ITEM_AQUARIUM_GARDEN] = 1;
    aBuy[STORE_ITEM_CHOCOLATE] = PURCHASE_COUNT_OFFSET + 10;
    aBuy[STORE_ITEM_TREE_OF_WISDOM] = 1;
    aBuy[STORE_ITEM_TREE_FOOD] = PURCHASE_COUNT_OFFSET + 10;
    aBuy[STORE_ITEM_FIRSTAID] = 1;
    aBuy[STORE_ITEM_PLANT_FOOD_SLOT] = PLANTFOOD_MAX_SLOT_UPGRADES;
    aBuy[STORE_ITEM_PLANT_FOOD_FERTILIZER] = PURCHASE_COUNT_OFFSET + PLANTFOOD_MAX_FERTILIZER;

    // Every plant boosted
    for (int i = 0; i < static_cast<int>(SeedType::NUM_SEEDS_IN_CHOOSER); i++)
        PlantFood_SetSoldCount(thePlayer, static_cast<SeedType>(i), PLANTFOOD_SALES_TO_BOOST);
    // Max coins
    thePlayer->mCoins = 99999;

    // Zen Garden: emptied (anything in the wheelbarrow is kept), then ApplyFullUnlockMod puts one of each
    // normal plant in the gardens (v2.39; it used to be Melon-pults everywhere, Magnet-shrooms and Sea-shrooms).
    std::vector<PottedPlant> aKeep;
    for (int i = 0; i < thePlayer->mNumPottedPlants; i++)
    {
        if (thePlayer->mPottedPlant[i].mWhichZenGarden == GardenType::GARDEN_WHEELBARROW)
            aKeep.push_back(thePlayer->mPottedPlant[i]);
    }
    thePlayer->mNumPottedPlants = 0;
    for (const PottedPlant& aPlant : aKeep)
        thePlayer->mPottedPlant[thePlayer->mNumPottedPlants++] = aPlant;

    ApplyFullUnlockMod(thePlayer);   // v2.28: the mod's unlocks (also topped up later, see Cheats_UpdateApp); v2.39: after the gardens are emptied

    thePlayer->mPurchases[CHEATS_FULL_UNLOCK_INDEX] = CHEATS_FULL_UNLOCK_MARK;
    (void)theApp;
}

void Cheats_DoFullUnlock(LawnApp* theApp)
{
    PlayerInfo* aOld = theApp->mPlayerInfo;
    if (aOld == nullptr || Cheats_IsFullUnlockProfile(aOld))
        return;

    aOld->SaveDetails();
    PlayerInfo aCopy = *aOld;
    std::string aName = aOld->mName + " (full unlock)";

    PlayerInfo* aClone = theApp->mProfileMgr->GetProfile(aName);
    if (aClone == nullptr)
    {
        aClone = theApp->mProfileMgr->AddProfile(aName);
        if (aClone == nullptr)
            return;

        uint32_t aId = aClone->mId;
        uint32_t aUseSeq = aClone->mUseSeq;
        *aClone = aCopy;
        aClone->mName = aName;
        aClone->mId = aId;
        aClone->mUseSeq = aUseSeq;
    }

    ApplyFullUnlock(theApp, aClone);
    aClone->SaveDetails();

    theApp->mPlayerInfo = aClone;
    theApp->mProfileMgr->Save();
    theApp->mWidgetManager->MarkAllDirty();
    if (theApp->mGameSelector)
        theApp->mGameSelector->SyncProfile(true);
}

void Cheats_DrawFlexText(Graphics* g, LawnApp* theApp, int theRightX, int theBaselineY)
{
    if (!Cheats_IsFullUnlockProfile(theApp->mPlayerInfo))
        return;

    _Font* aFont = FONT_BRIANNETOD12 ? FONT_BRIANNETOD12 : FONT_BRIANNETOD16;
    if (aFont == nullptr)
        return;
    PvzpDrawString(g, "full unlock on, dont trust someone flexing.", theRightX, theBaselineY, aFont, Color(255, 255, 255, 70), DS_ALIGN_RIGHT);
}

// =====================================================================================
//  Challenges
// =====================================================================================

struct ModChallengeState
{
    int     mType = CHALLENGE_NONE;     // active challenge
    int     mLevel = 0;                 // 1..50
    int     mPendingType = CHALLENGE_NONE;
    int     mPendingLevel = 0;
    Board*  mAmbushBoard = nullptr;     // board that already got its ambush
    Board*  mFeastBoard = nullptr;      // v2.92 Gargantuar's Feast: the board it was set up for
    int     mFeastTimer = 0;            // ticks until the next big zombie (the first one: the time to prepare)
    int     mFeastSent = 0;             // big zombies sent so far
    Board*  mRebellionBoard = nullptr;  // board the Rebellion health was set up for
    Board*  mEndangeredBoard = nullptr; // board that got its Puff-shrooms
    int     mEndangeredCount = 0;
    int     mPlayerHP = 0;
    int     mEnemyHP = 0;
    int     mExtraLevel = 0;            // Extra Levels: which sky level (1..NUM_EXTRA_LEVELS)
    int     mPendingExtraLevel = 0;
    int     mWorld = CHALLENGE_NONE;    // PvZ 1.5: a challenge played on an Extra Level (CHALLENGE_SKY_STORM or CHALLENGE_DINO_MARSH)
    int     mPendingWorld = CHALLENGE_NONE;
    bool    mDark = false;              // v3.54: a Deep Dark Sea level (a Deep Sea level at night)
    bool    mPendingDark = false;
    Board*  mSkyBoard = nullptr;        // board the Sky City ship health was set up for
    int     mShipHP = 0;
    int     mSkyImpWave = 0;            // Extra Levels: last wave that sent Imp Attackers
    bool    mDragonSpawned = false;     // Sky 5 boss
    bool    mDragonDefeated = false;
    int     mDragonDelay = 0;           // Sky 5: ticks until the dragon arrives
    int     mShipFlash = 0;
    int     mEnemyTimer = 0;
    int     mHurtFlashPlayer = 0;
    int     mHurtFlashEnemy = 0;
    int     mOpeningPlants = 0;
    int     mEnemySun = 0;                              // Rebellion: the rebels' sun bank
    int     mEnemySunTimer = 0;                         // counts down to their next free sun
    int     mEnemyCooldown[SeedType::NUM_SEED_TYPES] = {};   // their seed packet recharge
    SeedType mEnemyNext = SeedType::SEED_NONE;          // what they're saving up for
    SeedType mGhostSeed = SeedType::SEED_NONE;          // a plant being carried from their packet to its tile
    int     mGhostCol = 0;
    int     mGhostRow = 0;
    int     mGhostAge = 0;
    float   mGhostFromX = 0.0f;
    float   mGhostFromY = 0.0f;
};
static const int REBEL_GHOST_TIME = 70;                 // ticks to carry a plant to its tile

static const int REBELLION_HP = 1000;         // your health
static const int REBELLION_ENEMY_HP = 1500;   // theirs: they get more
static ModChallengeState gChallenge;
static bool gPendingPurgatory = false;     // v4.17: start Zombie Purgatory on the next app update
static bool gPendingGods = false;          // v4.01: start The Gods on the next app update
static bool gPendingLabEndless = false;    // v3.94: start Zombie Lab Endless on the next app update
static bool gPendingDarkEndless = false;   // v3.76: start Deep Dark Sea Endless on the next app update

// PvZ 1.5: true on that world's levels, also when another challenge is being played on one of them
static bool InWorld(int theType)
{
    return gChallenge.mType == theType || (gChallenge.mType != CHALLENGE_NONE && gChallenge.mWorld == theType);
}

// PvZ 1.5 Jurassic Marsh: a tab in Extra Levels. Its levels are Dino Marsh with mExtraLevel set.
// It opens (with the Marsh map in Sandbox) once you beat the Dino Marsh challenge.
static const int PURCHASE_DINO_MARSH_BEATEN = 75;   // PlayerInfo::mPurchases slot
static bool DinoMarshBeaten(LawnApp* theApp)
{
    return theApp && theApp->mPlayerInfo && theApp->mPlayerInfo->mPurchases[PURCHASE_DINO_MARSH_BEATEN] > 0;
}
static const int NUM_JURASSIC_LEVELS = 5;

// PvZ 1.5 (v3.09, Bubba): the Deep Sea. The DEEP SEA challenge card (one set level) opens the DEEP SEA tab of
// Extra Levels: 5 levels, in order. mPurchases[78] bit 16: the challenge beaten; bits 17-19: how many levels beaten.
static const int DEEP_SEA_BEATEN_BIT = 1 << 16;
static const int DEEP_SEA_LEVELS_SHIFT = 17;
static const int NUM_DEEP_SEA_LEVELS = 5;
static const int DEEP_SEA_LEVEL = 29;   // the challenge plays like 3-9 (a day pool level, no new zombie)
// the day pool Adventure level each Extra Level plays like (no level with a land-only new zombie)
static const int kDeepSeaAdventure[NUM_DEEP_SEA_LEVELS] = { 22, 23, 27, 28, 39 };   // v3.26: 5 is at night (4-9's lawn, no fog)
static const char* kDeepSeaNames[NUM_DEEP_SEA_LEVELS] = { "Shallows", "Kelp Forest", "Coral Reef", "The Trench", "The Abyss" };
static const char* kDeepSeaInfo[NUM_DEEP_SEA_LEVELS] = {
    "Basic, Conehead and Buckethead swimmers, and quick Surfboard Zombies.",
    "Snorkels dive under your shots; Seaweed Zombies call Kelp backup dancers.",
    "Jellyfish Zombies zap and freeze your plants.",
    "Dolphin Riders jump your front line.",
    "Boss fight at night: Giga Poseidon and the zombies he raises." };   // v3.26
static bool DeepSeaBeaten(LawnApp* theApp)
{
    return theApp && theApp->mPlayerInfo && (theApp->mPlayerInfo->mPurchases[78] & DEEP_SEA_BEATEN_BIT) != 0;
}
static int DeepSeaLevelsBeaten(LawnApp* theApp)
{
    if (!theApp || !theApp->mPlayerInfo)
        return 0;
    return std::min(NUM_DEEP_SEA_LEVELS, static_cast<int>((static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[78]) >> DEEP_SEA_LEVELS_SHIFT) & 7u));
}
static void SetDeepSeaLevelsBeaten(LawnApp* theApp, int theCount)
{
    uint32_t aValue = static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[78]);
    aValue = (aValue & ~(7u << DEEP_SEA_LEVELS_SHIFT)) | (static_cast<uint32_t>(std::clamp(theCount, 0, NUM_DEEP_SEA_LEVELS)) << DEEP_SEA_LEVELS_SHIFT);
    theApp->mPlayerInfo->mPurchases[78] = aValue;
}
// v3.54 (Bubba): the Deep Dark Sea, a secret. Typing DARK at the end of Deep Sea 4 opens it (bit 25 of mPurchases[78]);
// it is under the Deep Sea levels on the DEEP SEA tab (scroll down). The same 5 levels at night (bits 26-28: how many
// beaten), on the night pool lawn (4-x) with the fog off.
static const uint32_t DEEP_DARK_OPEN_BIT = 1u << 25;
static const int DEEP_DARK_LEVELS_SHIFT = 26;
static const int kDeepDarkAdventure[NUM_DEEP_SEA_LEVELS] = { 32, 33, 37, 38, 39 };
static bool DeepDarkOpen(LawnApp* theApp)
{
    return theApp && theApp->mPlayerInfo && (static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[78]) & DEEP_DARK_OPEN_BIT) != 0;
}
static int DeepDarkBeaten(LawnApp* theApp)
{
    if (!theApp || !theApp->mPlayerInfo)
        return 0;
    return std::min(NUM_DEEP_SEA_LEVELS, static_cast<int>((static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[78]) >> DEEP_DARK_LEVELS_SHIFT) & 7u));
}
static void SetDeepDarkBeaten(LawnApp* theApp, int theCount)
{
    uint32_t aValue = static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[78]);
    aValue = (aValue & ~(7u << DEEP_DARK_LEVELS_SHIFT)) | (static_cast<uint32_t>(std::clamp(theCount, 0, NUM_DEEP_SEA_LEVELS)) << DEEP_DARK_LEVELS_SHIFT);
    theApp->mPlayerInfo->mPurchases[78] = aValue;
}

// ---- v3.76 (Bubba): Boss Rush, the 3rd BOSS FIGHTS button ------------------------------------------------------------
// The Giga-Gladiantuar, the Football Mech, Giga Poseidon (Deep Sea 5's fight) and the Squid Mech (Deep Dark Sea 5's), back
// to back. Each is its own boss level, on its own lawn, with a new seed choice; beating one starts the next at once
// (Cheats_FinishChallenge). Losing and trying again restarts the boss you were on. Stages give none of their own rewards.
static constexpr int NUM_BOSS_RUSH = 4;
static bool gBossRush = false;
static int  gBossRushStage = 0;
static const char* kBossRushNames[NUM_BOSS_RUSH] = { "Giga-Gladiantuar", "Football Mech", "Giga Poseidon", "Squid Mech" };

static void SetBossRushStage(int theStage, bool thePending)
{
    gBossRushStage = std::clamp(theStage, 0, NUM_BOSS_RUSH - 1);
    int aType = CHALLENGE_GLADIANTUAR, aLevel = 19, aExtra = 0;
    bool aDark = false;
    if (gBossRushStage == 1) { aType = CHALLENGE_FOOTBALL_MECH; aLevel = 9; }   // GARG_FEAST_LEVEL, the 1-9 day lawn
    else if (gBossRushStage >= 2)
    {
        aType = CHALLENGE_DEEP_SEA;
        aExtra = NUM_DEEP_SEA_LEVELS;
        aDark = gBossRushStage == 3;
        aLevel = aDark ? kDeepDarkAdventure[NUM_DEEP_SEA_LEVELS - 1] : kDeepSeaAdventure[NUM_DEEP_SEA_LEVELS - 1];
    }
    if (thePending)
    {
        gChallenge.mPendingType = aType;
        gChallenge.mPendingLevel = aLevel;
        gChallenge.mPendingExtraLevel = aExtra;
        gChallenge.mPendingDark = aDark;
        gChallenge.mPendingWorld = CHALLENGE_NONE;
    }
    else
    {
        gChallenge.mType = aType;
        gChallenge.mLevel = aLevel;
        gChallenge.mExtraLevel = aExtra;
        gChallenge.mDark = aDark;
        gChallenge.mWorld = CHALLENGE_NONE;
    }
}

bool Cheats_BossRush() { return gBossRush; }
// the Adventure level each one plays like (its waves and zombies): 1-4, 1-6, 1-7, 1-8, 1-9
static const int kJurassicAdventure[NUM_JURASSIC_LEVELS] = { 4, 6, 7, 8, 9 };
static const char* kJurassicNames[NUM_JURASSIC_LEVELS] = { "First Steps", "Raptor Run", "Stampede", "Tar Pits", "Extinction" };
static const char* kJurassicInfo[NUM_JURASSIC_LEVELS] = {
    "Easy: the dinosaurs come twice and leave sooner.",
    "The full herd, every 4 waves.",
    "The herd comes every 3 waves.",
    "The herd comes from wave 2 and stays longer.",
    "BOSS: the Zombot calls a Brontosaurus to stomp your plants!" };
// PvZ 1.5 Great Wall: a third Extra Levels tab. It opens from the Chinese zombies at the bottom of the
// Achievements screen ("TRAVEL TO GREAT WALL"). Flat stone: everything needs a Flower Pot, but nothing is slanted.
static const int PURCHASE_GREAT_WALL = 78;           // bits: 1 opened, 2 pot skin won, 4 skin on, 8 and 16 Almanac hints shown
static const int PURCHASE_GREAT_WALL_BEATEN = 79;    // how many Great Wall levels are beaten (in order)
static const uint32_t GW_OPEN = 1, GW_SKIN = 2, GW_SKIN_ON = 4, GW_HINT_ALMANAC = 8, GW_HINT_POT = 16;
static const int NUM_GREAT_WALL_LEVELS = 5;
static const int kGreatWallAdventure[NUM_GREAT_WALL_LEVELS] = { 4, 6, 7, 8, 9 };   // day levels: flat, no pool
static const char* kGreatWallNames[NUM_GREAT_WALL_LEVELS] = { "The Gate", "Watchtower", "Beacon Fire", "Dragon's Spine", "Ox-Demon King" };
static const char* kGreatWallInfo[NUM_GREAT_WALL_LEVELS] = {
    "Plain and Conehead zombies. Bring Flower Pots!",
    "Pole Vaulters and Buckets join in.",
    "Newspaper and Screen Door zombies.",
    "Footballers and Dancers storm the wall.",
    "BOSS: Dr. Zomboss as the Ox-Demon King!" };
static const char* kGreatWallReward[NUM_GREAT_WALL_LEVELS] = { "FLOWER POT SKIN", "", "", "", "" };
static uint32_t GreatWallBits(LawnApp* theApp)
{
    return theApp && theApp->mPlayerInfo ? static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[PURCHASE_GREAT_WALL]) : 0;
}
static void SetGreatWallBit(LawnApp* theApp, uint32_t theBit, bool theOn)
{
    if (theApp == nullptr || theApp->mPlayerInfo == nullptr)
        return;
    uint32_t aBits = GreatWallBits(theApp);
    uint32_t aNew = theOn ? (aBits | theBit) : (aBits & ~theBit);
    if (aNew != aBits)
    {
        theApp->mPlayerInfo->mPurchases[PURCHASE_GREAT_WALL] = aNew;
        theApp->mPlayerInfo->SaveDetails();
    }
}
static int GreatWallBeaten(LawnApp* theApp)
{
    if (theApp == nullptr || theApp->mPlayerInfo == nullptr)
        return 0;
    return std::clamp(static_cast<int>(theApp->mPlayerInfo->mPurchases[PURCHASE_GREAT_WALL_BEATEN] & 255u), 0, NUM_GREAT_WALL_LEVELS);
}
bool Cheats_GreatWallOpen(LawnApp* theApp) { return (GreatWallBits(theApp) & GW_OPEN) != 0; }
bool Cheats_PotSkinUnlocked(LawnApp* theApp) { return (GreatWallBits(theApp) & GW_SKIN) != 0; }
bool Cheats_PotSkinOn(LawnApp* theApp) { return (GreatWallBits(theApp) & (GW_SKIN | GW_SKIN_ON)) == (GW_SKIN | GW_SKIN_ON); }
void Cheats_TogglePotSkin(LawnApp* theApp)
{
    if (Cheats_PotSkinUnlocked(theApp))
        SetGreatWallBit(theApp, GW_SKIN_ON, !Cheats_PotSkinOn(theApp));
}
int Cheats_PotSkinHint(LawnApp* theApp, bool theMark, int theHint)
{
    uint32_t aBit = theHint == 1 ? GW_HINT_ALMANAC : GW_HINT_POT;
    if (!Cheats_PotSkinUnlocked(theApp) || (GreatWallBits(theApp) & aBit) != 0)
        return 0;   // nothing to say
    if (theMark)
        SetGreatWallBit(theApp, aBit, true);
    return theHint;
}
// PvZ 1.5 (v2.26): the ice Snow Pea skin, won by beating the Blizzard holiday special. Same slot as the pot skin.
static const uint32_t SP_SKIN = 32, SP_SKIN_ON = 64, SP_HINT_ALMANAC = 128, SP_HINT_ARROW = 256;
bool Cheats_SnowPeaSkinUnlocked(LawnApp* theApp) { return (GreatWallBits(theApp) & SP_SKIN) != 0; }
bool Cheats_SnowPeaSkinOn(LawnApp* theApp) { return (GreatWallBits(theApp) & (SP_SKIN | SP_SKIN_ON)) == (SP_SKIN | SP_SKIN_ON); }
void Cheats_ToggleSnowPeaSkin(LawnApp* theApp)
{
    if (Cheats_SnowPeaSkinUnlocked(theApp))
        SetGreatWallBit(theApp, SP_SKIN_ON, !Cheats_SnowPeaSkinOn(theApp));
}
int Cheats_SnowPeaSkinHint(LawnApp* theApp, bool theMark, int theHint)
{
    uint32_t aBit = theHint == 1 ? SP_HINT_ALMANAC : SP_HINT_ARROW;
    if (!Cheats_SnowPeaSkinUnlocked(theApp) || (GreatWallBits(theApp) & aBit) != 0)
        return 0;
    if (theMark)
        SetGreatWallBit(theApp, aBit, true);
    return theHint;
}
// PvZ 1.5 (v4.55, Bubba): the Pult-shroom's color-changing skin
static uint32_t PultBits(LawnApp* theApp) { return theApp && theApp->mPlayerInfo ? theApp->mPlayerInfo->mPurchases[PURCHASE_GREAT_WALL_BEATEN] : 0; }
bool Cheats_PultSkinUnlocked(LawnApp* theApp) { return (PultBits(theApp) & PULT_SKIN) != 0; }
bool Cheats_PultSkinOn(LawnApp* theApp) { return (PultBits(theApp) & (PULT_SKIN | PULT_SKIN_ON)) == (PULT_SKIN | PULT_SKIN_ON); }
void Cheats_TogglePultSkin(LawnApp* theApp)
{
    if (!Cheats_PultSkinUnlocked(theApp))
        return;
    theApp->mPlayerInfo->mPurchases[PURCHASE_GREAT_WALL_BEATEN] ^= PULT_SKIN_ON;
    theApp->mPlayerInfo->SaveDetails();
}
int Cheats_PultSkinHint(LawnApp* theApp, bool theMark, int theHint)
{
    uint32_t aBit = theHint == 1 ? PULT_HINT_ALMANAC : PULT_HINT_ARROW;
    if (!Cheats_PultSkinUnlocked(theApp) || (PultBits(theApp) & aBit) != 0)
        return 0;
    if (theMark)
    {
        theApp->mPlayerInfo->mPurchases[PURCHASE_GREAT_WALL_BEATEN] |= aBit;
        theApp->mPlayerInfo->SaveDetails();
    }
    return theHint;
}
void Cheats_TravelToGreatWall(LawnApp* theApp)
{    if (theApp == nullptr || theApp->mPlayerInfo == nullptr)
        return;
    bool aFirst = !Cheats_GreatWallOpen(theApp);
    SetGreatWallBit(theApp, GW_OPEN, true);
    theApp->DoDialog(20106, true, "THE GREAT WALL", aFirst ?
        "You traveled to the Great Wall! Play its 5 levels in EXTRA LEVELS (in the MORE menu). Bring Flower Pots!" :
        "The Great Wall is open in EXTRA LEVELS (in the MORE menu).", "[DIALOG_BUTTON_OK]", Dialog::BUTTONS_FOOTER);
}
static const char* kJurassicReward[NUM_JURASSIC_LEVELS] = {
    "PRIMAL SUNFLOWER", "PRIMAL PEASHOOTER", "PRIMAL POTATO MINE", "PERFUME-SHROOM", "MEGA CHOMPER (shop)" };
// PvZ 1.5: how many Jurassic Marsh levels are beaten (you have to beat them in order)
static const int PURCHASE_JURASSIC_BEATEN = 76;     // PlayerInfo::mPurchases slot
int Cheats_JurassicBeaten(LawnApp* theApp)
{
    if (theApp == nullptr || theApp->mPlayerInfo == nullptr)
        return 0;
    return std::clamp(static_cast<int>(theApp->mPlayerInfo->mPurchases[PURCHASE_JURASSIC_BEATEN] & 255u), 0, NUM_JURASSIC_LEVELS);
}
bool Cheats_PrimalUnlocked(LawnApp* theApp, SeedType theSeedType)
{
    int aLevel = theSeedType == SeedType::SEED_PRIMAL_SUNFLOWER ? 1 : theSeedType == SeedType::SEED_PRIMAL_PEASHOOTER ? 2 :
        theSeedType == SeedType::SEED_PRIMAL_POTATOMINE ? 3 : theSeedType == SeedType::SEED_PERFUME_SHROOM ? 4 : 0;
    return aLevel > 0 && Cheats_JurassicBeaten(theApp) >= aLevel;
}

int Cheats_GreatWallLevel()
{
    return InWorld(CHALLENGE_GREAT_WALL) ? std::clamp(gChallenge.mExtraLevel, 0, NUM_GREAT_WALL_LEVELS) : 0;
}

int Cheats_ForestLevel()
{
    if (gChallenge.mType == CHALLENGE_LIGHTS_OUT)
        return 4;   // v4.44: the mini-game is Forest 4
    return InWorld(CHALLENGE_FOREST) ? std::clamp(gChallenge.mExtraLevel, 0, NUM_FOREST_LEVELS) : 0;   // v4.36
}
int Cheats_DaveLevel()
{
    return InWorld(CHALLENGE_ABANDONED_DAVE) ? std::clamp(gChallenge.mExtraLevel, 0, NUM_DAVE_LEVELS) : 0;   // v5.10
}
int Cheats_MoonLevel()
{
    return InWorld(CHALLENGE_MOON) ? std::clamp(gChallenge.mExtraLevel, 0, NUM_MOON_LEVELS) : 0;   // v4.49
}
// v4.68 (Bubba): "for beating level 10, make it a harder zomboss"
bool Cheats_MoonBoss()
{
    return Cheats_MoonLevel() == NUM_MOON_LEVELS;
}
// v4.45: Forest 4 itself (not the mini-game), played again after beating it: a Bigfoot Zombie comes
bool Cheats_ForestReplay4(LawnApp* theApp)
{
    return gChallenge.mType != CHALLENGE_LIGHTS_OUT && Cheats_ForestLevel() == 4 && theApp && ForestLevelsBeaten(theApp->mPlayerInfo) >= 4;
}
bool Cheats_IsForest()
{
    return Cheats_ForestLevel() > 0;
}

static bool SandboxOnGreatWall();
bool Cheats_IsGreatWall()
{
    return Cheats_GreatWallLevel() > 0 || SandboxOnGreatWall();   // a Great Wall level, or Sandbox on the Wall map
}

int Cheats_JurassicLevel()
{
    return InWorld(CHALLENGE_DINO_MARSH) ? std::clamp(gChallenge.mExtraLevel, 0, NUM_JURASSIC_LEVELS) : 0;
}

static const char* ChallengeName(int theType)
{
    switch (theType)
    {
    case CHALLENGE_FRIENDLY_FIRE:   return "Friendly Fire";
    case CHALLENGE_AMBUSH:          return "Ambush";
    case CHALLENGE_REBELLION:       return "Rebellion";
    case CHALLENGE_SLEEP_DEPRIVED:  return "Sleep Deprived";
    case CHALLENGE_GIGA_GATHERING:  return "Giga Gathering";
    case CHALLENGE_INFLATION:       return "Inflation";
    case CHALLENGE_GOOD_CHOICE:     return "Good Choice";
    case CHALLENGE_ENDANGERED:      return "Endangered";
    case CHALLENGE_MIRROR:          return "Mirror";
    case CHALLENGE_SKY_CITY:        return "Sky City";
    case CHALLENGE_SKY_STORM:       return "Extra Level";
    case CHALLENGE_DINO_MARSH:      return "Dino Marsh";
    case CHALLENGE_GREAT_WALL:      return "Great Wall";
    case CHALLENGE_FOREST:          return "Forest";   // v4.36
    case CHALLENGE_ABANDONED_DAVE:  return "Abandoned Dave";   // v5.10
    case CHALLENGE_MOON:            return "Moon";   // v4.49
    case CHALLENGE_LIGHTS_OUT:      return "Lights Out!";   // v4.44
    case CHALLENGE_CUSTOM_MAP:      return "Custom Map";
    case CHALLENGE_HOLIDAY_BLIZZARD: return "Blizzard";
    case CHALLENGE_HOLIDAY_PLANTOWEEN: return "Plant-o-ween";
    case CHALLENGE_HOLIDAY_FOOD_FIGHT: return "Food Fight";
    case CHALLENGE_HOLIDAY_APRIL_FOOLS: return "April Fools";
    case CHALLENGE_BORDERLINE:      return "Borderline";   // v2.83
    case CHALLENGE_GLADIANTUAR:     return "Giga-Gladiantuar";   // v2.84
    case CHALLENGE_DOUBLE_TROUBLE:  return "Double Trouble";     // v2.85
    case CHALLENGE_GARG_FEAST:      return "Gargantuar's Feast"; // v2.92
    case CHALLENGE_FOOTBALL_MATCH:  return "Football Match";     // v2.99
    case CHALLENGE_DEEP_SEA:        return "Deep Sea";           // v3.09
    case CHALLENGE_CHESS:           return "Chess";              // v3.18
    case CHALLENGE_FOOTBALL_MECH:   return "Football Mech";      // v3.46
    case CHALLENGE_LONG_LAWN:       return "19 Columns";         // v4.69
    case CHALLENGE_LONG_ROWS:       return "19 Rows";            // v4.73
    case CHALLENGE_LONG_BOTH:       return "19 19 19!";          // v4.73
    case CHALLENGE_ALL_OUT:         return "All Out Attack";     // v4.81
    case CHALLENGE_THUNDERSTRIKE:   return "Thunderstrike";      // v4.92
    case CHALLENGE_NOT_ZEN:         return "Not Very Zen Garden"; // v5.47
    case CHALLENGE_FUSION_LAB:      return "Fusion Lab";         // v3.88
    case CHALLENGE_ZOMBIE_LAB:      return "Zombie Lab";         // v3.92
    case CHALLENGE_AUTO_PVZ:        return "Auto: Plants vs Zombies";   // v4.13
    case CHALLENGE_FOOTBALL_ATTACK: return "Football Attack";    // v4.13
    case CHALLENGE_VERSUS:          return "Versus";             // v4.29
    case CHALLENGE_DAILY:           return "Daily Challenge";    // v4.34
    case CHALLENGE_FOURTH_OF_JULY:  return "4th of July";        // v3.02
    default:                        return "";
    }
}

// Levels a challenge can't be played on
static bool ChallengeLevelLocked(int theType, int theLevel)   // theLevel 1..50
{
    int aArea = (theLevel - 1) / 10;   // 0 day, 1 night, 2 pool, 3 fog, 4 roof
    if (theType == CHALLENGE_SLEEP_DEPRIVED && (aArea == 1 || aArea == 3))
        return true;   // night and fog: mushrooms would be awake anyway
    if (theType == CHALLENGE_REBELLION && (theLevel % 10 == 5 || theLevel == 50))
        return true;   // mini-game levels and Dr. Zomboss need zombies
    if (theType == CHALLENGE_GOOD_CHOICE && (theLevel % 10 == 5 || theLevel % 10 == 0))
        return true;   // mini-game and conveyor-belt levels have no seed picking
    if ((theType == CHALLENGE_ENDANGERED || theType == CHALLENGE_MIRROR || theType == CHALLENGE_BORDERLINE) && theLevel % 10 == 5)
        return true;   // mini-game levels have their own rules
    return false;
}

bool Cheats_BlocksZombieSpawning()
{
    // Sky 5: no waves at all, every zombie comes from the dragon
    return Cheats_IsSandbox() || gChallenge.mType == CHALLENGE_REBELLION || gChallenge.mDragonDefeated || Cheats_ExtraLevel() == 5 ||
        Cheats_JurassicLevel() == 5 ||   // PvZ 1.5: the Jurassic Marsh 5 Zombot calls in its own zombies
        Cheats_GreatWallLevel() == 5 ||  // and Dr. Zomboss on Great Wall 5
        Cheats_MoonBoss() ||             // v4.68: and on Moon 10
        gChallenge.mType == CHALLENGE_GLADIANTUAR ||   // v2.84: and the Giga-Gladiantuar
        gChallenge.mType == CHALLENGE_GARG_FEAST ||    // v2.92: Gargantuar's Feast sends its own
        gChallenge.mType == CHALLENGE_FOOTBALL_MECH || // v3.46: the Football Mech's boss fight
        Versus_Active() ||                             // v4.29: the zombie player (or the computer) sends them
        AutoBattle_Active() ||                         // v4.13: the AUTO levels send their own
        Cheats_IsNotZen() ||                           // v5.47: and the Not Very Zen Garden
        Purgatory_BlocksSpawning() ||                  // v4.24: 10 s of quiet after Zombie Purgatory's Venus Fly Trap
        DeepSea_BlocksWaves() ||                       // v3.26: Deep Sea 5, Giga Poseidon's boss fight (v3.66: Deep Dark Sea 5, the Squid Mech)
        CustomMaps_Rule(GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_9);   // v2.69: an I, Zombie map
}

bool Cheats_DragonDefeated()
{
    return gChallenge.mDragonDefeated;
}

// v3.82 (Bubba: killing Giga Poseidon didn't end the level): a boss that falls drops his loot (and tries for the level
// award) before the boss fight's code marks the waves done, so nothing was left to give the award. Called right after
// the fight is marked won and the other zombies are gone: the falling boss gives it now.
void Cheats_BossFightAward(Board* theBoard, Zombie* theBoss)
{
    if (theBoard == nullptr || theBoss == nullptr || theBoss->mDead || theBoard->HasLevelAwardDropped() || theBoard->mLevelComplete)
        return;
    theBoss->mDroppedLoot = false;
    theBoss->TrySpawnLevelAward();
}

bool Cheats_IsCustomMap()   // v5.06
{
    return gChallenge.mType == CHALLENGE_CUSTOM_MAP;
}

void Cheats_SetDragonDefeated()
{
    gChallenge.mDragonDefeated = true;
}

bool Cheats_ForceSleep(Plant* thePlant)
{
    if (gChallenge.mType != CHALLENGE_SLEEP_DEPRIVED || thePlant->mBoard == nullptr || thePlant->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return false;
    switch (thePlant->mSeedType)
    {
    case SeedType::SEED_INSTANT_COFFEE:
    case SeedType::SEED_LILYPAD:
    case SeedType::SEED_FLOWERPOT:
    case SeedType::SEED_IMITATER:
        return false;
    default:
        return true;
    }
}

bool Cheats_NoPlantFoodWakeUp()
{
    return gChallenge.mType == CHALLENGE_SLEEP_DEPRIVED;
}

// PvZ 1.5 (v2.63): April Fools: every Conehead wears 10 cones and every Buckethead 20 buckets, each with its own health
static const int APRIL_CONES = 10, APRIL_BUCKETS = 20;
static void MakeAprilStack(Zombie* theZombie)   // v2.65: also for the Sandbox's 10 CONE and 20 BUCKET
{
    if (theZombie == nullptr || theZombie->mAprilStack > 0)
        return;
    if (theZombie->mZombieType == ZombieType::ZOMBIE_TRAFFIC_CONE)
        theZombie->mAprilStack = APRIL_CONES;
    else if (theZombie->mZombieType == ZombieType::ZOMBIE_PAIL)
        theZombie->mAprilStack = APRIL_BUCKETS;
    else
        return;
    theZombie->mHelmHealth *= theZombie->mAprilStack;
    theZombie->mHelmMaxHealth = theZombie->mHelmHealth;
}
static void AprilFoolsZombie(Zombie* theZombie)
{
    if (gChallenge.mType != CHALLENGE_HOLIDAY_APRIL_FOOLS || !theZombie->IsOnBoard())
        return;
    MakeAprilStack(theZombie);
}

// v2.68: a Magnet-shroom can't lift 20 buckets. It tugs for a second (the pile shakes), then the whole pile
// flies off the zombie at it and crushes it and the plant behind it.
static const int APRIL_PULL_TICKS = 100, APRIL_FLY_TICKS = 40;

bool Cheats_AprilMagnetTry(Plant* theMagnet, Zombie* theZombie)
{
    if (theZombie->mAprilStack <= 1 || theZombie->mHelmType != HelmType::HELMTYPE_PAIL || theZombie->mHelmHealth <= 0)
        return false;
    theZombie->mAprilPull = APRIL_PULL_TICKS;
    theZombie->mAprilPullPlant = static_cast<PlantID>(theMagnet->mBoard->mPlants.DataArrayGetID(theMagnet));
    theZombie->mAprilCrushCol = theMagnet->mPlantCol;
    theZombie->mAprilCrushRow = theMagnet->mRow;
    return true;
}

static int AprilPiecesLeft(Zombie* theZombie)
{
    if (theZombie->mAprilStack <= 0 || theZombie->mHelmMaxHealth <= 0)
        return 0;
    int aPer = std::max(1, theZombie->mHelmMaxHealth / theZombie->mAprilStack);
    return std::clamp((theZombie->mHelmHealth + aPer - 1) / aPer, 1, theZombie->mAprilStack);
}

void Cheats_UpdateAprilPull(Zombie* theZombie)
{
    Board* aBoard = theZombie->mBoard;
    if (aBoard == nullptr || (theZombie->mAprilPull <= 0 && theZombie->mAprilFly <= 0))
        return;
    if (theZombie->mAprilPull > 0)
    {
        Plant* aMagnet = aBoard->mPlants.DataArrayTryToGet(static_cast<unsigned int>(theZombie->mAprilPullPlant));
        if (aMagnet == nullptr || aMagnet->mDead || theZombie->IsDeadOrDying() || theZombie->mHelmType != HelmType::HELMTYPE_PAIL)
        {
            theZombie->mAprilPull = 0;   // the magnet or the pile is gone: never mind
            return;
        }
        if (--theZombie->mAprilPull > 0)
            return;
        // it can't hold on: the pile comes off and flies at the magnet
        float aX = theZombie->mPosX + 60.0f, aY = theZombie->mPosY;
        theZombie->GetTrackPosition("anim_bucket", aX, aY);
        theZombie->mAprilFlyPieces = AprilPiecesLeft(theZombie);
        theZombie->mAprilFlyDX = aMagnet->mX + 20.0f - aX;
        theZombie->mAprilFlyDY = aMagnet->mY + 10.0f - aY;
        theZombie->mHelmHealth = 0;
        theZombie->mHelmType = HelmType::HELMTYPE_NONE;
        theZombie->ReanimShowPrefix("anim_bucket", RENDER_GROUP_HIDDEN);
        theZombie->ReanimShowPrefix("anim_hair", RENDER_GROUP_NORMAL);
        theZombie->mAprilFly = APRIL_FLY_TICKS;
        theZombie->mApp->PlayFoley(FoleyType::FOLEY_MAGNETSHROOM);
        return;
    }
    if (--theZombie->mAprilFly > 0)
        return;
    // CRASH: the magnet and the plant behind it are flattened
    for (Plant* aPlant : aBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->mRow != theZombie->mAprilCrushRow)
            continue;
        if (JuggerNut_Shields(aPlant))   // v5.74: the pile can't flatten him either
        {
            if (aPlant->mPlantCol >= theZombie->mAprilCrushCol - 2 && aPlant->mPlantCol <= theZombie->mAprilCrushCol)
                JuggerNut_Clank(aPlant);
        }
        else if (aPlant->mPlantCol == theZombie->mAprilCrushCol || aPlant->mPlantCol == theZombie->mAprilCrushCol - 1)
            aPlant->Die();
    }
    theZombie->mApp->PlaySample(SOUND_GARGANTUAR_THUMP);
    aBoard->ShakeBoard(1, 4);
    theZombie->mAprilFlyPieces = 0;
}

void Cheats_DrawAprilStack(Zombie* theZombie, Reanimation* theBodyReanim, Graphics* g)
{
    if (theZombie->mAprilFly > 0 && theZombie->mAprilFlyPieces > 0 && theBodyReanim != nullptr && theBodyReanim->TrackExists("anim_bucket"))
    {
        // v2.68: the whole pile in the air, arcing over to the magnet
        int aIndex = theBodyReanim->FindTrackIndex("anim_bucket");
        float f = 1.0f - static_cast<float>(theZombie->mAprilFly) / APRIL_FLY_TICKS;
        float aStep = 17.0f * theBodyReanim->mOverlayMatrix.m11;
        float aOldX = theBodyReanim->mOverlayMatrix.m02, aOldY = theBodyReanim->mOverlayMatrix.m12;
        float aBaseX = aOldX + theZombie->mAprilFlyDX * f, aBaseY = aOldY + theZombie->mAprilFlyDY * f - sinf(f * 3.14159f) * 90.0f;
        PvzpTriangleGroup aGroup;
        for (int i = 0; i < theZombie->mAprilFlyPieces; i++)
        {
            theBodyReanim->mOverlayMatrix.m02 = aBaseX;
            theBodyReanim->mOverlayMatrix.m12 = aBaseY - aStep * i;
            theBodyReanim->DrawTrack(g, aIndex, RENDER_GROUP_NORMAL, &aGroup);
            aGroup.DrawGroup(g);
        }
        theBodyReanim->mOverlayMatrix.m02 = aOldX;
        theBodyReanim->mOverlayMatrix.m12 = aOldY;
        return;
    }
    if (theZombie->mAprilStack <= 1 || theZombie->mHelmHealth <= 0 || theZombie->mHelmMaxHealth <= 0 || theBodyReanim == nullptr)
        return;
    bool aCone = theZombie->mHelmType == HelmType::HELMTYPE_TRAFFIC_CONE;
    if (!aCone && theZombie->mHelmType != HelmType::HELMTYPE_PAIL)
        return;
    const char* aTrack = aCone ? "anim_cone" : "anim_bucket";
    if (!theBodyReanim->TrackExists(aTrack))
        return;
    int aIndex = theBodyReanim->FindTrackIndex(aTrack);
    // one piece falls off for every piece's worth of health lost
    int aPer = theZombie->mHelmMaxHealth / theZombie->mAprilStack;
    int aLeft = std::clamp((theZombie->mHelmHealth + aPer - 1) / aPer, 1, theZombie->mAprilStack);
    float aStep = (aCone ? 13.0f : 17.0f) * theBodyReanim->mOverlayMatrix.m11;   // how far up each one sits (a guess)
    float aOldY = theBodyReanim->mOverlayMatrix.m12, aOldX = theBodyReanim->mOverlayMatrix.m02;
    PvzpTriangleGroup aGroup;
    for (int i = 1; i < aLeft; i++)
    {
        // v2.68: while a magnet tugs, the pile wobbles, more at the top
        float aWobble = theZombie->mAprilPull > 0 ? sinf(theZombie->mAprilPull * 0.9f + i * 0.5f) * i * 0.6f : 0.0f;
        theBodyReanim->mOverlayMatrix.m02 = aOldX + aWobble;
        theBodyReanim->mOverlayMatrix.m12 = aOldY - aStep * i;
        theBodyReanim->DrawTrack(g, aIndex, RENDER_GROUP_NORMAL, &aGroup);
        aGroup.DrawGroup(g);
    }
    theBodyReanim->mOverlayMatrix.m02 = aOldX;
    theBodyReanim->mOverlayMatrix.m12 = aOldY;
}

void Cheats_OnZombieInit(Zombie* theZombie)
{
    AprilFoolsZombie(theZombie);
    if (Cheats_IsGigaGathering() && theZombie->mBoard && theZombie->mFootball == FB_NONE)
    {
        // v5.00 (Bubba): Football Zombies are Giga Football Zombies here, and Imps giga Imps (the sunglasses look from
        // NewLooks.cpp and, a guess, twice an Imp's health). Gargantuars: at the top of Zombie::ZombieInitialize
        if (theZombie->mZombieType == ZombieType::ZOMBIE_FOOTBALL && !Football_RandomSuppressed())
            Football_Make(theZombie, FB_GIGA);
        else if (theZombie->mZombieType == ZombieType::ZOMBIE_IMP)
        {
            theZombie->mBodyHealth *= 2;
            theZombie->mBodyMaxHealth *= 2;
        }
        else if (theZombie->mZombieType == ZombieType::ZOMBIE_DANCER && !GigaDancer_Calling())
            GigaDancer_Make(theZombie);   // every Dancing Zombie is a Giga Dancer here, but not the ones he calls
    }
    if (gChallenge.mType != CHALLENGE_GIGA_GATHERING || !theZombie->IsOnBoard())
        return;
    theZombie->mBodyHealth *= 2;    theZombie->mBodyMaxHealth *= 2;
    theZombie->mHelmHealth *= 2;    theZombie->mHelmMaxHealth *= 2;
    theZombie->mShieldHealth *= 2;  theZombie->mShieldMaxHealth *= 2;
    theZombie->mFlyingHealth *= 2;  theZombie->mFlyingMaxHealth *= 2;
}

int Cheats_AdjustPlantCost(int theCost)
{
    return gChallenge.mType == CHALLENGE_INFLATION ? theCost * 2 : theCost;
}

// Good Choice kinds
enum SeedKind { KIND_BASE, KIND_SUN, KIND_ATTACKER, KIND_SUPPORT };

static SeedKind GetSeedKind(SeedType theSeedType)
{
    switch (theSeedType)
    {
    case SeedType::SEED_LILYPAD:
    case SeedType::SEED_FLOWERPOT:
        return KIND_BASE;
    case SeedType::SEED_SUNFLOWER:
    case SeedType::SEED_TWINSUNFLOWER:
    case SeedType::SEED_SUNSHROOM:
        return KIND_SUN;
    case SeedType::SEED_PEASHOOTER:
    case SeedType::SEED_SKYSHOOTER:
    case SeedType::SEED_SNOWPEA:
    case SeedType::SEED_BLOVEPEATER:   // v4.94
    case SeedType::SEED_REPEATER:
    case SeedType::SEED_THREEPEATER:
    case SeedType::SEED_SPLITPEA:
    case SeedType::SEED_GATLINGPEA:
    case SeedType::SEED_LEFTPEATER:
    case SeedType::SEED_PUFFSHROOM:
    case SeedType::SEED_SCAREDYSHROOM:
    case SeedType::SEED_FUMESHROOM:
    case SeedType::SEED_GLOOMSHROOM:
    case SeedType::SEED_SEASHROOM:
    case SeedType::SEED_CACTUS:
    case SeedType::SEED_STARFRUIT:
    case SeedType::SEED_STAR_SHROOM:   // v4.87
    case SeedType::SEED_MORTAR_ZAPPER: // v4.93
    case SeedType::SEED_POPCORN_PULT:  // v5.35
    case SeedType::SEED_PUMPKIN_PULT:
    case SeedType::SEED_CANTALOUPE_PULT:
    case SeedType::SEED_CABBAGEPULT:
    case SeedType::SEED_COLDSLAW_PULT:
    case SeedType::SEED_KERNELPULT:
    case SeedType::SEED_MELONPULT:
    case SeedType::SEED_WINTERMELON:
    case SeedType::SEED_CATTAIL:
    case SeedType::SEED_CHOMPER:
    case SeedType::SEED_SPIKEWEED:
    case SeedType::SEED_SPIKEROCK:
    case SeedType::SEED_COBCANNON:
        return KIND_ATTACKER;
    default:
        return KIND_SUPPORT;   // instant-use and support plants
    }
}

static bool LevelNeedsBase(Board* theBoard)
{
    return theBoard->StageHasPool() || theBoard->StageHasRoof();
}

int Cheats_SeedBankSizeOverride(Board* theBoard)
{
    if (gChallenge.mType != CHALLENGE_GOOD_CHOICE)
        return 0;
    return LevelNeedsBase(theBoard) ? 4 : 3;
}

bool Cheats_GoodChoiceBlocks(SeedChooserScreen* theChooser, SeedType theSeedType)
{
    if (gChallenge.mType != CHALLENGE_GOOD_CHOICE || theSeedType == SeedType::SEED_NONE)
        return false;

    SeedKind aKind = GetSeedKind(theSeedType);
    if (aKind == KIND_BASE && !LevelNeedsBase(theChooser->mBoard))
        return true;   // no water or roof here: no spare slot for pots and lily pads

    if (theChooser->mChosenSeeds[theSeedType].mSeedState != ChosenSeedState::SEED_IN_CHOOSER)
        return false;  // already picked: let it be clicked back out

    for (int i = 0; i < static_cast<int>(SeedType::NUM_SEEDS_IN_CHOOSER); i++)
    {
        const ChosenSeed& aChosen = theChooser->mChosenSeeds[i];
        bool aPicked = aChosen.mSeedState == ChosenSeedState::SEED_IN_BANK || aChosen.mSeedState == ChosenSeedState::SEED_FLYING_TO_BANK;
        if (aPicked && GetSeedKind(static_cast<SeedType>(i)) == aKind)
            return true;   // already have one of this kind
    }
    return false;
}

bool Cheats_SkipDavePicks()
{
    // v3.49 (Bubba: "remove crazy dave picked this for more"): nothing on the More menu (challenges, Extra Levels,
    // boss fights, holiday specials, custom maps) gets Crazy Dave's picked seeds; Good Choice never did
    // v3.50 (Bubba: "for cheats add turn off crazy dave picking seed slots"): Options > Cheats can switch them off everywhere
    return gChallenge.mType != CHALLENGE_NONE || (gLawnApp && Cheats_DavePicksOff(gLawnApp->mPlayerInfo));
}

static const uint32_t DAVE_PICKS_OFF_BIT = 1u << 24;   // slot 78 (bits 17-19 are the Deep Sea levels)

bool Cheats_DavePicksOff(PlayerInfo* thePlayer)
{
    return thePlayer && (thePlayer->mPurchases[78] & DAVE_PICKS_OFF_BIT) != 0;
}

void Cheats_SetDavePicksOff(PlayerInfo* thePlayer, bool theOff)
{
    if (thePlayer == nullptr)
        return;
    if (theOff)
        thePlayer->mPurchases[78] |= DAVE_PICKS_OFF_BIT;
    else
        thePlayer->mPurchases[78] &= ~DAVE_PICKS_OFF_BIT;
}

bool Cheats_IsChallenge()
{
    return gChallenge.mType != CHALLENGE_NONE;
}

bool Cheats_IsGigaGathering()   // PvZ 1.5 (v5.00)
{
    return gChallenge.mType == CHALLENGE_GIGA_GATHERING;
}

bool Cheats_IsEndangered()   // PvZ 1.5 (v3.78): the Ladder item isn't allowed here
{
    return gChallenge.mType == CHALLENGE_ENDANGERED;
}

bool Cheats_IsGladiantuar()
{
    return gChallenge.mType == CHALLENGE_GLADIANTUAR;
}

bool Cheats_IsFootballMech()
{
    return gChallenge.mType == CHALLENGE_FOOTBALL_MECH;
}

bool Cheats_IsLongLawn()
{
    return Cheats_LongLawnHasCols() || Cheats_LongLawnHasRows();   // v4.69
}

bool Cheats_LongLawnHasCols()
{
    return gChallenge.mType == CHALLENGE_LONG_LAWN || gChallenge.mType == CHALLENGE_LONG_BOTH;   // v4.73
}

bool Cheats_LongLawnHasRows()
{
    return gChallenge.mType == CHALLENGE_LONG_ROWS || gChallenge.mType == CHALLENGE_LONG_BOTH;   // v4.73
}

bool Cheats_IsNotZen()
{
    return gChallenge.mType == CHALLENGE_NOT_ZEN;
}

bool Cheats_IsAllOut()
{
    return gChallenge.mType == CHALLENGE_ALL_OUT;   // v4.81
}

bool Cheats_IsThunderstrike()
{
    return gChallenge.mType == CHALLENGE_THUNDERSTRIKE;   // v4.92
}

bool Cheats_IsFusionLab()
{
    return gChallenge.mType == CHALLENGE_FUSION_LAB;   // v3.88
}

bool Cheats_IsFourthOfJuly()
{
    return gChallenge.mType == CHALLENGE_FOURTH_OF_JULY;
}

bool Cheats_IsZombieLab()
{
    return gChallenge.mType == CHALLENGE_ZOMBIE_LAB || ZombieLab_Endless();   // v3.92 (v3.94: and its endless)
}

bool Cheats_IsVersus()
{
    return gChallenge.mType == CHALLENGE_VERSUS;   // v4.29
}

void Cheats_QueueVersus()
{
    gChallenge.mPendingType = CHALLENGE_VERSUS;
    gChallenge.mPendingLevel = 9;   // 1-9, like the AUTO levels (v4.64: its background is the lawn picked, Cheats_PickBackground)
}

bool Cheats_IsAutoPvz()
{
    return gChallenge.mType == CHALLENGE_AUTO_PVZ;   // v4.13
}

bool Cheats_IsFootballAttack()
{
    return gChallenge.mType == CHALLENGE_FOOTBALL_ATTACK;   // v4.13
}

bool Cheats_IsFootballMatch()
{
    return gChallenge.mType == CHALLENGE_FOOTBALL_MATCH;
}

bool Cheats_IsDeepSea()
{
    return gChallenge.mType == CHALLENGE_DEEP_SEA;
}

bool Cheats_IsSeaMap();
bool Cheats_IsLabMap();
void Cheats_SetSandboxMap(int theMap);

int Cheats_DeepSeaLevel()
{
    return gChallenge.mType == CHALLENGE_DEEP_SEA ? std::clamp(gChallenge.mExtraLevel, 0, NUM_DEEP_SEA_LEVELS) : 0;
}

bool Cheats_DeepDarkSea()
{
    return Cheats_DeepSeaLevel() > 0 && gChallenge.mDark;   // v3.54
}

// v3.54 (Bubba): typing D A R K at the end of Deep Sea 4 (once its final wave has come) opens the Deep Dark Sea
bool Cheats_SecretKeyChar(Board* theBoard, char theChar)
{
    static char sTyped[5] = {};
    char aChar = static_cast<char>(std::tolower(static_cast<unsigned char>(theChar)));
    memmove(sTyped, sTyped + 1, 3);
    sTyped[3] = aChar;
    if (Cheats_DeepSeaLevel() != 4 || gChallenge.mDark || theBoard == nullptr || theBoard->mApp->mPlayerInfo == nullptr)
        return false;
    if (strncmp(sTyped, "dark", 4) != 0)
        return false;
    if (!theBoard->mLevelComplete && theBoard->mCurrentWave < theBoard->mNumWaves)
        return false;   // only at the end of the level
    LawnApp* aApp = theBoard->mApp;
    if (DeepDarkOpen(aApp))
        return false;
    aApp->mPlayerInfo->mPurchases[78] = static_cast<uint32_t>(aApp->mPlayerInfo->mPurchases[78]) | DEEP_DARK_OPEN_BIT;
    aApp->mPlayerInfo->SaveDetails();
    sTyped[0] = sTyped[1] = sTyped[2] = sTyped[3] = 0;
    aApp->PlaySample(SOUND_FINALWAVE);
    theBoard->ShakeBoard(3, -4);
    theBoard->DisplayAdvice("The DEEP DARK SEA has opened... Scroll down on the DEEP SEA tab of EXTRA LEVELS.", MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
    return true;
}

bool Cheats_IsDoubleTrouble()
{
    return gChallenge.mType == CHALLENGE_DOUBLE_TROUBLE;
}

// PvZ 1.5 (v2.83): Borderline. Column 1 keeps its ground; every other square is road (or the pool's water) and
// can't be planted on. The road is drawn shapes, no art.
bool Cheats_BorderlineRoad(int theGridX, int theGridY)
{
    (void)theGridY;
    return gChallenge.mType == CHALLENGE_BORDERLINE && theGridX >= 1;
}

void Cheats_DrawBorderlineRoad(Board* theBoard, Graphics* g)
{
    if (gChallenge.mType != CHALLENGE_BORDERLINE)
        return;
    int aRows = LawnLanes(theBoard->StageHas6Rows());
    int aHeight = (theBoard->StageHasPool() || theBoard->StageHasRoof()) ? 85 : 100;
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    for (int y = 0; y < aRows; y++)
    {
        for (int x = 1; x < MAX_GRID_SIZE_X; x++)
        {
            if (theBoard->mGridSquareType[x][y] == GridSquareType::GRIDSQUARE_POOL)
                continue;   // the water stays water
            int aX = theBoard->GridToPixelX(x, y), aY = theBoard->GridToPixelY(x, y);
            aG.SetColor(Color(68, 68, 74));
            aG.FillRect(aX, aY, 80, aHeight);
            aG.SetColor(Color(58, 58, 63));   // a few darker specks so it looks like asphalt
            for (int k = 0; k < 6; k++)
                aG.FillRect(aX + (k * 29 + x * 13 + y * 7) % 74, aY + (k * 17 + x * 5 + y * 11) % (aHeight - 4), 4, 3);
            if (y + 1 < aRows && theBoard->mGridSquareType[x][y + 1] != GridSquareType::GRIDSQUARE_POOL)
            {
                aG.SetColor(Color(235, 235, 235));   // dashed white line between the lanes
                aG.FillRect(aX + 10, aY + aHeight - 2, 30, 4);
                aG.FillRect(aX + 50, aY + aHeight - 2, 20, 4);
            }
            if (x == 1)
            {
                aG.SetColor(Color(190, 190, 195));   // the curb where the grass ends
                aG.FillRect(aX, aY, 6, aHeight);
                aG.SetColor(Color(140, 140, 145));
                aG.FillRect(aX + 6, aY, 2, aHeight);
            }
        }
    }
}

int Cheats_ChallengeLevel()
{
    return gChallenge.mType != CHALLENGE_NONE ? gChallenge.mLevel : 0;
}

// Wipes everything a challenge remembers about the board it was played on (health bars, ship,
// rebels...), keeping only which challenge and level it is. A new board is often made at the
// same address as the old one, so without this the old health (even 0) carried over.
static void ResetChallengeBoardState()
{
    ModChallengeState aFresh;
    aFresh.mType = gChallenge.mType;
    aFresh.mLevel = gChallenge.mLevel;
    aFresh.mExtraLevel = gChallenge.mExtraLevel;
    aFresh.mPendingType = gChallenge.mPendingType;
    aFresh.mPendingLevel = gChallenge.mPendingLevel;
    aFresh.mPendingExtraLevel = gChallenge.mPendingExtraLevel;
    aFresh.mWorld = gChallenge.mWorld;
    aFresh.mPendingWorld = gChallenge.mPendingWorld;
    aFresh.mDark = gChallenge.mDark;                 // v3.54
    aFresh.mPendingDark = gChallenge.mPendingDark;
    gChallenge = aFresh;
}

void Cheats_ResetChallengeBoard()
{
    ResetChallengeBoardState();
}

static void StartChallenge(LawnApp* theApp)
{
    theApp->KillGameSelector();
    ResetChallengeBoardState();
    theApp->mGameMode = gChallenge.mType == CHALLENGE_CUSTOM_MAP ? static_cast<GameMode>(CustomMaps_PlayGameMode()) : GameMode::GAMEMODE_ADVENTURE;   // v2.69: I, Zombie maps
    theApp->NewGame();     // not PreNewGame: that would erase the real Adventure save
}

bool Cheats_IsDaily()
{
    return gChallenge.mType == CHALLENGE_DAILY;   // v4.34
}

void Cheats_StartDaily(LawnApp* theApp, int theLevel)
{
    // v4.34: the Daily Challenge / a Random Run, on Adventure x-8 of its world (Daily.cpp picks the rest)
    Cheats_ClearModeVariants();
    gChallenge = ModChallengeState();
    gChallenge.mType = CHALLENGE_DAILY;
    gChallenge.mLevel = theLevel;
    StartChallenge(theApp);
}

void Cheats_QueueDaily(int theLevel)
{
    Cheats_ClearModeVariants();
    gChallenge.mPendingType = CHALLENGE_DAILY;
    gChallenge.mPendingLevel = theLevel;
}

void Cheats_StartLongLawn(LawnApp* theApp, bool theCols, bool theRows)
{
    // v4.69: 19 Columns, a day lawn with its own zombies (LongLawn_OverrideWaves)
    Cheats_ClearModeVariants();
    gChallenge = ModChallengeState();
    gChallenge.mType = !theRows ? CHALLENGE_LONG_LAWN : theCols ? CHALLENGE_LONG_BOTH : CHALLENGE_LONG_ROWS;
    gChallenge.mLevel = 9;
    StartChallenge(theApp);
}

void Cheats_StartAllOut(LawnApp* theApp)
{
    // v4.81: All Out Attack, the day lawn with zombies from all four sides (AllOut.cpp)
    Cheats_ClearModeVariants();
    gChallenge = ModChallengeState();
    gChallenge.mType = CHALLENGE_ALL_OUT;
    gChallenge.mLevel = 9;
    StartChallenge(theApp);
}

void Cheats_StartThunderstrike(LawnApp* theApp)
{
    // v4.92: Thunderstrike, the Forest (v4.99) at night in a thunderstorm (Thunderstrike.cpp)
    Cheats_ClearModeVariants();
    gChallenge = ModChallengeState();
    gChallenge.mType = CHALLENGE_THUNDERSTRIKE;
    gChallenge.mLevel = 9;
    StartChallenge(theApp);
}

void Cheats_StartNotZen(LawnApp* theApp)
{
    // v5.47: Not Very Zen Garden, the greenhouse with your own plants in it (NotZen.cpp)
    Cheats_ClearModeVariants();
    gChallenge = ModChallengeState();
    gChallenge.mType = CHALLENGE_NOT_ZEN;
    gChallenge.mLevel = 9;
    StartChallenge(theApp);
}

void Cheats_StartFusionLab(LawnApp* theApp)
{
    // v3.88: Fusion Lab, a day lawn with Adventure 1-9's waves
    Cheats_ClearModeVariants();
    gChallenge = ModChallengeState();
    gChallenge.mType = CHALLENGE_FUSION_LAB;
    gChallenge.mLevel = 9;
    StartChallenge(theApp);
}

void Cheats_StartLightsOut(LawnApp* theApp)
{
    // v4.44: Lights Out!, the same as Forest 4 but always open (Forest progress stays as it is)
    Cheats_ClearModeVariants();
    gChallenge = ModChallengeState();
    gChallenge.mType = CHALLENGE_LIGHTS_OUT;
    gChallenge.mLevel = kForestAdventure[3];
    StartChallenge(theApp);
}

bool Cheats_RestartChallenge(LawnApp* theApp, GameMode theGameMode)
{
    if (gChallenge.mType == CHALLENGE_NONE)
        return false;
    if (theGameMode != GameMode::GAMEMODE_ADVENTURE && !(gChallenge.mType == CHALLENGE_CUSTOM_MAP && theGameMode == CustomMaps_PlayGameMode()))
    {
        gChallenge = ModChallengeState();
        return false;
    }
    StartChallenge(theApp);   // "Restart Level" replays the same challenge level
    return true;
}

static bool SkyCityBeaten(LawnApp* theApp);
static void CheckHolidayUnlock(LawnApp* theApp);

// PvZ 1.5 holiday specials (v2.22+): each opens for good once the game is played in its month
static const int PURCHASE_HOLIDAY = 71;          // the unlock-flags slot (air zombies, dinosaurs, achievements...)
struct HolidayDef
{
    int         mType;          // CHALLENGE_HOLIDAY_*
    const char* mName;
    const char* mInfo;
    const char* mMonthName;
    int         mMonth;         // tm_mon: 0 January .. 11 December
    int         mSlot;          // the mPurchases slot its unlock bit is in (71 was full by v2.31)
    uint32_t    mBit;
    int         mLevel;         // the Adventure level it's played on
};
static const HolidayDef kHolidays[] = {
    { CHALLENGE_HOLIDAY_BLIZZARD,   "BLIZZARD",     "Dr. Zomboss on a snowy roof, in a blizzard",       "DECEMBER", 11, 71, 4096,     50 },   // 5-10
    { CHALLENGE_HOLIDAY_PLANTOWEEN, "PLANT-O-WEEN", "A foggy conveyor belt night, full of scarecrows",  "OCTOBER",  9,  71, 1u << 30, 20 },   // 2-10, with fog (v2.27)
    { CHALLENGE_HOLIDAY_FOOD_FIGHT, "FOOD FIGHT",   "A Thanksgiving conveyor belt of pults and Squash", "NOVEMBER", 10, 78, 512,      10 },   // 1-10 (v2.31)
    { CHALLENGE_HOLIDAY_APRIL_FOOLS, "APRIL FOOLS", "Coneheads with 10 cones, Bucketheads with 20 buckets!", "APRIL", 3, 78, 8192, 9 },   // 1-9 (v2.63)
    { CHALLENGE_FOURTH_OF_JULY, "4TH OF JULY", "A pool conveyor belt, then the whole football team!", "JULY", 6, 78, 1u << 15, 30 },   // 3-10 (v3.03, Bubba)
};

// v2.70: Blizzard Survival / Endless are the Roof survival game modes with this flag on
static bool gBlizzardSurvival = false;
void Cheats_StartBlizzardSurvival(LawnApp* theApp, bool theEndless)
{
    gBlizzardSurvival = true;   // from page 2 of the Survival screen
    // v2.71: looks for its own saved game (Blizzard has its own save file, see GetSavedGameName)
    theApp->PreNewGame(theEndless ? GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_5 : GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_5, true);
}
bool Cheats_BlizzardSurvival()
{
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    return gBlizzardSurvival && aApp && (aApp->mGameMode == GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_5 ||
        aApp->mGameMode == GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_5);
}
bool Cheats_BlizzardEndless()
{
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    return Cheats_BlizzardSurvival() && aApp->mGameMode == GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_5;
}
const char* Cheats_BlizzardSurvivalName()
{
    if (Cheats_LastStandEndless())
        return "Last Stand Endless";   // v2.73
    if (Cheats_ZombossEndless())
        return "Zomboss Endless";      // v2.73
    if (Cheats_LastStandBoard() > 0)
        return Cheats_LastStandBoardName(Cheats_LastStandBoard());   // v2.75
    if (Zombotany3_Active())
        return "Zombotany 3";   // v2.76
    if (Paintbrush_Active())
        return "Magic Paintbrush";   // v3.85
    if (ZombotanyDeluxe_Active())
        return ZombotanyDeluxe_BoardName();   // v3.32 (v3.39: with its map)
    if (DeepSea_DarkEndless())
        return "Deep Dark Sea Endless";       // v3.76
    if (Purgatory_Active())
        return "Zombie Purgatory";            // v4.17
    if (Gods_Active())
        return "The Gods";                    // v4.01
    if (ZombieLab_Endless())
        return "Zombie Lab Endless";          // v3.94
    if (const char* aWorld = PuzzleWorlds_Name())
        return aWorld;          // v2.79
    if (const char* aDeluxe = SurvivalDeluxe_Name())
        return aDeluxe;         // v3.03
    if (!Cheats_BlizzardSurvival())
        return nullptr;
    return Cheats_BlizzardEndless() ? "Blizzard Endless" : "Blizzard Survival";
}

// v2.73: Last Stand Endless is the Last Stand game mode with this flag on: it never reaches its final stage, so the
// set-up / onslaught rounds keep coming (Board::IsLastStandFinalStage). Best flags in LAST_STAND_ENDLESS_RECORD.
static bool gLastStandEndless = false;
static int gLastStandBoard = 0;   // v2.75: 0 the normal Pool Last Stand, else LAST_STAND_DAY..LAST_STAND_BLIZZARD
void Cheats_StartLastStandEndless(LawnApp* theApp)
{
    gLastStandEndless = true;   // from page 2 of the Survival screen
    gLastStandBoard = 0;
    theApp->PreNewGame(GameMode::GAMEMODE_CHALLENGE_LAST_STAND, true);   // its own save file, see GetSavedGameName
}
// v2.75: Last Stand on another board (page 3 of the Survival screen). Same game mode, own background, save file and
// trophy (mChallengeRecords[LAST_STAND_BOARD_RECORD + board - 1], counted up on a win through GetCurrentChallengeIndex).
void Cheats_StartLastStandBoard(LawnApp* theApp, int theBoard)
{
    gLastStandEndless = false;
    gLastStandBoard = theBoard;
    theApp->PreNewGame(GameMode::GAMEMODE_CHALLENGE_LAST_STAND, true);
}
int Cheats_LastStandBoard()
{
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    return aApp && aApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_LAST_STAND ? gLastStandBoard : 0;
}
const char* Cheats_LastStandBoardName(int theBoard)
{
    static const char* kNames[] = { "Last Stand", "Last Stand: Day", "Last Stand: Night", "Last Stand: Fog", "Last Stand: Roof", "Last Stand: Blizzard" };
    return theBoard >= 0 && theBoard < NUM_LAST_STAND_BOARDS ? kNames[theBoard] : kNames[0];
}
bool Cheats_BlizzardWeatherBoard()
{
    return Cheats_BlizzardSurvival() || Cheats_LastStandBoard() == LAST_STAND_BLIZZARD || PuzzleWorlds_Blizzard() ||   // v2.79: and the Blizzard puzzles
        SurvivalDeluxe_Blizzard() ||  // v3.03: a Blizzard round of Survival Endless Deluxe
        ZombotanyDeluxe_Blizzard();   // v3.39: Zombotany Deluxe's Blizzard map
}
bool Cheats_LastStandEndless()
{
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    return gLastStandEndless && aApp && aApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_LAST_STAND;
}
void Cheats_LastStandEndlessSaveScore(Board* theBoard)
{
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    if (!Cheats_LastStandEndless() || !aApp->mPlayerInfo || !theBoard)
        return;
    uint32_t aFlags = theBoard->GetSurvivalFlagsCompleted();
    uint32_t& aRecord = aApp->mPlayerInfo->mChallengeRecords[LAST_STAND_ENDLESS_RECORD];
    if (aFlags > aRecord)
    {
        aRecord = aFlags;
        aApp->WriteCurrentUserConfig();
    }
}

// v2.73: Zomboss Endless is Dr. Zomboss's Revenge with this flag on. He can't be beaten: when his health runs out he
// rebuilds his Zombot to full health and keeps going. The score is all the damage dealt to him (best one in
// ZOMBOSS_ENDLESS_RECORD). Always a new game, since the damage count isn't in the save file.
static bool gZombossEndless = false;
static uint32_t gZombossDamage = 0;
static int gZombossRebuilds = 0;
void Cheats_StartZombossEndless(LawnApp* theApp)
{
    gZombossEndless = true;
    gZombossDamage = 0;
    gZombossRebuilds = 0;
    theApp->PreNewGame(GameMode::GAMEMODE_CHALLENGE_FINAL_BOSS, false);
}
bool Cheats_ZombossEndless()
{
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    return gZombossEndless && aApp && aApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_FINAL_BOSS;
}
uint32_t Cheats_ZombossEndlessDamage() { return gZombossDamage; }
void Cheats_ZombossEndlessNewGame() { gZombossDamage = 0; gZombossRebuilds = 0; }
bool Cheats_ZombossEndlessHit(Zombie* theBoss, int theHealthBefore)
{
    if (!Cheats_ZombossEndless() || !theBoss)
        return false;
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    int aLost = theHealthBefore - std::max(theBoss->mBodyHealth, 0);
    if (aLost > 0)
        gZombossDamage += static_cast<uint32_t>(aLost);
    if (aApp->mPlayerInfo && gZombossDamage > aApp->mPlayerInfo->mChallengeRecords[ZOMBOSS_ENDLESS_RECORD])
        aApp->mPlayerInfo->mChallengeRecords[ZOMBOSS_ENDLESS_RECORD] = gZombossDamage;   // written with the profile
    if (theBoss->mBodyHealth > 1)
        return false;
    // out of health: rebuild instead of dying
    gZombossRebuilds++;
    theBoss->mBodyHealth = theBoss->mBodyMaxHealth;
    if (Reanimation* aBodyReanim = aApp->ReanimationTryToGet(theBoss->mBodyReanimID))
    {
        for (const char* aTrack : { "Boss_head", "Boss_jaw", "Boss_outerarm_hand", "Boss_outerarm_thumb2", "Boss_innerleg_foot", "Boss_outerleg_foot" })
            aBodyReanim->SetImageOverride(aTrack, nullptr);
    }
    theBoss->ApplyBossSmokeParticles(false);
    Cheats_GreatWallBossLook(theBoss);
    aApp->PlayFoley(FoleyType::FOLEY_HYDRAULIC);
    if (theBoss->mBoard)
        theBoss->mBoard->DisplayAdvice(std::format("Dr. Zomboss rebuilt his Zombot! (rebuild {})", gZombossRebuilds),
            MessageStyle::MESSAGE_STYLE_BIG_MIDDLE_FAST, AdviceType::ADVICE_NONE);
    return true;
}
static constexpr int NUM_HOLIDAYS = static_cast<int>(sizeof(kHolidays) / sizeof(kHolidays[0]));
static bool HolidayUnlocked(LawnApp* theApp, int theHoliday)
{
    return theApp->mPlayerInfo && (theApp->mPlayerInfo->mPurchases[kHolidays[theHoliday].mSlot] & kHolidays[theHoliday].mBit) != 0;
}
static bool HolidayBlizzardUnlocked(LawnApp* theApp) { return HolidayUnlocked(theApp, 0); }

bool Cheats_IsPlantoween()
{
    return gChallenge.mType == CHALLENGE_HOLIDAY_PLANTOWEEN;
}
bool Cheats_IsAprilFools()
{
    return gChallenge.mType == CHALLENGE_HOLIDAY_APRIL_FOOLS;
}
bool Cheats_IsFoodFight()
{
    return gChallenge.mType == CHALLENGE_HOLIDAY_FOOD_FIGHT;
}

// v2.28: the Ghost Pepper, won by beating Plant-o-ween (the last free bit of slot 71)
static const uint32_t GHOST_PEPPER_BIT = 1u << 31;
bool Cheats_GhostPepperUnlocked(LawnApp* theApp)
{
    return theApp->mPlayerInfo && (theApp->mPlayerInfo->mPurchases[PURCHASE_HOLIDAY] & GHOST_PEPPER_BIT) != 0;
}

// v2.64: the Applejack Shooter, won by beating April Fools (slot 78 bit 16384)
static const uint32_t APPLEJACK_BIT = 16384;
bool Cheats_ApplejackUnlocked(LawnApp* theApp)
{
    return theApp->mPlayerInfo && (theApp->mPlayerInfo->mPurchases[78] & APPLEJACK_BIT) != 0;
}

// v3.10: the Earth Pad, won by beating Deep Sea 1
bool Cheats_EarthPadUnlocked(LawnApp* theApp)
{
    return DeepSeaLevelsBeaten(theApp) >= 1;
}

// v3.15: the Water Pot, won by beating Deep Sea 2
bool Cheats_WaterPotUnlocked(LawnApp* theApp)
{
    return DeepSeaLevelsBeaten(theApp) >= 2;
}

// v3.20: the Leaf Mask, won by beating Deep Sea 3 (v3.21: a seed packet, planted on a Scaredy-shroom)
bool Cheats_ElectricCattailUnlocked(LawnApp* theApp)
{
    return DeepSeaLevelsBeaten(theApp) >= 4;   // v3.24: beat Deep Sea 4
}

bool Cheats_MoonBathUnlocked(LawnApp* theApp)
{
    return DeepDarkBeaten(theApp) >= 1;   // v3.56: beat Deep Dark Sea 1
}

bool Cheats_SeashooterUnlocked(LawnApp* theApp)
{
    return DeepDarkBeaten(theApp) >= 2;   // v3.57: beat Deep Dark Sea 2
}

bool Cheats_MetalPotUnlocked(LawnApp* theApp)
{
    return DeepDarkBeaten(theApp) >= 3;   // v3.62: beat Deep Dark Sea 3
}

bool Cheats_GlueLilyUnlocked(LawnApp* theApp)
{
    return DeepDarkBeaten(theApp) >= 4;   // v3.62: beat Deep Dark Sea 4
}

bool Cheats_ScyllaUnlocked(LawnApp* theApp)
{
    return DeepDarkBeaten(theApp) >= 5;   // v3.67: beat Deep Dark Sea 5
}

bool Cheats_GigaCattailUnlocked(LawnApp* theApp)
{
    return DeepSeaLevelsBeaten(theApp) >= 5;   // v3.28: beat Deep Sea 5
}

bool Cheats_LeafMaskUnlocked(LawnApp* theApp)
{
    return DeepSeaLevelsBeaten(theApp) >= 3;
}

// v2.32: the Cornucopia-pult, won by beating Food Fight (slot 78 bit 1024)
static const uint32_t CORNUCOPIA_BIT = 1024;
bool Cheats_CornucopiaUnlocked(LawnApp* theApp)
{
    return theApp->mPlayerInfo && (theApp->mPlayerInfo->mPurchases[78] & CORNUCOPIA_BIT) != 0;
}
// ---- Extra Levels: a sky world that starts easy (like the first level of a world) and ramps up ----
static const int NUM_EXTRA_LEVELS = 5;
static const int PURCHASE_EXTRA_LEVELS_BEATEN = 67;   // mPurchases slot: how many extra levels are beaten

struct ExtraLevelDef
{
    const char* mName;
    const char* mInfo;
    int         mWaves;
    int         mPointsPercent;    // zombie points per wave, 100 = normal
    int         mShipHP;
    std::vector<ZombieType> mZombies;
};

static const ExtraLevelDef gExtraLevels[NUM_EXTRA_LEVELS] = {
    { "Takeoff",         "One flag. Plain and Conehead zombies only.", 10, 100, 1000,
      { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_FLAG, ZombieType::ZOMBIE_TRAFFIC_CONE } },
    { "Cloud Cover",     "Two flags. CLOAK ZOMBIES, Buckets and Pole Vaulters.", 20, 100, 1000,
      { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_FLAG, ZombieType::ZOMBIE_TRAFFIC_CONE, ZombieType::ZOMBIE_PAIL,
        ZombieType::ZOMBIE_POLEVAULTER } },
    { "Headwind",        "Two flags. IMP ATTACKERS and IMP CARRIERS!", 20, 125, 1000,
      { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_FLAG, ZombieType::ZOMBIE_TRAFFIC_CONE, ZombieType::ZOMBIE_PAIL,
        ZombieType::ZOMBIE_NEWSPAPER, ZombieType::ZOMBIE_DOOR, ZombieType::ZOMBIE_BALLOON } },
    { "Turbulence",      "Three flags. Football, Dancers and more Imp Carriers.", 30, 125, 1000,
      { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_FLAG, ZombieType::ZOMBIE_TRAFFIC_CONE, ZombieType::ZOMBIE_PAIL,
        ZombieType::ZOMBIE_DOOR, ZombieType::ZOMBIE_BALLOON, ZombieType::ZOMBIE_FOOTBALL, ZombieType::ZOMBIE_DANCER } },
    { "Dark Dragon",     "BOSS: the Zombot Dark Dragon calls in every zombie. Mushrooms stay awake in the storm.", 10, 100, 1000,
      { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_FLAG, ZombieType::ZOMBIE_TRAFFIC_CONE, ZombieType::ZOMBIE_PAIL,
        ZombieType::ZOMBIE_DOOR, ZombieType::ZOMBIE_BALLOON, ZombieType::ZOMBIE_FOOTBALL } },
};

static const ExtraLevelDef* CurrentExtraLevel()
{
    if (!InWorld(CHALLENGE_SKY_STORM))
        return nullptr;
    return &gExtraLevels[std::clamp(gChallenge.mExtraLevel, 1, NUM_EXTRA_LEVELS) - 1];
}

static int ExtraLevelsBeaten(LawnApp* theApp)
{
    if (theApp == nullptr || theApp->mPlayerInfo == nullptr)
        return 0;
    int aBeaten = static_cast<int>(theApp->mPlayerInfo->mPurchases[PURCHASE_EXTRA_LEVELS_BEATEN]);
    if (theApp->mPlayerInfo->mPurchases[STORE_ITEM_PLANT_SKYSHOOTER] > 0)
        aBeaten = std::max(aBeaten, 1);   // old saves that beat the first Storm Front
    return std::clamp(aBeaten, 0, NUM_EXTRA_LEVELS);
}

static int ShipMaxHP()
{
    const ExtraLevelDef* aDef = CurrentExtraLevel();
    return aDef ? aDef->mShipHP : 1000;
}

int Cheats_SkyNumWaves(int theNumWaves)
{
    if (const ExtraLevelDef* aDef = CurrentExtraLevel())
        return aDef->mWaves;
    if (gChallenge.mType == CHALLENGE_ZOMBIE_LAB)
        return 30;   // v3.95 (Bubba): the Zombie Lab is 3 huge waves
    if (Cheats_IsLongLawn())
        return LongLawn_Waves();   // v4.69
    if (Cheats_IsAllOut())
        return 20;   // v4.81: 2 huge waves
    if (Cheats_IsThunderstrike())
        return 20;   // v4.92: 2 huge waves, so 1, 2, then 3 lightning bolts at once
    if (gChallenge.mType == CHALLENGE_DAILY)
        return 20;   // v4.34: 2 huge waves, the same for every profile
    if (LightsOut_Active())
        return 20;   // v4.44: 2 huge waves
    if (int aDave = Cheats_DaveLevel())
        return AbandonedDave_Def(aDave).mWaves;   // v5.10
    if (int aMoon = Cheats_MoonLevel())
        return kMoonWaves[aMoon - 1];   // v4.49
    return Cheats_IsSkyCity() ? std::min(theNumWaves, 20) : theNumWaves;
}

int Cheats_ExtraLevelsBeaten(LawnApp* theApp)
{
    return ExtraLevelsBeaten(theApp);
}

int Cheats_ExtraLevel()
{
    return InWorld(CHALLENGE_SKY_STORM) ? std::clamp(gChallenge.mExtraLevel, 1, NUM_EXTRA_LEVELS) : 0;
}

int Cheats_SkyZombiePoints(int thePoints)
{
    if (Cheats_IsLongLawn())
        return thePoints * 3 / 2 + 1;   // v4.69: a lot of lawn to defend with (v4.71: more late, LongLawn_ZombiePoints)
    if (LightsOut_Active())
        return thePoints * 2;   // v4.44 (Bubba): "survive the onslaught"; a belt level, so more zombies
    if (int aDave = Cheats_DaveLevel())
        return std::max(1, thePoints * AbandonedDave_Def(aDave).mPoints / 100);   // v5.10
    if (int aMoon = Cheats_MoonLevel())
        return thePoints * kMoonPoints[aMoon - 1] / 100;   // v4.65
    if (const ExtraLevelDef* aDef = CurrentExtraLevel())
        return std::max(1, thePoints * aDef->mPointsPercent / 100);
    return thePoints;
}

// PvZ 1.5 (v2.67): a challenge that gives a new plant drops its seed packet and shows it on the award screen,
// like a new plant in Adventure
static SeedType gModAwardSeed = SeedType::SEED_NONE;
static std::string gModAwardMessage;
static const char* gModAwardTitle = "CHALLENGE COMPLETE!";

SeedType Cheats_WinSeed(LawnApp* theApp)
{
    if (theApp == nullptr || theApp->mPlayerInfo == nullptr || gChallenge.mType == CHALLENGE_NONE)
        return SeedType::SEED_NONE;
    if (gChallenge.mWorld != CHALLENGE_NONE && gChallenge.mWorld != gChallenge.mType)
        return SeedType::SEED_NONE;   // a challenge played on an Extra Level gives no Extra Level rewards
    if (gChallenge.mType == CHALLENGE_SKY_STORM)
    {
        int aLevel = std::clamp(gChallenge.mExtraLevel, 1, NUM_EXTRA_LEVELS);
        static const int kItems[4] = { STORE_ITEM_PLANT_SKYSHOOTER, STORE_ITEM_PLANT_SPINAPPLE, STORE_ITEM_PLANT_MOON_BEAN, STORE_ITEM_PLANT_SKY_POT };
        static const SeedType kSeeds[4] = { SeedType::SEED_SKYSHOOTER, SeedType::SEED_SPINAPPLE, SeedType::SEED_MOON_BEAN, SeedType::SEED_SKY_POT };
        return aLevel <= 4 && theApp->mPlayerInfo->mPurchases[kItems[aLevel - 1]] == 0 ? kSeeds[aLevel - 1] : SeedType::SEED_NONE;
    }
    if (Cheats_DaveLevel() > 0)
        return SeedType::SEED_NONE;   // v5.10: no prizes yet
    if (Cheats_MoonLevel() == 9)
        return !Cheats_StarShroomUnlocked(theApp) ? SeedType::SEED_STAR_SHROOM : SeedType::SEED_NONE;   // v4.90 (Bubba)
    if (Cheats_MoonLevel() == 8)
        return !Cheats_BowlingBulbUnlocked(theApp) ? SeedType::SEED_BOWLING_BULB : SeedType::SEED_NONE;   // v4.66, v4.68
    if (Cheats_MoonLevel() == 7)
        return !Cheats_ZaptailUnlocked(theApp) ? SeedType::SEED_ZAPTAIL : SeedType::SEED_NONE;   // v4.65
    if (Cheats_MoonLevel() == 6)
        return !Cheats_UnrootedShroomUnlocked(theApp) ? SeedType::SEED_UNROOTED_SHROOM : SeedType::SEED_NONE;   // v4.65
    if (Cheats_MoonLevel() == 5)
        return !Cheats_VoltShroomUnlocked(theApp) ? SeedType::SEED_VOLT_SHROOM : SeedType::SEED_NONE;   // v4.63
    if (Cheats_MoonLevel() == 4)
        return !Cheats_LightningReedUnlocked(theApp) ? SeedType::SEED_LIGHTNING_REED : SeedType::SEED_NONE;   // v4.62
    if (Cheats_MoonLevel() == 3)
        return !Cheats_BloodOrangeUnlocked(theApp) ? SeedType::SEED_BLOOD_ORANGE : SeedType::SEED_NONE;   // v4.60
    if (Cheats_MoonLevel() == 2)
        return !Cheats_MortarShroomUnlocked(theApp) ? SeedType::SEED_MORTAR_SHROOM : SeedType::SEED_NONE;   // v4.56
    if (Cheats_MoonLevel() > 0)
        return Cheats_MoonLevel() == 1 && !Cheats_PultShroomUnlocked(theApp) ? SeedType::SEED_PULT_SHROOM : SeedType::SEED_NONE;   // v4.55
    if (Cheats_IsForest() && Cheats_ForestLevel() == 2)
        return !Cheats_ChardGuardUnlocked(theApp) ? SeedType::SEED_CHARD_GUARD : SeedType::SEED_NONE;   // v4.39
    if (Cheats_IsForest() && Cheats_ForestLevel() == 3)
        return !Cheats_BonkChoyUnlocked(theApp) ? SeedType::SEED_BONK_CHOY : SeedType::SEED_NONE;   // v4.43
    if (Cheats_IsForest() && Cheats_ForestLevel() == 4)
        return gChallenge.mType != CHALLENGE_LIGHTS_OUT && !Cheats_LumeShroomUnlocked(theApp) ? SeedType::SEED_LUME_SHROOM : SeedType::SEED_NONE;   // v4.46
    if (Cheats_IsForest() && Cheats_ForestLevel() == 5)
        return !Cheats_MegaJalapenoUnlocked(theApp) ? SeedType::SEED_MEGA_JALAPENO : SeedType::SEED_NONE;   // v4.48
    if (Cheats_IsForest())
        return Cheats_ForestLevel() == 1 && !Cheats_BeeshooterUnlocked(theApp) ? SeedType::SEED_BEESHOOTER : SeedType::SEED_NONE;   // v4.36
    if (Cheats_GreatWallLevel() > 0)
        return SeedType::SEED_NONE;
    if (Cheats_DeepDarkSea())   // v3.54: the Deep Dark Sea gives no plants but (v3.56) the Moon-bath-shroom on level 1
    {
        if (Cheats_DeepSeaLevel() == 1 && !Cheats_MoonBathUnlocked(theApp))
            return SeedType::SEED_MOON_BATH_SHROOM;
        if (Cheats_DeepSeaLevel() == 2 && !Cheats_SeashooterUnlocked(theApp))
            return SeedType::SEED_SEASHOOTER;   // v3.57
        if (Cheats_DeepSeaLevel() == 3 && !Cheats_MetalPotUnlocked(theApp))
            return SeedType::SEED_METAL_POT;    // v3.62
        if (Cheats_DeepSeaLevel() == 4 && !Cheats_GlueLilyUnlocked(theApp))
            return SeedType::SEED_GLUE_LILY;    // v3.62
        if (Cheats_DeepSeaLevel() == 5 && !Cheats_ScyllaUnlocked(theApp))
            return SeedType::SEED_SCYLLA;       // v3.67
        return SeedType::SEED_NONE;
    }
    if (Cheats_DeepSeaLevel() == 1)
        return Cheats_EarthPadUnlocked(theApp) ? SeedType::SEED_NONE : SeedType::SEED_EARTH_PAD;   // v3.10
    if (Cheats_DeepSeaLevel() == 2)
        return Cheats_WaterPotUnlocked(theApp) ? SeedType::SEED_NONE : SeedType::SEED_WATER_POT;   // v3.15
    if (Cheats_DeepSeaLevel() == 3)
        return Cheats_LeafMaskUnlocked(theApp) ? SeedType::SEED_NONE : SeedType::SEED_LEAF_MASK;   // v3.21
    if (Cheats_DeepSeaLevel() == 4)
        return Cheats_ElectricCattailUnlocked(theApp) ? SeedType::SEED_NONE : SeedType::SEED_ELECTRIC_CATTAIL;   // v3.24
    if (Cheats_DeepSeaLevel() == 5)
        return Cheats_GigaCattailUnlocked(theApp) ? SeedType::SEED_NONE : SeedType::SEED_GIGA_CATTAIL;           // v3.28
    if (int aLevel = Cheats_JurassicLevel(); aLevel >= 1 && aLevel <= 4)
    {
        static const SeedType kSeeds[4] = { SeedType::SEED_PRIMAL_SUNFLOWER, SeedType::SEED_PRIMAL_PEASHOOTER, SeedType::SEED_PRIMAL_POTATOMINE, SeedType::SEED_PERFUME_SHROOM };
        return Cheats_JurassicBeaten(theApp) < aLevel ? kSeeds[aLevel - 1] : SeedType::SEED_NONE;
    }
    if (gChallenge.mType == CHALLENGE_FUSION_LAB && !Cheats_BlovepeaterUnlocked(theApp))
        return SeedType::SEED_BLOVEPEATER;   // v4.94
    if (gChallenge.mType == CHALLENGE_HOLIDAY_PLANTOWEEN && !Cheats_GhostPepperUnlocked(theApp))
        return SeedType::SEED_GHOST_PEPPER;
    if (gChallenge.mType == CHALLENGE_HOLIDAY_FOOD_FIGHT && !Cheats_CornucopiaUnlocked(theApp))
        return SeedType::SEED_CORNUCOPIA_PULT;
    if (gChallenge.mType == CHALLENGE_HOLIDAY_APRIL_FOOLS && !Cheats_ApplejackUnlocked(theApp))
        return SeedType::SEED_APPLEJACK_SHOOTER;
    return SeedType::SEED_NONE;
}

SeedType Cheats_ModAwardSeed()
{
    return gModAwardSeed;
}

void Cheats_ModAwardDone(LawnApp* theApp)
{
    gModAwardSeed = SeedType::SEED_NONE;
    theApp->ShowGameSelector();   // leaves the challenge
    theApp->DoDialog(20102, true, gModAwardTitle, gModAwardMessage, "[DIALOG_BUTTON_OK]", Dialog::BUTTONS_FOOTER);
}

bool Cheats_FinishChallenge(LawnApp* theApp)
{
    if (gChallenge.mType == CHALLENGE_NONE)
        return false;
    if (gBossRush)
    {
        // v3.76: Boss Rush: on to the next boss, or done
        theApp->KillBoard();
        if (gBossRushStage < NUM_BOSS_RUSH - 1)
        {
            SetBossRushStage(gBossRushStage + 1, false);
            StartChallenge(theApp);
            return true;
        }
        std::string aMessage = "You beat the Giga-Gladiantuar, the Football Mech, Giga Poseidon AND the Squid Mech in a row!";
        theApp->ShowGameSelector();   // leaves the challenge (and the rush)
        theApp->DoDialog(20102, true, "BOSS RUSH COMPLETE!", aMessage, "[DIALOG_BUTTON_OK]", Dialog::BUTTONS_FOOTER);
        return true;
    }
    SeedType aWonSeed = Cheats_WinSeed(theApp);   // v2.67: before the rewards below are saved

    std::string aMessage;
    if (gChallenge.mType == CHALLENGE_CUSTOM_MAP)
        aMessage = std::format("You beat {}!", CustomMaps_PlayMap().mName);   // PvZ 1.5
    else if (gChallenge.mWorld == CHALLENGE_SKY_STORM && gChallenge.mType != CHALLENGE_SKY_STORM)
    {
        int aLevel = std::clamp(gChallenge.mExtraLevel, 1, NUM_EXTRA_LEVELS);   // PvZ 1.5: a challenge on an Extra Level
        aMessage = std::format("You beat {} on Sky {}: {}!", ChallengeName(gChallenge.mType), aLevel, gExtraLevels[aLevel - 1].mName);
    }
    else if (gChallenge.mWorld == CHALLENGE_DINO_MARSH && gChallenge.mType != CHALLENGE_DINO_MARSH)
    {
        int aLevel = std::clamp(gChallenge.mExtraLevel, 1, NUM_JURASSIC_LEVELS);
        aMessage = std::format("You beat {} on Jurassic Marsh {}: {}!", ChallengeName(gChallenge.mType), aLevel, kJurassicNames[aLevel - 1]);
    }
    else if (gChallenge.mWorld == CHALLENGE_GREAT_WALL && gChallenge.mType != CHALLENGE_GREAT_WALL)
    {
        int aLevel = std::clamp(gChallenge.mExtraLevel, 1, NUM_GREAT_WALL_LEVELS);
        aMessage = std::format("You beat {} on Great Wall {}: {}!", ChallengeName(gChallenge.mType), aLevel, kGreatWallNames[aLevel - 1]);
    }
    else if (Cheats_GreatWallLevel() > 0)
    {
        // PvZ 1.5: level 1 gives the Flower Pot skin
        int aLevel = Cheats_GreatWallLevel();
        const char* aName = kGreatWallNames[aLevel - 1];
        bool aFirst = theApp->mPlayerInfo && GreatWallBeaten(theApp) < aLevel;
        bool aSkin = aLevel == 1 && theApp->mPlayerInfo && !Cheats_PotSkinUnlocked(theApp);
        if (aFirst)
        {
            uint32_t& aSlot = theApp->mPlayerInfo->mPurchases[PURCHASE_GREAT_WALL_BEATEN];
            aSlot = (aSlot & ~255u) | static_cast<uint32_t>(aLevel);
            theApp->mPlayerInfo->SaveDetails();
        }
        if (aSkin)
            SetGreatWallBit(theApp, GW_SKIN | GW_SKIN_ON, true);
        if (aSkin)
            aMessage = "You unlocked a skin! Check out the Almanac!";
        else if (aFirst && aLevel < NUM_GREAT_WALL_LEVELS)
            aMessage = std::format("You beat Great Wall {}: {}! Great Wall {} is now open in EXTRA LEVELS.", aLevel, aName, aLevel + 1);
        else if (aFirst)
            aMessage = std::format("You beat Great Wall {}: {}! You beat the Ox-Demon King and the whole Great Wall!", aLevel, aName);
        else
            aMessage = std::format("You beat Great Wall {}: {} again!", aLevel, aName);
    }
    else if (gChallenge.mType == CHALLENGE_LIGHTS_OUT)
        aMessage = "You beat Lights Out! You're not afraid of the dark!";   // v4.44
    else if (Cheats_DaveLevel() > 0)
    {
        // v5.10: no prizes, each level opens the next one
        int aLevel = Cheats_DaveLevel();
        const char* aName = AbandonedDave_Def(aLevel).mName;
        bool aFirst = theApp->mPlayerInfo && DaveLevelsBeaten(theApp->mPlayerInfo) < aLevel;
        if (aFirst)
        {
            uint32_t aValue = static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[DAVE_SLOT]);
            theApp->mPlayerInfo->mPurchases[DAVE_SLOT] = (aValue & ~(15u << DAVE_SHIFT)) | (static_cast<uint32_t>(aLevel) << DAVE_SHIFT);
            theApp->mPlayerInfo->SaveDetails();
        }
        if (aFirst && aLevel < NUM_DAVE_LEVELS)
            aMessage = std::format("You beat Abandoned Dave {}: {}! Level {} is open.", aLevel, aName, aLevel + 1);
        else if (aFirst)
            aMessage = std::format("You beat Abandoned Dave {}: {}! You beat the whole world!", aLevel, aName);
        else
            aMessage = std::format("You beat Abandoned Dave {}: {} again!", aLevel, aName);
    }
    else if (Cheats_MoonLevel() > 0)
    {
        // v4.55: level 1 gives the Pult-shroom; his skin is for beating any level without planting him (once you have him)
        int aLevel = Cheats_MoonLevel();
        const char* aName = kMoonNames[aLevel - 1];
        bool aSkin = Cheats_PultShroomUnlocked(theApp) && !Cheats_PultSkinUnlocked(theApp) && theApp->mBoard && !(theApp->mBoard->mModFlags & BOARD_PULT_PLANTED);
        bool aFirst = theApp->mPlayerInfo && MoonLevelsBeaten(theApp->mPlayerInfo) < aLevel;
        if (aFirst)
        {
            SetMoonLevelsBeaten(theApp->mPlayerInfo, aLevel);
            theApp->mPlayerInfo->SaveDetails();
        }
        if (aFirst && aLevel == 1)
            aMessage = std::format("You beat Moon 1: {}! You won the PULT-SHROOM: he hurls puffs over whatever is in the way! Moon 2 is open.", aName);
        else if (aFirst && aLevel == 2)
            aMessage = std::format("You beat Moon 2: {}! You won the MORTAR-SHROOM: his spores splash, but he can't shoot zombies close to him! Moon 3 is open.", aName);   // v4.56
        else if (aFirst && aLevel == 3)
            aMessage = std::format("You beat Moon 3: {}! You won the BLOOD ORANGE: a flying half Cherry Bomb! Zombies that live through it get mad. Moon 4 is open.", aName);   // v4.60
        else if (aFirst && aLevel == 4)
            aMessage = std::format("You beat Moon 4: {}! You won the LIGHTNING REED: his zaps jump from zombie to zombie! Moon 5 is open.", aName);   // v4.62
        else if (aFirst && aLevel == 5)
            aMessage = std::format("You beat Moon 5: {}! You won the VOLT-SHROOM: he shocks everybody near him! The MEGA MAGNET-SHROOM is in Crazy Dave's shop, and Moon 6 is open.", aName);   // v4.63
        else if (aFirst && aLevel == 6)
            aMessage = std::format("You beat Moon 6: {}! You won the UNROOTED-SHROOM: he lobs puffs down his whole lane and needs no Flower Pot! Moon 7 is open.", aName);   // v4.65
        else if (aFirst && aLevel == 7)
            aMessage = std::format("You beat Moon 7: {}! You won the ZAPTAIL: a mini Lightning Reed, and up to 5 fit on one tile! The MORTAR ZAPPER-PULT is in Crazy Dave's shop, and Moon 8 is open.", aName);   // v4.65
        else if (aFirst && aLevel == 8 && !KeptBowlingBulb(theApp->mPlayerInfo))
            aMessage = std::format("You beat Moon 8: {}! You won the BOWLING BULB: his balls get stronger the longer they roll! Moon 9 is open.", aName);   // v4.66, v4.68
        else if (aFirst && aLevel == 9 && aWonSeed == SeedType::SEED_STAR_SHROOM)
            aMessage = std::format("You beat Moon 9: {}! You won the STAR-SHROOM: he shoots stars in 5 directions, but not very far! Moon 10 is open.", aName);   // v4.90
        else if (aFirst && aLevel < NUM_MOON_LEVELS)
            aMessage = std::format("You beat Moon {}: {}! Moon {} is open.", aLevel, aName, aLevel + 1);
        else if (aFirst)
            aMessage = std::format("You beat Moon {}: {}! You sent Dr. Zomboss flying off the Moon! The MEGA BOWLING BULB is in Crazy Dave's shop!", aLevel, aName);   // v4.68
        else
            aMessage = std::format("You beat Moon {}: {} again!", aLevel, aName);
        if (aSkin)
        {
            theApp->mPlayerInfo->mPurchases[PURCHASE_GREAT_WALL_BEATEN] |= PULT_SKIN | PULT_SKIN_ON;
            theApp->mPlayerInfo->SaveDetails();
            aMessage += " And with no Pult-shroom! You unlocked his COLOR SKIN: right-click him in a level to change his color!";
        }
    }
    else if (Cheats_IsForest())
    {
        // v4.36: level 1 gives the Beeshooter; v4.39: level 2 the Chard Guard; v4.43: level 3 Bonk Choy
        int aLevel = Cheats_ForestLevel();
        const char* aName = kForestNames[aLevel - 1];
        bool aFirst = theApp->mPlayerInfo && ForestLevelsBeaten(theApp->mPlayerInfo) < aLevel;
        if (aFirst)
        {
            SetForestLevelsBeaten(theApp->mPlayerInfo, aLevel);
            theApp->mPlayerInfo->SaveDetails();
        }
        if (aFirst && aLevel == 1)
            aMessage = std::format("You beat Forest 1: {}! You won the BEESHOOTER: his bees fly both ways and right through bushes! Forest 2 is open.", aName);
        else if (aFirst && aLevel == 2)
            aMessage = std::format("You beat Forest 2: {}! You won the CHARD GUARD: his 3 leaves throw zombies back! Forest 3 is open.", aName);
        else if (aFirst && aLevel == 3)
            aMessage = std::format("You beat Forest 3: {}! You won BONK CHOY: he punches zombies in front of him and behind him! Forest 4 is open.", aName);
        else if (aFirst && aLevel == 4)
            aMessage = std::format("You beat Forest 4: {}! You won the LUME-SHROOM: 6 seconds of big light that takes away zombies' buffs! Forest 5 is open. Play this level again and somebody big might show up...", aName);
        else if (aFirst && aLevel < NUM_FOREST_LEVELS)
            aMessage = std::format("You beat Forest {}: {}! Forest {} is open.", aLevel, aName, aLevel + 1);
        else if (aFirst)
            aMessage = std::format("You beat Forest {}: {}! You won the MEGA JALAPENO: he burns his whole row and his whole column! You made it through the whole Forest!", aLevel, aName);
        else
            aMessage = std::format("You beat Forest {}: {} again!", aLevel, aName);
    }
    else if (gChallenge.mType == CHALLENGE_SKY_CITY)
    {
        bool aFirst = theApp->mPlayerInfo && !SkyCityBeaten(theApp);
        if (aFirst)
        {
            theApp->mPlayerInfo->mPurchases[65] = 1;   // PURCHASE_SKY_CITY_BEATEN: Sky map, jetpacks, Extra Levels
            theApp->mPlayerInfo->SaveDetails();
        }
        aMessage = aFirst ? "You defended the airship! You unlocked EXTRA LEVELS in the MORE menu, and the Sky map and jetpack zombies in Sandbox." :
            "You defended the airship!";
    }
    else if (gChallenge.mType == CHALLENGE_SKY_STORM)
    {
        int aLevel = std::clamp(gChallenge.mExtraLevel, 1, NUM_EXTRA_LEVELS);
        const char* aName = gExtraLevels[aLevel - 1].mName;
        bool aFirst = theApp->mPlayerInfo && ExtraLevelsBeaten(theApp) < aLevel;
        int aRewardItem = aLevel == 1 ? STORE_ITEM_PLANT_SKYSHOOTER : aLevel == 2 ? STORE_ITEM_PLANT_SPINAPPLE :
            aLevel == 3 ? STORE_ITEM_PLANT_MOON_BEAN : aLevel == 4 ? STORE_ITEM_PLANT_SKY_POT : -1;
        bool aReward = theApp->mPlayerInfo && aRewardItem >= 0 && theApp->mPlayerInfo->mPurchases[aRewardItem] == 0;
        bool aDragonReward = theApp->mPlayerInfo && aLevel == 5 &&
            (theApp->mPlayerInfo->mPurchases[PURCHASE_AIR_ZOMBIES_SEEN] & AIR_SEEN_DRAGON) == 0;
        if (aDragonReward)
            theApp->mPlayerInfo->mPurchases[PURCHASE_AIR_ZOMBIES_SEEN] |= AIR_SEEN_DRAGON;   // saved just below
        if (aFirst || aReward || aDragonReward)
        {
            if (aFirst)
                theApp->mPlayerInfo->mPurchases[PURCHASE_EXTRA_LEVELS_BEATEN] = aLevel;
            if (aReward)
                theApp->mPlayerInfo->mPurchases[aRewardItem] = 1;
            theApp->mPlayerInfo->SaveDetails();
        }
        if (aDragonReward)
            aMessage = std::format("You beat Sky {}: {}! You unlocked the ZOMBOT DARK DRAGON in Sandbox! Something unlocked in the shop...", aLevel, aName);
        else if (aReward && aLevel == 1)
            aMessage = std::format("You beat Sky {}: {}! You unlocked the SKYSHOOTER: he shoots twice as fast and can fly!", aLevel, aName);
        else if (aReward && aLevel == 4)
            aMessage = std::format("You beat Sky {}: {}! You unlocked the SKY POT: a Flower Pot with wings that goes anywhere, even open sky!", aLevel, aName);
        else if (aReward && aLevel == 3)
            aMessage = std::format("You beat Sky {}: {}! You unlocked the MOON BEAN: cheap, hurts every zombie around it, and leaves sun when eaten!", aLevel, aName);
        else if (aReward && aLevel == 2)
            aMessage = std::format("You beat Sky {}: {}! You unlocked the SPINAPPLE: a flying wall that bats Imp Attacker shots back!", aLevel, aName);
        else if (aFirst && aLevel < NUM_EXTRA_LEVELS)
            aMessage = std::format("You beat Sky {}: {}! Sky {} is now open in EXTRA LEVELS.", aLevel, aName, aLevel + 1);
        else if (aFirst)
            aMessage = std::format("You beat Sky {}: {}! You beat every Extra Level!", aLevel, aName);
        else
            aMessage = std::format("You beat Sky {}: {} again!", aLevel, aName);
    }
    else if (Cheats_JurassicLevel() > 0)
    {
        // PvZ 1.5: each level beaten for the first time gives its plant (level 5: the Mega Chomper in the shop)
        int aLevel = Cheats_JurassicLevel();
        const char* aName = kJurassicNames[aLevel - 1];
        bool aFirst = theApp->mPlayerInfo && Cheats_JurassicBeaten(theApp) < aLevel;
        if (aFirst)
        {
            theApp->mPlayerInfo->mPurchases[PURCHASE_JURASSIC_BEATEN] = (theApp->mPlayerInfo->mPurchases[PURCHASE_JURASSIC_BEATEN] & ~255u) | aLevel;   // v5.10: the rest is Abandoned Dave's
            theApp->mPlayerInfo->SaveDetails();
        }
        static const char* kUnlockText[NUM_JURASSIC_LEVELS] = {
            "You unlocked the PRIMAL SUNFLOWER: it makes big suns worth 50!",
            "You unlocked the PRIMAL PEASHOOTER: heavy peas that knock zombies back!",
            "You unlocked the PRIMAL POTATO MINE: it arms fast, blows up bigger and leaves a new Potato Mine!",
            "You unlocked the PERFUME-SHROOM: it hypnotizes every zombie AND dinosaur in its lane!",
            "The MEGA CHOMPER is now in Crazy Dave's shop!" };
        if (aFirst)
            aMessage = std::format("You beat Jurassic Marsh {}: {}! {}", aLevel, aName, kUnlockText[aLevel - 1]);
        else
            aMessage = std::format("You beat Jurassic Marsh {}: {} again!", aLevel, aName);
    }
    else if (Cheats_DeepDarkSea())
    {
        // v3.54: a Deep Dark Sea level
        int aLevel = Cheats_DeepSeaLevel();
        bool aFirst = theApp->mPlayerInfo && DeepDarkBeaten(theApp) < aLevel;
        if (aFirst)
        {
            SetDeepDarkBeaten(theApp, aLevel);
            theApp->mPlayerInfo->SaveDetails();
        }
        if (aFirst && aLevel == 1)
            aMessage = std::format("You beat Deep Dark Sea 1: {}! You won the MOON-BATH-SHROOM: its suns get bigger forever! Deep Dark Sea 2 is open.", kDeepSeaNames[0]);   // v3.56
        else if (aFirst && aLevel == 2)
            aMessage = std::format("You beat Deep Dark Sea 2: {}! You won the SEASHOOTER: on water he shoots peas in a V! Deep Dark Sea 3 is open.", kDeepSeaNames[1]);   // v3.57
        else if (aFirst && aLevel == 3)
            aMessage = std::format("You beat Deep Dark Sea 3: {}! You won the METAL POT: a Flower Pot that floats! Deep Dark Sea 4 is open.", kDeepSeaNames[2]);   // v3.62
        else if (aFirst && aLevel == 4)
            aMessage = std::format("You beat Deep Dark Sea 4: {}! You won the GLUE LILY: Fisherman Zombies can't pull plants off it! Deep Dark Sea 5 is open.", kDeepSeaNames[3]);   // v3.62
        else if (aFirst && aLevel == 5)
            aMessage = std::format("You beat Deep Dark Sea 5: {}! You won SCYLLA LEVIATHAN: tons of homing spores, and you can feed her! You conquered the Deep Dark Sea!", kDeepSeaNames[4]);   // v3.67
        else if (aFirst && aLevel < NUM_DEEP_SEA_LEVELS)
            aMessage = std::format("You beat Deep Dark Sea {}: {}! Deep Dark Sea {} is open.", aLevel, kDeepSeaNames[aLevel - 1], aLevel + 1);
        else if (aFirst)
            aMessage = std::format("You beat Deep Dark Sea {}: {}! You conquered the Deep Dark Sea!", aLevel, kDeepSeaNames[aLevel - 1]);
        else
            aMessage = std::format("You beat Deep Dark Sea {}: {} again!", aLevel, kDeepSeaNames[aLevel - 1]);
    }
    else if (Cheats_DeepSeaLevel() > 0)
    {
        // v3.09: a Deep Sea Extra Level
        int aLevel = Cheats_DeepSeaLevel();
        bool aFirst = theApp->mPlayerInfo && DeepSeaLevelsBeaten(theApp) < aLevel;
        if (aFirst)
        {
            SetDeepSeaLevelsBeaten(theApp, aLevel);
            theApp->mPlayerInfo->SaveDetails();
        }
        if (aFirst && aLevel == 1)
            aMessage = std::format("You beat Deep Sea 1: {}! You won the EARTH PAD! Deep Sea 2 is open.", kDeepSeaNames[0]);   // v3.10
        else if (aFirst && aLevel == 2)
            aMessage = std::format("You beat Deep Sea 2: {}! You won the WATER POT! Deep Sea 3 is open.", kDeepSeaNames[1]);   // v3.15
        else if (aFirst && aLevel == 3)
            aMessage = std::format("You beat Deep Sea 3: {}! You won the LEAF MASK: plant it on a Scaredy-shroom and it is never scared! Deep Sea 4 is open.", kDeepSeaNames[2]);   // v3.20
        else if (aFirst && aLevel == 4)
            aMessage = std::format("You beat Deep Sea 4: {}! You won the ELECTRIC CATTAIL! Poseidon is in Sandbox now. Deep Sea 5 is open.", kDeepSeaNames[3]);   // v3.24
        else if (aFirst && aLevel < NUM_DEEP_SEA_LEVELS)
            aMessage = std::format("You beat Deep Sea {}: {}! Deep Sea {} is open.", aLevel, kDeepSeaNames[aLevel - 1], aLevel + 1);
        else if (aFirst)
            aMessage = std::format("You beat Deep Sea {}: {}! You won the GIGA CATTAIL! Feed her Lily Pads and Sea-shrooms. You conquered the whole Deep Sea!", aLevel, kDeepSeaNames[aLevel - 1]);   // v3.28
        else
            aMessage = std::format("You beat Deep Sea {}: {} again!", aLevel, kDeepSeaNames[aLevel - 1]);
    }
    else if (gChallenge.mType == CHALLENGE_DEEP_SEA)
    {
        bool aFirst = theApp->mPlayerInfo && !DeepSeaBeaten(theApp);
        if (aFirst)
        {
            theApp->mPlayerInfo->mPurchases[78] |= DEEP_SEA_BEATEN_BIT;
            theApp->mPlayerInfo->SaveDetails();
        }
        aMessage = aFirst ? "You survived the Deep Sea! You unlocked DEEP SEA in EXTRA LEVELS." : "You survived the Deep Sea!";
    }
    else if (gChallenge.mType == CHALLENGE_DINO_MARSH)
    {
        bool aFirst = theApp->mPlayerInfo && !DinoMarshBeaten(theApp);
        if (aFirst)
        {
            theApp->mPlayerInfo->mPurchases[PURCHASE_DINO_MARSH_BEATEN] = 1;
            theApp->mPlayerInfo->SaveDetails();
        }
        aMessage = aFirst ? "You beat Dino Marsh! You unlocked JURASSIC MARSH in EXTRA LEVELS, and the Marsh map in Sandbox." :
            "You beat Dino Marsh!";
    }
    else if (gChallenge.mType == CHALLENGE_HOLIDAY_BLIZZARD)
    {
        // PvZ 1.5 (v2.26): the first win gives the ice Snow Pea skin
        bool aSkin = theApp->mPlayerInfo && !Cheats_SnowPeaSkinUnlocked(theApp);
        if (aSkin)
            SetGreatWallBit(theApp, SP_SKIN | SP_SKIN_ON, true);
        aMessage = aSkin ? "You beat Dr. Zomboss in the Blizzard! You unlocked a SKIN for the Snow Pea! Check out the Almanac!" :
            "You beat Dr. Zomboss in the Blizzard!";
    }
    else if (gChallenge.mType == CHALLENGE_HOLIDAY_PLANTOWEEN)
    {
        // v2.28: the first win gives the Ghost Pepper
        bool aNew = theApp->mPlayerInfo && !Cheats_GhostPepperUnlocked(theApp);
        if (aNew)
        {
            theApp->mPlayerInfo->mPurchases[PURCHASE_HOLIDAY] |= GHOST_PEPPER_BIT;
            theApp->mPlayerInfo->SaveDetails();
        }
        aMessage = aNew ? "You survived Plant-o-ween! Happy Halloween! You won the GHOST PEPPER! Check out the Almanac!" :
            "You survived Plant-o-ween! Happy Halloween!";
    }
    else if (gChallenge.mType == CHALLENGE_HOLIDAY_FOOD_FIGHT)
    {
        // v2.32: the first win gives the Cornucopia-pult
        bool aNew = theApp->mPlayerInfo && !Cheats_CornucopiaUnlocked(theApp);
        if (aNew)
            SetGreatWallBit(theApp, CORNUCOPIA_BIT, true);
        aMessage = aNew ? "You won the Food Fight! Happy Thanksgiving! You won the CORNUCOPIA-PULT! Check out the Almanac!" :
            "You won the Food Fight! Happy Thanksgiving!";
    }
    else if (gChallenge.mType == CHALLENGE_GLADIANTUAR)
        aMessage = "You beat the Giga-Gladiantuar!";   // v2.84
    else if (gChallenge.mType == CHALLENGE_FOOTBALL_MECH)
        aMessage = "Game over for the Football Mech! You beat him!";   // v3.46
    else if (gChallenge.mType == CHALLENGE_DOUBLE_TROUBLE)
        aMessage = "Double Trouble beaten! You took down Dr. Zomboss AND the Giga-Gladiantuar!";   // v2.85
    else if (gChallenge.mType == CHALLENGE_GARG_FEAST)
        aMessage = "You survived Gargantuar's Feast! Every Gargantuar went home hungry!";   // v2.92
    else if (gChallenge.mType == CHALLENGE_FOOTBALL_MATCH)
        aMessage = "Touchdown! You won the Football Match!";   // v2.99
    else if (gChallenge.mType == CHALLENGE_LONG_LAWN)
        aMessage = "You beat 19 Columns! That was a loooong walk for the zombies!";   // v4.69
    else if (gChallenge.mType == CHALLENGE_LONG_ROWS)
        aMessage = "You beat 19 Rows! Not one zombie got through all 19 lanes!";   // v4.73
    else if (gChallenge.mType == CHALLENGE_LONG_BOTH)
        aMessage = "You beat 19 19 19! That's 361 tiles of zombies, and you won!";   // v4.73
    else if (gChallenge.mType == CHALLENGE_ALL_OUT)
        aMessage = "You survived the All Out Attack! Not even four sides were enough!";   // v4.81
    else if (gChallenge.mType == CHALLENGE_THUNDERSTRIKE)
        aMessage = "You beat Thunderstrike! The storm is over, and your brains are safe!";   // v4.92
    else if (gChallenge.mType == CHALLENGE_FUSION_LAB)
    {
        aMessage = "You beat the Fusion Lab! Science wins again!";   // v3.88
        if (aWonSeed == SeedType::SEED_BLOVEPEATER)
        {
            // v4.94: the first win gives the Blovepeater
            theApp->mPlayerInfo->mPurchases[79] |= BLOVEPEATER_WON;
            theApp->mPlayerInfo->SaveDetails();
            aMessage = "You beat the Fusion Lab! You won the BLOVEPEATER: he shoots 2 peas, and his two Blovers blow close zombies back!";
        }
    }
    else if (gChallenge.mType == CHALLENGE_DAILY)
        aMessage = Daily_Won(theApp, theApp->mBoard);   // v4.34: the score
    else if (gChallenge.mType == CHALLENGE_ZOMBIE_LAB)
        aMessage = "You beat the Zombie Lab! Every experiment escaped... and lost!";   // v3.92
    else if (gChallenge.mType == CHALLENGE_FOURTH_OF_JULY)
        aMessage = "Happy 4th of July! The whole football team got sent home!";   // v3.02
    else if (gChallenge.mType == CHALLENGE_HOLIDAY_APRIL_FOOLS)
    {
        // v2.64: the first win gives the Applejack Shooter
        bool aNew = theApp->mPlayerInfo && !Cheats_ApplejackUnlocked(theApp);
        if (aNew)
            SetGreatWallBit(theApp, APPLEJACK_BIT, true);
        aMessage = aNew ? "You knocked over every cone and bucket! Happy April Fools! You won the APPLEJACK SHOOTER! Check out the Almanac!" :
            "You knocked over every cone and bucket! Happy April Fools!";
    }
    else
        aMessage = std::format("You beat {} on level {}-{}!", ChallengeName(gChallenge.mType), (gChallenge.mLevel - 1) / 10 + 1, (gChallenge.mLevel - 1) % 10 + 1);
    aMessage += Badges_OnChallengeWon(theApp, gChallenge.mType);   // PvZ 1.5 (v2.24): badges earned by this win
    theApp->KillBoard();          // challenge still active, so the real Adventure save is left alone
    if (aWonSeed != SeedType::SEED_NONE)
    {
        // v2.67: the NEW PLANT screen first, like Adventure; its button goes on to the message
        gModAwardSeed = aWonSeed;
        gModAwardMessage = aMessage;
        theApp->ShowAwardScreen(AwardType::AWARD_MOD_PLANT, false);
        return true;
    }
    theApp->ShowGameSelector();   // leaves the challenge
    theApp->DoDialog(20102, true, gChallenge.mType == CHALLENGE_CUSTOM_MAP ? "MAP COMPLETE!" : "CHALLENGE COMPLETE!", aMessage, "[DIALOG_BUTTON_OK]", Dialog::BUTTONS_FOOTER);
    return true;
}

void Cheats_ClearModeVariants()
{
    gBlizzardSurvival = false;
    gLastStandEndless = false;
    gLastStandBoard = 0;
    gZombossEndless = false;
    Zombotany3_ClearFlag();   // v2.76
    Paintbrush_ClearFlag();   // v3.85
    PuzzleWorlds_ClearFlag(); // v2.79
    IZDeluxe_ClearFlag();     // v2.93
    SurvivalDeluxe_ClearFlag();   // v3.03
    ZombotanyDeluxe_ClearFlag();  // v3.32
    DeepSea_ClearDarkEndless();   // v3.76
    ZombieLab_ClearEndless();     // v3.94
}

void Cheats_LeaveChallenge(LawnApp* theApp)
{
    (void)theApp;
    gChallenge.mType = CHALLENGE_NONE;
    gChallenge.mLevel = 0;
    gChallenge.mExtraLevel = 0;
    gChallenge.mWorld = CHALLENGE_NONE;
    gChallenge.mDark = false;     // v3.54
    gBossRush = false;            // v3.76
    gBossRushStage = 0;
    gBlizzardSurvival = false;    // v2.70
    gLastStandEndless = false;    // v2.73
    gLastStandBoard = 0;          // v2.75
    gZombossEndless = false;
    Zombotany3_ClearFlag();       // v2.76
    Paintbrush_ClearFlag();       // v3.85
    PuzzleWorlds_ClearFlag();     // v2.79
    IZDeluxe_ClearFlag();         // v2.93
    SurvivalDeluxe_ClearFlag();   // v3.03
    ZombotanyDeluxe_ClearFlag();  // v3.32
    DeepSea_ClearDarkEndless();   // v3.76
    ZombieLab_ClearEndless();     // v3.94
    ResetChallengeBoardState();   // no health bars or ship left over for the next game
    DinoMarsh_Reset();
    CustomMaps_SetPlaying(false);   // PvZ 1.5
}

void Cheats_DecorateLevelName(std::string& theLevelName)
{
    if (Cheats_ZombossEndless())
    {
        theLevelName = std::format("Zomboss Endless - Damage: {}", gZombossDamage);   // v2.73
        return;
    }
    if (gChallenge.mType == CHALLENGE_CUSTOM_MAP)
        theLevelName = CustomMaps_PlayMap().mName;   // PvZ 1.5
    else if (gChallenge.mType == CHALLENGE_LIGHTS_OUT)
        theLevelName = "Lights Out!";   // v4.44
    else if (int aDave = Cheats_DaveLevel())
        theLevelName = std::format("Abandoned Dave {}: {}", aDave, AbandonedDave_Def(aDave).mName);   // v5.10
    else if (Cheats_MoonLevel() > 0)
        theLevelName = std::format("Moon {}: {}", Cheats_MoonLevel(), kMoonNames[Cheats_MoonLevel() - 1]);   // v4.49
    else if (Cheats_IsForest())
        theLevelName = std::format("Forest {}: {}", Cheats_ForestLevel(), kForestNames[Cheats_ForestLevel() - 1]);   // v4.36
    else if (Cheats_GreatWallLevel() > 0 && gChallenge.mType != CHALLENGE_GREAT_WALL)
        theLevelName = std::format("{} - Great Wall {}", ChallengeName(gChallenge.mType), Cheats_GreatWallLevel());   // PvZ 1.5
    else if (Cheats_GreatWallLevel() > 0)
        theLevelName = std::format("Great Wall {}: {}", Cheats_GreatWallLevel(), kGreatWallNames[Cheats_GreatWallLevel() - 1]);
    else if (Cheats_JurassicLevel() > 0 && gChallenge.mType != CHALLENGE_DINO_MARSH)
        theLevelName = std::format("{} - Jurassic Marsh {}", ChallengeName(gChallenge.mType), Cheats_JurassicLevel());   // PvZ 1.5
    else if (Cheats_ExtraLevel() > 0 && gChallenge.mType != CHALLENGE_SKY_STORM)
        theLevelName = std::format("{} - Sky {}", ChallengeName(gChallenge.mType), Cheats_ExtraLevel());
    else if (Cheats_JurassicLevel() > 0)
        theLevelName = std::format("Jurassic Marsh {}: {}", Cheats_JurassicLevel(), kJurassicNames[Cheats_JurassicLevel() - 1]);
    else if (gChallenge.mType == CHALLENGE_GLADIANTUAR)
        theLevelName = "Giga-Gladiantuar Boss Fight";   // v2.84
    else if (gChallenge.mType == CHALLENGE_FOOTBALL_MECH)
        theLevelName = "Football Mech Boss Fight";      // v3.46
    else if (gChallenge.mType == CHALLENGE_DOUBLE_TROUBLE)
        theLevelName = "Double Trouble";   // v2.85
    else if (gChallenge.mType == CHALLENGE_GARG_FEAST)
        theLevelName = "Gargantuar's Feast";   // v2.92
    else if (gChallenge.mType == CHALLENGE_FOOTBALL_MATCH)
        theLevelName = "Football Match";       // v2.99
    else if (gChallenge.mType == CHALLENGE_LONG_LAWN)
        theLevelName = "19 Columns";           // v4.69
    else if (gChallenge.mType == CHALLENGE_LONG_ROWS)
        theLevelName = "19 Rows";              // v4.73
    else if (gChallenge.mType == CHALLENGE_LONG_BOTH)
        theLevelName = "19 19 19!";            // v4.73
    else if (gChallenge.mType == CHALLENGE_ALL_OUT)
        theLevelName = "All Out Attack";       // v4.81
    else if (gChallenge.mType == CHALLENGE_THUNDERSTRIKE)
        theLevelName = "Thunderstrike";        // v4.92
    else if (gChallenge.mType == CHALLENGE_FUSION_LAB)
        theLevelName = "Fusion Lab";           // v3.88
    else if (gChallenge.mType == CHALLENGE_ZOMBIE_LAB)
        theLevelName = "Zombie Lab";           // v3.92
    else if (gChallenge.mType == CHALLENGE_AUTO_PVZ)
        theLevelName = "Auto: Plants vs Zombies";   // v4.13
    else if (gChallenge.mType == CHALLENGE_FOOTBALL_ATTACK)
        theLevelName = "Football Attack";           // v4.13
    else if (gChallenge.mType == CHALLENGE_VERSUS)
        theLevelName = "Versus";                    // v4.29
    else if (gChallenge.mType == CHALLENGE_DAILY)
        Daily_LevelName(theLevelName);              // v4.34
    else if (Cheats_DeepDarkSea())
        theLevelName = std::format("Deep Dark Sea {}: {}", Cheats_DeepSeaLevel(), kDeepSeaNames[Cheats_DeepSeaLevel() - 1]);   // v3.54
    else if (Cheats_DeepSeaLevel() > 0)
        theLevelName = std::format("Deep Sea {}: {}", Cheats_DeepSeaLevel(), kDeepSeaNames[Cheats_DeepSeaLevel() - 1]);   // v3.09
    else if (gChallenge.mType == CHALLENGE_DEEP_SEA)
        theLevelName = "Deep Sea";             // v3.09
    else if (gChallenge.mType == CHALLENGE_FOURTH_OF_JULY)
        theLevelName = "4th of July";          // v3.02
    else if (gChallenge.mType != CHALLENGE_NONE)
        theLevelName = std::format("{} - {}", ChallengeName(gChallenge.mType), theLevelName);
    if (gBossRush)
        theLevelName = std::format("Boss Rush {}/{} - {}", gBossRushStage + 1, NUM_BOSS_RUSH, kBossRushNames[gBossRushStage]);   // v3.76
}

static bool PvpActive();
static bool StartRebelGhost(Board* theBoard, SeedType theSeed);
static void UpdateRebelGhost(Board* theBoard);
static void RebellionThink(Board* theBoard);

static void UpdateRebellion(Board* theBoard)
{
    if (gChallenge.mRebellionBoard != theBoard)
    {
        gChallenge.mRebellionBoard = theBoard;
        gChallenge.mPlayerHP = REBELLION_HP;
        gChallenge.mEnemyHP = REBELLION_ENEMY_HP;
        gChallenge.mEnemyTimer = 150;
        gChallenge.mOpeningPlants = 1 + std::max(gChallenge.mLevel, 1) / 25;   // a free sunflower or two to start
        gChallenge.mEnemySun = 150;
        gChallenge.mEnemySunTimer = 600;
        gChallenge.mEnemyNext = SeedType::SEED_NONE;
        gChallenge.mGhostSeed = SeedType::SEED_NONE;
        std::fill(std::begin(gChallenge.mEnemyCooldown), std::end(gChallenge.mEnemyCooldown), 0);
    }
    if (theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;

    if (gChallenge.mHurtFlashPlayer > 0) gChallenge.mHurtFlashPlayer--;
    if (gChallenge.mHurtFlashEnemy > 0) gChallenge.mHurtFlashEnemy--;

    // Packet recharge and free sun, like a player gets from the sky
    for (int& aCooldown : gChallenge.mEnemyCooldown)
    {
        if (aCooldown > 0)
            aCooldown--;
    }
    if (--gChallenge.mEnemySunTimer <= 0)
    {
        gChallenge.mEnemySun = std::min(gChallenge.mEnemySun + 25, 9990);
        gChallenge.mEnemySunTimer = std::max(700, 1000 - std::max(gChallenge.mLevel, 1) * 5);   // 25 sun every 10s (7s late)
    }

    UpdateRebelGhost(theBoard);
    if (gChallenge.mGhostSeed == SeedType::SEED_NONE && --gChallenge.mEnemyTimer <= 0)
    {
        if (gChallenge.mOpeningPlants > 0)
        {
            gChallenge.mOpeningPlants--;
            StartRebelGhost(theBoard, SeedType::SEED_SUNFLOWER);   // free
            gChallenge.mEnemyTimer = 200;
        }
        else
        {
            RebellionThink(theBoard);
            gChallenge.mEnemyTimer = 100 + Rand(150);   // they look at their packets every 1 to 2.5 seconds
        }
    }

    if (gChallenge.mEnemyHP <= 0 && !theBoard->mLevelComplete)
    {
        theBoard->mLevelComplete = true;   // their health is gone: you win
    }
    else if (gChallenge.mPlayerHP <= 0 && theBoard->mApp->mGameScene == GameScenes::SCENE_PLAYING)
    {
        gChallenge.mPlayerHP = 0;
        theBoard->ZombiesWon(nullptr);     // your health is gone: game over
    }
}

// Endangered: a Puff-shroom in column 6 of every lane; losing any of them loses the level
static void UpdateEndangered(Board* theBoard)
{
    if (theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;

    const int aCol = 5;   // column 6
    if (gChallenge.mEndangeredBoard != theBoard)
    {
        gChallenge.mEndangeredBoard = theBoard;
        gChallenge.mEndangeredCount = 0;
        for (int aRow = 0; aRow < MAX_GRID_SIZE_Y; aRow++)
        {
            if (!theBoard->RowCanHaveZombies(aRow))
                continue;
            if (theBoard->CanPlantAt(aCol, aRow, SeedType::SEED_PUFFSHROOM) != PlantingReason::PLANTING_OK)
            {
                SeedType aBase = theBoard->mPlantRow[aRow] == PlantRowType::PLANTROW_POOL ? SeedType::SEED_LILYPAD : SeedType::SEED_FLOWERPOT;
                if (theBoard->CanPlantAt(aCol, aRow, aBase) == PlantingReason::PLANTING_OK)
                    theBoard->NewPlant(aCol, aRow, aBase, SeedType::SEED_NONE);
                if (theBoard->CanPlantAt(aCol, aRow, SeedType::SEED_PUFFSHROOM) != PlantingReason::PLANTING_OK)
                    continue;
            }
            Plant* aPuff = theBoard->NewPlant(aCol, aRow, SeedType::SEED_PUFFSHROOM, SeedType::SEED_NONE);
            aPuff->mEndangered = true;
            theBoard->DoPlantingEffects(aCol, aRow, aPuff);
            gChallenge.mEndangeredCount++;
        }
        return;
    }

    int aAlive = 0;
    for (Plant* aPlant : theBoard->mPlants)
    {
        if (!aPlant->mDead && aPlant->mEndangered)
            aAlive++;
    }
    if (aAlive < gChallenge.mEndangeredCount)
    {
        gChallenge.mEndangeredCount = 0;   // only trigger once
        theBoard->ZombiesWon(nullptr);
    }
}

// ---- Sky City -----------------------------------------------------------------------
//  The lawn is an airship: columns 1-3 are the metal deck and everything else is open sky,
//  where nothing can be planted. The ship has health instead of a house: jetpack zombies
//  torch it once they reach the deck, every zombie that gets all the way across does more
//  damage, and planting Blover or Hurrikale blows away half the ship's full health.
static const int SKY_SHIP_HP = 1000;
static const int SKY_DECK_COLUMNS = 3;

static const int SKY_LEVEL = 9;            // waves and sun like level 1-9, with Sky City's own zombies


// PvZ 1.5: Dino Marsh is one set level too, played like level 1-9
static const int DINO_LEVEL = 9;
static const int GARG_FEAST_LEVEL = 9;      // v2.92: Gargantuar's Feast is played on a day lawn like 1-9


bool Cheats_IsDinoMarsh()
{
    return InWorld(CHALLENGE_DINO_MARSH);
}

bool Cheats_IsSkyCity()
{
    return gChallenge.mType == CHALLENGE_SKY_CITY || InWorld(CHALLENGE_SKY_STORM);
}

int Cheats_SkyPlantingRule(Board* theBoard, int theGridX, int theGridY, SeedType theSeedType, bool theHasPot)
{
    (void)theBoard;
    (void)theGridY;
    if (!Cheats_IsSkyMap() || theGridX < SKY_DECK_COLUMNS)
        return -1;
    if (theSeedType == SeedType::SEED_SKYSHOOTER || theSeedType == SeedType::SEED_SPINAPPLE || theSeedType == SeedType::SEED_SKY_POT || theSeedType == SeedType::SEED_BLOOD_ORANGE)
        return -1;                                           // it flies
    if (theHasPot)
        return -1;                                           // anything can sit in a Sky Pot
    return PlantingReason::PLANTING_NOT_HERE;                // nothing else grows on air, not even in a normal pot
}

static int SkyZombieDamage(ZombieType theType)
{
    switch (theType)
    {
    case ZombieType::ZOMBIE_PAIL:
    case ZombieType::ZOMBIE_DOOR:       return 250;
    case ZombieType::ZOMBIE_FOOTBALL:   return 350;
    case ZombieType::ZOMBIE_TRAFFIC_CONE:
    case ZombieType::ZOMBIE_POLEVAULTER:
    case ZombieType::ZOMBIE_NEWSPAPER:  return 175;
    default:                            return 125;
    }
}

static void HurtShip(Board* theBoard, int theDamage)
{
    gChallenge.mShipHP = std::max(gChallenge.mShipHP - theDamage, 0);
    gChallenge.mShipFlash = 40;
    theBoard->ShakeBoard(2, 3);
}

bool Cheats_SkyShipActive(Board* theBoard)
{
    return Cheats_IsSkyCity() && gChallenge.mSkyBoard == theBoard && gChallenge.mShipHP > 0;
}

// An Imp Attacker's shot reached the ship (where the zombies park and burn it)
void Cheats_SkyShotHitShip(Board* theBoard, int theDamage)
{
    if (!Cheats_SkyShipActive(theBoard))
        return;
    HurtShip(theBoard, theDamage);
    if (gChallenge.mShipHP <= 0)
        theBoard->ZombiesWon(nullptr);
}

bool Cheats_SkyZombieReachedShip(Board* theBoard, Zombie* theZombie)
{
    if (!Cheats_IsSkyCity() || theZombie == nullptr || gChallenge.mSkyBoard != theBoard || gChallenge.mShipHP <= 0)
        return false;
    HurtShip(theBoard, SkyZombieDamage(theZombie->mZombieType));
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
    if (gChallenge.mShipHP <= 0)
        return false;          // the ship is done for: the zombies win
    theZombie->DieNoLoot();
    return true;
}

void Cheats_SkyPickZombies(Board* theBoard)
{
    if (Cheats_IsDaily())
    {
        Daily_PickZombies(theBoard);   // v4.34: the day's (or the Random Run's) zombies
        return;
    }
    if (Cheats_IsDeepSea())
    {
        // v3.09: only swimmers (every lane is water); each Deep Sea level adds some (the challenge is like level 3)
        int aLevel = Cheats_DeepSeaLevel() > 0 ? Cheats_DeepSeaLevel() : 3;
        std::fill(std::begin(theBoard->mZombieAllowed), std::end(theBoard->mZombieAllowed), false);
        std::vector<ZombieType> aList = { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_FLAG, ZombieType::ZOMBIE_TRAFFIC_CONE, ZombieType::ZOMBIE_PAIL };
        if (aLevel >= 2) aList.push_back(ZombieType::ZOMBIE_SNORKEL);
        if (Cheats_DeepDarkSea() && aLevel == 1) aList.push_back(ZombieType::ZOMBIE_FOOTBALL);   // v3.55 (Bubba): the Volleyball Zombie, a sea Football Zombie
        // v3.11 (Bubba): no Zombotany in the Deep Sea; Basic Zombies can be Surfboard Zombies (DeepSea_OnZombieInit)
        if (aLevel >= 4) aList.push_back(ZombieType::ZOMBIE_DOLPHIN_RIDER);
        if (aLevel >= 5) aList.push_back(ZombieType::ZOMBIE_BALLOON);
        for (ZombieType aType : aList)
            theBoard->mZombieAllowed[aType] = true;
        return;
    }
    if (Cheats_DaveLevel() > 0)
    {
        AbandonedDave_PickZombies(theBoard);   // v5.10
        return;
    }
    if (int aMoon = Cheats_MoonLevel())
    {
        // v4.49: each Moon level adds a few kinds of zombie (no Dancers, Diggers or Zombonis: it's a roof)
        std::fill(std::begin(theBoard->mZombieAllowed), std::end(theBoard->mZombieAllowed), false);
        std::vector<ZombieType> aList = { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_FLAG, ZombieType::ZOMBIE_TRAFFIC_CONE };
        if (aMoon >= 2) { aList.push_back(ZombieType::ZOMBIE_PAIL); aList.push_back(ZombieType::ZOMBIE_NEWSPAPER); }
        if (aMoon >= 3) { aList.push_back(ZombieType::ZOMBIE_DOOR); aList.push_back(ZombieType::ZOMBIE_BUNGEE); }
        if (aMoon >= 4) { aList.push_back(ZombieType::ZOMBIE_FOOTBALL); aList.push_back(ZombieType::ZOMBIE_LADDER); }
        if (aMoon >= 5) { aList.push_back(ZombieType::ZOMBIE_JACK_IN_THE_BOX); aList.push_back(ZombieType::ZOMBIE_CATAPULT); }
        if (aMoon >= 6) { aList.push_back(ZombieType::ZOMBIE_POGO); aList.push_back(ZombieType::ZOMBIE_IMP); }   // v4.65
        if (aMoon >= 7) aList.push_back(ZombieType::ZOMBIE_GARGANTUAR);
        if (aMoon >= 9) aList.push_back(ZombieType::ZOMBIE_REDEYE_GARGANTUAR);
        if (Cheats_MoonBoss())   // v4.69: the ones Dr. Zomboss drops (`Moon_BossSpawn`), so the street shows the right zombies while you pick
            std::erase_if(aList, [](ZombieType t) { return t == ZombieType::ZOMBIE_FLAG || t == ZombieType::ZOMBIE_IMP || t == ZombieType::ZOMBIE_REDEYE_GARGANTUAR; });
        for (ZombieType aType : aList)
            theBoard->mZombieAllowed[aType] = true;
        return;
    }
    if (int aForest = Cheats_ForestLevel())
    {
        // v4.36: each Forest level adds a few kinds of zombie
        std::fill(std::begin(theBoard->mZombieAllowed), std::end(theBoard->mZombieAllowed), false);
        std::vector<ZombieType> aList = { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_FLAG, ZombieType::ZOMBIE_TRAFFIC_CONE };
        if (aForest >= 2) { aList.push_back(ZombieType::ZOMBIE_POLEVAULTER); aList.push_back(ZombieType::ZOMBIE_PAIL); }
        if (aForest >= 3) { aList.push_back(ZombieType::ZOMBIE_NEWSPAPER); aList.push_back(ZombieType::ZOMBIE_DOOR); }
        if (aForest >= 4) aList.push_back(ZombieType::ZOMBIE_FOOTBALL);
        if (aForest >= 5) { aList.push_back(ZombieType::ZOMBIE_DANCER); aList.push_back(ZombieType::ZOMBIE_JACK_IN_THE_BOX); aList.push_back(ZombieType::ZOMBIE_LADDER); }
        for (ZombieType aType : aList)
            theBoard->mZombieAllowed[aType] = true;
        return;
    }
    if (int aWall = Cheats_GreatWallLevel())
    {
        // PvZ 1.5 Great Wall: each level adds a few kinds of zombie
        std::fill(std::begin(theBoard->mZombieAllowed), std::end(theBoard->mZombieAllowed), false);
        std::vector<ZombieType> aList = { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_FLAG, ZombieType::ZOMBIE_TRAFFIC_CONE };
        if (aWall >= 2) { aList.push_back(ZombieType::ZOMBIE_POLEVAULTER); aList.push_back(ZombieType::ZOMBIE_PAIL); }
        if (aWall >= 3) { aList.push_back(ZombieType::ZOMBIE_NEWSPAPER); aList.push_back(ZombieType::ZOMBIE_DOOR); }
        if (aWall >= 4) { aList.push_back(ZombieType::ZOMBIE_FOOTBALL); aList.push_back(ZombieType::ZOMBIE_DANCER); }
        for (ZombieType aType : aList)
            theBoard->mZombieAllowed[aType] = true;
        return;
    }
    if (!Cheats_IsSkyCity())
        return;
    std::fill(std::begin(theBoard->mZombieAllowed), std::end(theBoard->mZombieAllowed), false);
    for (ZombieType aType : { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_FLAG, ZombieType::ZOMBIE_TRAFFIC_CONE, ZombieType::ZOMBIE_PAIL,
                              ZombieType::ZOMBIE_POLEVAULTER, ZombieType::ZOMBIE_NEWSPAPER, ZombieType::ZOMBIE_DOOR,
                              ZombieType::ZOMBIE_BALLOON, ZombieType::ZOMBIE_FOOTBALL })
        theBoard->mZombieAllowed[aType] = true;
    if (const ExtraLevelDef* aDef = CurrentExtraLevel())
    {
        std::fill(std::begin(theBoard->mZombieAllowed), std::end(theBoard->mZombieAllowed), false);
        for (ZombieType aType : aDef->mZombies)
            theBoard->mZombieAllowed[aType] = true;
    }
}

static void SkyOnPlant(Board* theBoard, SeedType theSeedType)
{
    if (!Cheats_IsSkyCity() || gChallenge.mSkyBoard != theBoard || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    if (theSeedType == SeedType::SEED_BLOVER || theSeedType == SeedType::SEED_HURRIKALE)
    {
        HurtShip(theBoard, ShipMaxHP() / 2);   // the wind blows away half the ship's health: twice and the ship is gone
        if (gChallenge.mShipHP <= 0)
            theBoard->ZombiesWon(nullptr);
    }
}

bool Cheats_SkyStorm()
{
    return Cheats_IsSkyCity() && Cheats_ExtraLevel() == 5;
}

bool Cheats_MushroomsAwake()
{
    return Cheats_SkyStorm() || Cheats_WeatherStorm() || Cheats_SandboxWeather() == WEATHER_STORMY_NIGHT ||   // PvZ 1.5: a Sandbox storm too
        PuzzleWorlds_MushroomsAwake() ||   // v2.79: the day puzzle boards
        LightsOut_Active() ||         // v4.46: pitch black, so the Lume-shroom is awake
        Cheats_IsNotZen() ||          // v5.47: nobody sleeps through this
        gChallenge.mType == CHALLENGE_FUSION_LAB ||   // v3.88: the Fusion Lab's Puff-shroom lines
        Cheats_IsZombieLab() || Cheats_IsLabMap();     // v3.92: the Zombie Lab is indoors (v3.94: its endless too; v3.95: the Lab map)
}

static void UpdateSkyCity(Board* theBoard)
{
    if (gChallenge.mSkyBoard != theBoard)
    {
        gChallenge.mSkyBoard = theBoard;
        gChallenge.mShipHP = ShipMaxHP();
        gChallenge.mShipFlash = 0;
        gChallenge.mSkyImpWave = 0;
        SkyCity_ResetStorm();
        if (Cheats_SkyStorm())
            theBoard->mApp->PlayFoley(FoleyType::FOLEY_RAIN);
        theBoard->DisplayAdvice("Defend the airship! Jetpack zombies torch the ship once they reach the deck.", MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
    }
    if (gChallenge.mShipFlash > 0)
        gChallenge.mShipFlash--;
    if (Cheats_SkyStorm())
        SkyCity_UpdateStorm(theBoard);

    // Sky 5 is a boss battle: no waves, the Zombot Dark Dragon arrives after a short setup time
    // and calls in every zombie itself
    int aExtra = Cheats_ExtraLevel();
    if (aExtra == 5 && !gChallenge.mDragonSpawned && ++gChallenge.mDragonDelay >= 1500)
    {
        if (Zombie* aDragon = theBoard->AddZombie(ZombieType::ZOMBIE_NORMAL, 0))
        {
            gChallenge.mDragonSpawned = true;
            SkyCity_MakeDragon(aDragon);
            theBoard->DisplayAdvice("The Zombot Dark Dragon is coming! Shoot it from every lane, and watch for lightning!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        }
    }
    // Sky 3 on: a few Imp Attackers come with every wave from the third
    if (aExtra >= 3 && theBoard->mCurrentWave != gChallenge.mSkyImpWave)
    {
        gChallenge.mSkyImpWave = theBoard->mCurrentWave;
        int aWave = theBoard->mCurrentWave - 1;
        if (aWave >= 2)
        {
            int aCount = 1 + (aExtra >= 5 ? 1 : 0) + (theBoard->IsFlagWave(aWave) ? 1 : 0);
            for (int i = 0; i < aCount; i++)
                theBoard->AddZombie(ZombieType::ZOMBIE_IMP, aWave);
        }
        // Imp Carriers: from the fifth wave, every fourth wave and every flag
        if (aWave >= 4 && (aWave % 4 == 0 || theBoard->IsFlagWave(aWave)))
        {
            if (Zombie* aCarrier = theBoard->AddZombie(ZombieType::ZOMBIE_NORMAL, aWave))
                SkyCity_MakeCarrier(aCarrier);
        }
    }

    // Flamethrowers: every zombie over the deck burns the ship a little (about 4 health a second each)
    if (theBoard->mMainCounter % 25 == 0 && gChallenge.mShipHP > 0)
    {
        int aBurn = 0;
        for (Zombie* aZombie : theBoard->mZombies)
        {
            if (SkyCity_IsFlaming(aZombie))
                aBurn++;
        }
        if (aBurn > 0)
        {
            gChallenge.mShipHP = std::max(gChallenge.mShipHP - aBurn, 0);
            if (gChallenge.mShipFlash < 8)
                gChallenge.mShipFlash = 8;
            if (gChallenge.mShipHP <= 0)
                theBoard->ZombiesWon(nullptr);
        }
    }
}

static void DrawShipBar(Graphics* g)
{
    Rect aRect(8, 562, 220, 26);
    g->SetColor(Color(0, 0, 0, 180));
    g->FillRect(aRect);
    int aFill = (aRect.mWidth - 4) * std::clamp(gChallenge.mShipHP, 0, ShipMaxHP()) / ShipMaxHP();
    g->SetColor(gChallenge.mShipFlash > 0 && gChallenge.mShipFlash % 6 < 3 ? Color(255, 80, 80) : Color(90, 200, 255));
    g->FillRect(aRect.mX + 2, aRect.mY + 2, aFill, aRect.mHeight - 4);
    g->SetColor(Color(255, 255, 255));
    g->DrawRect(aRect.mX, aRect.mY, aRect.mWidth - 1, aRect.mHeight - 1);
    PvzpDrawString(g, std::format("SHIP  {}", gChallenge.mShipHP), aRect.mX + aRect.mWidth / 2, aRect.mY + 19, FONT_BRIANNETOD16, Color(255, 255, 255), DS_ALIGN_CENTER);
}

// ---- v2.92 Gargantuar's Feast (Bubba's design) ---------------------------------------------------
// A day lawn (1-9), no waves. You get time and sun to prepare, then the big zombies come one at a time, each one
// picked at random from three: a Gargantuar, a Giga-gargantuar or a Gladiantuar (Gladiantuar.h). The last three come
// together. The level is won when the last of them (and their Imps) is beaten.
static const int GARG_FEAST_PREP = 4000;        // 40 seconds to get ready
static const int GARG_FEAST_START_SUN = 1000;
static const int GARG_FEAST_COUNT = 10;
static const int GARG_FEAST_FINAL = 3;          // the last ones come at once
static int GargFeastGap(int theSent)            // 18 seconds between them at first, 10 by the end
{
    return 1800 - 800 * std::min(theSent, GARG_FEAST_COUNT - GARG_FEAST_FINAL) / (GARG_FEAST_COUNT - GARG_FEAST_FINAL);
}

static void SendFeastZombie(Board* theBoard)
{
    int aPick = Sexy::Rand(3);
    ZombieType aType = aPick == 1 ? ZombieType::ZOMBIE_REDEYE_GARGANTUAR : ZombieType::ZOMBIE_GARGANTUAR;
    Zombie* aZombie = theBoard->AddZombie(aType, gChallenge.mFeastSent);
    if (aZombie != nullptr && aPick == 2)
        Gladiantuar_MakePlain(aZombie);
    gChallenge.mFeastSent++;
}

static void UpdateGargFeast(Board* theBoard)
{
    if (theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    if (gChallenge.mFeastBoard != theBoard)
    {
        gChallenge.mFeastBoard = theBoard;
        gChallenge.mFeastTimer = GARG_FEAST_PREP;
        gChallenge.mFeastSent = 0;
        theBoard->mSunMoney = std::max(theBoard->mSunMoney, GARG_FEAST_START_SUN);
        theBoard->DisplayAdvice("Gargantuar's Feast! Get ready: the Gargantuars are hungry and come in 40 seconds!",
            MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    }
    if (gChallenge.mFeastSent >= GARG_FEAST_COUNT || --gChallenge.mFeastTimer > 0)
        return;
    bool aFirst = gChallenge.mFeastSent == 0;
    if (gChallenge.mFeastSent >= GARG_FEAST_COUNT - GARG_FEAST_FINAL)
    {
        while (gChallenge.mFeastSent < GARG_FEAST_COUNT)
            SendFeastZombie(theBoard);
        theBoard->mApp->PlaySample(SOUND_HUGE_WAVE);
        theBoard->DisplayAdvice("The last Gargantuars are coming all at once!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    }
    else
    {
        SendFeastZombie(theBoard);
        if (aFirst)
            theBoard->mApp->PlaySample(SOUND_AWOOGA);
    }
    gChallenge.mFeastTimer = GargFeastGap(gChallenge.mFeastSent);
    if (gChallenge.mFeastSent >= GARG_FEAST_COUNT)
        theBoard->mCurrentWave = theBoard->mNumWaves;   // nothing more comes: the level ends when the last one is beaten
}

static void DrawGargFeast(Board* theBoard, Graphics* g)
{
    if (gChallenge.mType != CHALLENGE_GARG_FEAST || gChallenge.mFeastBoard != theBoard || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    std::string aText;
    if (gChallenge.mFeastSent == 0)
        aText = std::format("Get ready! The Gargantuars come in {}", (gChallenge.mFeastTimer + 99) / 100);
    else
    {
        int aAlive = 0;
        for (Zombie* aZombie : theBoard->mZombies)
            if (!aZombie->mDead && !aZombie->IsDeadOrDying() && (aZombie->mZombieType == ZombieType::ZOMBIE_GARGANTUAR || aZombie->mZombieType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR))
                aAlive++;
        aText = std::format("Gargantuars to come: {}   On the lawn: {}", GARG_FEAST_COUNT - gChallenge.mFeastSent, aAlive);
    }
    PvzpDrawString(g, aText, 401, 581, FONT_HOUSEOFTERROR16, Color(0, 0, 0, 180), DS_ALIGN_CENTER);
    PvzpDrawString(g, aText, 400, 580, FONT_HOUSEOFTERROR16, Color(255, 225, 120), DS_ALIGN_CENTER);
}

static void UpdateChallengeBoard(Board* theBoard)
{
    if (Cheats_IsSkyCity() && theBoard->mApp->mGameScene == GameScenes::SCENE_PLAYING)
        UpdateSkyCity(theBoard);
    if (gChallenge.mType == CHALLENGE_REBELLION)
        UpdateRebellion(theBoard);
    if (gChallenge.mType == CHALLENGE_ENDANGERED)
        UpdateEndangered(theBoard);
    if (InWorld(CHALLENGE_DINO_MARSH) && theBoard->mApp->mGameScene == GameScenes::SCENE_PLAYING)
    {
        DinoMarsh_Update(theBoard);   // PvZ 1.5
        // Jurassic Marsh 5 is a boss battle: the Zombot Dinotronic Mechasaur comes after a short setup time
        if (Cheats_JurassicLevel() == 5 && !gChallenge.mDragonSpawned)
        {
            for (Zombie* aZombie : theBoard->mZombies)
                if (!aZombie->mDead && aZombie->mSkyDragon)
                    gChallenge.mDragonSpawned = true;   // (a loaded game already has it)
            if (!gChallenge.mDragonSpawned && ++gChallenge.mDragonDelay >= 1500)
            {
                if (Zombie* aBoss = theBoard->AddZombie(ZombieType::ZOMBIE_NORMAL, 0))
                {
                    gChallenge.mDragonSpawned = true;
                    aBoss->mJurassicBully = false;
                    SkyCity_MakeDragon(aBoss);
                    theBoard->DisplayAdvice("The Zombot Dinotronic Mechasaur is here! Shoot it from every lane, and watch out for the Brontosaurus's foot!",
                        MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
                }
            }
        }
    }


    // PvZ 1.5 Great Wall 5: Dr. Zomboss (as the Ox-Demon King) comes after a short setup time
    // v4.68: and Dr. Zomboss himself on Moon 10
    if ((Cheats_GreatWallLevel() == 5 || Cheats_MoonBoss()) && theBoard->mApp->mGameScene == GameScenes::SCENE_PLAYING && !gChallenge.mDragonSpawned)
    {
        for (Zombie* aZombie : theBoard->mZombies)
            if (!aZombie->mDead && aZombie->mZombieType == ZombieType::ZOMBIE_BOSS)
                gChallenge.mDragonSpawned = true;   // (a loaded game already has him)
        if (!gChallenge.mDragonSpawned && ++gChallenge.mDragonDelay >= 1000)
        {
            if (theBoard->AddZombieInRow(ZombieType::ZOMBIE_BOSS, 0, Zombie::ZOMBIE_WAVE_DEBUG))
            {
                gChallenge.mDragonSpawned = true;
                theBoard->DisplayAdvice(Cheats_MoonBoss() ? "Dr. Zomboss is here! Melt his ice balls, freeze his fire balls, and hit him when his head comes down!" :
                    "The Ox-Demon King is here! Melt his fire and ice balls, and hit him when his head comes down!",
                    MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
            }
        }
    }

    if (gChallenge.mType == CHALLENGE_GARG_FEAST)
        UpdateGargFeast(theBoard);   // v2.92

    // Ambush: once the first wave arrives, every other wave comes with it
    if (gChallenge.mType == CHALLENGE_AMBUSH && gChallenge.mAmbushBoard != theBoard &&
        theBoard->mApp->mGameScene == GameScenes::SCENE_PLAYING && theBoard->mCurrentWave >= 1)
    {
        gChallenge.mAmbushBoard = theBoard;
        while (theBoard->mCurrentWave < theBoard->mNumWaves)
            theBoard->SpawnZombieWave();
        theBoard->mApp->PlaySample(SOUND_HUGE_WAVE);
    }
}

// Weighted: mostly basic plants and walls, strong shooters are rare and only come later
static std::vector<std::pair<SeedType, int>> RebelPool(int theLevel)
{
    std::vector<std::pair<SeedType, int>> aPool = {
        { SeedType::SEED_PEASHOOTER, 6 }, { SeedType::SEED_WALLNUT, 4 }, { SeedType::SEED_CABBAGEPULT, 3 }, { SeedType::SEED_SNOWPEA, 2 },
    };
    if (theLevel >= 5)  { aPool.push_back({ SeedType::SEED_KERNELPULT, 2 }); aPool.push_back({ SeedType::SEED_CHOMPER, 2 }); }
    if (theLevel >= 10) { aPool.push_back({ SeedType::SEED_REPEATER, 1 }); aPool.push_back({ SeedType::SEED_SPLITPEA, 1 }); }
    if (theLevel >= 20) { aPool.push_back({ SeedType::SEED_TALLNUT, 2 }); aPool.push_back({ SeedType::SEED_MELONPULT, 1 }); }
    if (theLevel >= 35) { aPool.push_back({ SeedType::SEED_WINTERMELON, 1 }); aPool.push_back({ SeedType::SEED_GATLINGPEA, 1 }); }
    return aPool;
}

// The rebels' seed packets, in the order they're shown: Sunflower first, then their pool
static std::vector<SeedType> RebelPackets(int theLevel)
{
    std::vector<SeedType> aPackets = { SeedType::SEED_SUNFLOWER };
    for (const auto& aEntry : RebelPool(theLevel))
        aPackets.push_back(aEntry.first);
    return aPackets;
}

// The packets share the space right of the sun counter; more packets means smaller ones
static const int REBEL_PACKET_X = 518;
struct RebelPacketLayout { int mGap; int mW; int mH; int mY; float mScale; };
static RebelPacketLayout GetRebelPacketLayout(int theCount)
{
    RebelPacketLayout aLayout;
    aLayout.mGap = std::min(31, (BOARD_WIDTH - 4 - REBEL_PACKET_X) / std::max(theCount, 1));
    aLayout.mW = aLayout.mGap - 1;
    aLayout.mScale = aLayout.mW / 50.0f;
    aLayout.mH = static_cast<int>(70.0f * aLayout.mScale);
    aLayout.mY = 592 - aLayout.mH;
    return aLayout;
}

static SeedType PickRebelSeed(int theLevel)
{
    auto aPool = RebelPool(theLevel);
    int aTotal = 0;
    for (const auto& aEntry : aPool)
        aTotal += aEntry.second;
    int aPick = Rand(aTotal);
    for (const auto& aEntry : aPool)
    {
        if (aPick < aEntry.second)
            return aEntry.first;
        aPick -= aEntry.second;
    }
    return SeedType::SEED_PEASHOOTER;
}

static bool IsRebelWall(SeedType theSeed)
{
    return theSeed == SeedType::SEED_WALLNUT || theSeed == SeedType::SEED_TALLNUT;
}

static int RebelCost(SeedType theSeed)
{
    return Plant::GetCost(theSeed, SeedType::SEED_NONE);
}

// Where would the rebels put this plant? (right side of the lawn, facing your house)
static bool FindRebelSpot(Board* theBoard, SeedType theSeed, int& theCol, int& theRow)
{
    bool aWall = IsRebelWall(theSeed);
    bool aSun = theSeed == SeedType::SEED_SUNFLOWER;
    for (int aTry = 0; aTry < 40; aTry++)
    {
        int aRow = Rand(MAX_GRID_SIZE_Y);
        int aCol = aSun ? 8 : aWall ? 5 + Rand(2) : 6 + Rand(3);   // sunflowers at the back, walls up front
        if (!theBoard->RowCanHaveZombies(aRow))
            continue;
        if (theBoard->CanPlantAt(aCol, aRow, theSeed) != PlantingReason::PLANTING_OK)
        {
            // Water needs a lily pad and the roof needs a pot first (placed when the plant lands)
            SeedType aBase = theBoard->mPlantRow[aRow] == PlantRowType::PLANTROW_POOL ? SeedType::SEED_LILYPAD : SeedType::SEED_FLOWERPOT;
            if (theBoard->GetTopPlantAt(aCol, aRow, PlantPriority::TOPPLANT_ANY) != nullptr ||
                theBoard->CanPlantAt(aCol, aRow, aBase) != PlantingReason::PLANTING_OK)
                continue;
        }
        theCol = aCol;
        theRow = aRow;
        return true;
    }
    return false;
}

// The plant lands: returns false if the tile got taken meanwhile
static bool RebellionPlant(Board* theBoard, SeedType theSeed, int theCol, int theRow)
{
    if (theBoard->CanPlantAt(theCol, theRow, theSeed) != PlantingReason::PLANTING_OK)
    {
        SeedType aBase = theBoard->mPlantRow[theRow] == PlantRowType::PLANTROW_POOL ? SeedType::SEED_LILYPAD : SeedType::SEED_FLOWERPOT;
        if (theBoard->CanPlantAt(theCol, theRow, aBase) != PlantingReason::PLANTING_OK)
            return false;
        theBoard->NewPlant(theCol, theRow, aBase, SeedType::SEED_NONE);   // stays neutral
        if (theBoard->CanPlantAt(theCol, theRow, theSeed) != PlantingReason::PLANTING_OK)
            return false;
    }

    Plant* aPlant = theBoard->NewPlant(theCol, theRow, theSeed, SeedType::SEED_NONE);
    aPlant->mSandboxHypno = true;
    aPlant->mSandboxBackward = true;
    theBoard->DoPlantingEffects(theCol, theRow, aPlant);
    if (theSeed != SeedType::SEED_SUNFLOWER && Rand(100) < 5 + std::min(gChallenge.mLevel, 50) / 5)
        PlantFood_Apply(aPlant, false);   // some rebels show up already Plant Fooded
    return true;
}

// Pick the plant up from its packet: it's carried to the tile like when you plant
static bool StartRebelGhost(Board* theBoard, SeedType theSeed)
{
    int aCol, aRow;
    if (!FindRebelSpot(theBoard, theSeed, aCol, aRow))
        return false;
    auto aPackets = RebelPackets(std::clamp(gChallenge.mLevel, 1, 50));
    int aIndex = static_cast<int>(std::find(aPackets.begin(), aPackets.end(), theSeed) - aPackets.begin());
    gChallenge.mGhostSeed = theSeed;
    gChallenge.mGhostCol = aCol;
    gChallenge.mGhostRow = aRow;
    gChallenge.mGhostAge = 0;
    RebelPacketLayout aLayout = GetRebelPacketLayout(static_cast<int>(aPackets.size()));
    gChallenge.mGhostFromX = static_cast<float>(REBEL_PACKET_X + aIndex * aLayout.mGap - 30);
    gChallenge.mGhostFromY = static_cast<float>(aLayout.mY - 50);
    theBoard->mApp->PlaySample(SOUND_SEEDLIFT);
    return true;
}

static void UpdateRebelGhost(Board* theBoard)
{
    if (gChallenge.mGhostSeed == SeedType::SEED_NONE)
        return;
    if (++gChallenge.mGhostAge >= REBEL_GHOST_TIME)
    {
        SeedType aSeed = gChallenge.mGhostSeed;
        gChallenge.mGhostSeed = SeedType::SEED_NONE;
        if (!RebellionPlant(theBoard, aSeed, gChallenge.mGhostCol, gChallenge.mGhostRow))
            gChallenge.mEnemySun = std::min(gChallenge.mEnemySun + RebelCost(aSeed), 9990);   // tile got taken: refund
    }
}

// The rebels' turn: like a player, they need the sun and a recharged packet for every plant
static void RebellionThink(Board* theBoard)
{
    int aLevel = std::clamp(gChallenge.mLevel, 1, 50);
    int aRebels = 0, aShooters = 0, aSunflowers = 0;
    for (Plant* aPlant : theBoard->mPlants)
    {
        if (aPlant->mDead || !aPlant->mSandboxHypno)
            continue;
        aRebels++;
        if (aPlant->mSeedType == SeedType::SEED_SUNFLOWER)
            aSunflowers++;
        else if (!IsRebelWall(aPlant->mSeedType))
            aShooters++;
    }
    if (aRebels >= 14 + aLevel / 5)   // 14 plants early, up to 24 late
        return;

    if (gChallenge.mEnemyNext == SeedType::SEED_NONE)
    {
        // A few sunflowers first, then whatever the level allows
        if (aSunflowers < 2 + aLevel / 15 && gChallenge.mEnemyCooldown[SeedType::SEED_SUNFLOWER] <= 0)
            gChallenge.mEnemyNext = SeedType::SEED_SUNFLOWER;
        else
        {
            SeedType aSeed = PickRebelSeed(aLevel);
            if (aShooters >= 8 + aLevel / 10 && aSeed != SeedType::SEED_TALLNUT)
                aSeed = SeedType::SEED_WALLNUT;   // enough attackers already: they shore up instead
            gChallenge.mEnemyNext = aSeed;
        }
    }

    SeedType aSeed = gChallenge.mEnemyNext;
    if (gChallenge.mEnemyCooldown[aSeed] > 0)
    {
        gChallenge.mEnemyNext = SeedType::SEED_NONE;   // still recharging: think of something else next time
        return;
    }
    int aCost = RebelCost(aSeed);
    if (gChallenge.mEnemySun < aCost)
        return;                                         // saving up for it

    if (StartRebelGhost(theBoard, aSeed))
    {
        gChallenge.mEnemySun -= aCost;
        gChallenge.mEnemyCooldown[aSeed] = Plant::GetRefreshTime(aSeed, SeedType::SEED_NONE);
    }
    gChallenge.mEnemyNext = SeedType::SEED_NONE;
}

bool Cheats_RebelTakesSun(Plant* thePlant, int theAmount)
{
    if (gChallenge.mType != CHALLENGE_REBELLION || !thePlant->mSandboxHypno)
        return false;
    gChallenge.mEnemySun = std::min(gChallenge.mEnemySun + theAmount, 9990);   // rebel sunflowers fill the rebels' bank
    return true;
}

static bool IsHypnoShot(Projectile* theProjectile)
{
    return (theProjectile->mDamageRangeFlags & (1 << static_cast<int>(DamageRangeFlags::DAMAGES_ONLY_MINDCONTROLLED))) != 0;
}

static void HurtSide(bool thePlayer, int theDamage)
{
    if (thePlayer)
    {
        gChallenge.mPlayerHP = std::max(gChallenge.mPlayerHP - theDamage, 0);
        gChallenge.mHurtFlashPlayer = 20;
    }
    else
    {
        gChallenge.mEnemyHP = std::max(gChallenge.mEnemyHP - theDamage, 0);
        gChallenge.mHurtFlashEnemy = 20;
    }
}

void Cheats_ProjectileLeftLawn(Projectile* theProjectile)
{
    if (gChallenge.mType != CHALLENGE_REBELLION || theProjectile->mShooterCol < 0)
        return;
    int aDamage = theProjectile->GetDamage();
    bool aHypno = IsHypnoShot(theProjectile);
    if (aHypno && theProjectile->mPosX + theProjectile->mWidth < 0)
        HurtSide(true, aDamage / 2);             // a rebel shot reached your house (half damage)
    else if (!aHypno && theProjectile->mPosX > WIDE_BOARD_WIDTH)
        HurtSide(false, aDamage);                // your shot got through an open lane
}

void Cheats_LobLanded(Projectile* theProjectile, Zombie* theZombie)
{
    if (gChallenge.mType != CHALLENGE_REBELLION || theZombie != nullptr || theProjectile->mShooterCol < 0)
        return;
    int aDamage = theProjectile->GetDamage();
    bool aHypno = IsHypnoShot(theProjectile);
    if (aHypno && theProjectile->mPosX <= 150.0f)
        HurtSide(true, aDamage / 2);
    else if (!aHypno && theProjectile->mPosX >= 600.0f)
        HurtSide(false, aDamage);
}

static void FillCircle(Graphics* g, float theCX, float theCY, float theR);

static void DrawRebellionBars(Board* theBoard, Graphics* g)
{
    struct { const char* mLabel; int mHP; int mX; Color mColor; int mFlash; } aBars[2] = {
        { "YOU",    gChallenge.mPlayerHP, 8,   Color(90, 220, 70),  gChallenge.mHurtFlashPlayer },
        { "REBELS", gChallenge.mEnemyHP,  188, Color(210, 100, 255), gChallenge.mHurtFlashEnemy },
    };
    int aMaxHP[2] = { REBELLION_HP, REBELLION_ENEMY_HP };
    int aBarIndex = 0;
    for (auto& aBar : aBars)
    {
        Rect aRect(aBar.mX, 562, 174, 26);
        g->SetColor(Color(0, 0, 0, 180));
        g->FillRect(aRect);
        int aMax = aMaxHP[aBarIndex++];
        int aFill = (aRect.mWidth - 4) * std::clamp(aBar.mHP, 0, aMax) / aMax;
        g->SetColor(aBar.mFlash > 0 && aBar.mFlash % 6 < 3 ? Color(255, 80, 80) : aBar.mColor);
        g->FillRect(aRect.mX + 2, aRect.mY + 2, aFill, aRect.mHeight - 4);
        g->SetColor(Color(255, 255, 255));
        g->DrawRect(aRect.mX, aRect.mY, aRect.mWidth - 1, aRect.mHeight - 1);
        PvzpDrawString(g, std::format("{}  {}", aBar.mLabel, aBar.mHP), aRect.mX + aRect.mWidth / 2, aRect.mY + 19, FONT_BRIANNETOD16, Color(255, 255, 255), DS_ALIGN_CENTER);
    }

    // The rebels' sun bank
    Rect aSunRect(368, 562, 144, 26);
    g->SetColor(Color(0, 0, 0, 180));
    g->FillRect(aSunRect);
    g->SetColor(Color(255, 220, 80));
    g->DrawRect(aSunRect.mX, aSunRect.mY, aSunRect.mWidth - 1, aSunRect.mHeight - 1);
    g->SetColor(Color(255, 200, 40));
    FillCircle(g, aSunRect.mX + 15.0f, aSunRect.mY + 13.0f, 9.0f);
    g->SetColor(Color(255, 245, 150));
    FillCircle(g, aSunRect.mX + 13.0f, aSunRect.mY + 11.0f, 4.0f);
    PvzpDrawString(g, std::format("REBEL SUN {}", gChallenge.mEnemySun), aSunRect.mX + aSunRect.mWidth / 2 + 10, aSunRect.mY + 19, FONT_BRIANNETOD12,
        Color(255, 240, 150), DS_ALIGN_CENTER);

    // The rebels' seed packets: dark while recharging, gray when they can't afford it, gold edge on the one they want
    auto aPackets = RebelPackets(std::clamp(gChallenge.mLevel, 1, 50));
    RebelPacketLayout aL = GetRebelPacketLayout(static_cast<int>(aPackets.size()));
    for (size_t i = 0; i < aPackets.size(); i++)
    {
        SeedType aSeed = aPackets[i];
        int aX = REBEL_PACKET_X + static_cast<int>(i) * aL.mGap;
        if (aX + aL.mW > BOARD_WIDTH - 2)
            break;
        int aCost = RebelCost(aSeed);
        bool aAfford = gChallenge.mEnemySun >= aCost;
        Graphics aPacketG(*g);
        aPacketG.mScaleX = aL.mScale;
        aPacketG.mScaleY = aL.mScale;
        DrawSeedPacket(&aPacketG, static_cast<float>(aX), static_cast<float>(aL.mY), aSeed, SeedType::SEED_NONE, 0.0f, aAfford ? 255 : 128, false, false);

        int aRefresh = std::max(Plant::GetRefreshTime(aSeed, SeedType::SEED_NONE), 1);
        int aCooldown = gChallenge.mEnemyCooldown[aSeed];
        if (aCooldown > 0)
        {
            int aDark = aL.mH * std::clamp(aCooldown, 0, aRefresh) / aRefresh;
            g->SetColor(Color(0, 0, 0, 140));
            g->FillRect(aX, aL.mY, aL.mW, aDark);
        }
        if (aSeed == gChallenge.mEnemyNext || aSeed == gChallenge.mGhostSeed)
        {
            g->SetColor(Color(255, 220, 60));
            g->DrawRect(aX - 1, aL.mY - 1, aL.mW + 1, aL.mH + 1);
        }
        _Font* aCostFont = FONT_PICO129 ? FONT_PICO129 : FONT_BRIANNETOD12;
        PvzpDrawString(g, std::to_string(aCost), aX + aL.mW / 2, aL.mY + aL.mH - 3, aCostFont,
            aAfford ? Color(0, 0, 0) : Color(160, 0, 0), DS_ALIGN_CENTER);
    }

    // A plant on its way from their packet to its tile, like a player planting
    if (gChallenge.mGhostSeed != SeedType::SEED_NONE)
    {
        float aT = std::clamp(gChallenge.mGhostAge / static_cast<float>(REBEL_GHOST_TIME), 0.0f, 1.0f);
        aT = aT * aT * (3.0f - 2.0f * aT);   // ease in and out
        float aToX = static_cast<float>(theBoard->GridToPixelX(gChallenge.mGhostCol, gChallenge.mGhostRow));
        float aToY = static_cast<float>(theBoard->GridToPixelY(gChallenge.mGhostCol, gChallenge.mGhostRow));
        float aX = gChallenge.mGhostFromX + (aToX - gChallenge.mGhostFromX) * aT;
        float aY = gChallenge.mGhostFromY + (aToY - gChallenge.mGhostFromY) * aT;

        // faint copy waiting on the target tile, the carried plant on top
        Graphics aTileG(*g);
        aTileG.SetColorizeImages(true);
        aTileG.SetColor(Color(235, 160, 255, 90));
        aTileG.mScaleX = -1.0f;   // rebels face your house
        Plant::DrawSeedType(&aTileG, gChallenge.mGhostSeed, SeedType::SEED_NONE, DrawVariation::VARIATION_NORMAL, aToX + 80.0f, aToY);

        Graphics aGhostG(*g);
        aGhostG.SetColorizeImages(true);
        aGhostG.SetColor(Color(235, 160, 255, 200));
        aGhostG.mScaleX = -1.0f;
        Plant::DrawSeedType(&aGhostG, gChallenge.mGhostSeed, SeedType::SEED_NONE, DrawVariation::VARIATION_NORMAL, aX + 80.0f, aY);
    }
}

// ---- The More menu ------------------------------------------------------------------------

static void RequestMapEditor(LawnApp* theApp, const CustomMap& theMap);   // PvZ 1.5: Custom Maps
static int gPresetLevel = 0;   // v2.36: a NEW MAP copied from this Adventure level: its waves are filled in once the editor's board exists
static bool PlayCustomMap(LawnApp* theApp, const std::string& theName);

class MoreMenuWidget : public Widget
{
public:
    enum Page { PAGE_MAIN, PAGE_CHALLENGES, PAGE_LEVELS, PAGE_EXTRA, PAGE_JURASSIC, PAGE_GREAT_WALL, PAGE_CUSTOM, PAGE_MAP_EDIT, PAGE_MAP_PLAY, PAGE_HOLIDAY, PAGE_MAP_PRESET, PAGE_BOSS, PAGE_DEEP_SEA, PAGE_ZOMBIE_LAB, PAGE_AUTO, PAGE_FOREST, PAGE_MOON, PAGE_DAVE };   // v5.10: PAGE_DAVE   // v4.49: PAGE_MOON   // v4.36: PAGE_FOREST   // v4.13: PAGE_AUTO   // v3.94: PAGE_ZOMBIE_LAB, its PLAY / ENDLESS   // v3.09: PAGE_DEEP_SEA   // v2.85: PAGE_BOSS, the boss fights   // v2.36: PAGE_MAP_PRESET, what a NEW MAP starts from   // PvZ 1.5 (v2.23): PAGE_HOLIDAY, the holiday specials
    // PvZ 1.5: Custom Maps. PAGE_CUSTOM picks MAP EDITOR or MAP PLAYER, then a list of the saved maps
    static bool IsMapListPage(int thePage) { return thePage == PAGE_MAP_EDIT || thePage == PAGE_MAP_PLAY; }
    static Rect CustomButton(int i) { return Rect(250, 175 + i * 120, 300, 70); }
    static constexpr int kMapRows = 6;
    static Rect MapRow(int i) { return Rect(170, 160 + i * 48, 400, 42); }
    static Rect MapDelete(int i) { return Rect(576, 160 + i * 48, 56, 42); }
    static Rect NewMapRect() { return Rect(250, 104, 300, 46); }
    static Rect PresetBlankRect() { return Rect(160, 104, 236, 46); }   // v2.36
    static Rect PresetSnowRect()  { return Rect(404, 104, 236, 46); }
    std::string FreeMapName(const std::string& theBase) const
    {
        for (int n = 1; n < 1000; n++)
        {
            std::string aName = n == 1 ? theBase : std::format("{} {}", theBase, n);
            if (std::find(mMaps.begin(), mMaps.end(), aName) == mMaps.end())
                return aName;
        }
        return theBase;
    }
    static Rect MapPrevRect() { return Rect(162, 116, 48, 30); }
    static Rect MapNextRect() { return Rect(590, 116, 48, 30); }
    std::vector<std::string> mMaps;
    int         mMapScroll = 0;
    int FirstMapRowY() const { return mPage == PAGE_MAP_EDIT ? 1 : 0; }   // the editor's list starts below NEW MAP
    Rect ListRow(int i) const { return MapRow(i + FirstMapRowY()); }
    Rect ListDelete(int i) const { return MapDelete(i + FirstMapRowY()); }
    int ListRows() const { return kMapRows - FirstMapRowY(); }
    void OpenMapList(int thePage)
    {
        mPage = thePage;
        mMaps = CustomMaps_List();
        mMapScroll = 0;
    }    // Extra Levels has three tabs: the Sky levels (PAGE_EXTRA), Jurassic Marsh (PAGE_JURASSIC) and the Great Wall
    static Rect ExtraTabRect(int i)   // v5.10: seven tabs; v5.15: each as wide as its name needs
    {
        static constexpr int kWidths[] = { 70, 80, 96, 74, 70, 64, 64 };
        int aX = 134;
        for (int t = 0; t < i; t++)
            aX += kWidths[t] + 2;
        return Rect(aX, 106, kWidths[i], 38);
    }
    static bool IsExtraPage(int thePage) { return thePage == PAGE_EXTRA || thePage == PAGE_JURASSIC || thePage == PAGE_GREAT_WALL || thePage == PAGE_DEEP_SEA || thePage == PAGE_FOREST || thePage == PAGE_MOON || thePage == PAGE_DAVE; }
    static int TabPage(int i) { return i == 0 ? PAGE_EXTRA : i == 1 ? PAGE_JURASSIC : i == 2 ? PAGE_GREAT_WALL : i == 3 ? PAGE_DEEP_SEA : i == 4 ? PAGE_FOREST : i == 5 ? PAGE_MOON : PAGE_DAVE; }
    static constexpr int kNumExtraTabs = 7;
    static int ExtraTabAt(int x, int y) { for (int i = 0; i < kNumExtraTabs; i++) if (ExtraTabRect(i).Contains(x, y)) return i; return -1; }
    int FirstOpenTab() const { for (int i = 0; i < kNumExtraTabs; i++) if (ExtraTabOpen(i)) return i; return 0; }
    static constexpr int kNumExtraLevels = 5;
    static Rect ExtraLevelButton(int i) { return Rect(170, 158 + i * 60, 460, 54); }
    // v5.29: what each card of the first page opens: 0 Sandbox, 1 Challenges, 2 Extra Levels, 3 Custom Maps, 4 Holiday Specials, 5 Crazy Dave's Street, 6 Boss Fights, 7 Zombie Lab, 8 Auto
    static constexpr int kCardKinds[NUM_MORE_CARDS] = { 0, 1, 2, 3, 6, 7, 5, 4, 8 };
    static constexpr int kNumBossFights = 3;   // v2.85: the Giga-Gladiantuar; v3.46: the Football Mech; v3.76: Boss Rush
    static constexpr int kNumHolidays = NUM_HOLIDAYS;   // v2.23: Blizzard (December); v2.27: Plant-o-ween (October)
    bool ExtraTabOpen(int i) const { return i == 0 ? SkyCityBeaten(mApp) : i == 1 ? DinoMarshBeaten(mApp) : i == 2 ? Cheats_GreatWallOpen(mApp) : i == 3 ? DeepSeaBeaten(mApp) : true; }
    static Rect JurassicLevelButton(int i) { return Rect(150, 150 + i * 56, 500, 52); }
    // v3.54: the DEEP SEA tab scrolls down to the Deep Dark Sea once it is open (typed DARK at the end of Deep Sea 4)
    int         mDeepScroll = 0;
    static Rect DeepViewRect() { return Rect(134, 148, 532, 310); }
    static Rect DeepBarRect() { return Rect(653, 150, 12, 306); }
    static constexpr int kDeepDarkTop = 470;   // where the Deep Dark Sea header starts, before scrolling
    int DeepMaxScroll() const { return DeepDarkOpen(mApp) ? kDeepDarkTop + 44 + NUM_DEEP_SEA_LEVELS * 56 + 66 - 4 - (DeepViewRect().mY + DeepViewRect().mHeight) + 8 : 0; }   // v3.76: + the endless button
    void ScrollDeep(int theBy) { mDeepScroll = std::clamp(mDeepScroll + theBy, 0, DeepMaxScroll()); MarkDirty(); }
    // v4.65: the MOON tab scrolls too (its own spot, the same view and bar)
    int         mMoonScroll = 0;
    static constexpr int kMoonMaxScroll = 280;   // the 5 levels that don't fit
    Rect MoonButton(int i) const { return Rect(150, 150 + i * 56 - mMoonScroll, 500, 52); }
    void ScrollMoon(int theBy) { mMoonScroll = std::clamp(mMoonScroll + theBy, 0, kMoonMaxScroll); MarkDirty(); }
    // i 0..4 the Deep Sea levels, 5..9 the Deep Dark Sea levels
    Rect DeepSeaButton(int i) const
    {
        if (i < NUM_DEEP_SEA_LEVELS)
            return Rect(150, 150 + i * 56 - mDeepScroll, 500, 52);
        if (i == NUM_DEEP_SEA_LEVELS * 2)
            return Rect(150, kDeepDarkTop + 44 + NUM_DEEP_SEA_LEVELS * 56 + 10 - mDeepScroll, 500, 52);   // v3.76: Deep Dark Sea Endless
        return Rect(150, kDeepDarkTop + 44 + (i - NUM_DEEP_SEA_LEVELS) * 56 - mDeepScroll, 500, 52);
    }
    static Rect LabButton(int i) { return Rect(150, 146 + i * 50, 500, 46); }   // v4.17: 6 buttons on the ZOMBIE LAB page
    Rect LabBoardRect() const { Rect r = LabButton(1); return Rect(r.mX + r.mWidth - 112, r.mY + 10, 102, 32); }   // v3.94
    Rect DarkEndlessBoardRect() const { Rect r = DeepSeaButton(NUM_DEEP_SEA_LEVELS * 2); return Rect(r.mX + r.mWidth - 132, r.mY + 10, 122, 32); }

    LawnApp*    mApp;
    int         mPage = PAGE_MAIN;
    int         mPickedChallenge = CHALLENGE_NONE;
    int         mMouseX = -1;
    int         mMouseY = -1;

    explicit MoreMenuWidget(LawnApp* theApp) : mApp(theApp) {}

    static Rect PanelRect()      { return Rect(130, 80, 540, 450); }
    static Rect BackRect()       { return Rect(300, 462, 200, 48); }
    static Rect ChallengeButton(int i) { return Rect(144 + (i % 3) * 172, 152 + (i / 3) * 98, 166, 92); }
    static constexpr int kNumChallenges = CHALLENGE_SKY_CITY + 7;   // (v3.93: the Zombie Lab moved to its own More menu button)   // v3.18: + Chess   // v3.09: + Deep Sea   // v2.92: + Gargantuar's Feast, v2.99: + Football Match (v3.03: 4th of July is a holiday special)   // the cards (Extra Levels have their own page), then Dino Marsh, Borderline and Double Trouble (holiday specials: PAGE_HOLIDAY, bosses: PAGE_BOSS)
    // the challenge on card i (they're in enum order, except Dino Marsh and Borderline (v2.83) come after the Extra Levels' entry)
    static int CardType(int i) { return i + 1 <= CHALLENGE_SKY_CITY ? i + 1 : i == CHALLENGE_SKY_CITY ? CHALLENGE_DINO_MARSH : i == CHALLENGE_SKY_CITY + 1 ? CHALLENGE_BORDERLINE : i == CHALLENGE_SKY_CITY + 2 ? CHALLENGE_DOUBLE_TROUBLE : i == CHALLENGE_SKY_CITY + 3 ? CHALLENGE_GARG_FEAST : i == CHALLENGE_SKY_CITY + 4 ? CHALLENGE_FOOTBALL_MATCH : i == CHALLENGE_SKY_CITY + 5 ? CHALLENGE_DEEP_SEA : CHALLENGE_CHESS; }
    static constexpr int kCardsPerPage = 9;
    int         mChallengePage = 0;
    static Rect PageArrowRect() { return Rect(600, 116, 48, 30); }
    static int NumChallengePages() { return (kNumChallenges + kCardsPerPage - 1) / kCardsPerPage; }
    static Rect LevelButton(int theLevel)   // theLevel 0..49
    {
        int aRow = theLevel / 10, aCol = theLevel % 10;
        return Rect(160 + aCol * 49, 162 + aRow * 48, 44, 44);
    }
    // PvZ 1.5: the Extra Levels under them: 0..4 Sky 1-5, 5..9 Jurassic Marsh 1-5
    static Rect WorldLevelButton(int i) { return Rect(160 + i * 49, 410, 44, 44); }
    bool WorldLevelLocked(int i) const
    {
        bool aSky = i < 5;
        int aLevel = i % 5;   // 0..4
        if (aSky ? !SkyCityBeaten(mApp) || aLevel > ExtraLevelsBeaten(mApp) : !DinoMarshBeaten(mApp) || aLevel > Cheats_JurassicBeaten(mApp))
            return true;   // open it in EXTRA LEVELS first
        if (mPickedChallenge == CHALLENGE_REBELLION && aLevel == 4)
            return true;   // the boss levels need zombies
        if (mPickedChallenge == CHALLENGE_GOOD_CHOICE || mPickedChallenge == CHALLENGE_ENDANGERED || mPickedChallenge == CHALLENGE_BORDERLINE)
            return aSky;   // the airship deck has no room for these rules
        return false;
    }

    bool Over(const Rect& theRect) const { return theRect.Contains(mMouseX, mMouseY); }

    void DrawWoodButton(Graphics* g, const Rect& theRect, bool theHover)
    {
        g->SetColor(theHover ? Color(170, 115, 60) : Color(130, 85, 40));
        g->FillRect(theRect);
        g->SetColor(Color(95, 60, 25));
        for (int y = theRect.mY + 12; y < theRect.mY + theRect.mHeight - 4; y += 14)
            g->FillRect(theRect.mX + 4, y, theRect.mWidth - 8, 1);   // plank lines
        g->SetColor(Color(60, 35, 15));
        g->DrawRect(theRect.mX, theRect.mY, theRect.mWidth - 1, theRect.mHeight - 1);
        g->DrawRect(theRect.mX + 1, theRect.mY + 1, theRect.mWidth - 3, theRect.mHeight - 3);
    }

    static void DrawDisc(Graphics* g, int theCX, int theCY, int theR, const Color& theColor)
    {
        g->SetColor(theColor);
        for (int dy = -theR; dy <= theR; dy++)
        {
            int aHalf = static_cast<int>(sqrtf(static_cast<float>(theR * theR - dy * dy)) + 0.5f);
            g->FillRect(theCX - aHalf, theCY + dy, aHalf * 2 + 1, 1);
        }
    }

    // Icon in a ~56x60 box whose top-left is (x, y)
    void DrawChallengeIcon(Graphics* g, int theType, int x, int y)
    {
        Graphics aG(*g);
        aG.ClipRect(x, y - 4, 58, 64);
        ReanimatorCache* aCache = mApp->mReanimatorCache.get();
        switch (theType)
        {
        case CHALLENGE_FRIENDLY_FIRE:
            aG.mScaleX = aG.mScaleY = 0.32f;
            aCache->DrawCachedPlant(&aG, x - 2, y + 18, SeedType::SEED_PEASHOOTER, DrawVariation::VARIATION_NORMAL);
            aCache->DrawCachedPlant(&aG, x + 24, y + 18, SeedType::SEED_WALLNUT, DrawVariation::VARIATION_NORMAL);
            DrawDisc(g, x + 25, y + 25, 4, Color(40, 120, 20));   // the pea
            DrawDisc(g, x + 25, y + 25, 3, Color(130, 230, 60));
            break;
        case CHALLENGE_AMBUSH:
            aG.mScaleX = aG.mScaleY = 0.26f;
            aCache->DrawCachedZombie(&aG, x - 6, y - 6, ZombieType::ZOMBIE_NORMAL);
            aCache->DrawCachedZombie(&aG, x + 10, y - 2, ZombieType::ZOMBIE_TRAFFIC_CONE);
            break;
        case CHALLENGE_REBELLION:
            aG.mScaleX = -0.45f;
            aG.mScaleY = 0.45f;
            aG.SetColorizeImages(true);
            aG.SetColor(Color(235, 120, 255));
            aCache->DrawCachedPlant(&aG, x + 6 + 0.45f * 80.0f, y + 6, SeedType::SEED_PEASHOOTER, DrawVariation::VARIATION_NORMAL);
            break;
        case CHALLENGE_SLEEP_DEPRIVED:
            aG.mScaleX = aG.mScaleY = 0.45f;
            aCache->DrawCachedPlant(&aG, x + 2, y + 10, SeedType::SEED_SUNFLOWER, DrawVariation::VARIATION_NORMAL);
            PvzpDrawString(g, "Zzz", x + 42, y + 10, FONT_HOUSEOFTERROR16, Color(200, 220, 255), DS_ALIGN_CENTER);
            break;
        case CHALLENGE_GIGA_GATHERING:
            aG.mScaleX = aG.mScaleY = 0.22f;
            aCache->DrawCachedZombie(&aG, x - 4, y - 4, ZombieType::ZOMBIE_REDEYE_GARGANTUAR);   // v5.00: they're giga ones here
            PvzpDrawString(g, "x2", x + 44, y + 54, FONT_HOUSEOFTERROR16, Color(255, 90, 70), DS_ALIGN_CENTER);
            break;
        case CHALLENGE_INFLATION:
            DrawDisc(g, x + 24, y + 26, 17, Color(255, 200, 40));    // a sun
            DrawDisc(g, x + 24, y + 26, 12, Color(255, 240, 120));
            PvzpDrawString(g, "x2", x + 44, y + 54, FONT_HOUSEOFTERROR16, Color(255, 90, 70), DS_ALIGN_CENTER);
            break;
        case CHALLENGE_ENDANGERED:
            aG.mScaleX = aG.mScaleY = 0.55f;
            aCache->DrawCachedPlant(&aG, x + 2, y + 12, SeedType::SEED_PUFFSHROOM, DrawVariation::VARIATION_NORMAL);
            PvzpDrawString(g, "!", x + 44, y + 30, FONT_HOUSEOFTERROR28, Color(255, 70, 60), DS_ALIGN_CENTER);
            break;
        case CHALLENGE_SKY_CITY:
        {
            // sky, the edge of the metal deck, and a jetpack zombie
            g->SetColor(Color(80, 190, 235));
            g->FillRect(x + 2, y + 2, 52, 54);
            g->SetColor(Color(235, 245, 255, 200));
            g->FillRect(x + 30, y + 10, 18, 5);
            g->FillRect(x + 26, y + 14, 24, 5);
            for (int aRow = 0; aRow < 3; aRow++)
            {
                g->SetColor(aRow % 2 ? Color(120, 125, 135) : Color(170, 175, 185));
                g->FillRect(x + 2, y + 2 + aRow * 18, 12, 17);
            }
            Graphics aZombieG(aG);
            aZombieG.mScaleX = aZombieG.mScaleY = 0.26f;
            g->SetColor(Color(150, 160, 175));
            g->FillRect(x + 40, y + 22, 5, 14);   // jetpack
            g->SetColor(Color(255, 160, 40));
            g->FillRect(x + 41, y + 36, 3, 6);    // exhaust
            aCache->DrawCachedZombie(&aZombieG, x + 18, y + 2, ZombieType::ZOMBIE_NORMAL);
            break;
        }
        case CHALLENGE_MIRROR:
        {
            // a Peashooter facing its mirror zombie
            Graphics aPlantG(aG);
            aPlantG.mScaleX = aPlantG.mScaleY = 0.3f;
            aCache->DrawCachedPlant(&aPlantG, x - 2, y + 22, SeedType::SEED_PEASHOOTER, DrawVariation::VARIATION_NORMAL);
            g->SetColor(Color(200, 230, 255));
            g->FillRect(x + 27, y + 2, 2, 54);   // the mirror
            Graphics aZombieG(aG);
            aZombieG.mScaleX = aZombieG.mScaleY = 0.24f;
            aCache->DrawCachedZombie(&aZombieG, x + 22, y - 2, ZombieType::ZOMBIE_NORMAL);
            break;
        }
        case CHALLENGE_DINO_MARSH:
            DinoMarsh_DrawIcon(&aG, x, y);
            break;
        case CHALLENGE_GLADIANTUAR:
            Gladiantuar_DrawIcon(g, x, y);   // v2.84
            break;
        case CHALLENGE_FOOTBALL_MECH:
            FootballMech_DrawIcon(g, x, y);  // v3.46
            break;
        case CHALLENGE_AUTO_PVZ:
        {
            // v4.13: a Peashooter facing a zombie, with a little gear for "auto"
            Graphics aPlantG(aG);
            aPlantG.mScaleX = aPlantG.mScaleY = 0.36f;
            aCache->DrawCachedPlant(&aPlantG, x - 2, y + 22, SeedType::SEED_PEASHOOTER, DrawVariation::VARIATION_NORMAL);
            aG.mScaleX = aG.mScaleY = 0.24f;
            aCache->DrawCachedZombie(&aG, x + 24, y - 2, ZombieType::ZOMBIE_NORMAL);
            g->SetColor(Color(200, 200, 210));
            g->FillRect(x + 24, y + 44, 12, 12);
            g->SetColor(Color(90, 90, 100));
            g->FillRect(x + 28, y + 48, 4, 4);
            break;
        }
        case CHALLENGE_FOOTBALL_ATTACK:
        {
            // v4.13: two Football Zombies face to face, the left one hypnotized purple
            aG.mScaleX = aG.mScaleY = 0.22f;
            Graphics aLeftG(aG);
            aLeftG.SetColorizeImages(true);
            aLeftG.SetColor(Color(220, 120, 255));
            aCache->DrawCachedZombie(&aLeftG, x - 8, y - 2, ZombieType::ZOMBIE_FOOTBALL);
            aCache->DrawCachedZombie(&aG, x + 26, y - 2, ZombieType::ZOMBIE_FOOTBALL);
            break;
        }
        case CHALLENGE_DOUBLE_TROUBLE:
            // v2.85: the Giga-Gladiantuar on the Zomboss's roof, two of them
            Gladiantuar_DrawIcon(g, x, y);
            PvzpDrawString(g, "x2", x + 44, y + 54, FONT_HOUSEOFTERROR16, Color(255, 90, 70), DS_ALIGN_CENTER);
            break;
        case CHALLENGE_FOURTH_OF_JULY:
        {
            // v3.02: a Football Zombie over red, white and blue stripes, with a firework
            static const Color kStripes[] = { Color(200, 40, 40), Color(240, 240, 240), Color(40, 70, 190) };
            for (int s = 0; s < 3; s++)
            {
                g->SetColor(kStripes[s]);
                g->FillRect(x + 2, y + 2 + s * 18, 56, 18);
            }
            aG.mScaleX = aG.mScaleY = 0.3f;
            aCache->DrawCachedZombie(&aG, x - 2, y - 4, ZombieType::ZOMBIE_FOOTBALL);
            PvzpDrawString(g, "4th", x + 44, y + 16, FONT_HOUSEOFTERROR16, Color(255, 240, 80), DS_ALIGN_CENTER);
            break;
        }
        case CHALLENGE_DEEP_SEA:
        {
            // v3.09: deep blue water with a Sea-shroom and a Snorkel Zombie
            g->SetColor(Color(20, 60, 130));
            g->FillRect(x + 2, y + 2, 56, 54);
            g->SetColor(Color(60, 130, 200));
            for (int w = 0; w < 3; w++)
                g->FillRect(x + 6 + w * 4, y + 14 + w * 16, 40, 2);
            Graphics aPlantG(aG);
            aPlantG.mScaleX = aPlantG.mScaleY = 0.35f;
            aCache->DrawCachedPlant(&aPlantG, x - 2, y + 22, SeedType::SEED_SEASHROOM, DrawVariation::VARIATION_NORMAL);
            aG.mScaleX = aG.mScaleY = 0.28f;
            aCache->DrawCachedZombie(&aG, x + 18, y - 2, ZombieType::ZOMBIE_SNORKEL);
            break;
        }
        case CHALLENGE_CHESS:
        {
            // v3.18: a little checkerboard with a Sunflower and a Gargantuar on it
            for (int r = 0; r < 4; r++)
                for (int c = 0; c < 4; c++)
                {
                    g->SetColor((r + c) % 2 ? Color(85, 145, 50) : Color(150, 205, 90));
                    g->FillRect(x + 4 + c * 13, y + 4 + r * 13, 13, 13);
                }
            Graphics aPlantG(aG);
            aPlantG.mScaleX = aPlantG.mScaleY = 0.33f;
            aCache->DrawCachedPlant(&aPlantG, x - 2, y + 26, SeedType::SEED_SUNFLOWER, DrawVariation::VARIATION_NORMAL);
            aG.mScaleX = aG.mScaleY = 0.17f;
            aCache->DrawCachedZombie(&aG, x + 24, y - 2, ZombieType::ZOMBIE_GARGANTUAR);
            break;
        }
        case CHALLENGE_ZOMBIE_LAB:
        {
            // v3.92: a blue lab tile with a Peashooter Zombie and the Chrono Zombie
            for (int r = 0; r < 4; r++)
                for (int c = 0; c < 4; c++)
                {
                    g->SetColor((r + c) % 2 ? Color(25, 45, 110) : Color(40, 110, 210));
                    g->FillRect(x + 4 + c * 13, y + 4 + r * 13, 13, 13);
                }
            aG.mScaleX = aG.mScaleY = 0.28f;
            aCache->DrawCachedZombie(&aG, x - 12, y - 4, ZombieType::ZOMBIE_PEA_HEAD);
            if (Image* aArt = ModArt_Get("chrono_zombie"))
            {
                Graphics aArtG(*g);
                aArtG.SetColorizeImages(false);
                aArtG.DrawImage(aArt, Rect(x + 22, y + 2, 41, 52), Rect(0, 0, aArt->GetWidth(), aArt->GetHeight()));
            }
            break;
        }
        case CHALLENGE_FOOTBALL_MATCH:
            // v2.99: a Football Zombie and a gold All-Star
            aG.mScaleX = aG.mScaleY = 0.3f;
            aCache->DrawCachedZombie(&aG, x - 12, y - 4, ZombieType::ZOMBIE_FOOTBALL);
            aG.SetColorizeImages(true);
            aG.SetColor(Color(255, 215, 110));
            aCache->DrawCachedZombie(&aG, x + 10, y, ZombieType::ZOMBIE_FOOTBALL);
            aG.SetColorizeImages(false);
            break;
        case CHALLENGE_GARG_FEAST:
            // v2.92: a Gargantuar and a Giga-gargantuar side by side
            aG.mScaleX = aG.mScaleY = 0.2f;
            aCache->DrawCachedZombie(&aG, x - 10, y - 2, ZombieType::ZOMBIE_GARGANTUAR);
            aCache->DrawCachedZombie(&aG, x + 12, y + 2, ZombieType::ZOMBIE_REDEYE_GARGANTUAR);
            break;
        case CHALLENGE_BORDERLINE:
        {
            // v2.83: one strip of grass with a Peashooter, then road with a dashed line
            g->SetColor(Color(90, 170, 60));
            g->FillRect(x + 2, y + 2, 16, 54);
            g->SetColor(Color(70, 70, 76));
            g->FillRect(x + 18, y + 2, 34, 54);
            g->SetColor(Color(200, 200, 205));
            g->FillRect(x + 18, y + 2, 2, 54);   // curb
            g->SetColor(Color(255, 215, 60));
            for (int k = 0; k < 3; k++)
                g->FillRect(x + 24 + k * 11, y + 28, 7, 2);
            Graphics aPlantG(aG);
            aPlantG.mScaleX = aPlantG.mScaleY = 0.3f;
            aCache->DrawCachedPlant(&aPlantG, x - 4, y + 20, SeedType::SEED_PEASHOOTER, DrawVariation::VARIATION_NORMAL);
            break;
        }
        case CHALLENGE_HOLIDAY_FOOD_FIGHT:
        {
            // v2.31: a pumpkin pie and a melon on an autumn orange sky
            g->SetColor(Color(230, 140, 60));
            g->FillRect(x, y, 52, 54);
            g->SetColor(Color(120, 190, 70));   // a melon
            g->FillRect(x + 28, y + 6, 18, 16);
            g->SetColor(Color(70, 130, 40));
            g->FillRect(x + 31, y + 9, 3, 10);
            g->FillRect(x + 38, y + 9, 3, 10);
            g->SetColor(Color(200, 150, 80));   // pie crust
            g->FillRect(x + 5, y + 30, 42, 16);
            g->SetColor(Color(215, 110, 30));   // pumpkin filling
            g->FillRect(x + 9, y + 26, 34, 10);
            g->SetColor(Color(255, 245, 225));  // whipped cream
            g->FillRect(x + 22, y + 21, 8, 6);
            break;
        }
        case CHALLENGE_HOLIDAY_APRIL_FOOLS:
        {
            // v2.63: a tall pile of orange cones and a pile of buckets on a sky
            g->SetColor(Color(130, 200, 255));
            g->FillRect(x, y, 52, 54);
            for (int i = 0; i < 6; i++)
            {
                g->SetColor(i % 2 ? Color(255, 150, 40) : Color(240, 110, 20));
                g->FillRect(x + 8 + i, y + 46 - i * 7, 14 - i * 2, 7);
            }
            for (int i = 0; i < 7; i++)
            {
                g->SetColor(i % 2 ? Color(200, 200, 210) : Color(150, 150, 165));
                g->FillRect(x + 30, y + 47 - i * 6, 16, 6);
            }
            break;
        }
        case CHALLENGE_HOLIDAY_PLANTOWEEN:
        {
            // a jack-o'-lantern under a purple moon
            g->SetColor(Color(45, 20, 70));
            g->FillRect(x, y, 52, 54);
            g->SetColor(Color(230, 220, 255));
            g->FillRect(x + 36, y + 5, 10, 10);
            g->SetColor(Color(240, 130, 30));
            g->FillRect(x + 10, y + 22, 32, 26);
            g->FillRect(x + 7, y + 27, 38, 16);
            g->SetColor(Color(70, 140, 40));
            g->FillRect(x + 24, y + 16, 4, 7);
            g->SetColor(Color(255, 230, 80));
            g->FillRect(x + 15, y + 28, 6, 5);
            g->FillRect(x + 31, y + 28, 6, 5);
            g->FillRect(x + 15, y + 38, 22, 3);
            g->FillRect(x + 19, y + 41, 3, 2);
            g->FillRect(x + 30, y + 41, 3, 2);
            break;
        }
        case CHALLENGE_HOLIDAY_BLIZZARD:
        {
            // a snowman under falling snow
            g->SetColor(Color(30, 40, 90));
            g->FillRect(x, y, 52, 54);
            g->SetColor(Color(245, 250, 255));
            g->FillRect(x + 16, y + 30, 20, 18);
            g->FillRect(x + 19, y + 16, 14, 14);
            g->SetColor(Color(20, 20, 20));
            g->FillRect(x + 22, y + 20, 2, 2);
            g->FillRect(x + 28, y + 20, 2, 2);
            g->FillRect(x + 25, y + 35, 2, 2);
            g->FillRect(x + 25, y + 41, 2, 2);
            g->SetColor(Color(255, 140, 40));
            g->FillRect(x + 25, y + 24, 6, 2);
            g->SetColor(Color(200, 40, 40));
            g->FillRect(x + 18, y + 29, 16, 3);
            g->SetColor(Color(255, 255, 255));
            for (int k = 0; k < 9; k++)
                g->FillRect(x + 3 + (k * 17) % 46, y + 3 + (k * 11) % 26, 2, 2);
            break;
        }
        case CHALLENGE_GOOD_CHOICE:
            aG.mScaleX = aG.mScaleY = 0.26f;
            aCache->DrawCachedPlant(&aG, x - 2, y + 4, SeedType::SEED_PEASHOOTER, DrawVariation::VARIATION_NORMAL);
            aCache->DrawCachedPlant(&aG, x + 22, y + 4, SeedType::SEED_SUNFLOWER, DrawVariation::VARIATION_NORMAL);
            aCache->DrawCachedPlant(&aG, x + 10, y + 30, SeedType::SEED_CHERRYBOMB, DrawVariation::VARIATION_NORMAL);
            break;
        default:
            break;
        }
    }

    void Draw(Graphics* g) override
    {
        if (mPage == PAGE_MAIN)
        {
            MainMenu_DrawMore(g, mApp->mPlayerInfo ? mApp->mPlayerInfo->mName : "", mMouseX, mMouseY);   // v5.29: cards in the main menu's look
            return;
        }

        g->SetColor(Color(0, 0, 0, 150));
        g->FillRect(0, 0, mWidth, mHeight);

        Rect aPanel = PanelRect();
        g->SetColor(Color(35, 40, 30, 240));
        g->FillRect(aPanel);
        g->SetColor(Color(140, 230, 90));
        g->DrawRect(aPanel.mX, aPanel.mY, aPanel.mWidth - 1, aPanel.mHeight - 1);
        g->DrawRect(aPanel.mX + 2, aPanel.mY + 2, aPanel.mWidth - 5, aPanel.mHeight - 5);

        Color aGold(255, 230, 120);
        Color aCream(255, 245, 210);
        if (mPage == PAGE_CUSTOM)
        {
            PvzpDrawString(g, "CUSTOM MAPS", 400, 140, FONT_HOUSEOFTERROR28, aGold, DS_ALIGN_CENTER);
            const char* aNames[2] = { "MAP EDITOR", "MAP PLAYER" };
            const char* aInfo[2] = { "Build a level: lawn, plants, zombies, waves", "Play any map you made" };
            for (int i = 0; i < 2; i++)
            {
                Rect aRect = CustomButton(i);
                DrawWoodButton(g, aRect, Over(aRect));
                PvzpDrawString(g, aNames[i], aRect.mX + aRect.mWidth / 2, aRect.mY + 46, FONT_HOUSEOFTERROR28, aCream, DS_ALIGN_CENTER);
                PvzpDrawString(g, aInfo[i], aRect.mX + aRect.mWidth / 2, aRect.mY + aRect.mHeight + 22, FONT_BRIANNETOD16, Color(200, 230, 180), DS_ALIGN_CENTER);
            }
        }
        if (IsMapListPage(mPage))
        {
            bool aEdit = mPage == PAGE_MAP_EDIT;
            if (aEdit)
            {
                Rect aNew = NewMapRect();
                DrawWoodButton(g, aNew, Over(aNew));
                PvzpDrawString(g, "+ NEW MAP", aNew.mX + aNew.mWidth / 2, aNew.mY + 32, FONT_HOUSEOFTERROR20, aCream, DS_ALIGN_CENTER);
            }
            else
                PvzpDrawString(g, "MAP PLAYER", 400, 140, FONT_HOUSEOFTERROR28, aGold, DS_ALIGN_CENTER);
            int aCount = static_cast<int>(mMaps.size());
            if (aCount == 0)
                PvzpDrawString(g, aEdit ? "No maps yet. Click NEW MAP to make one!" : "No maps yet. Make one in the MAP EDITOR.", 400, aEdit ? 200 : 250,
                    FONT_BRIANNETOD16, Color(200, 230, 180), DS_ALIGN_CENTER);
            for (int i = 0; i < ListRows(); i++)
            {
                int aIndex = mMapScroll + i;
                if (aIndex >= aCount)
                    break;
                Rect aRow = ListRow(i);
                DrawWoodButton(g, aRow, Over(aRow));
                PvzpDrawString(g, mMaps[aIndex], aRow.mX + 16, aRow.mY + 28, FONT_HOUSEOFTERROR20, aCream, DS_ALIGN_LEFT);
                PvzpDrawString(g, aEdit ? "EDIT" : "PLAY", aRow.mX + aRow.mWidth - 14, aRow.mY + 27, FONT_BRIANNETOD16, aGold, DS_ALIGN_RIGHT);
                {   // every saved map has an X to delete it (editor and player)
                    Rect aDel = ListDelete(i);
                    DrawWoodButton(g, aDel, Over(aDel));
                    PvzpDrawString(g, "X", aDel.mX + aDel.mWidth / 2, aDel.mY + 30, FONT_HOUSEOFTERROR20, Color(255, 120, 100), DS_ALIGN_CENTER);
                }
            }
            if (mMapScroll > 0)
            {
                DrawWoodButton(g, MapPrevRect(), Over(MapPrevRect()));
                PvzpDrawString(g, "<", MapPrevRect().mX + 24, MapPrevRect().mY + 22, FONT_HOUSEOFTERROR20, aCream, DS_ALIGN_CENTER);
            }
            if (mMapScroll + ListRows() < aCount)
            {
                DrawWoodButton(g, MapNextRect(), Over(MapNextRect()));
                PvzpDrawString(g, ">", MapNextRect().mX + 24, MapNextRect().mY + 22, FONT_HOUSEOFTERROR20, aCream, DS_ALIGN_CENTER);
            }
        }
        if (IsExtraPage(mPage))
        {
            // PvZ 1.5: the three Extra Levels tabs
            const char* aTabs[kNumExtraTabs] = { "SKY CITY", "JURASSIC", "GREAT WALL", "DEEP SEA", "FOREST", "MOON", "DAVE" };   // v4.49: six tabs
            for (int t = 0; t < kNumExtraTabs; t++)
            {
                Rect aRect = ExtraTabRect(t);
                bool aOn = TabPage(t) == mPage;
                bool aOpen = ExtraTabOpen(t);
                DrawWoodButton(g, aRect, aOn || (aOpen && Over(aRect)));
                if (!aOn)
                {
                    g->SetColor(Color(0, 0, 0, aOpen ? 110 : 160));
                    g->FillRect(aRect);
                }
                const char* aLabel = aOpen ? aTabs[t] : "LOCKED";
                bool aFits = FONT_HOUSEOFTERROR16->StringWidth(aLabel) <= aRect.mWidth - 6;   // v4.49: the tabs got narrower
                PvzpDrawString(g, aLabel, aRect.mX + aRect.mWidth / 2, aRect.mY + 25, aFits ? FONT_HOUSEOFTERROR16 : FONT_BRIANNETOD12,
                    aOn ? aGold : Color(180, 170, 150), DS_ALIGN_CENTER);
            }
            if (!ExtraTabOpen(0) && Over(ExtraTabRect(0)))
                PvzpDrawString(g, "Beat Sky City in CHALLENGES to open", 400, 100, FONT_BRIANNETOD12, Color(255, 200, 160), DS_ALIGN_CENTER);
            if (!ExtraTabOpen(1) && Over(ExtraTabRect(1)))
                PvzpDrawString(g, "Beat Dino Marsh in CHALLENGES to open", 400, 100, FONT_BRIANNETOD12, Color(255, 200, 160), DS_ALIGN_CENTER);
            if (!ExtraTabOpen(2) && Over(ExtraTabRect(2)))
                PvzpDrawString(g, "Find the Chinese zombies in ACHIEVEMENTS to open", 400, 100, FONT_BRIANNETOD12, Color(255, 200, 160), DS_ALIGN_CENTER);
            if (!ExtraTabOpen(3) && Over(ExtraTabRect(3)))
                PvzpDrawString(g, "Beat Deep Sea in CHALLENGES to open", 400, 100, FONT_BRIANNETOD12, Color(255, 200, 160), DS_ALIGN_CENTER);
            {
            }
        }
        if (mPage == PAGE_MAP_PRESET)
        {
            // v2.36: what a new map starts from
            DrawWoodButton(g, PresetBlankRect(), Over(PresetBlankRect()));
            PvzpDrawString(g, "BLANK (ALL DIRT)", PresetBlankRect().mX + PresetBlankRect().mWidth / 2, PresetBlankRect().mY + 30, FONT_HOUSEOFTERROR16, aCream, DS_ALIGN_CENTER);
            DrawWoodButton(g, PresetSnowRect(), Over(PresetSnowRect()));
            PvzpDrawString(g, "SNOWY ROOF", PresetSnowRect().mX + PresetSnowRect().mWidth / 2, PresetSnowRect().mY + 30, FONT_HOUSEOFTERROR16, Color(200, 230, 255), DS_ALIGN_CENTER);
            for (int aLevel = 0; aLevel < 50; aLevel++)
            {
                Rect aRect = LevelButton(aLevel);
                DrawWoodButton(g, aRect, Over(aRect));
                PvzpDrawString(g, std::format("{}-{}", aLevel / 10 + 1, aLevel % 10 + 1), aRect.mX + aRect.mWidth / 2, aRect.mY + 28, FONT_BRIANNETOD16, aCream, DS_ALIGN_CENTER);
            }
            PvzpDrawString(g, "Or copy an Adventure level: its lawn, waves, sun and conveyor belt.", 400, 425, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
        }
        if (mPage == PAGE_CUSTOM || IsMapListPage(mPage) || mPage == PAGE_MAP_PRESET)
        {
        }
else if (mPage == PAGE_AUTO)
        {
            // PvZ 1.5 (v4.13, Bubba): AUTO, levels that play themselves
            PvzpDrawString(g, "AUTO", 400, 140, FONT_HOUSEOFTERROR28, aGold, DS_ALIGN_CENTER);
            const char* kAutoNames[3] = { "PLANTS VS ZOMBIES", "FOOTBALL ATTACK", "AUTO CHESS" };
            const char* kAutoInfo[3] = { "A plant AI against a zombie AI. Who holds the lawn?",
                "Backward football zombies against forward ones. First to 5 touchdowns!",
                "The computer plays chess against itself." };
            const int kAutoIcons[3] = { CHALLENGE_AUTO_PVZ, CHALLENGE_FOOTBALL_ATTACK, CHALLENGE_CHESS };
            for (int i = 0; i < 3; i++)
            {
                Rect aRect = JurassicLevelButton(i);
                DrawWoodButton(g, aRect, Over(aRect));
                DrawChallengeIcon(g, kAutoIcons[i], aRect.mX + 4, aRect.mY - 1);
                PvzpDrawString(g, kAutoNames[i], aRect.mX + 66, aRect.mY + 22, FONT_HOUSEOFTERROR20, aCream, DS_ALIGN_LEFT);
                PvzpDrawString(g, kAutoInfo[i], aRect.mX + 66, aRect.mY + 42, FONT_BRIANNETOD12, Color(255, 235, 190), DS_ALIGN_LEFT);
            }
            PvzpDrawString(g, "You just watch. Use SPEED to go faster.", 400, 340, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
        }
        else if (mPage == PAGE_ZOMBIE_LAB)
        {
            // PvZ 1.5 (v3.94): the Zombie Lab and Zombie Lab Endless
            PvzpDrawString(g, "ZOMBIE LAB", 400, 140, FONT_HOUSEOFTERROR28, aGold, DS_ALIGN_CENTER);
            uint32_t aBest = mApp->mPlayerInfo ? mApp->mPlayerInfo->mChallengeRecords[ZOMBIE_LAB_ENDLESS_RECORD] : 0;
            uint32_t aGodsBest = mApp->mPlayerInfo ? mApp->mPlayerInfo->mChallengeRecords[static_cast<int>(GameMode::GAMEMODE_CHALLENGE_SQUIRREL) - static_cast<int>(GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_1)] : 0;
            uint32_t aPurgBest = mApp->mPlayerInfo ? mApp->mPlayerInfo->mChallengeRecords[PURGATORY_RECORD] : 0;
            const char* kLabNames[6] = { "ZOMBIE LAB", "ZOMBIE LAB ENDLESS", "LAB SANDBOX", "ZOMBIE MAKER", "THE GODS", "ZOMBIE PURGATORY" };
            std::string kLabInfo[6] = { "Plant zombies, portals, energy, shields and lasers.",
                std::format("Zomboss and an event every 3 huge waves, a new plant every 3. Best: {} flags", aBest),
                "The Sandbox on the lab floor (TIDE, FOG MACH and EVENT on Hazards).",
                "Make your own zombie: head, body and things to wear.",
                std::format("Endless, no Zomboss or events. A new god every 3 huge waves. Best: {} flags", aGodsBest),
                std::format("1 huge wave a round, then spend energy on upgrades. Best: {} flags", aPurgBest) };   // v4.17
            for (int i = 0; i < 6; i++)
            {
                Rect aRect = LabButton(i);
                bool aHover = Over(aRect) && !(i == 1 && Over(LabBoardRect()));
                DrawWoodButton(g, aRect, aHover);
                DrawChallengeIcon(g, CHALLENGE_ZOMBIE_LAB, aRect.mX + 4, aRect.mY - 1);
                PvzpDrawString(g, kLabNames[i], aRect.mX + 66, aRect.mY + 22, FONT_HOUSEOFTERROR20, aCream, DS_ALIGN_LEFT);
                PvzpDrawString(g, kLabInfo[i], aRect.mX + 66, aRect.mY + 42, FONT_BRIANNETOD12, Color(255, 235, 190), DS_ALIGN_LEFT);
            }
            Rect aBoard = LabBoardRect();
            g->SetColor(Over(aBoard) ? Color(170, 130, 60) : Color(125, 90, 40));
            g->FillRect(aBoard);
            g->SetColor(Color(50, 30, 10));
            g->DrawRect(aBoard.mX, aBoard.mY, aBoard.mWidth - 1, aBoard.mHeight - 1);
            PvzpDrawString(g, "LEADERBOARD", aBoard.mX + aBoard.mWidth / 2, aBoard.mY + 22, FONT_BRIANNETOD12, Color(255, 240, 150), DS_ALIGN_CENTER);
            PvzpDrawString(g, "Events: TIDE (3rd-5th columns from the right flood) and FOG MACHINE (only a Plantern sees through).", 400, 458, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
        }
        else if (mPage == PAGE_BOSS)
        {
            // PvZ 1.5 (v2.85): the boss fights
            PvzpDrawString(g, "BOSS FIGHTS", 400, 140, FONT_HOUSEOFTERROR28, aGold, DS_ALIGN_CENTER);
            static const char* kBossNames[kNumBossFights] = { "GIGA-GLADIANTUAR", "FOOTBALL MECH", "BOSS RUSH" };
            static const char* kBossInfo[kNumBossFights] = { "Slams, vases, roars and zombie hands. The middle is roof!",
                "Charges, footballs and his team. 40 seconds to get ready!",
                "Gladiantuar, Football Mech, Giga Poseidon, Squid Mech in a row!" };
            static const int kBossTypes[kNumBossFights] = { CHALLENGE_GLADIANTUAR, CHALLENGE_FOOTBALL_MECH, CHALLENGE_GLADIANTUAR };
            for (int i = 0; i < kNumBossFights; i++)
            {
                Rect aRect = JurassicLevelButton(i);
                DrawWoodButton(g, aRect, Over(aRect));
                DrawChallengeIcon(g, kBossTypes[i], aRect.mX + 4, aRect.mY - 1);
                PvzpDrawString(g, kBossNames[i], aRect.mX + 66, aRect.mY + 22, FONT_HOUSEOFTERROR20, aCream, DS_ALIGN_LEFT);
                PvzpDrawString(g, kBossInfo[i], aRect.mX + 66, aRect.mY + 42, FONT_BRIANNETOD12, Color(255, 235, 190), DS_ALIGN_LEFT);
            }
        }
        else if (mPage == PAGE_HOLIDAY)
        {
            // PvZ 1.5 (v2.23): the holiday specials, each open once played in its month
            PvzpDrawString(g, "HOLIDAY SPECIALS", 400, 140, FONT_HOUSEOFTERROR28, aGold, DS_ALIGN_CENTER);
            for (int i = 0; i < kNumHolidays; i++)
            {
                const HolidayDef& aDef = kHolidays[i];
                Rect aRect = JurassicLevelButton(i);
                bool aOpen = HolidayUnlocked(mApp, i);
                DrawWoodButton(g, aRect, aOpen && Over(aRect));
                DrawChallengeIcon(g, aDef.mType, aRect.mX + 4, aRect.mY - 1);
                Color aText = aOpen ? aCream : Color(150, 140, 120);
                PvzpDrawString(g, aDef.mName, aRect.mX + 66, aRect.mY + 22, FONT_HOUSEOFTERROR20, aText, DS_ALIGN_LEFT);
                PvzpDrawString(g, aDef.mInfo, aRect.mX + 66, aRect.mY + 42, FONT_BRIANNETOD12,
                    aOpen ? Color(255, 235, 190) : Color(170, 160, 140), DS_ALIGN_LEFT);
                PvzpDrawString(g, aOpen ? aDef.mMonthName : "LOCKED", aRect.mX + aRect.mWidth - 14, aRect.mY + 22, FONT_BRIANNETOD16,
                    aOpen ? Color(190, 225, 255) : Color(200, 120, 100), DS_ALIGN_RIGHT);
                if (!aOpen)
                {
                    std::string aMonth = aDef.mMonthName;   // "OCTOBER" -> "October"
                    for (size_t c = 1; c < aMonth.size(); c++)
                        aMonth[c] = static_cast<char>(std::tolower(static_cast<unsigned char>(aMonth[c])));
                    std::string aWhen = std::format("Play in {} to open", aMonth);
                    PvzpDrawString(g, aWhen, aRect.mX + aRect.mWidth - 14, aRect.mY + 42, FONT_BRIANNETOD12, Color(190, 225, 255), DS_ALIGN_RIGHT);
                    g->SetColor(Color(0, 0, 0, 100));
                    g->FillRect(aRect);
                }
            }            PvzpDrawString(g, "Play the game during a holiday to open its special for good.", 400, 448, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
        }
        else if (mPage == PAGE_GREAT_WALL)
        {
            int aBeatenCount = GreatWallBeaten(mApp);
            for (int i = 0; i < NUM_GREAT_WALL_LEVELS; i++)
            {
                Rect aRect = JurassicLevelButton(i);
                bool aOpen = i <= aBeatenCount;
                DrawWoodButton(g, aRect, aOpen && Over(aRect));
                if (!aOpen)
                {
                    g->SetColor(Color(0, 0, 0, 120));
                    g->FillRect(aRect);
                }
                Color aText = aOpen ? aCream : Color(150, 140, 120);
                PvzpDrawString(g, std::format("LEVEL {}: {}", i + 1, kGreatWallNames[i]), aRect.mX + 14, aRect.mY + 22, FONT_HOUSEOFTERROR20, aText, DS_ALIGN_LEFT);
                PvzpDrawString(g, aOpen ? kGreatWallInfo[i] : std::format("Beat level {} to open", i).c_str(), aRect.mX + 14, aRect.mY + 42, FONT_BRIANNETOD12,
                    aOpen ? Color(255, 235, 190) : Color(170, 160, 140), DS_ALIGN_LEFT);
                if (i < aBeatenCount)
                    PvzpDrawString(g, "BEATEN!", aRect.mX + aRect.mWidth - 14, aRect.mY + 22, FONT_BRIANNETOD16, Color(140, 255, 120), DS_ALIGN_RIGHT);
                else if (!aOpen)
                    PvzpDrawString(g, "LOCKED", aRect.mX + aRect.mWidth - 14, aRect.mY + 22, FONT_BRIANNETOD16, Color(200, 120, 100), DS_ALIGN_RIGHT);
                if (kGreatWallReward[i][0] != 0)
                    PvzpDrawString(g, std::format("Reward: {}", kGreatWallReward[i]), aRect.mX + aRect.mWidth - 14, aRect.mY + 42, FONT_BRIANNETOD12,
                        Color(255, 215, 90), DS_ALIGN_RIGHT);
            }
            PvzpDrawString(g, "Flat stone: every plant needs a Flower Pot.", 400, 448, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
        }
        else if (mPage == PAGE_FOREST)
        {
            int aBeatenCount = ForestLevelsBeaten(mApp->mPlayerInfo);
            for (int i = 0; i < NUM_FOREST_LEVELS; i++)
            {
                Rect aRect = JurassicLevelButton(i);
                bool aOpen = i <= aBeatenCount;
                DrawWoodButton(g, aRect, aOpen && Over(aRect));
                if (!aOpen)
                {
                    g->SetColor(Color(0, 0, 0, 120));
                    g->FillRect(aRect);
                }
                Color aText = aOpen ? aCream : Color(150, 140, 120);
                PvzpDrawString(g, std::format("LEVEL {}: {}", i + 1, kForestNames[i]), aRect.mX + 14, aRect.mY + 22, FONT_HOUSEOFTERROR20, aText, DS_ALIGN_LEFT);
                PvzpDrawString(g, aOpen ? kForestInfo[i] : std::format("Beat level {} to open", i).c_str(), aRect.mX + 14, aRect.mY + 42, FONT_BRIANNETOD12,
                    aOpen ? Color(255, 235, 190) : Color(170, 160, 140), DS_ALIGN_LEFT);
                if (i < aBeatenCount)
                    PvzpDrawString(g, "BEATEN!", aRect.mX + aRect.mWidth - 14, aRect.mY + 22, FONT_BRIANNETOD16, Color(140, 255, 120), DS_ALIGN_RIGHT);
                else if (!aOpen)
                    PvzpDrawString(g, "LOCKED", aRect.mX + aRect.mWidth - 14, aRect.mY + 22, FONT_BRIANNETOD16, Color(200, 120, 100), DS_ALIGN_RIGHT);
                if (kForestReward[i][0] != 0)
                    PvzpDrawString(g, std::format("Reward: {}", kForestReward[i]), aRect.mX + aRect.mWidth - 14, aRect.mY + 42, FONT_BRIANNETOD12,
                        Color(255, 215, 90), DS_ALIGN_RIGHT);
            }
            PvzpDrawString(g, "Bushes hide zombies from plants. Explosions burn bushes away.", 400, 448, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
        }
        else if (mPage == PAGE_MOON || mPage == PAGE_DAVE)
        {
            // v4.65: 10 levels, so the list scrolls like the DEEP SEA tab's (v5.10: Abandoned Dave has 10 too)
            bool aDave = mPage == PAGE_DAVE;
            int aBeatenCount = aDave ? DaveLevelsBeaten(mApp->mPlayerInfo) : MoonLevelsBeaten(mApp->mPlayerInfo);
            Graphics aG(*g);
            Rect aView = DeepViewRect();
            aG.ClipRect(aView.mX, aView.mY, aView.mWidth, aView.mHeight);
            bool aInView = aView.Contains(mMouseX, mMouseY);
            for (int i = 0; i < NUM_MOON_LEVELS; i++)
            {
                Rect aRect = MoonButton(i);
                if (aRect.mY + aRect.mHeight < aView.mY || aRect.mY > aView.mY + aView.mHeight)
                    continue;
                bool aOpen = i <= aBeatenCount;
                DrawWoodButton(&aG, aRect, aOpen && Over(aRect) && aInView);
                if (!aOpen)
                {
                    aG.SetColor(Color(0, 0, 0, 120));
                    aG.FillRect(aRect);
                }
                Color aText = aOpen ? aCream : Color(150, 140, 120);
                PvzpDrawString(&aG, std::format("LEVEL {}: {}", i + 1, aDave ? AbandonedDave_Def(i + 1).mName : kMoonNames[i]), aRect.mX + 14, aRect.mY + 22, FONT_HOUSEOFTERROR20, aText, DS_ALIGN_LEFT);
                PvzpDrawString(&aG, aOpen ? (aDave ? AbandonedDave_Def(i + 1).mInfo : kMoonInfo[i]) : std::format("Beat level {} to open", i).c_str(), aRect.mX + 14, aRect.mY + 42, FONT_BRIANNETOD12,
                    aOpen ? Color(255, 235, 190) : Color(170, 160, 140), DS_ALIGN_LEFT);
                if (i < aBeatenCount)
                    PvzpDrawString(&aG, "BEATEN!", aRect.mX + aRect.mWidth - 14, aRect.mY + 22, FONT_BRIANNETOD16, Color(140, 255, 120), DS_ALIGN_RIGHT);
                else if (!aOpen)
                    PvzpDrawString(&aG, "LOCKED", aRect.mX + aRect.mWidth - 14, aRect.mY + 22, FONT_BRIANNETOD16, Color(200, 120, 100), DS_ALIGN_RIGHT);
                if (!aDave && kMoonReward[i][0] != 0)
                    PvzpDrawString(&aG, std::format("Reward: {}", kMoonReward[i]), aRect.mX + aRect.mWidth - 14, aRect.mY + 42, FONT_BRIANNETOD12,
                        Color(255, 215, 90), DS_ALIGN_RIGHT);
            }
            PvzpDrawString(&aG, aDave ? "Crazy Dave left this place a long time ago..." : "The blood moon turns zombies red and fast for 5 seconds!", 400, 150 + NUM_MOON_LEVELS * 56 + 18 - mMoonScroll, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
            Rect aBar = DeepBarRect();
            g->SetColor(Color(20, 25, 20, 200));
            g->FillRect(aBar);
            int aThumbH = aBar.mHeight * aView.mHeight / (aView.mHeight + kMoonMaxScroll);
            int aThumbY = aBar.mY + (aBar.mHeight - aThumbH) * mMoonScroll / kMoonMaxScroll;
            g->SetColor(Over(aBar) ? (aDave ? Color(190, 220, 120) : Color(255, 150, 130)) : (aDave ? Color(140, 170, 80) : Color(210, 90, 80)));
            g->FillRect(aBar.mX + 1, aThumbY, aBar.mWidth - 2, aThumbH);
            if (mMoonScroll == 0)
            {
                int aPulse = static_cast<int>(120 + 100 * std::sin(mApp->mUpdateCount * 0.08));
                PvzpDrawString(g, "v", aBar.mX + aBar.mWidth / 2, aBar.mY + aBar.mHeight - 6, FONT_BRIANNETOD16, Color(255, 210, 200, std::clamp(aPulse, 0, 255)), DS_ALIGN_CENTER);
            }
        }
        else if (mPage == PAGE_DEEP_SEA)
        {
            // v3.09: the Deep Sea levels; v3.54: scrolled down, the Deep Dark Sea under them
            mDeepScroll = std::clamp(mDeepScroll, 0, DeepMaxScroll());
            Graphics aG(*g);
            Rect aView = DeepViewRect();
            aG.ClipRect(aView.mX, aView.mY, aView.mWidth, aView.mHeight);
            bool aDarkOpen = DeepDarkOpen(mApp);
            int aNumButtons = aDarkOpen ? NUM_DEEP_SEA_LEVELS * 2 : NUM_DEEP_SEA_LEVELS;
            for (int b = 0; b < aNumButtons; b++)
            {
                bool aDark = b >= NUM_DEEP_SEA_LEVELS;
                int i = b % NUM_DEEP_SEA_LEVELS;
                int aBeatenCount = aDark ? DeepDarkBeaten(mApp) : DeepSeaLevelsBeaten(mApp);
                Rect aRect = DeepSeaButton(b);
                if (aRect.mY + aRect.mHeight < aView.mY || aRect.mY > aView.mY + aView.mHeight)
                    continue;
                bool aOpen = i <= aBeatenCount;
                bool aHover = aOpen && Over(aRect) && aView.Contains(mMouseX, mMouseY);
                DrawWoodButton(&aG, aRect, aHover);
                if (aDark)
                {
                    aG.SetColor(Color(10, 0, 40, aHover ? 90 : 140));   // the night sea: a dark blue wash over the wood
                    aG.FillRect(aRect);
                }
                if (!aOpen)
                {
                    aG.SetColor(Color(0, 0, 0, 120));
                    aG.FillRect(aRect);
                }
                Color aText = aOpen ? (aDark ? Color(215, 200, 255) : aCream) : Color(150, 140, 120);
                PvzpDrawString(&aG, std::format("LEVEL {}: {}", i + 1 + (aDark ? NUM_DEEP_SEA_LEVELS : 0), kDeepSeaNames[i]), aRect.mX + 14, aRect.mY + 22, FONT_HOUSEOFTERROR20, aText, DS_ALIGN_LEFT);
                PvzpDrawString(&aG, aOpen ? (aDark ? std::string("At night. ") + (i == 0 ? "Volleyball Zombies (sea Football Zombies) swim in too." : i == 1 ? "Swan Tube Zombies rush you once their swan pops." : i == 2 ? "Lifeguard Zombies boost everyone and hand out swans." : i == 3 ? "Fisherman Zombies reel your plants off their Lily Pads." : "Boss fight: the Squid Mech raises zombies and stuns your plants.") : std::string(kDeepSeaInfo[i])) : std::format("Beat level {} to open", i), aRect.mX + 14, aRect.mY + 42, FONT_BRIANNETOD12,
                    aOpen ? (aDark ? Color(180, 170, 240) : Color(190, 225, 255)) : Color(170, 160, 140), DS_ALIGN_LEFT);
                if (i < aBeatenCount)
                    PvzpDrawString(&aG, "BEATEN!", aRect.mX + aRect.mWidth - 14, aRect.mY + 22, FONT_BRIANNETOD16, Color(140, 255, 120), DS_ALIGN_RIGHT);
                else if (!aOpen)
                    PvzpDrawString(&aG, "LOCKED", aRect.mX + aRect.mWidth - 14, aRect.mY + 22, FONT_BRIANNETOD16, Color(200, 120, 100), DS_ALIGN_RIGHT);
            }
            if (aDarkOpen)
            {
                // v3.76 (Bubba): Deep Dark Sea Endless, under level 10, with its leaderboard
                Rect aRect = DeepSeaButton(NUM_DEEP_SEA_LEVELS * 2);
                Rect aBoard = DarkEndlessBoardRect();
                bool aInView = aView.Contains(mMouseX, mMouseY);
                bool aHover = Over(aRect) && aInView && !Over(aBoard);
                DrawWoodButton(&aG, aRect, aHover);
                aG.SetColor(Color(25, 0, 60, aHover ? 90 : 150));
                aG.FillRect(aRect);
                PvzpDrawString(&aG, "DEEP DARK SEA ENDLESS", aRect.mX + 14, aRect.mY + 22, FONT_HOUSEOFTERROR20, Color(225, 205, 255), DS_ALIGN_LEFT);
                uint32_t aBest = mApp->mPlayerInfo ? mApp->mPlayerInfo->mChallengeRecords[DEEP_DARK_ENDLESS_RECORD] : 0;
                PvzpDrawString(&aG, std::format("Round after round on the night sea. Best: {} flags", aBest), aRect.mX + 14, aRect.mY + 42, FONT_BRIANNETOD12, Color(180, 170, 240), DS_ALIGN_LEFT);
                bool aBoardHover = Over(aBoard) && aInView;
                aG.SetColor(aBoardHover ? Color(170, 130, 60) : Color(125, 90, 40));
                aG.FillRect(aBoard);
                aG.SetColor(Color(50, 30, 10));
                aG.DrawRect(aBoard.mX, aBoard.mY, aBoard.mWidth - 1, aBoard.mHeight - 1);
                PvzpDrawString(&aG, "LEADERBOARD", aBoard.mX + aBoard.mWidth / 2, aBoard.mY + 22, FONT_BRIANNETOD12, Color(255, 240, 150), DS_ALIGN_CENTER);
            }
            PvzpDrawString(&aG, "Every lane is water. Aquatic plants thrive, the rest are slower.", 400, 448 - mDeepScroll, FONT_BRIANNETOD12, Color(190, 225, 255), DS_ALIGN_CENTER);
            if (aDarkOpen)
            {
                int aTop = kDeepDarkTop - mDeepScroll;
                PvzpDrawString(&aG, "DEEP DARK SEA", 400, aTop + 24, FONT_HOUSEOFTERROR28, Color(190, 150, 255), DS_ALIGN_CENTER);
                PvzpDrawString(&aG, "The same five levels, at night. No sun falls from the sky.", 400, aTop + 40, FONT_BRIANNETOD12, Color(180, 170, 240), DS_ALIGN_CENTER);
                // the scroll bar
                Rect aBar = DeepBarRect();
                g->SetColor(Color(20, 25, 20, 200));
                g->FillRect(aBar);
                int aMax = std::max(1, DeepMaxScroll());
                int aThumbH = aBar.mHeight * aView.mHeight / (aView.mHeight + aMax);
                int aThumbY = aBar.mY + (aBar.mHeight - aThumbH) * mDeepScroll / aMax;
                g->SetColor(Over(aBar) ? Color(200, 170, 255) : Color(150, 120, 220));
                g->FillRect(aBar.mX + 1, aThumbY, aBar.mWidth - 2, aThumbH);
                if (mDeepScroll == 0)
                {
                    int aPulse = static_cast<int>(120 + 100 * std::sin(mApp->mUpdateCount * 0.08));
                    PvzpDrawString(g, "v", aBar.mX + aBar.mWidth / 2, aBar.mY + aBar.mHeight - 6, FONT_BRIANNETOD16, Color(220, 200, 255, std::clamp(aPulse, 0, 255)), DS_ALIGN_CENTER);
                }
            }
        }
        else if (mPage == PAGE_JURASSIC)
        {
            int aBeatenCount = Cheats_JurassicBeaten(mApp);
            for (int i = 0; i < NUM_JURASSIC_LEVELS; i++)
            {
                Rect aRect = JurassicLevelButton(i);
                bool aOpen = i <= aBeatenCount;
                DrawWoodButton(g, aRect, aOpen && Over(aRect));
                if (!aOpen)
                {
                    g->SetColor(Color(0, 0, 0, 120));
                    g->FillRect(aRect);
                }
                Color aText = aOpen ? aCream : Color(150, 140, 120);
                PvzpDrawString(g, std::format("LEVEL {}: {}", i + 1, kJurassicNames[i]), aRect.mX + 14, aRect.mY + 22, FONT_HOUSEOFTERROR20, aText, DS_ALIGN_LEFT);
                PvzpDrawString(g, aOpen ? kJurassicInfo[i] : std::format("Beat level {} to open", i).c_str(), aRect.mX + 14, aRect.mY + 42, FONT_BRIANNETOD12,
                    aOpen ? Color(255, 235, 190) : Color(170, 160, 140), DS_ALIGN_LEFT);
                if (i < aBeatenCount)
                    PvzpDrawString(g, "BEATEN!", aRect.mX + aRect.mWidth - 14, aRect.mY + 22, FONT_BRIANNETOD16, Color(140, 255, 120), DS_ALIGN_RIGHT);
                else if (!aOpen)
                    PvzpDrawString(g, "LOCKED", aRect.mX + aRect.mWidth - 14, aRect.mY + 22, FONT_BRIANNETOD16, Color(200, 120, 100), DS_ALIGN_RIGHT);
                PvzpDrawString(g, std::format("Reward: {}", kJurassicReward[i]), aRect.mX + aRect.mWidth - 14, aRect.mY + 42, FONT_BRIANNETOD12,
                    Color(255, 215, 90), DS_ALIGN_RIGHT);
            }
            PvzpDrawString(g, "For the full challenge, play Dino Marsh in CHALLENGES.", 400, 448, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
        }
        else if (mPage == PAGE_EXTRA)
        {
            for (int i = 0; i < kNumExtraLevels; i++)
            {
                Rect aRect = ExtraLevelButton(i);
                int aBeatenCount = ExtraLevelsBeaten(mApp);
                bool aOpen = i <= aBeatenCount;
                bool aBeaten = i < aBeatenCount;
                const ExtraLevelDef& aDef = gExtraLevels[i];
                DrawWoodButton(g, aRect, aOpen && Over(aRect));
                if (!aOpen)
                {
                    g->SetColor(Color(0, 0, 0, 120));
                    g->FillRect(aRect);
                }
                Color aText = aOpen ? aCream : Color(150, 140, 120);
                PvzpDrawString(g, std::format("SKY {}: {}", i + 1, aDef.mName), aRect.mX + 14, aRect.mY + 24, FONT_HOUSEOFTERROR20, aText, DS_ALIGN_LEFT);
                PvzpDrawString(g, aOpen ? aDef.mInfo : std::format("Beat Sky {} to open", i).c_str(), aRect.mX + 14, aRect.mY + 44, FONT_BRIANNETOD12,
                    aOpen ? Color(255, 235, 190) : Color(170, 160, 140), DS_ALIGN_LEFT);
                if (aBeaten)
                    PvzpDrawString(g, "BEATEN!", aRect.mX + aRect.mWidth - 14, aRect.mY + 24, FONT_BRIANNETOD16, Color(140, 255, 120), DS_ALIGN_RIGHT);
                else if (!aOpen)
                    PvzpDrawString(g, "LOCKED", aRect.mX + aRect.mWidth - 14, aRect.mY + 24, FONT_BRIANNETOD16, Color(200, 120, 100), DS_ALIGN_RIGHT);
                if (i == 3)
                    PvzpDrawString(g, "Reward: SKY POT", aRect.mX + aRect.mWidth - 14, aRect.mY + 44, FONT_BRIANNETOD12, aGold, DS_ALIGN_RIGHT);
                if (i == 2)
                    PvzpDrawString(g, "Reward: MOON BEAN", aRect.mX + aRect.mWidth - 14, aRect.mY + 44, FONT_BRIANNETOD12, aGold, DS_ALIGN_RIGHT);
                if (i == 1)
                    PvzpDrawString(g, "Reward: SPINAPPLE", aRect.mX + aRect.mWidth - 14, aRect.mY + 44, FONT_BRIANNETOD12, aGold, DS_ALIGN_RIGHT);
                if (i == 0)
                    PvzpDrawString(g, "Reward: SKYSHOOTER", aRect.mX + aRect.mWidth - 14, aRect.mY + 44, FONT_BRIANNETOD12, aGold, DS_ALIGN_RIGHT);
            }
        }
        else if (mPage == PAGE_CHALLENGES)
        {
            PvzpDrawString(g, "CHALLENGES", 400, 140, FONT_HOUSEOFTERROR28, aGold, DS_ALIGN_CENTER);
            const char* aInfo[kNumChallenges][3] = {
                { "Your shots hit", "your own plants", "in the way." },
                { "Every wave", "attacks at once.", "" },
                { "Hypno plants", "attack! Drain", "their health." },
                { "All plants sleep.", "Only Coffee", "wakes them." },
                { "Every zombie", "has double", "health." },
                { "Every plant", "costs double", "the sun." },
                { "1 attacker,", "1 sun maker,", "1 instant/support." },
                { "Protect the", "Puff-shrooms in", "column 6!" },
                { "Every plant sends", "a zombie worth", "the same sun." },
                { "Defend the", "airship from", "jetpack zombies!" },
                { "Dinosaurs show", "up and help", "the zombies!" },
                { "Only column 1", "can be planted.", "The rest is road!" },   // v2.83
                { "Dr. Zomboss AND", "the Giga-Gladiantuar", "at the same time!" },   // v2.85
                { "Get ready, then", "only Gargantuars", "come to eat!" },   // v2.92
                { "Only football", "zombies take", "the field!" },   // v2.99
                { "Every lane is", "water! Aquatic", "plants thrive." },   // v3.09
                { "Just chess!", "Plants against", "the zombies." },   // v3.18
            };
            // arrow to the next page of challenges
            {
                Rect aArrow = PageArrowRect();
                DrawWoodButton(g, aArrow, Over(aArrow));
                bool aLeft = mChallengePage == NumChallengePages() - 1;
                int aCX = aArrow.mX + aArrow.mWidth / 2, aCY = aArrow.mY + aArrow.mHeight / 2;
                g->SetColor(Color(255, 225, 80));
                for (int i = 0; i <= 8; i++)
                {
                    int aHalf = 8 - i;
                    g->FillRect(aLeft ? aCX + 5 - i : aCX - 5 + i, aCY - aHalf, 1, aHalf * 2 + 1);
                }
                g->FillRect(aLeft ? aCX + 5 : aCX - 13, aCY - 3, 9, 7);
                PvzpDrawString(g, std::format("{}/{}", mChallengePage + 1, NumChallengePages()), aArrow.mX - 8, aArrow.mY + 21, FONT_BRIANNETOD16, aCream, DS_ALIGN_RIGHT);
            }
            for (int i = mChallengePage * kCardsPerPage; i < std::min(kNumChallenges, (mChallengePage + 1) * kCardsPerPage); i++)
            {
                Rect aRect = ChallengeButton(i % kCardsPerPage);
                DrawWoodButton(g, aRect, Over(aRect));
                PvzpDrawString(g, ChallengeName(CardType(i)), aRect.mX + aRect.mWidth / 2, aRect.mY + 20, FONT_HOUSEOFTERROR16, aCream, DS_ALIGN_CENTER);
                DrawChallengeIcon(g, CardType(i), aRect.mX + 4, aRect.mY + 28);
                for (int aLine = 0; aLine < 3; aLine++)
                    PvzpDrawString(g, aInfo[i][aLine], aRect.mX + 60 + (aRect.mWidth - 62) / 2, aRect.mY + 44 + aLine * 15, FONT_BRIANNETOD12, Color(255, 235, 190), DS_ALIGN_CENTER);
                if (CardType(i) == CHALLENGE_HOLIDAY_BLIZZARD && !HolidayBlizzardUnlocked(mApp))
                {
                    g->SetColor(Color(0, 0, 0, 160));   // PvZ 1.5: locked until played in December
                    g->FillRect(aRect);
                    PvzpDrawString(g, "PLAY IN DECEMBER", aRect.mX + aRect.mWidth / 2, aRect.mY + 56, FONT_BRIANNETOD16, Color(190, 225, 255), DS_ALIGN_CENTER);
                }
            }
            PvzpDrawString(g, mChallengePage == 0 ? "No lawnmowers in challenges. You pick the level next." : "Sky City and Dino Marsh are their own levels. Beat Sky City to unlock the Sky map in Sandbox.",
                400, 452, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
        }
        else
        {
            PvzpDrawString(g, std::format("{}: PICK A LEVEL", ChallengeName(mPickedChallenge)), 400, 136, FONT_HOUSEOFTERROR20, aGold, DS_ALIGN_CENTER);
            for (int i = 0; i < 10; i++)
            {
                Rect aRect = WorldLevelButton(i);
                bool aLocked = WorldLevelLocked(i);
                DrawWoodButton(g, aRect, Over(aRect) && !aLocked);
                Color aText = aLocked ? Color(120, 100, 80) : (i < 5 ? Color(190, 230, 255) : Color(200, 240, 170));
                PvzpDrawString(g, i < 5 ? "SKY" : "DINO", aRect.mX + aRect.mWidth / 2, aRect.mY + 18, FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
                PvzpDrawString(g, std::format("{}", i % 5 + 1), aRect.mX + aRect.mWidth / 2, aRect.mY + 37, FONT_BRIANNETOD16, aText, DS_ALIGN_CENTER);
                if (aLocked)
                {
                    g->SetColor(Color(0, 0, 0, 140));
                    g->FillRect(aRect);
                }
            }
            PvzpDrawString(g, "EXTRA LEVELS (open them in EXTRA LEVELS first)", 400, 405, FONT_BRIANNETOD12, Color(255, 235, 190), DS_ALIGN_CENTER);
            for (int aLevel = 0; aLevel < 50; aLevel++)
            {
                Rect aRect = LevelButton(aLevel);
                bool aLocked = ChallengeLevelLocked(mPickedChallenge, aLevel + 1);
                DrawWoodButton(g, aRect, Over(aRect) && !aLocked);
                PvzpDrawString(g, std::format("{}-{}", aLevel / 10 + 1, aLevel % 10 + 1), aRect.mX + aRect.mWidth / 2, aRect.mY + 28, FONT_BRIANNETOD16, aLocked ? Color(120, 100, 80) : aCream, DS_ALIGN_CENTER);
                if (aLocked)
                {
                    g->SetColor(Color(0, 0, 0, 140));
                    g->FillRect(aRect);
                }
            }
            if (mPickedChallenge == CHALLENGE_SLEEP_DEPRIVED)
                PvzpDrawString(g, "Night and Fog levels are locked.", 400, 156, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
            else if (mPickedChallenge == CHALLENGE_REBELLION)
                PvzpDrawString(g, "Mini-game levels and Dr. Zomboss are locked.", 400, 156, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
            else if (mPickedChallenge == CHALLENGE_BORDERLINE)
                PvzpDrawString(g, "Mini-game levels and Sky levels are locked.", 400, 156, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
            else if (mPickedChallenge == CHALLENGE_ENDANGERED || mPickedChallenge == CHALLENGE_MIRROR)
                PvzpDrawString(g, "Mini-game levels are locked.", 400, 156, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
            else if (mPickedChallenge == CHALLENGE_GOOD_CHOICE)
                PvzpDrawString(g, "Mini-game and conveyor-belt levels are locked.", 400, 156, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
        }

        Rect aBack = BackRect();
        DrawWoodButton(g, aBack, Over(aBack));
        PvzpDrawString(g, "BACK", aBack.mX + aBack.mWidth / 2, aBack.mY + 33, FONT_HOUSEOFTERROR20, aCream, DS_ALIGN_CENTER);
        if (Leaderboard_IsOpen())
            Leaderboard_Draw(g, mApp, mMouseX, mMouseY);   // v3.76: Deep Dark Sea Endless's leaderboard
    }

    void MouseMove(int x, int y) override
    {
        mMouseX = x;
        mMouseY = y;
        MarkDirty();
    }

    void GoBack()
    {
        mApp->PlaySample(SOUND_TAP);
        if (mPage == PAGE_MAIN)
            Cheats_CloseMoreMenu(mApp);
        else
        {
            mPage = mPage == PAGE_LEVELS ? PAGE_CHALLENGES : mPage == PAGE_MAP_PRESET ? PAGE_MAP_EDIT : IsMapListPage(mPage) ? PAGE_CUSTOM : PAGE_MAIN;
            MarkDirty();
        }
    }

    void MouseDown(int x, int y, int theClickCount) override
    {
        mMouseX = x;
        mMouseY = y;
        if (theClickCount < 0)
            return;
        if (Leaderboard_IsOpen())
        {
            Leaderboard_Click(mApp, x, y);   // v3.76: the panel takes every click while it's open
            MarkDirty();
            return;
        }

        if (mPage == PAGE_MAIN ? MainMenu_MoreRect(MORE_BACK).Contains(x, y) : BackRect().Contains(x, y))
        {
            GoBack();
            return;
        }

        if (mPage == PAGE_MAIN)
        {
            for (int i = MENU_OPTIONS; i <= MENU_QUIT + 1; i++)   // v5.29: Options, Help, Quit and the player's name, like on the main menu
            {
                if (!(i > MENU_QUIT ? MainMenu_NameRect() : MainMenu_Rect(i)).Contains(x, y))
                    continue;
                GameSelector* aSelector = mApp->mGameSelector.get();
                Cheats_CloseMoreMenu(mApp);
                aSelector->ClickTopButton(i);
                return;
            }
            int aKind = -1;
            for (int i = 0; i < NUM_MORE_CARDS; i++)
                if (MainMenu_MoreRect(i).Contains(x, y))
                    aKind = kCardKinds[i];
            if (aKind == 0)
            {
                mApp->PlaySample(SOUND_GRAVEBUTTON);
                Cheats_RequestSandbox(mApp);
                Cheats_CloseMoreMenu(mApp);
            }
            else if (aKind == 1)
            {
                mApp->PlaySample(SOUND_TAP);
                mPage = PAGE_CHALLENGES;
            }
            else if (aKind == 2)
            {
                mApp->PlaySample(SOUND_TAP);
                mPage = TabPage(FirstOpenTab());
            }
            else if (aKind == 3)
            {
                mApp->PlaySample(SOUND_TAP);
                mPage = PAGE_CUSTOM;
            }
            else if (aKind == 4)
            {
                mApp->PlaySample(SOUND_TAP);
                mPage = PAGE_HOLIDAY;
            }
            else if (aKind == 5)   // v2.48
            {
                mApp->PlaySample(SOUND_TAP);
                Street_Open(mApp);
            }
            else if (aKind == 6)   // v2.85
            {
                mApp->PlaySample(SOUND_TAP);
                mPage = PAGE_BOSS;
            }
            else if (aKind == 7)   // v3.93 (Bubba): the Zombie Lab has its own button (v3.94: a page with the level and its endless)
            {
                mApp->PlaySample(SOUND_TAP);
                mPage = PAGE_ZOMBIE_LAB;
            }
            else if (aKind == 8)   // v4.13 (Bubba): AUTO, levels that play themselves
            {
                mApp->PlaySample(SOUND_TAP);
                mPage = PAGE_AUTO;
            }
        }
        else if (mPage == PAGE_CUSTOM)
        {
            for (int i = 0; i < 2; i++)
            {
                if (!CustomButton(i).Contains(x, y))
                    continue;
                mApp->PlaySample(SOUND_TAP);
                OpenMapList(i == 0 ? PAGE_MAP_EDIT : PAGE_MAP_PLAY);
            }
        }
        else if (IsMapListPage(mPage))
        {
            bool aEdit = mPage == PAGE_MAP_EDIT;
            int aCount = static_cast<int>(mMaps.size());
            if (aEdit && NewMapRect().Contains(x, y))
            {
                mApp->PlaySample(SOUND_TAP);
                mPage = PAGE_MAP_PRESET;   // v2.36: pick what it starts from
                MarkDirty();
                return;
            }
            if (mMapScroll > 0 && MapPrevRect().Contains(x, y))
            {
                mApp->PlaySample(SOUND_TAP);
                mMapScroll = std::max(0, mMapScroll - ListRows());
            }
            else if (mMapScroll + ListRows() < aCount && MapNextRect().Contains(x, y))
            {
                mApp->PlaySample(SOUND_TAP);
                mMapScroll += ListRows();
            }
            for (int i = 0; i < ListRows(); i++)
            {
                int aIndex = mMapScroll + i;
                if (aIndex >= aCount)
                    break;
                std::string aName = mMaps[aIndex];
                if (ListDelete(i).Contains(x, y))
                {
                    if (mApp->LawnMessageBox(20104, "DELETE MAP?", std::format("Are you sure you want to delete \"{}\"? It can't be brought back.", aName).c_str(), "Delete", "Cancel", 2) != 1000)
                        return;
                    CustomMaps_Delete(aName);
                    mApp->PlaySample(SOUND_TAP);
                    OpenMapList(mPage);
                    mMapScroll = std::min(mMapScroll, std::max(0, static_cast<int>(mMaps.size()) - 1) / ListRows() * ListRows());
                    MarkDirty();
                    return;
                }
                if (!ListRow(i).Contains(x, y))
                    continue;
                if (aEdit)
                {
                    CustomMap aMap;
                    if (!CustomMaps_Load(aName, aMap))
                    {
                        mApp->PlaySample(SOUND_BUZZER);
                        return;
                    }
                    mApp->PlaySample(SOUND_GRAVEBUTTON);
                    RequestMapEditor(mApp, aMap);
                }
                else
                {
                    CustomMap aChessMap;   // v3.19: a CHESS map opens the Chess screen over this menu instead of a lawn
                    if (CustomMaps_Load(aName, aChessMap) && CustomMaps_IsChessMap(aChessMap))
                    {
                        mApp->PlaySample(SOUND_GRAVEBUTTON);
                        Chess_Open(mApp, aChessMap.mChess.data(), aChessMap.mName);
                        return;
                    }
                    if (!PlayCustomMap(mApp, aName))
                    {
                        mApp->PlaySample(SOUND_BUZZER);
                        return;
                    }
                    mApp->PlaySample(SOUND_GRAVEBUTTON);
                }
                Cheats_CloseMoreMenu(mApp);
                return;
            }
        }
        else if (mPage == PAGE_MAP_PRESET)
        {
            // v2.36: a blank map, the Snowy Roof, or a copy of an Adventure level
            CustomMap aMap = CustomMaps_NewMap();
            int aLevel = 0;
            for (int i = 0; i < 50; i++)
                if (LevelButton(i).Contains(x, y))
                    aLevel = i + 1;
            if (PresetBlankRect().Contains(x, y))
                aMap.mName = FreeMapName("My Map");
            else if (PresetSnowRect().Contains(x, y))
            {
                for (std::vector<int>& aTile : aMap.mTiles)
                    aTile.clear();                       // the roof picture, not dirt
                aMap.mLawn = 9;                          // SANDBOX_SNOW_ROOF_MAP (declared further down)
                aMap.mWeather = WEATHER_SNOW;
                aMap.mSkySun = false;                    // a snowy night
                aMap.mName = FreeMapName("Snowy Roof");
            }
            else if (aLevel > 0)
            {
                for (std::vector<int>& aTile : aMap.mTiles)
                    aTile.clear();                       // the level's own lawn
                int aWorld = (aLevel - 1) / 10;
                aMap.mLawn = aLevel >= 50 ? 5 : aWorld;
                aMap.mSun = 50;
                aMap.mSkySun = aLevel < 50 && (aWorld == 0 || aWorld == 2 || aWorld == 4);   // no sun falls at night
                aMap.mWaves.clear();                     // filled in from the level once the editor is up
                if (aLevel % 10 == 0)                    // the x-10 levels are conveyor belts
                {
                    static const std::vector<int> kBelts[5] = {
                        { SEED_PEASHOOTER, SEED_CHERRYBOMB, SEED_WALLNUT, SEED_REPEATER, SEED_POTATOMINE, SEED_SNOWPEA, SEED_CHOMPER },
                        { SEED_PUFFSHROOM, SEED_FUMESHROOM, SEED_SCAREDYSHROOM, SEED_HYPNOSHROOM, SEED_ICESHROOM, SEED_DOOMSHROOM, SEED_GRAVEBUSTER },
                        { SEED_LILYPAD, SEED_SQUASH, SEED_THREEPEATER, SEED_TANGLEKELP, SEED_JALAPENO, SEED_SPIKEWEED, SEED_TORCHWOOD, SEED_TALLNUT },
                        { SEED_PLANTERN, SEED_CACTUS, SEED_BLOVER, SEED_SPLITPEA, SEED_STARFRUIT, SEED_PUMPKINSHELL, SEED_MAGNETSHROOM, SEED_SEASHROOM },
                        { SEED_FLOWERPOT, SEED_CABBAGEPULT, SEED_KERNELPULT, SEED_MELONPULT, SEED_JALAPENO, SEED_ICESHROOM, SEED_PUMPKINSHELL } };
                    aMap.mConveyor = true;
                    aMap.mBelt = kBelts[std::clamp(aWorld, 0, 4)];
                }
                aMap.mName = FreeMapName(std::format("Level {}-{}", aWorld + 1, (aLevel - 1) % 10 + 1));
                gPresetLevel = aLevel;
            }
            else
                return;
            mApp->PlaySample(SOUND_GRAVEBUTTON);
            RequestMapEditor(mApp, aMap);
            Cheats_CloseMoreMenu(mApp);
            return;
        }
        else if (IsExtraPage(mPage) && ExtraTabAt(x, y) >= 0)
        {
            int aTab = ExtraTabAt(x, y);
            if (!ExtraTabOpen(aTab))
            {
                mApp->PlaySample(SOUND_BUZZER);
                return;
            }
            mApp->PlaySample(SOUND_TAP);
            mPage = TabPage(aTab);
        }
else if (mPage == PAGE_AUTO)
        {
            // v4.13: AUTO, Plants vs Zombies and Football Attack are set levels on the 1-9 day lawn; Auto Chess is the chess screen
            if (JurassicLevelButton(0).Contains(x, y) || JurassicLevelButton(1).Contains(x, y))
            {
                mApp->PlaySample(SOUND_GRAVEBUTTON);
                gChallenge.mPendingType = JurassicLevelButton(0).Contains(x, y) ? CHALLENGE_AUTO_PVZ : CHALLENGE_FOOTBALL_ATTACK;
                gChallenge.mPendingLevel = GARG_FEAST_LEVEL;
                Cheats_CloseMoreMenu(mApp);
                return;
            }
            if (JurassicLevelButton(2).Contains(x, y))
            {
                mApp->PlaySample(SOUND_GRAVEBUTTON);
                Chess_Open(mApp, nullptr, "", true);
                return;
            }
        }
        else if (mPage == PAGE_ZOMBIE_LAB)
        {
            if (LabBoardRect().Contains(x, y))
            {
                mApp->PlaySample(SOUND_BUTTONCLICK);   // v3.94
                Leaderboard_Open(mApp, LB_ZOMBIE_LAB_ENDLESS);
                MarkDirty();
                return;
            }
            if (LabButton(0).Contains(x, y))
            {
                mApp->PlaySample(SOUND_GRAVEBUTTON);   // v3.93: one set level (1-9)
                gChallenge.mPendingType = CHALLENGE_ZOMBIE_LAB;
                gChallenge.mPendingLevel = GARG_FEAST_LEVEL;
                Cheats_CloseMoreMenu(mApp);
                return;
            }
            if (LabButton(3).Contains(x, y))
            {
                mApp->PlaySample(SOUND_GRAVEBUTTON);   // v3.96 (Bubba): the Zombie Maker
                ZombieMaker_Open(mApp);
                return;
            }
            if (LabButton(2).Contains(x, y))
            {
                mApp->PlaySample(SOUND_GRAVEBUTTON);   // v3.95 (Bubba): the Sandbox on the Lab map
                Cheats_RequestSandbox(mApp);
                Cheats_SetSandboxMap(11);
                Cheats_CloseMoreMenu(mApp);
                return;
            }
            if (LabButton(5).Contains(x, y))
            {
                mApp->PlaySample(SOUND_GRAVEBUTTON);   // v4.17 (Bubba): Zombie Purgatory
                gPendingPurgatory = true;
                Cheats_CloseMoreMenu(mApp);
                return;
            }
            if (LabButton(4).Contains(x, y))
            {
                mApp->PlaySample(SOUND_GRAVEBUTTON);   // v4.01 (Bubba): The Gods
                gPendingGods = true;
                Cheats_CloseMoreMenu(mApp);
                return;
            }
            if (LabButton(1).Contains(x, y))
            {
                mApp->PlaySample(SOUND_GRAVEBUTTON);   // v3.94: Zombie Lab Endless
                gPendingLabEndless = true;
                Cheats_CloseMoreMenu(mApp);
                return;
            }
        }
        else if (mPage == PAGE_BOSS)
        {
            // v2.85: the Giga-Gladiantuar is one set level (v2.87: a night lawn with a roof lane, like 2-9)
            if (JurassicLevelButton(0).Contains(x, y))
            {
                mApp->PlaySample(SOUND_GRAVEBUTTON);
                gChallenge.mPendingType = CHALLENGE_GLADIANTUAR;
                gChallenge.mPendingLevel = 19;
                Cheats_CloseMoreMenu(mApp);
                return;
            }
            if (JurassicLevelButton(1).Contains(x, y))
            {
                // v3.46: the Football Mech, one set level (the 1-9 day lawn)
                mApp->PlaySample(SOUND_GRAVEBUTTON);
                gChallenge.mPendingType = CHALLENGE_FOOTBALL_MECH;
                gChallenge.mPendingLevel = GARG_FEAST_LEVEL;
                Cheats_CloseMoreMenu(mApp);
                return;
            }
            if (JurassicLevelButton(2).Contains(x, y))
            {
                // v3.76: Boss Rush, starting with the Giga-Gladiantuar
                mApp->PlaySample(SOUND_GRAVEBUTTON);
                gBossRush = true;
                SetBossRushStage(0, true);
                Cheats_CloseMoreMenu(mApp);
                return;
            }
        }
        else if (mPage == PAGE_HOLIDAY)
        {
            for (int i = 0; i < kNumHolidays; i++)
            {
                if (!JurassicLevelButton(i).Contains(x, y))
                    continue;
                if (!HolidayUnlocked(mApp, i))
                {
                    mApp->PlaySample(SOUND_BUZZER);   // not its month yet
                    return;
                }
                mApp->PlaySample(SOUND_GRAVEBUTTON);
                gChallenge.mPendingType = kHolidays[i].mType;
                gChallenge.mPendingLevel = kHolidays[i].mLevel;
                Cheats_CloseMoreMenu(mApp);
                return;
            }        }
        else if (mPage == PAGE_GREAT_WALL)
        {
            for (int i = 0; i < NUM_GREAT_WALL_LEVELS; i++)            {
                if (!JurassicLevelButton(i).Contains(x, y))
                    continue;
                if (i > GreatWallBeaten(mApp))
                {
                    mApp->PlaySample(SOUND_BUZZER);   // beat the one before first
                    return;
                }
                mApp->PlaySample(SOUND_GRAVEBUTTON);
                gChallenge.mPendingType = CHALLENGE_GREAT_WALL;
                gChallenge.mPendingLevel = kGreatWallAdventure[i];
                gChallenge.mPendingExtraLevel = i + 1;
                Cheats_CloseMoreMenu(mApp);
                return;
            }
        }
        else if (mPage == PAGE_FOREST)
        {
            for (int i = 0; i < NUM_FOREST_LEVELS; i++)
            {
                if (!JurassicLevelButton(i).Contains(x, y))
                    continue;
                if (i > ForestLevelsBeaten(mApp->mPlayerInfo))
                {
                    mApp->PlaySample(SOUND_BUZZER);   // beat the one before first
                    return;
                }
                mApp->PlaySample(SOUND_GRAVEBUTTON);
                gChallenge.mPendingType = CHALLENGE_FOREST;
                gChallenge.mPendingLevel = kForestAdventure[i];
                gChallenge.mPendingExtraLevel = i + 1;
                Cheats_CloseMoreMenu(mApp);
                return;
            }
        }
        else if (mPage == PAGE_MOON || mPage == PAGE_DAVE)
        {
            bool aDave = mPage == PAGE_DAVE;   // v5.10
            if (DeepBarRect().Contains(x, y))
            {
                Rect aBar = DeepBarRect();   // v4.65
                mMoonScroll = std::clamp((y - aBar.mY) * kMoonMaxScroll / std::max(1, aBar.mHeight - 1), 0, kMoonMaxScroll);
                MarkDirty();
                return;
            }
            if (!DeepViewRect().Contains(x, y))
                return;
            for (int i = 0; i < NUM_MOON_LEVELS; i++)
            {
                if (!MoonButton(i).Contains(x, y))
                    continue;
                if (i > (aDave ? DaveLevelsBeaten(mApp->mPlayerInfo) : MoonLevelsBeaten(mApp->mPlayerInfo)))
                {
                    mApp->PlaySample(SOUND_BUZZER);   // beat the one before first
                    return;
                }
                mApp->PlaySample(SOUND_GRAVEBUTTON);
                gChallenge.mPendingType = aDave ? CHALLENGE_ABANDONED_DAVE : CHALLENGE_MOON;
                gChallenge.mPendingLevel = aDave ? AbandonedDave_Def(i + 1).mAdventure : kMoonAdventure[i];
                gChallenge.mPendingExtraLevel = i + 1;
                Cheats_CloseMoreMenu(mApp);
                return;
            }
        }
        else if (mPage == PAGE_DEEP_SEA)
        {
            if (DeepMaxScroll() > 0 && DeepBarRect().Contains(x, y))
            {
                // v3.54: click the scroll bar above or below the middle to scroll
                Rect aBar = DeepBarRect();
                mDeepScroll = std::clamp((y - aBar.mY) * DeepMaxScroll() / std::max(1, aBar.mHeight - 1), 0, DeepMaxScroll());
                MarkDirty();
                return;
            }
            if (!DeepViewRect().Contains(x, y))
                return;
            if (DeepDarkOpen(mApp) && DarkEndlessBoardRect().Contains(x, y))
            {
                mApp->PlaySample(SOUND_BUTTONCLICK);   // v3.76
                Leaderboard_Open(mApp, LB_DEEP_DARK_ENDLESS);
                MarkDirty();
                return;
            }
            if (DeepDarkOpen(mApp) && DeepSeaButton(NUM_DEEP_SEA_LEVELS * 2).Contains(x, y))
            {
                mApp->PlaySample(SOUND_GRAVEBUTTON);   // v3.76: Deep Dark Sea Endless
                gPendingDarkEndless = true;
                Cheats_CloseMoreMenu(mApp);
                return;
            }
            int aNumButtons = DeepDarkOpen(mApp) ? NUM_DEEP_SEA_LEVELS * 2 : NUM_DEEP_SEA_LEVELS;
            for (int b = 0; b < aNumButtons; b++)   // v3.09; v3.54: 5..9 the Deep Dark Sea
            {
                if (!DeepSeaButton(b).Contains(x, y))
                    continue;
                bool aDark = b >= NUM_DEEP_SEA_LEVELS;
                int i = b % NUM_DEEP_SEA_LEVELS;
                if (i > (aDark ? DeepDarkBeaten(mApp) : DeepSeaLevelsBeaten(mApp)))
                {
                    mApp->PlaySample(SOUND_BUZZER);   // beat the one before first
                    return;
                }
                mApp->PlaySample(SOUND_GRAVEBUTTON);
                gChallenge.mPendingType = CHALLENGE_DEEP_SEA;
                gChallenge.mPendingLevel = aDark ? kDeepDarkAdventure[i] : kDeepSeaAdventure[i];
                gChallenge.mPendingExtraLevel = i + 1;
                gChallenge.mPendingDark = aDark;
                Cheats_CloseMoreMenu(mApp);
                return;
            }
        }
        else if (mPage == PAGE_JURASSIC)
        {
            for (int i = 0; i < NUM_JURASSIC_LEVELS; i++)
            {
                if (!JurassicLevelButton(i).Contains(x, y))
                    continue;
                if (i > Cheats_JurassicBeaten(mApp))
                {
                    mApp->PlaySample(SOUND_BUZZER);   // beat the one before first
                    return;
                }
                mApp->PlaySample(SOUND_GRAVEBUTTON);
                gChallenge.mPendingType = CHALLENGE_DINO_MARSH;
                gChallenge.mPendingLevel = kJurassicAdventure[i];
                gChallenge.mPendingExtraLevel = i + 1;
                Cheats_CloseMoreMenu(mApp);
                return;
            }
        }
        else if (mPage == PAGE_EXTRA)
        {
            for (int i = 0; i < kNumExtraLevels; i++)
            {
                if (!ExtraLevelButton(i).Contains(x, y))
                    continue;
                if (i > ExtraLevelsBeaten(mApp))
                {
                    mApp->PlaySample(SOUND_BUZZER);
                    return;
                }
                mApp->PlaySample(SOUND_GRAVEBUTTON);
                gChallenge.mPendingType = CHALLENGE_SKY_STORM;
                gChallenge.mPendingLevel = SKY_LEVEL;
                gChallenge.mPendingExtraLevel = i + 1;
                Cheats_CloseMoreMenu(mApp);
                return;
            }
        }
        else if (mPage == PAGE_CHALLENGES)
        {
            if (PageArrowRect().Contains(x, y))
            {
                mApp->PlaySample(SOUND_TAP);
                mChallengePage = (mChallengePage + 1) % NumChallengePages();
                MarkDirty();
                return;
            }
            for (int i = mChallengePage * kCardsPerPage; i < std::min(kNumChallenges, (mChallengePage + 1) * kCardsPerPage); i++)
            {
                if (ChallengeButton(i % kCardsPerPage).Contains(x, y))
                {
                    if (CardType(i) == CHALLENGE_HOLIDAY_BLIZZARD)
                    {
                        // PvZ 1.5 (v2.22): the holiday special is one set level: Dr. Zomboss (5-10)
                        if (!HolidayBlizzardUnlocked(mApp))
                        {
                            mApp->PlaySample(SOUND_BUZZER);
                            return;
                        }
                        mApp->PlaySample(SOUND_GRAVEBUTTON);
                        gChallenge.mPendingType = CHALLENGE_HOLIDAY_BLIZZARD;
                        gChallenge.mPendingLevel = 50;
                        Cheats_CloseMoreMenu(mApp);
                        return;
                    }
                    if (CardType(i) == CHALLENGE_DINO_MARSH)
                    {
                        // PvZ 1.5: Dino Marsh is one set level on its own map
                        mApp->PlaySample(SOUND_GRAVEBUTTON);
                        gChallenge.mPendingType = CHALLENGE_DINO_MARSH;
                        gChallenge.mPendingLevel = DINO_LEVEL;
                        Cheats_CloseMoreMenu(mApp);
                        return;
                    }
                    if (CardType(i) == CHALLENGE_CHESS)
                    {
                        // v3.18: Chess is its own screen over the More menu, not a level
                        mApp->PlaySample(SOUND_GRAVEBUTTON);
                        Chess_Open(mApp);
                        return;
                    }
                    if (CardType(i) == CHALLENGE_DEEP_SEA)
                    {
                        // v3.09: one set level, the Deep Sea (like 3-9, every lane water)
                        mApp->PlaySample(SOUND_GRAVEBUTTON);
                        gChallenge.mPendingType = CHALLENGE_DEEP_SEA;
                        gChallenge.mPendingLevel = DEEP_SEA_LEVEL;
                        Cheats_CloseMoreMenu(mApp);
                        return;
                    }
                    if (CardType(i) == CHALLENGE_ZOMBIE_LAB)
                    {
                        // v3.92: one set level, the day lawn (1-9) drawn as Bubba's lab
                        mApp->PlaySample(SOUND_GRAVEBUTTON);
                        gChallenge.mPendingType = CHALLENGE_ZOMBIE_LAB;
                        gChallenge.mPendingLevel = GARG_FEAST_LEVEL;
                        Cheats_CloseMoreMenu(mApp);
                        return;
                    }
                    if (CardType(i) == CHALLENGE_FOOTBALL_MATCH)
                    {
                        // v2.99: one set level, a day lawn (1-9)
                        mApp->PlaySample(SOUND_GRAVEBUTTON);
                        gChallenge.mPendingType = CHALLENGE_FOOTBALL_MATCH;
                        gChallenge.mPendingLevel = GARG_FEAST_LEVEL;
                        Cheats_CloseMoreMenu(mApp);
                        return;
                    }
                    if (CardType(i) == CHALLENGE_GARG_FEAST)
                    {
                        // v2.92: one set level, a day lawn (1-9)
                        mApp->PlaySample(SOUND_GRAVEBUTTON);
                        gChallenge.mPendingType = CHALLENGE_GARG_FEAST;
                        gChallenge.mPendingLevel = GARG_FEAST_LEVEL;
                        Cheats_CloseMoreMenu(mApp);
                        return;
                    }
                    if (CardType(i) == CHALLENGE_DOUBLE_TROUBLE)
                    {
                        // v2.85: one set level, Dr. Zomboss's roof (5-10) with the Giga-Gladiantuar too
                        mApp->PlaySample(SOUND_GRAVEBUTTON);
                        gChallenge.mPendingType = CHALLENGE_DOUBLE_TROUBLE;
                        gChallenge.mPendingLevel = 50;
                        Cheats_CloseMoreMenu(mApp);
                        return;
                    }
                    if (CardType(i) == CHALLENGE_SKY_CITY)
                    {
                        // Sky City is one set level: no level picker
                        mApp->PlaySample(SOUND_GRAVEBUTTON);
                        gChallenge.mPendingType = CHALLENGE_SKY_CITY;
                        gChallenge.mPendingLevel = SKY_LEVEL;
                        Cheats_CloseMoreMenu(mApp);
                        return;
                    }
                    mApp->PlaySample(SOUND_TAP);
                    mPickedChallenge = CardType(i);   // v2.83: card order isn't enum order past Sky City
                    mPage = PAGE_LEVELS;
                }
            }
        }
        else
        {
            for (int i = 0; i < 10; i++)
            {
                if (!WorldLevelButton(i).Contains(x, y))
                    continue;
                if (WorldLevelLocked(i))
                {
                    mApp->PlaySample(SOUND_BUZZER);
                    return;
                }
                // PvZ 1.5: this challenge on an Extra Level
                mApp->PlaySample(SOUND_GRAVEBUTTON);
                gChallenge.mPendingType = mPickedChallenge;
                gChallenge.mPendingLevel = i < 5 ? SKY_LEVEL : kJurassicAdventure[i - 5];
                gChallenge.mPendingExtraLevel = i % 5 + 1;
                gChallenge.mPendingWorld = i < 5 ? CHALLENGE_SKY_STORM : CHALLENGE_DINO_MARSH;
                Cheats_CloseMoreMenu(mApp);
                return;
            }
            for (int aLevel = 0; aLevel < 50; aLevel++)
            {
                if (LevelButton(aLevel).Contains(x, y) && !ChallengeLevelLocked(mPickedChallenge, aLevel + 1))
                {
                    if (aLevel + 1 == 50 && mApp->LawnMessageBox(20103, "WARNING", "ZOMBOSS MIGHT NOT WORK FOR SOME CHALLENGES.", "Play Anyway", "Cancel", 2) != 1000)
                        return;   // Dr. Zomboss's fight has its own rules
                    mApp->PlaySample(SOUND_GRAVEBUTTON);
                    gChallenge.mPendingType = mPickedChallenge;
                    gChallenge.mPendingLevel = aLevel + 1;
                    Cheats_CloseMoreMenu(mApp);
                    return;
                }
            }
        }
        MarkDirty();
    }

    void KeyDown(KeyCode theKey) override
    {
        if (theKey == KeyCode::KEYCODE_ESCAPE && Leaderboard_IsOpen())
        {
            Leaderboard_Close();   // v3.76
            MarkDirty();
        }
        else if (theKey == KeyCode::KEYCODE_ESCAPE)
            GoBack();
        else if (mPage == PAGE_DEEP_SEA && (theKey == KeyCode::KEYCODE_DOWN || theKey == KeyCode::KEYCODE_UP))
            ScrollDeep(theKey == KeyCode::KEYCODE_DOWN ? 56 : -56);   // v3.54
        else if ((mPage == PAGE_MOON || mPage == PAGE_DAVE) && (theKey == KeyCode::KEYCODE_DOWN || theKey == KeyCode::KEYCODE_UP))
            ScrollMoon(theKey == KeyCode::KEYCODE_DOWN ? 56 : -56);   // v4.65
    }

    void MouseWheel(int theDelta) override
    {
        if (mPage == PAGE_DEEP_SEA && theDelta != 0)
            ScrollDeep(theDelta > 0 ? -56 : 56);   // v3.54: the Deep Dark Sea is further down
        if ((mPage == PAGE_MOON || mPage == PAGE_DAVE) && theDelta != 0)
            ScrollMoon(theDelta > 0 ? -56 : 56);   // v4.65
    }
};

static MoreMenuWidget* gMoreMenu = nullptr;

void Cheats_FocusMoreMenu(LawnApp* theApp)
{
    if (gMoreMenu)
        theApp->mWidgetManager->SetFocus(gMoreMenu);
}

void Cheats_CloseMoreMenu(LawnApp* theApp)
{
    Versus_CloseMenu(theApp);   // v4.29
    if (gMoreMenu == nullptr)
        return;
    theApp->mWidgetManager->RemoveWidget(gMoreMenu);
    theApp->SafeDeleteWidget(gMoreMenu);
    gMoreMenu = nullptr;
    Leaderboard_Close();   // v3.76
    Cheats_PlayMenuMusic(theApp);
}

// v5.29 (Bubba): the More menu has its own song
void Cheats_PlayMenuMusic(LawnApp* theApp)
{
    theApp->mMusic->MakeSureMusicIsPlaying(gMoreMenu && theApp->mMusic->mHasMoreMenuSong ? MusicTune::MUSIC_TUNE_MORE_MENU : MusicTune::MUSIC_TUNE_TITLE_CRAZY_DAVE_MAIN_THEME);
}

static bool PvpActive()
{
    return Cheats_IsSandbox() || gChallenge.mType == CHALLENGE_REBELLION || CustomMaps_IsPlaying() ||   // PvZ 1.5: hypnotized plants on a custom map
        Zombotany3_Active() || ZombotanyDeluxe_Active() || Cheats_IsZombieLab() ||
        Versus_Active();   // v4.32: hypnotized plants from the zombie player's Hypno / Imitater / Lily Pad zombies   // v3.92: the Zombie Lab's Hypno / Imitater zombies   // v2.76: the Imitater Zombie's hypnotized plants (v3.36: Zombotany Deluxe too)
}

static bool CanShowMenuArrow(LawnApp* theApp)
{
    GameSelector* aSelector = theApp->mGameSelector.get();
    return aSelector && theApp->mPlayerInfo && theApp->HasFinishedAdventure() && gMoreMenu == nullptr &&
        !aSelector->mStartingGame && !aSelector->mShowStartButton && aSelector->mX == 0 && aSelector->mY == 0;
}


static const Rect kArrowRect(24, 252, 176, 46);
static const Rect kVersusRect(24, 312, 176, 46);   // v4.29 (Bubba): VERSUS, right under MORE (the spot is a guess)
static const Rect kDailyRect(24, 382, 176, 46);    // v4.34: DAILY, under VERSUS (a guess)

// v5.30: where MORE, DAILY and VERSUS are on the menu that is on (kArrowRect...: the old one's wooden signs)
static Rect MenuRect(LawnApp* theApp, int theButton)
{
    if (!theApp->mGameSelector || !theApp->mGameSelector->mClassicMenu)
        return MainMenu_Rect(theButton);
    return theButton == MENU_MORE ? kArrowRect : theButton == MENU_DAILY ? kDailyRect : kVersusRect;
}

static void DrawMenuSign(Graphics* g, LawnApp* theApp, const Rect& r, const char* theText)
{
    int aMouseX = theApp->mWidgetManager->mLastMouseX;
    int aMouseY = theApp->mWidgetManager->mLastMouseY;
    bool aHover = r.Contains(aMouseX, aMouseY);
    int aBodyW = r.mWidth - 34;

    // Wooden arrow sign pointing right
    g->SetColor(Color(60, 35, 15));
    g->FillRect(r.mX + 30, r.mY + r.mHeight, 8, 18);   // post
    Color aWood = aHover ? Color(185, 125, 65) : Color(150, 100, 50);
    g->SetColor(Color(60, 35, 15));
    g->FillRect(r.mX - 2, r.mY - 2, aBodyW + 2, r.mHeight + 4);
    for (int i = 0; i <= 36; i++)
    {
        int aHalf = (r.mHeight / 2 + 4) - i * (r.mHeight / 2 + 4) / 36;
        g->FillRect(r.mX + aBodyW + i, r.mY + r.mHeight / 2 - aHalf, 1, aHalf * 2);
    }
    g->SetColor(aWood);
    g->FillRect(r.mX, r.mY, aBodyW, r.mHeight);
    for (int i = 0; i < 34; i++)
    {
        int aHalf = (r.mHeight / 2) - i * (r.mHeight / 2) / 34;
        g->FillRect(r.mX + aBodyW + i, r.mY + r.mHeight / 2 - aHalf, 1, aHalf * 2);
    }
    g->SetColor(Color(110, 70, 30));
    g->FillRect(r.mX + 4, r.mY + r.mHeight / 2, aBodyW - 4, 1);   // plank seam
    PvzpDrawString(g, theText, r.mX + aBodyW / 2 + 6, r.mY + 32, FONT_HOUSEOFTERROR28, aHover ? Color(255, 255, 160) : Color(255, 235, 140), DS_ALIGN_CENTER);
}

void Cheats_DrawMenuArrow(Graphics* g, LawnApp* theApp)
{
    if (!CanShowMenuArrow(theApp))
        return;
    DrawMenuSign(g, theApp, kArrowRect, "MORE");
    DrawMenuSign(g, theApp, kVersusRect, "VERSUS");   // v4.29
    DrawMenuSign(g, theApp, kDailyRect, "DAILY");     // v4.34
}

// v5.29: MORE, DAILY and VERSUS on the new main menu (MainMenu.cpp draws them)
void Cheats_MenuLook(LawnApp* theApp, MainMenuLook& theLook)
{
    bool aOpen = theApp->HasFinishedAdventure();
    for (int i : { MENU_MORE, MENU_DAILY, MENU_VERSUS })
    {
        theLook.mLocked[i] = !aOpen;
        if (CanShowMenuArrow(theApp) && MainMenu_Rect(i).Contains(theApp->mWidgetManager->mLastMouseX, theApp->mWidgetManager->mLastMouseY))
            theLook.mOver = i;
    }
    theLook.mNewToday = aOpen && !Daily_PlayedToday(theApp);
}

bool Cheats_MoreMenuMainPage()
{
    return gMoreMenu && gMoreMenu->mPage == MoreMenuWidget::PAGE_MAIN;
}

bool Cheats_MenuMouseDown(LawnApp* theApp, int x, int y)
{
    int aButton = -1;
    for (int i : { MENU_MORE, MENU_DAILY, MENU_VERSUS })
        if (MenuRect(theApp, i).Contains(x, y))
            aButton = i;
    if (aButton < 0 || !MainMenu_IsOpen() || theApp->mGameSelector->mStartingGame)
        return false;
    if (theApp->mGameSelector->mClassicMenu && !CanShowMenuArrow(theApp))
        return false;   // the old menu has no locked signs
    if (!theApp->HasFinishedAdventure())
    {
        theApp->PlaySample(SOUND_BUZZER);
        theApp->LawnMessageBox(Dialogs::DIALOG_MESSAGE, "[MODE_LOCKED]", "Beat Adventure to open this!", "[DIALOG_BUTTON_OK]", "", Dialog::BUTTONS_FOOTER);
        return true;
    }
    if (!CanShowMenuArrow(theApp))
        return false;
    if (aButton == MENU_DAILY)
    {
        theApp->PlaySample(SOUND_GRAVEBUTTON);
        Daily_OpenMenu(theApp);   // v4.34
        return true;
    }
    if (aButton == MENU_VERSUS)
    {
        theApp->PlaySample(SOUND_GRAVEBUTTON);
        Versus_OpenMenu(theApp);   // v4.29
        return true;
    }

    theApp->PlaySample(SOUND_GRAVEBUTTON);
    gMoreMenu = new MoreMenuWidget(theApp);
    gMoreMenu->Resize(0, 0, BOARD_WIDTH, BOARD_HEIGHT);
    theApp->mWidgetManager->AddWidget(gMoreMenu);
    theApp->mWidgetManager->BringToFront(gMoreMenu);
    theApp->mWidgetManager->SetFocus(gMoreMenu);
    Cheats_PlayMenuMusic(theApp);
    return true;
}

// =====================================================================================
//  Sandbox
// =====================================================================================

static const int NUM_TITANS_BEHIND = static_cast<int>(SeedType::SEED_KERNEL_CANNON) - static_cast<int>(SeedType::SEED_TITAN_CHOMPER) + 1;   // v5.42: every titan but the turret; their seeds are behind all the others
static const int SANDBOX_NUM_ITEM_PLANTS = 5 + NUM_TITANS_BEHIND;   // v4.21: Chrono Orb, Chrono Pea, Lumos Pea; v4.30: the Jack in the Box; v5.21: the Gatling Pea Turret, once made (SEED_CHRONO_ORB + 0..4); v5.24: the Titan Chomper Maw; v5.25: the Tank Maw
static const int SANDBOX_NUM_REAL_PLANTS = static_cast<int>(SeedType::NUM_SEEDS_IN_CHOOSER) - 1 + 2 + SANDBOX_NUM_ITEM_PLANTS;   // every plant except Imitater, plus the bowling nuts (v4.21: and the Chrono Orb, Chrono Pea, Lumos Pea on the ITEMS tab)
static SeedType SandboxPlantAt(int theEntry)
{
    // Entries skip the Imitater: 0..47 are the original plants, then the Coldslaw-pult and the mints,
    // then Explode-o-nut and Giant Wall-nut
    int aChooserEntries = static_cast<int>(SeedType::NUM_SEEDS_IN_CHOOSER) - 1;
    if (theEntry == aChooserEntries)
        return SeedType::SEED_EXPLODE_O_NUT;
    if (theEntry == aChooserEntries + 1)
        return SeedType::SEED_GIANT_WALLNUT;
    int aTitan = theEntry - (aChooserEntries + 2 + SANDBOX_NUM_ITEM_PLANTS - NUM_TITANS_BEHIND);
    if (aTitan >= 0 && aTitan < NUM_TITANS_BEHIND)
        return static_cast<SeedType>(static_cast<int>(SeedType::SEED_TITAN_CHOMPER) + aTitan);
    if (theEntry >= aChooserEntries + 2 && theEntry < aChooserEntries + 2 + SANDBOX_NUM_ITEM_PLANTS)
        return static_cast<SeedType>(static_cast<int>(SeedType::SEED_CHRONO_ORB) + theEntry - aChooserEntries - 2);   // v4.21
    return static_cast<SeedType>(theEntry < static_cast<int>(SeedType::SEED_IMITATER) ? theEntry : theEntry + 1);
}
static const int SANDBOX_NUM_ITEMS = 4;                                                 // rake and the three vases (ITEMS tab)
static const int SANDBOX_NUM_EXTRAS = SANDBOX_NUM_ITEMS + NUM_TILE_TOOLS + PURGATORY_SANDBOX_COUNT + NUM_DEBUG_PLANTS;   // PvZ 1.5: then the TILES tab (v4.21: then the shop packets)
// The bottom bar: every zombie, then Dr. Zomboss's tricks and lawn objects
enum SandboxObject
{
    OBJ_GRAVESTONE = static_cast<int>(ZombieType::NUM_ZOMBIE_TYPES),
    OBJ_AMBUSH,
    OBJ_CAMPER_VAN,
    OBJ_FIREBALL,
    OBJ_ICEBALL,
    OBJ_LADDER,
    OBJ_CLOAK_ZOMBIE,      // PvZ 1.5 air zombies: unlock when you first meet them in Extra Levels
    OBJ_IMP_ATTACKER,
    OBJ_IMP_CARRIER,
    OBJ_DARK_DRAGON,       // unlocks by beating Sky 5
    OBJ_DINO_RAPTOR,       // PvZ 1.5 Dino Marsh dinosaurs (Hazards tab): unlock when you first see them
    OBJ_DINO_LAST = OBJ_DINO_RAPTOR + DINO_NUM_KINDS - 1,
    OBJ_BULLY,             // PvZ 1.5 Jurassic Marsh: unlocks when you first meet one
    OBJ_MECHASAUR,         // the Jurassic Marsh 5 Zombot: unlocks by beating it
    OBJ_OX_ZOMBOSS,        // PvZ 1.5 Great Wall: Dr. Zomboss as the Ox-Demon King, unlocks by beating Great Wall 5
    OBJ_BRONTO_STOMP,      // the Brontosaurus's foot (Hazards tab): unlocks when you first see it
    OBJ_CONE_10,           // PvZ 1.5 (v2.65): the April Fools Conehead with 10 cones
    OBJ_BUCKET_20,         // and the Buckethead with 20 buckets
    OBJ_ZT3_FIRST,         // PvZ 1.5 (v2.76): OBJ_ZT3_FIRST + ZT3_* - 1: Umbrella Leaf, Puff-shroom, Legendary, Imitater Zombies
    OBJ_ZT3_LAST = OBJ_ZT3_FIRST + NUM_ZT3_KINDS - 2,
    OBJ_GLADIANTUAR,       // PvZ 1.5 (v2.91): the Giga-Gladiantuar boss (Bubba asked for him in Sandbox and the Map Editor)
    OBJ_GLAD_PLAIN,        // PvZ 1.5 (v2.93): the plain Gladiantuar from Gargantuar's Feast
    OBJ_RALLY,             // PvZ 1.5 (v2.94): the Rally Zombie
    OBJ_FB_FIRST,          // PvZ 1.5 (v2.99): OBJ_FB_FIRST + FB_* - 1: Bubba's football zombies (Football.h)
    OBJ_FB_LAST = OBJ_FB_FIRST + NUM_FB_KINDS - 2,
    OBJ_SURFER,            // PvZ 1.5 (v3.13): the Deep Sea's Surfboard Zombie
    OBJ_SEAWEED,           // PvZ 1.5 (v3.14): the Seaweed Zombie (calls Kelp Zombies)
    OBJ_KELP,              // and a Kelp Zombie on his own
    OBJ_JELLY,             // PvZ 1.5 (v3.15): the Jellyfish Zombie
    OBJ_TRIDENT_CART,      // PvZ 1.5 (v3.23): the secret Trident Cart Zombie (all of Deep Sea beaten)
    OBJ_POSEIDON,          // PvZ 1.5 (v3.23): Poseidon, the sea Gargantuar (beat Deep Sea 4)
    OBJ_ZTD_FIRST,         // PvZ 1.5 (v3.39): OBJ_ZTD_FIRST + ZTD_* - 1: the Zombotany Deluxe plant zombies
    OBJ_ZTD_LAST = OBJ_ZTD_FIRST + NUM_ZTD_KINDS - 2,
    OBJ_SWAN,              // PvZ 1.5 (v3.61): the Swan Tube Zombie (Deep Dark Sea 2)
    OBJ_LIFEGUARD,         // PvZ 1.5 (v3.61): the Lifeguard Zombie (Deep Dark Sea 3)
    OBJ_FISHERMAN,         // PvZ 1.5 (v3.62): the Fisherman Zombie (Deep Dark Sea 4)
    OBJ_JACK_BALLOON,      // PvZ 1.5 (v3.89): the secret Jack in the Ball-oon Zombie (only placed, never in waves)
    OBJ_CHRONO,            // PvZ 1.5 (v3.91): the Chrono Zombie (only placed, never in waves)
    OBJ_LEAF_BLOWER,       // PvZ 1.5 (v4.40): the Leaf Blower Zombie (the Forest)
    OBJ_LUMBERJACK,        // PvZ 1.5 (v4.42): the Lumberjack Zombie (the Forest)
    OBJ_BIGFOOT,           // PvZ 1.5 (v4.45): the Bigfoot Zombie (Forest 4 again)
    OBJ_HUNTER,            // PvZ 1.5 (v4.47): the Hunter Zombie (Forest 5)
    OBJ_VAMPIRE,           // PvZ 1.5 (v4.50): the Vampire Zombie (the Moon)
    OBJ_SKELETON,          // PvZ 1.5 (v4.58): the Skeleton Zombie (Moon 2)
    OBJ_SCARECROW,         // PvZ 1.5 (v4.61): the Scarecrow Zombie (Plant-o-ween, Moon 4)
    OBJ_CROW,              // PvZ 1.5 (v4.61): one of his crows on its own
    OBJ_PHANTOM_KNIGHT,    // PvZ 1.5 (v4.63): the Phantom Knight (Moon 5)
    OBJ_METAL_CONE,        // PvZ 1.5 (v5.06): the Metal Conehead
    OBJ_RUBBER_BUCKET,     // and the Rubber Buckethead (OddHats.h)
    OBJ_GIGA_DANCER,       // PvZ 1.5 (Bubba): the Giga Dancer (GigaDancer.h)
    OBJ_TEST_ZOMBIE,       // PvZ 1.5 (v5.69): the Test Zombie (TestZombie.h)
    OBJ_FOG_MACHINE,       // PvZ 1.5 (v3.95): the Zombie Lab's fog machine (Hazards tab): click a lane, click again to take it away
    OBJ_LIGHTNING,         // PvZ 1.5 (v5.02): a Thunderstrike bolt (Hazards tab)
    OBJ_LAB_EVENT,         // PvZ 1.5 (v3.95): a random Zombie Lab event (Hazards tab, Lab map): click the lawn, click again to stop it
    OBJ_MADE_FIRST,        // PvZ 1.5 (v3.96): OBJ_MADE_FIRST + i: the i-th Zombie Maker zombie (Lab map only)
    OBJ_MADE_LAST = OBJ_MADE_FIRST + ZOMBIE_MAKER_MAX - 1,
    OBJ_COUNT,      // end of the zombie bar
    OBJ_RAKE = OBJ_COUNT,  // these live at the end of the plant list instead:
    OBJ_VASE,              // Vasebreaker vase: a random plant or zombie inside
    OBJ_PLANT_VASE,        // leaf vase: a plant inside
    OBJ_ZOMBIE_VASE,       // zombie vase: a zombie inside
    OBJ_TILE_FIRST,        // PvZ 1.5 TILES tab: OBJ_TILE_FIRST + TILE_TOOL_* (SandboxTiles.h)
    OBJ_TILE_LAST = OBJ_TILE_FIRST + NUM_TILE_TOOLS - 1,
    OBJ_SHOP_FIRST,        // PvZ 1.5 (v4.21): OBJ_SHOP_FIRST + PURGATORY_SANDBOX_*: the shop for free (ITEMS tab)
    OBJ_SHOP_LAST = OBJ_SHOP_FIRST + PURGATORY_SANDBOX_COUNT - 1,
    OBJ_DEBUG_FIRST,       // PvZ 1.5 (v4.95): OBJ_DEBUG_FIRST + DEBUG_PLANT_* (DEBUG tab, DebugPlants.h)
    OBJ_DEBUG_LAST = OBJ_DEBUG_FIRST + NUM_DEBUG_PLANTS - 1,
};
static bool IsShopObject(int theObject) { return theObject >= OBJ_SHOP_FIRST && theObject <= OBJ_SHOP_LAST; }
static bool IsDebugObject(int theObject) { return theObject >= OBJ_DEBUG_FIRST && theObject <= OBJ_DEBUG_LAST; }
static bool IsTileObject(int theObject) { return theObject >= OBJ_TILE_FIRST && theObject <= OBJ_TILE_LAST; }
static const int SANDBOX_NUM_MAPS = 13;   // v4.37: the 13th, Forest (Bubba's forest lawn, always open); v3.95: the 12th, Lab (the Zombie Lab picture, always open)
static const int SANDBOX_LAB_MAP = 11;
static const int SANDBOX_FOREST_MAP = 12;
//   // v3.14: the 11th, Sea (all water, the Deep Sea's rules), opens by beating the Deep Sea challenge
static const int SANDBOX_SEA_MAP = 10;   // v2.36: the 10th, Snow Roof (Danny's snowy night roof picture)
static const int SANDBOX_SNOW_ROOF_MAP = 9;   // the 7th, Sky, unlocks by beating Sky City; the 8th, Marsh, by beating Dino Marsh; the 9th, Wall, by traveling to the Great Wall
static const int SANDBOX_SKY_MAP = 6;
static const int SANDBOX_MARSH_MAP = 7;
static const int SANDBOX_GREAT_WALL_MAP = 8;
static const int PURCHASE_SKY_CITY_BEATEN = 65;   // PlayerInfo::mPurchases slot

// Air zombies show in the bar as "?" until you've met them (the dragon: until you've beaten it)
static bool AirEntryLocked(LawnApp* theApp, int theEntry)
{
    int aBit = theEntry == OBJ_CLOAK_ZOMBIE ? AIR_SEEN_CLOAK : theEntry == OBJ_IMP_ATTACKER ? AIR_SEEN_ATTACKER :
        theEntry == OBJ_IMP_CARRIER ? AIR_SEEN_CARRIER : theEntry == OBJ_DARK_DRAGON ? AIR_SEEN_DRAGON : 0;
    if (aBit == 0)
        return false;
    if (theApp == nullptr || theApp->mPlayerInfo == nullptr)
        return true;
    return (theApp->mPlayerInfo->mPurchases[PURCHASE_AIR_ZOMBIES_SEEN] & aBit) == 0;
}

static bool IsAirEntry(int theEntry)
{
    return theEntry >= OBJ_CLOAK_ZOMBIE && theEntry <= OBJ_DARK_DRAGON;
}

static bool IsDinoEntry(int theEntry)
{
    return theEntry >= OBJ_DINO_RAPTOR && theEntry <= OBJ_DINO_LAST;
}

static bool EntryLocked(LawnApp* theApp, int theEntry)
{
    if (theEntry == OBJ_TRIDENT_CART)
        return DeepSeaLevelsBeaten(theApp) < NUM_DEEP_SEA_LEVELS;   // v3.23
    if (theEntry == OBJ_POSEIDON)
        return DeepSeaLevelsBeaten(theApp) < 4;   // v3.23: beat Deep Sea 4
    if (theEntry == OBJ_SWAN || theEntry == OBJ_LIFEGUARD || theEntry == OBJ_FISHERMAN)
        return !DeepDarkOpen(theApp);   // v3.61: open once the Deep Dark Sea is
    if (theEntry == OBJ_BULLY)
        return !DinoMarsh_BullySeen(theApp);
    if (theEntry == OBJ_OX_ZOMBOSS)
        return GreatWallBeaten(theApp) < NUM_GREAT_WALL_LEVELS;
    if (theEntry == OBJ_MECHASAUR)
        return Cheats_JurassicBeaten(theApp) < 5;
    if (theEntry == OBJ_BRONTO_STOMP)
        return !DinoMarsh_StompSeen(theApp);
    if (IsDinoEntry(theEntry))
        return !DinoMarsh_Seen(theApp, theEntry - OBJ_DINO_RAPTOR);
    return AirEntryLocked(theApp, theEntry);
}

static const int BAR_Y = 548;
static const int BAR_H = 50;
static const int ARROW1_X = 8;
static const int ARROW2_X = 56;
static const int ARROW_W = 44;
static const int STATUS_X = 104;        // third button: zombie modifiers
static const int PLANT_STATUS_X = 152;  // fourth button: plant modifiers
static const int SLOTS_X = 200;
static const int SLOT_W = 50;
static const int NUM_SLOTS = 10;

// Extra statuses a spawned zombie can have (toggled in the STATUS menu)
enum SandboxStatus
{
    STATUS_INVISIBLE,   // Invisi-ghoul
    STATUS_TINY,        // Big Trouble Little Zombie
    STATUS_PLANT_FOOD,  // glows and drops Plant Food
    STATUS_CHILLED,
    STATUS_FROZEN,
    STATUS_BUTTERED,
    STATUS_DOUBLE_HP,
    STATUS_JETPACK,     // Sky City: flies on a jetpack
    NUM_SANDBOX_STATUSES
};
static const char* kStatusNames[NUM_SANDBOX_STATUSES] = {
    "Invisible (Invisi-ghoul)", "Tiny (Little Trouble)", "Drops Plant Food", "Chilled", "Frozen", "Buttered", "Double health", "Jetpack (Sky City)"
};

// Extra statuses a placed plant can have (toggled in the PLANT menu)
enum SandboxPlantStatus
{
    PSTATUS_COLUMN,     // Column Like You See 'Em: fills the whole column
    PSTATUS_BOWLING,    // Wall-nut Bowling: rolls down the lane
    PSTATUS_CARDBOARD,  // I, Zombie: cardboard cutout
    PSTATUS_DELUXE,     // v3.08: Survival Endless Deluxe's planting rules on the whole lawn
    NUM_PLANT_STATUSES
};
static const char* kPlantStatusNames[NUM_PLANT_STATUSES] = {
    "Whole column (Column Like You See 'Em)", "Rolls (Wall-nut Bowling)", "Cardboard (I, Zombie)", "Deluxe planting (Survival Deluxe)"
};

enum { MENU_NONE = -1, MENU_ZOMBIE = 0, MENU_PLANT = 1 };
static const int STATUS_ROW_H = 22;
static const int STATUS_TITLE_H = 22;
static bool SkyCityBeaten(LawnApp* theApp);
static int MenuRows(int theMenu)
{
    if (theMenu == MENU_PLANT)
        return NUM_PLANT_STATUSES;
    return SkyCityBeaten(gLawnApp) ? NUM_SANDBOX_STATUSES : NUM_SANDBOX_STATUSES - 1;   // Jetpack unlocks with Sky City
}
static int MenuButtonX(int theMenu)     { return theMenu == MENU_PLANT ? PLANT_STATUS_X : STATUS_X; }
static const char* MenuName(int theMenu, int theRow) { return theMenu == MENU_PLANT ? kPlantStatusNames[theRow] : kStatusNames[theRow]; }
static Rect StatusMenuRect(int theMenu)
{
    int aWidth = theMenu == MENU_PLANT ? 250 : 180;
    int aHeight = STATUS_TITLE_H + MenuRows(theMenu) * STATUS_ROW_H + 10;
    return Rect(MenuButtonX(theMenu), BAR_Y - 4 - aHeight, aWidth, aHeight);
}
static Rect StatusRowRect(int theMenu, int theRow)
{
    Rect aMenu = StatusMenuRect(theMenu);
    return Rect(aMenu.mX + 5, aMenu.mY + 5 + STATUS_TITLE_H + theRow * STATUS_ROW_H, aMenu.mWidth - 10, STATUS_ROW_H);
}

struct SandboxState
{
    bool    mActive = false;
    bool    mPendingStart = false;
    bool    mPrevEasyPlanting = false;
    int     mMap = 0;
    int     mPlantScroll = 0;
    int     mZombieScroll = 0;
    int     mHeldZombie = -1;
    bool    mBackward = false;
    bool    mHypno = false;
    bool    mStatus[NUM_SANDBOX_STATUSES] = {};
    bool    mPlantStatus[NUM_PLANT_STATUSES] = {};
    int     mStatusMenuOpen = -1;   // MENU_NONE, MENU_ZOMBIE or MENU_PLANT
    int     mZombieTab = 0;         // PvZ 1.5: ZTAB_*
    int     mPlantTab = 0;          // PvZ 1.5: PTAB_*
    int     mCols = MAX_GRID_SIZE_X;   // v4.80: the lawn's size (LongLawn.cpp); rows 0 = the lawn's own 5 or 6
    int     mRows = 0;
};

static SandboxState gSandbox;
bool Cheats_HoldsTile(int theTool) { return gSandbox.mActive && gSandbox.mHeldZombie == OBJ_TILE_FIRST + theTool; }   // v5.81

// ---- PvZ 1.5 tabs (Danny): Zombies / Hazards on the bottom bar, Plants / Upgrades / Items on the seed bank ----
enum { ZTAB_ZOMBIES, ZTAB_HAZARDS, NUM_ZOMBIE_TABS };
enum { PTAB_PLANTS, PTAB_UPGRADES, PTAB_ITEMS, PTAB_TILES, PTAB_DEBUG, PTAB_TITANS, NUM_PLANT_TABS };
static const char* kZombieTabNames[NUM_ZOMBIE_TABS] = { "ZOMBIES", "HAZARDS" };
static const char* kPlantTabNames[NUM_PLANT_TABS] = { "PLANTS", "UPGRADES", "ITEMS", "TILES", "DEBUG", "TITAN" };
static const int ITEM_ENTRY = 1000;   // seed bank entries at or past this are objects (ITEM_ENTRY + OBJ_RAKE...)
static const int TAB_W = 84, TAB_H = 19;

static std::vector<int> ZombieBarEntries(int theTab)
{
    std::vector<int> aList;
    if (theTab == ZTAB_HAZARDS)
    {
        for (int i = OBJ_DINO_RAPTOR; i <= OBJ_DINO_LAST; i++)
            aList.push_back(i);
        aList.push_back(OBJ_BRONTO_STOMP);
        if (!CustomMaps_EditorActive())
            aList.push_back(OBJ_LIGHTNING);                 // v5.02 (Bubba); not in the editor: nothing moves there, its maps have the LIGHTNING STORM weather
        aList.push_back(OBJ_TILE_FIRST + TILE_TOOL_TIDE);   // v3.94 (Bubba): tide, painted like a tile
        aList.push_back(OBJ_FOG_MACHINE);                   // v3.95
        if (Cheats_IsLabMap())
            aList.push_back(OBJ_LAB_EVENT);                 // v3.95 (Bubba): random events in the lab Sandbox
        aList.push_back(static_cast<int>(ZombieType::ZOMBIE_BUNGEE));
        for (int aObj : { OBJ_AMBUSH, OBJ_GRAVESTONE, OBJ_CAMPER_VAN, OBJ_FIREBALL, OBJ_ICEBALL, OBJ_LADDER })
            aList.push_back(aObj);
        return aList;
    }
    for (int i = 0; i < static_cast<int>(ZombieType::NUM_ZOMBIE_TYPES); i++)
    {
        if (i != static_cast<int>(ZombieType::ZOMBIE_BUNGEE))
            aList.push_back(i);
        if (i == static_cast<int>(ZombieType::ZOMBIE_NORMAL) && !CustomMaps_EditorActive())
            aList.push_back(OBJ_TEST_ZOMBIE);   // v5.69: right after the Basic Zombie; not in maps, which could never be won with him
    }
    for (int i = OBJ_CLOAK_ZOMBIE; i <= OBJ_DARK_DRAGON; i++)
        aList.push_back(i);
    aList.push_back(OBJ_BULLY);
    aList.push_back(OBJ_MECHASAUR);
    aList.push_back(OBJ_OX_ZOMBOSS);
    aList.push_back(OBJ_CONE_10);   // v2.65
    aList.push_back(OBJ_BUCKET_20);
    for (int i = OBJ_ZT3_FIRST; i <= OBJ_ZT3_LAST; i++)   // v2.76
        aList.push_back(i);
    aList.push_back(OBJ_GLADIANTUAR);   // v2.91
    aList.push_back(OBJ_GLAD_PLAIN);    // v2.93
    aList.push_back(OBJ_RALLY);         // v2.94
    for (int i = OBJ_FB_FIRST; i <= OBJ_FB_LAST; i++)   // v2.99
        aList.push_back(i);
    aList.push_back(OBJ_SURFER);        // v3.13
    aList.push_back(OBJ_SEAWEED);       // v3.14
    aList.push_back(OBJ_KELP);
    aList.push_back(OBJ_JELLY);         // v3.15
    aList.push_back(OBJ_POSEIDON);      // v3.23
    aList.push_back(OBJ_SWAN);          // v3.61
    aList.push_back(OBJ_LIFEGUARD);
    aList.push_back(OBJ_FISHERMAN);     // v3.62
    aList.push_back(OBJ_JACK_BALLOON);  // v3.89
    aList.push_back(OBJ_CHRONO);        // v3.91
    aList.push_back(OBJ_LEAF_BLOWER);   // v4.40
    aList.push_back(OBJ_LUMBERJACK);    // v4.42
    aList.push_back(OBJ_BIGFOOT);       // v4.45
    aList.push_back(OBJ_HUNTER);        // v4.47
    aList.push_back(OBJ_VAMPIRE);       // v4.50
    aList.push_back(OBJ_SKELETON);      // v4.58
    aList.push_back(OBJ_SCARECROW);     // v4.61
    aList.push_back(OBJ_CROW);
    aList.push_back(OBJ_PHANTOM_KNIGHT); // v4.63
    aList.push_back(OBJ_METAL_CONE);     // v5.06
    aList.push_back(OBJ_RUBBER_BUCKET);
    aList.push_back(OBJ_GIGA_DANCER);
    if (Cheats_IsLabMap())               // v3.96: the Zombie Maker's zombies, in the Lab Sandbox
        for (int i = 0; i < ZombieMaker_Count() && i < ZOMBIE_MAKER_MAX; i++)
            aList.push_back(OBJ_MADE_FIRST + i);
    for (int i = OBJ_ZTD_FIRST; i <= OBJ_ZTD_LAST; i++)   // v3.39: Zombotany Deluxe plant zombies
        aList.push_back(i);
    if (gLawnApp && DeepSeaLevelsBeaten(gLawnApp) >= NUM_DEEP_SEA_LEVELS)
        aList.push_back(OBJ_TRIDENT_CART);   // v3.23: a secret, not even shown until all of Deep Sea is beaten
    return aList;
}

static bool IsUpgradeEntry(SeedType theSeed)
{
    return Plant::IsUpgrade(theSeed) || theSeed == SeedType::SEED_MEGA_GATLING || theSeed == SeedType::SEED_MEGA_DOOM ||
        theSeed == SeedType::SEED_MEGA_THREEPEATER || theSeed == SeedType::SEED_MEGA_CHOMPER || theSeed == SeedType::SEED_MEGA_MAGNET || theSeed == SeedType::SEED_MEGA_BOWLING_BULB;
}

static std::vector<int> PlantBankEntries(int theTab)
{
    std::vector<int> aList;
    if (theTab == PTAB_ITEMS)
    {
        for (int aObj = OBJ_RAKE; aObj < OBJ_RAKE + SANDBOX_NUM_ITEMS; aObj++)
            aList.push_back(ITEM_ENTRY + aObj);
        // v4.21 (Bubba: "Add this shop stuff for free in sandbox"): the Chrono Orb, Chrono Pea and Lumos Pea, then the shop
        for (int i = SANDBOX_NUM_REAL_PLANTS - SANDBOX_NUM_ITEM_PLANTS; i < SANDBOX_NUM_REAL_PLANTS; i++)
            if (!Titan_IsSeed(SandboxPlantAt(i)))   // v5.22: they're on the TITAN tab
                aList.push_back(i);
        for (int aObj = OBJ_SHOP_FIRST; aObj <= OBJ_SHOP_LAST; aObj++)
            aList.push_back(ITEM_ENTRY + aObj);
        return aList;
    }
    if (theTab == PTAB_DEBUG)   // v4.95 (Bubba)
    {
        for (bool aPowered : { true, false })   // v5.60 (Bubba): all the powered plants side by side
            for (int aKind = 0; aKind < NUM_DEBUG_PLANTS; aKind++)
                if (DebugPlants_IsPowered(aKind) == aPowered && aKind != DEBUG_PLANT_JICAMAGICKER)   // v5.22 (Bubba): not a debug plant anymore
                    aList.push_back(ITEM_ENTRY + OBJ_DEBUG_FIRST + aKind);
        return aList;
    }
    if (theTab == PTAB_TITANS)   // v5.22 (Bubba): the 2 tile fusions and who makes them, always there
    {
        for (int i = 0; i < SANDBOX_NUM_REAL_PLANTS; i++)
            if (Titan_IsSeed(SandboxPlantAt(i)) || SandboxPlantAt(i) == SeedType::SEED_JICAMAGICKER)
                aList.push_back(i);
        return aList;
    }
    if (theTab == PTAB_TILES)   // PvZ 1.5
    {
        for (int aObj = OBJ_TILE_FIRST; aObj <= OBJ_TILE_LAST; aObj++)
            if (aObj != OBJ_TILE_FIRST + TILE_TOOL_TIDE)   // v3.94: the tide is on the Hazards tab
                aList.push_back(ITEM_ENTRY + aObj);
        return aList;
    }
    for (int i = 0; i < SANDBOX_NUM_REAL_PLANTS - SANDBOX_NUM_ITEM_PLANTS; i++)   // v4.21: the last ones are on the ITEMS tab
    {
        SeedType aSeed = SandboxPlantAt(i);
        if (aSeed == SeedType::SEED_JICAMAGICKER)
            continue;   // v5.22: on the TITAN tab
        // PvZ 1.5: the Jurassic Marsh plants only show once you've won (or bought) them
        if (aSeed >= SeedType::SEED_PRIMAL_SUNFLOWER && aSeed <= SeedType::SEED_SCYLLA && (gLawnApp == nullptr || !gLawnApp->HasSeedType(aSeed)))
            continue;
        if ((aSeed == SeedType::SEED_BEESHOOTER || aSeed == SeedType::SEED_CHARD_GUARD || aSeed == SeedType::SEED_BONK_CHOY || aSeed == SeedType::SEED_LUME_SHROOM || aSeed == SeedType::SEED_MEGA_JALAPENO || aSeed == SeedType::SEED_PULT_SHROOM || aSeed == SeedType::SEED_MORTAR_SHROOM || aSeed == SeedType::SEED_BLOOD_ORANGE || aSeed == SeedType::SEED_LIGHTNING_REED || aSeed == SeedType::SEED_VOLT_SHROOM || aSeed == SeedType::SEED_MEGA_MAGNET || aSeed == SeedType::SEED_UNROOTED_SHROOM || aSeed == SeedType::SEED_ZAPTAIL || aSeed == SeedType::SEED_BOWLING_BULB || aSeed == SeedType::SEED_STAR_SHROOM || aSeed == SeedType::SEED_BLOVEPEATER) && (gLawnApp == nullptr || !gLawnApp->HasSeedType(aSeed)))
            continue;   // v4.36, v4.39, v4.43: once won in the Forest (v4.51: or on the Moon)
        // v4.01: the Fire Pea once earned or on the Lab map; the gods are always there (Bubba: "The gods should be in sandbox")
        if ((aSeed == SeedType::SEED_FIRE_PEA || aSeed == SeedType::SEED_PEA_VINE || aSeed == SeedType::SEED_ROOTED_PUMPKIN || aSeed == SeedType::SEED_BLOOM_O_RANG || aSeed == SeedType::SEED_BIRD_FEEDER ||
            aSeed == SeedType::SEED_SPORE_SHOOTER || aSeed == SeedType::SEED_COCOON_SHROOM || aSeed == SeedType::SEED_COPPER_REED || aSeed == SeedType::SEED_ACID_SHROOM || aSeed == SeedType::SEED_MARIGOLD_SPROUT || aSeed == SeedType::SEED_GOO_SHROOM || aSeed == SeedType::SEED_GOO_PEASHOOTER ||
            aSeed == SeedType::SEED_POPCORN_PULT || aSeed == SeedType::SEED_PUMPKIN_PULT || aSeed == SeedType::SEED_CANTALOUPE_PULT || aSeed == SeedType::SEED_ICEBERG || aSeed == SeedType::SEED_ELECTRIC_CURRANT || aSeed == SeedType::SEED_ELECTRIC_PEA) && !Cheats_IsLabMap() && (gLawnApp == nullptr || !gLawnApp->HasSeedType(aSeed)))
            continue;
        if (Gods_IsGod(aSeed) && CustomMaps_EditorActive())
            continue;   // v4.02 (Bubba): "gods only in the gods and sandbox", so not in the Map Editor
        // v4.69 (Bubba): the Mega Bowling Bulb is always there, on the Plants tab next to the Bowling Bulb and with the other Megas
        if (IsUpgradeEntry(aSeed) == (theTab == PTAB_UPGRADES) || aSeed == SeedType::SEED_MEGA_BOWLING_BULB)
            aList.push_back(i);
    }
    return aList;
}

static Rect ZombieTabRect(int theTab)
{
    return Rect(SLOTS_X + theTab * (TAB_W + 2), BAR_Y - TAB_H - 1, TAB_W, TAB_H);
}

static Rect PlantTabRect(Board* theBoard, int theTab)
{
    SeedBank* aBank = theBoard->mSeedBank.get();
    return Rect(aBank->mX + 10 + theTab * (TAB_W + 2), aBank->mY + aBank->mHeight, TAB_W, TAB_H);
}

static int ZombieScrollMax()
{
    return std::max(0, static_cast<int>(ZombieBarEntries(gSandbox.mZombieTab).size()) - NUM_SLOTS);
}

struct SandboxBall
{
    ReanimationID   mReanimID;
    int             mRow;
    bool            mFire;
    bool            mGiant = false;   // PvZ 1.5 (v2.21): an ice ball that rolled over snow
};

struct SandboxVan
{
    ReanimationID   mReanimID;
    int             mCol;
    int             mRow;
    bool            mLanded;
};

static std::vector<SandboxBall> gBalls;
static std::vector<SandboxVan> gVans;

static const BackgroundType gSandboxMaps[SANDBOX_NUM_MAPS] = {
    BackgroundType::BACKGROUND_1_DAY,
    BackgroundType::BACKGROUND_2_NIGHT,
    BackgroundType::BACKGROUND_3_POOL,
    BackgroundType::BACKGROUND_4_FOG,
    BackgroundType::BACKGROUND_5_ROOF,
    BackgroundType::BACKGROUND_6_BOSS,
    BackgroundType::BACKGROUND_1_DAY,   // Sky: the airship picture is drawn over a day lawn's grid
    BackgroundType::BACKGROUND_1_DAY,   // Marsh: Danny's marsh picture over a day lawn's grid
    BackgroundType::BACKGROUND_1_DAY,   // Wall: Danny's Great Wall picture over a day lawn's grid (pots needed)
    BackgroundType::BACKGROUND_6_BOSS,  // v2.36 Snow Roof: the Blizzard holiday's snowy roof picture over the 5-10 roof
    BackgroundType::BACKGROUND_3_POOL,  // v3.14 Sea: every lane water, drawn like the Deep Sea
    BackgroundType::BACKGROUND_1_DAY,   // v3.95 Lab: Bubba's Zombie Lab picture over a day lawn's grid
    BackgroundType::BACKGROUND_1_DAY,   // v4.37 Forest: Bubba's forest lawn over a day lawn's grid (no bushes on it until you place some)
};

static const char* gSandboxMapNames[SANDBOX_NUM_MAPS] = { "Day", "Night", "Pool", "Fog", "Roof", "Moon", "Sky", "Marsh", "Wall", "Snow Roof", "Sea", "Lab", "Forest" };

static bool SkyCityBeaten(LawnApp* theApp)
{
    return theApp->mPlayerInfo && theApp->mPlayerInfo->mPurchases[PURCHASE_SKY_CITY_BEATEN] > 0;
}

static bool SandboxMapOpen(LawnApp* theApp, int theMap)
{
    if (theMap == SANDBOX_SKY_MAP)
        return SkyCityBeaten(theApp);
    if (theMap == SANDBOX_MARSH_MAP)
        return DinoMarshBeaten(theApp);
    if (theMap == SANDBOX_GREAT_WALL_MAP)
        return Cheats_GreatWallOpen(theApp);
    if (theMap == SANDBOX_SEA_MAP)
        return DeepSeaBeaten(theApp);   // v3.14
    return true;
}

static bool SandboxOnGreatWall()
{
    return (gSandbox.mActive && gSandbox.mMap % SANDBOX_NUM_MAPS == SANDBOX_GREAT_WALL_MAP) ||
        (CustomMaps_IsPlaying() && CustomMaps_PlayingLawn() == SANDBOX_GREAT_WALL_MAP);   // PvZ 1.5: a custom map on the Wall
}

// v2.36: the Snow Roof map (Sandbox, or a custom map on it)
bool Cheats_IsSnowRoofMap()
{
    return (gSandbox.mActive && gSandbox.mMap % SANDBOX_NUM_MAPS == SANDBOX_SNOW_ROOF_MAP) ||
        (CustomMaps_IsPlaying() && CustomMaps_PlayingLawn() == SANDBOX_SNOW_ROOF_MAP);
}

static int NextSandboxMap(LawnApp* theApp, int theMap)
{
    for (int i = 1; i <= SANDBOX_NUM_MAPS; i++)
    {
        int aMap = (theMap + i) % SANDBOX_NUM_MAPS;
        if (SandboxMapOpen(theApp, aMap))
            return aMap;
    }
    return 0;
}

static int PrevSandboxMap(LawnApp* theApp, int theMap)
{
    for (int i = 1; i <= SANDBOX_NUM_MAPS; i++)
    {
        int aMap = (theMap - i + SANDBOX_NUM_MAPS * 2) % SANDBOX_NUM_MAPS;
        if (SandboxMapOpen(theApp, aMap))
            return aMap;
    }
    return 0;
}

bool Cheats_IsMarshMap()
{
    return Cheats_IsDinoMarsh() || (gSandbox.mActive && gSandbox.mMap % SANDBOX_NUM_MAPS == SANDBOX_MARSH_MAP) ||
        (CustomMaps_IsPlaying() && CustomMaps_PlayingLawn() == SANDBOX_MARSH_MAP);
}

// v3.14: the Sea map (Sandbox, or a custom map on it): all water, the Deep Sea's look and rules
bool Cheats_IsSeaMap()
{
    return (gSandbox.mActive && gSandbox.mMap % SANDBOX_NUM_MAPS == SANDBOX_SEA_MAP) ||
        (CustomMaps_IsPlaying() && CustomMaps_PlayingLawn() == SANDBOX_SEA_MAP);
}

// v3.95 (Bubba: "add sandbox to zombie lab"): the Lab map (Sandbox, or a custom map on it)
bool Cheats_IsLabMap()
{
    return (gSandbox.mActive && gSandbox.mMap % SANDBOX_NUM_MAPS == SANDBOX_LAB_MAP) ||
        (CustomMaps_IsPlaying() && CustomMaps_PlayingLawn() == SANDBOX_LAB_MAP);
}

// v4.37 (Bubba): the Forest lawn: a Forest level, the Sandbox map or a custom map on it
bool Cheats_IsForestMap()
{
    return Cheats_IsForest() || Cheats_IsThunderstrike() || Versus_IsOnLawn(VERSUS_LAWN_FOREST) || (gSandbox.mActive && gSandbox.mMap % SANDBOX_NUM_MAPS == SANDBOX_FOREST_MAP) ||
        (CustomMaps_IsPlaying() && CustomMaps_PlayingLawn() == SANDBOX_FOREST_MAP);
}

bool Cheats_IsSkyMap()
{
    return Cheats_IsSkyCity() || (gSandbox.mActive && gSandbox.mMap % SANDBOX_NUM_MAPS == SANDBOX_SKY_MAP) ||
        (CustomMaps_IsPlaying() && CustomMaps_PlayingLawn() == SANDBOX_SKY_MAP);
}

bool Cheats_IsSandbox()
{
    return gSandbox.mActive;
}

// ---- PvZ 1.5 (v2.19): weather and the Shift+F6 freeze ----
static int gSandboxWeather = WEATHER_CLEAR;
static bool gSandboxFrozen = false;
static const char* kWeatherNames[NUM_WEATHERS] = { "CLEAR", "RAIN", "STORM", "SNOW", "BLIZZARD", "STORMY NIGHT", "LIGHTNING STORM" };

int Cheats_SandboxWeather()
{
    if (Cheats_IsThunderstrike() || AbandonedDave_Lightning())
        return WEATHER_LIGHTNING;  // v4.92 (v5.02: a weather of its own)
    if (gChallenge.mType == CHALLENGE_HOLIDAY_BLIZZARD || Cheats_BlizzardWeatherBoard())
        return WEATHER_BLIZZARD;   // v2.22: the Blizzard holiday special (v2.70: and Blizzard Survival)
    if (gSandbox.mActive)
        return gSandboxWeather;
    return CustomMaps_PlayingWeather();
}

bool Cheats_WeatherRain()
{
    int aWeather = Cheats_SandboxWeather();
    return Cheats_SkyStorm() || aWeather == WEATHER_RAIN || aWeather == WEATHER_STORM || aWeather == WEATHER_LIGHTNING || aWeather == WEATHER_STORMY_NIGHT;
}

bool Cheats_WeatherStorm()
{
    int aWeather = Cheats_SandboxWeather();
    return Cheats_SkyStorm() || aWeather == WEATHER_STORM || aWeather == WEATHER_LIGHTNING;
}

bool Cheats_SandboxFrozen()
{
    return gSandbox.mActive && gSandboxFrozen;
}

static Board* gWeatherBoard = nullptr;
static bool gRainSoundOn = false;

static void UpdateWeather(Board* theBoard)
{
    int aWeather = Cheats_SandboxWeather();
    bool aRain = aWeather == WEATHER_RAIN || aWeather == WEATHER_STORM || aWeather == WEATHER_LIGHTNING || aWeather == WEATHER_STORMY_NIGHT;
    if (gWeatherBoard != theBoard)
    {
        gWeatherBoard = theBoard;
        gRainSoundOn = false;
        SkyCity_ResetStorm();
    }
    if (aRain != gRainSoundOn)
    {
        gRainSoundOn = aRain;
        if (aRain)
            theBoard->mApp->PlayFoley(FoleyType::FOLEY_RAIN);
        else
            theBoard->mApp->mSoundSystem->StopFoley(FoleyType::FOLEY_RAIN);
    }
    if (aWeather == WEATHER_STORM || aWeather == WEATHER_LIGHTNING)
        SkyCity_UpdateStorm(theBoard);   // thunder and lightning flashes, like Sky 5
    Blizzard_Update(theBoard);           // v2.20: snow piles, snowballs, slowed plants
}

// snowflakes drifting down, drawn with the weather (over the zombies, under the seed bank)
void Cheats_DrawSnow(Board* theBoard, Graphics* g)
{
    Graphics aLawnG(*g);
    aLawnG.mTransX -= LawnCam();   // v4.80: the snow on the lawn scrolls with it, the falling flakes don't
    aLawnG.mTransY -= LawnCamY();
    Blizzard_Draw(theBoard, &aLawnG);   // v2.20: snow piles and snowballs
    int aWeather = Cheats_SandboxWeather();
    if (aWeather != WEATHER_SNOW && aWeather != WEATHER_BLIZZARD)
        return;
    bool aBlizzard = aWeather == WEATHER_BLIZZARD;
    g->SetColor(Color(220, 232, 255, aBlizzard ? 70 : 40));
    g->FillRect(-1000, -1000, 2800, 2600);
    int aTime = theBoard->mEffectCounter * (aBlizzard ? 3 : 1);   // a blizzard blows hard
    for (int i = 0; i < (aBlizzard ? 320 : 140); i++)
    {
        int aSeed = (i * 7919 + 104729) % 10007;
        int aSpeed = 1 + aSeed % 3;                  // big flakes fall faster
        int aSize = 2 + aSeed % 3;
        int y = (aSeed * 13 + aTime * aSpeed / 2) % 660 - 30;
        int aSway = static_cast<int>(12.0f * sinf((aTime + aSeed) * 0.02f));
        int x = (aSeed * 31 + aTime / 4) % 860 - 30 + aSway;
        g->SetColor(Color(255, 255, 255, 150 + aSeed % 100));
        g->FillRect(x, y, aSize, aSize);
    }
}

static void DrawButtonBox(Graphics* g, int x, int y, int w, int h, bool theLit, const Color& theEdge);

static Rect WeatherButtonRect()
{
    return Rect(700, (CustomMaps_EditorActive() ? 114 : 66) + PlantFood_ButtonShift(gLawnApp ? gLawnApp->mBoard : nullptr), 92, 22);   // under the speed button (the editor's SAVE)
}

static void DrawWeatherButton(Board* theBoard, Graphics* g)
{
    if (!gSandbox.mActive || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    Rect aRect = WeatherButtonRect();
    bool aOn = gSandboxWeather != WEATHER_CLEAR;
    DrawButtonBox(g, aRect.mX, aRect.mY, aRect.mWidth, aRect.mHeight, aOn, aOn ? Color(140, 190, 255) : Color(200, 200, 200));
    std::string aText = gSandboxWeather == WEATHER_CLEAR ? "WEATHER: CLEAR" : kWeatherNames[gSandboxWeather];
    float aWide = static_cast<float>(FONT_BRIANNETOD12->StringWidth(aText));
    float aScale = std::min(1.0f, (aRect.mWidth - 6) / aWide);   // v5.02: a long name is squeezed to fit the button
    SexyMatrix3 aMatrix;
    PvzpScaleTransformMatrix(aMatrix, aRect.mX + (aRect.mWidth - aWide * aScale) / 2.0f + g->mTransX, aRect.mY + 16.0f + g->mTransY, aScale, 1.0f);
    PvzpDrawStringMatrix(g, FONT_BRIANNETOD12, aMatrix, aText, aOn ? Color(200, 225, 255) : Color(235, 235, 235));
    if (gSandboxFrozen && !CustomMaps_EditorActive())
    {
        g->SetColor(Color(0, 0, 0, 140));
        g->FillRect(290, 88, 220, 26);
        PvzpDrawString(g, "LAWN FROZEN  (Shift+F6)", 400, 106, FONT_BRIANNETOD12, Color(170, 220, 255), DS_ALIGN_CENTER);
    }
}

static bool ClickWeatherButton(Board* theBoard, int x, int y, int theClickCount)
{
    if (!gSandbox.mActive || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING || !WeatherButtonRect().Contains(x, y))
        return false;
    int aStep = theClickCount < 0 ? NUM_WEATHERS - 1 : 1;   // right click goes back
    gSandboxWeather = (gSandboxWeather + aStep) % NUM_WEATHERS;
    theBoard->mApp->PlaySample(SOUND_TAP);
    return true;
}

// =====================================================================================
//  PvZ 1.5 (v2.36): any Adventure level's waves, for the Sandbox LEVELS button and the
//  Map Editor's NEW MAP presets. The board is switched to Adventure on that level for a
//  moment, the game's own PickZombieWaves runs, and everything is put back.
// =====================================================================================
static int LevelMap(int theLevel)   // the Sandbox lawn for an Adventure level
{
    return theLevel >= 50 ? 5 : std::clamp((theLevel - 1) / 10, 0, 4);
}

static std::vector<std::vector<int>> LevelWaves(Board* theBoard, int theLevel)
{
    LawnApp* aApp = theBoard->mApp;
    GameMode aMode = aApp->mGameMode;
    int aLevel = theBoard->mLevel, aNumWaves = theBoard->mNumWaves;
    bool aSawYeti = aApp->mSawYeti;
    static ZombieType sWaves[MAX_ZOMBIE_WAVES][MAX_ZOMBIES_IN_WAVE];
    bool aAllowed[100];
    memcpy(sWaves, theBoard->mZombiesInWave, sizeof(sWaves));
    memcpy(aAllowed, theBoard->mZombieAllowed, sizeof(aAllowed));

    aApp->mGameMode = GameMode::GAMEMODE_ADVENTURE;
    theBoard->mLevel = theLevel;
    memset(theBoard->mZombieAllowed, 0, sizeof(theBoard->mZombieAllowed));
    theBoard->InitZombieWavesForLevel(theLevel);
    theBoard->PickZombieWaves();

    std::vector<std::vector<int>> aResult;
    for (int w = 0; w < std::min(theBoard->mNumWaves, static_cast<int>(MAX_ZOMBIE_WAVES)); w++)
    {
        std::vector<int> aWave;
        for (int i = 0; i < MAX_ZOMBIES_IN_WAVE; i++)
        {
            ZombieType aType = theBoard->mZombiesInWave[w][i];
            if (aType == ZombieType::ZOMBIE_INVALID)
                break;
            if (aType == ZombieType::ZOMBIE_BOSS || aType == ZombieType::ZOMBIE_BACKUP_DANCER || aType < 0 || aType >= ZombieType::NUM_ZOMBIE_TYPES)
                continue;
            aWave.push_back(aType);
        }
        aResult.push_back(aWave);
    }

    aApp->mGameMode = aMode;
    theBoard->mLevel = aLevel;
    theBoard->mNumWaves = aNumWaves;
    aApp->mSawYeti = aSawYeti;
    memcpy(theBoard->mZombiesInWave, sWaves, sizeof(sWaves));
    memcpy(theBoard->mZombieAllowed, aAllowed, sizeof(aAllowed));
    return aResult;
}

struct SandboxLevelRun
{
    int                             mLevel = 0;
    int                             mOnlyWave = -1;       // one wave, or -1 for the full level
    bool                            mWaitingForLawn = false;
    bool                            mActive = false;      // the full level is still sending waves
    std::vector<std::vector<int>>   mWaves;
    int                             mNext = 0;
    int                             mTimer = 0;
    int                             mMsgTime = 0;
    std::string                     mMsg;
    bool                            mMsgRed = false;
};
static SandboxLevelRun gLevelRun;
static bool gLevelPanel = false;
static int gPickLevel = 0;                              // the level picked in the panel (0 none)
static std::vector<std::vector<int>> gPickWaves;

static const int LEVEL_WAVE_TICKS = 2500;              // the next wave comes after 25 seconds...
static const int LEVEL_WAVE_EMPTY_TICKS = 500;         // ...or 5 seconds after the last zombie is gone

static std::string LevelName(int theLevel) { return std::format("{}-{}", (theLevel - 1) / 10 + 1, (theLevel - 1) % 10 + 1); }

static void LevelMessage(const std::string& theText, bool theRed)
{
    gLevelRun.mMsg = theText;
    gLevelRun.mMsgRed = theRed;
    gLevelRun.mMsgTime = 250;
}

static void SpawnLevelWave(Board* theBoard, int theWave)
{
    if (theWave < 0 || theWave >= static_cast<int>(gLevelRun.mWaves.size()))
        return;
    const std::vector<int>& aWave = gLevelRun.mWaves[theWave];
    for (int aType : aWave)
    {
        if (aType == ZombieType::ZOMBIE_BOBSLED && !theBoard->CanAddBobSled())
        {
            for (int i = 0; i < 4; i++)
                theBoard->AddZombie(ZombieType::ZOMBIE_NORMAL, theWave);   // no ice for the bobsled: 4 plain zombies, like the game does
        }
        else
        {
            // v2.37: the lawn isn't the level's, so pool zombies with no pool come in a ducky tube (like custom maps)
            if ((aType == ZombieType::ZOMBIE_SNORKEL || aType == ZombieType::ZOMBIE_DOLPHIN_RIDER) && !theBoard->StageHasPool())
                aType = ZombieType::ZOMBIE_DUCKY_TUBE;
            theBoard->AddZombie(static_cast<ZombieType>(aType), theWave);
        }
    }
    int aCount = static_cast<int>(gLevelRun.mWaves.size());
    bool aFlag = std::find(aWave.begin(), aWave.end(), static_cast<int>(ZombieType::ZOMBIE_FLAG)) != aWave.end();
    bool aFinal = theWave == aCount - 1 && gLevelRun.mOnlyWave < 0;
    if (aFinal)
    {
        theBoard->mApp->PlaySample(SOUND_FINALWAVE);
        LevelMessage(std::format("{}: FINAL WAVE!", LevelName(gLevelRun.mLevel)), true);
    }
    else if (aFlag)
    {
        theBoard->mApp->PlaySample(SOUND_HUGE_WAVE);
        LevelMessage(std::format("{}: A HUGE WAVE! ({}/{})", LevelName(gLevelRun.mLevel), theWave + 1, aCount), true);
    }
    else
    {
        theBoard->mApp->PlaySample(SOUND_SIREN);
        LevelMessage(std::format("{}: WAVE {}/{}", LevelName(gLevelRun.mLevel), theWave + 1, aCount), false);
    }
}

static void BeginLevelRun(Board* theBoard)
{
    if (gLevelRun.mOnlyWave >= 0)
    {
        SpawnLevelWave(theBoard, gLevelRun.mOnlyWave);
        gLevelRun.mActive = false;
        return;
    }
    gLevelRun.mActive = true;
    gLevelRun.mNext = 0;
    gLevelRun.mTimer = 300;   // 3 seconds to get ready
    LevelMessage(std::format("LEVEL {}: {} WAVES COMING!", LevelName(gLevelRun.mLevel), gLevelRun.mWaves.size()), false);
}

static void UpdateLevelRun(Board* theBoard)
{
    if (gLevelRun.mMsgTime > 0)
        gLevelRun.mMsgTime--;
    if (!gLevelRun.mActive || CustomMaps_LawnStill() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    int aAlive = 0;
    for (Zombie* aZombie : theBoard->mZombies)
        if (!aZombie->mDead && !aZombie->IsDeadOrDying() && !aZombie->mMindControlled)
            aAlive++;
    if (gLevelRun.mNext < static_cast<int>(gLevelRun.mWaves.size()))
    {
        if (aAlive == 0 && gLevelRun.mTimer > LEVEL_WAVE_EMPTY_TICKS)
            gLevelRun.mTimer = LEVEL_WAVE_EMPTY_TICKS;
        if (--gLevelRun.mTimer <= 0)
        {
            SpawnLevelWave(theBoard, gLevelRun.mNext++);
            gLevelRun.mTimer = LEVEL_WAVE_TICKS;
        }
    }
    else if (aAlive == 0)
    {
        gLevelRun.mActive = false;
        theBoard->mApp->PlaySample(SOUND_WINMUSIC);
        LevelMessage(std::format("LEVEL {} BEATEN!", LevelName(gLevelRun.mLevel)), false);
    }
}

static Rect LevelsButtonRect()      { return Rect(700, 90 + PlantFood_ButtonShift(gLawnApp ? gLawnApp->mBoard : nullptr), 92, 22); }   // under the weather button
static Rect LevelPanelRect()        { return Rect(100, 80, 600, 400); }
static Rect LevelPanelClose()       { return Rect(600, 86, 90, 24); }
static Rect LevelPanelStop()        { return Rect(500, 86, 90, 24); }
static Rect LevelPickRect(int i)    { return Rect(115 + (i % 10) * 57, 122 + (i / 10) * 40, 52, 34); }
static Rect LevelFullRect()         { return Rect(115, 345, 110, 28); }
static Rect LevelWaveRect(int i)    { return Rect(235 + (i % 12) * 38, 345 + (i / 12) * 32, 34, 28); }

// Shift+F5, and since v5.27 the MAP button on phones (Bubba). theDir: 1 next, -1 back
static void SwitchSandboxMap(Board* theBoard, int theDir)
{
    LawnApp* aApp = theBoard->mApp;
    if (CustomMaps_EditorActive())
    {
        CustomMaps_Capture(theBoard, CustomMaps_EditMap());   // PvZ 1.5: keep the map on the next lawn
        Cheats_EditorChangeLawn(aApp, theDir);
        return;
    }
    if (gSandbox.mMap % SANDBOX_NUM_MAPS == SANDBOX_LAB_MAP)
    {
        aApp->PlaySample(SOUND_BUZZER);   // v3.96 (Bubba): the Lab Sandbox is only ever the lab
        return;
    }
    auto aStep = [&](int theMap) { return theDir < 0 ? PrevSandboxMap(aApp, theMap) : NextSandboxMap(aApp, theMap); };
    gSandbox.mMap = aStep(gSandbox.mMap % SANDBOX_NUM_MAPS);
    if (gSandbox.mMap == SANDBOX_LAB_MAP)
        gSandbox.mMap = aStep(gSandbox.mMap);   // and the normal Sandbox never goes there
    if (gSandbox.mMap == SANDBOX_SNOW_ROOF_MAP && gSandboxWeather == WEATHER_CLEAR)
        gSandboxWeather = WEATHER_SNOW;   // v2.36: it's snowing on the Snow Roof
    gSandbox.mPendingStart = true;   // rebuilt next frame on the new map
}

// v5.27 (Bubba): phones have no Shift+F5, so the map's name at the right end of the bar is a button there
#if defined(__ANDROID__) || defined(PVZ15_MAP_BUTTON)
static const bool MAP_BUTTON = true;
#else
static const bool MAP_BUTTON = false;
#endif
static Rect MapButtonRect()         { return Rect(707, BAR_Y + 1, 87, BAR_H - 4); }

static bool ClickMapButton(Board* theBoard, int x, int y, int theClickCount)
{
    if (!MAP_BUTTON || !gSandbox.mActive || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING || !MapButtonRect().Contains(x, y))
        return false;
    theBoard->mApp->PlaySample(SOUND_TAP);
    SwitchSandboxMap(theBoard, theClickCount < 0 ? -1 : 1);
    return true;
}

static bool LevelsButtonShown(Board* theBoard)
{
    return gSandbox.mActive && !CustomMaps_EditorActive() && theBoard->mApp->mGameScene == GameScenes::SCENE_PLAYING;
}

static void DrawLevelsButton(Board* theBoard, Graphics* g)
{
    if (!LevelsButtonShown(theBoard))
        return;
    Rect aRect = LevelsButtonRect();
    bool aOn = gLevelRun.mActive || gLevelPanel;
    DrawButtonBox(g, aRect.mX, aRect.mY, aRect.mWidth, aRect.mHeight, aOn, aOn ? Color(255, 200, 120) : Color(200, 200, 200));
    std::string aText = gLevelRun.mActive ? std::format("{}: {}/{}", LevelName(gLevelRun.mLevel), gLevelRun.mNext, gLevelRun.mWaves.size()) : std::string("LEVELS");
    PvzpDrawString(g, aText, aRect.mX + aRect.mWidth / 2, aRect.mY + 16, FONT_BRIANNETOD12, aOn ? Color(255, 225, 170) : Color(235, 235, 235), DS_ALIGN_CENTER);

    if (gLevelRun.mMsgTime > 0 && !gLevelPanel)
    {
        int aAlpha = std::min(255, gLevelRun.mMsgTime * 6);
        g->SetColor(Color(0, 0, 0, aAlpha * 140 / 255));
        g->FillRect(200, 118, 400, 30);
        PvzpDrawString(g, gLevelRun.mMsg, 400, 139, FONT_HOUSEOFTERROR20,
            gLevelRun.mMsgRed ? Color(255, 90, 70, aAlpha) : Color(255, 235, 160, aAlpha), DS_ALIGN_CENTER);
    }
    if (!gLevelPanel)
        return;

    Rect aPanel = LevelPanelRect();
    g->SetColor(Color(25, 30, 20, 235));
    g->FillRect(aPanel);
    g->SetColor(Color(140, 230, 90));
    g->DrawRect(aPanel.mX, aPanel.mY, aPanel.mWidth - 1, aPanel.mHeight - 1);
    PvzpDrawString(g, "SEND A LEVEL'S ZOMBIES", 115, 105, FONT_HOUSEOFTERROR20, Color(255, 230, 120), DS_ALIGN_LEFT);
    DrawButtonBox(g, LevelPanelClose().mX, LevelPanelClose().mY, LevelPanelClose().mWidth, LevelPanelClose().mHeight, false, Color(200, 200, 200));
    PvzpDrawString(g, "CLOSE", LevelPanelClose().mX + 45, LevelPanelClose().mY + 17, FONT_BRIANNETOD12, Color(235, 235, 235), DS_ALIGN_CENTER);
    if (gLevelRun.mActive)
    {
        DrawButtonBox(g, LevelPanelStop().mX, LevelPanelStop().mY, LevelPanelStop().mWidth, LevelPanelStop().mHeight, true, Color(255, 120, 100));
        PvzpDrawString(g, "STOP LEVEL", LevelPanelStop().mX + 45, LevelPanelStop().mY + 17, FONT_BRIANNETOD12, Color(255, 190, 170), DS_ALIGN_CENTER);
    }
    for (int i = 0; i < 50; i++)
    {
        Rect aRect = LevelPickRect(i);
        bool aSel = gPickLevel == i + 1;
        DrawButtonBox(g, aRect.mX, aRect.mY, aRect.mWidth, aRect.mHeight, aSel, aSel ? Color(255, 230, 120) : Color(170, 200, 150));
        PvzpDrawString(g, LevelName(i + 1), aRect.mX + aRect.mWidth / 2, aRect.mY + 23, FONT_BRIANNETOD16, aSel ? Color(255, 235, 150) : Color(240, 240, 230), DS_ALIGN_CENTER);
    }
    if (gPickLevel == 0)
    {
        PvzpDrawString(g, "Pick a level, then one wave or the full level. Your lawn and plants stay.", 400, 352, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_CENTER);
        return;
    }
    PvzpDrawString(g, std::format("{} has {} waves:", LevelName(gPickLevel), gPickWaves.size()), 115, 338, FONT_BRIANNETOD12, Color(200, 230, 180), DS_ALIGN_LEFT);
    DrawButtonBox(g, LevelFullRect().mX, LevelFullRect().mY, LevelFullRect().mWidth, LevelFullRect().mHeight, true, Color(255, 200, 120));
    PvzpDrawString(g, "FULL LEVEL", LevelFullRect().mX + 55, LevelFullRect().mY + 19, FONT_BRIANNETOD12, Color(255, 225, 170), DS_ALIGN_CENTER);
    for (int i = 0; i < std::min(static_cast<int>(gPickWaves.size()), 48); i++)
    {
        Rect aRect = LevelWaveRect(i);
        bool aFlag = std::find(gPickWaves[i].begin(), gPickWaves[i].end(), static_cast<int>(ZombieType::ZOMBIE_FLAG)) != gPickWaves[i].end();
        DrawButtonBox(g, aRect.mX, aRect.mY, aRect.mWidth, aRect.mHeight, false, aFlag ? Color(255, 120, 100) : Color(200, 200, 200));
        PvzpDrawString(g, std::format("{}", i + 1), aRect.mX + aRect.mWidth / 2, aRect.mY + 19, FONT_BRIANNETOD12, aFlag ? Color(255, 170, 150) : Color(235, 235, 235), DS_ALIGN_CENTER);
    }
}

// ---- v4.80 (Bubba): "Add 16 rows and collums and both in level editor and sandbox, you can pick up to 25" ----
// The panel and the big lawns themselves are in LongLawn.cpp.
static Rect SizeButtonRect()        { return Rect(700, 114 + PlantFood_ButtonShift(gLawnApp ? gLawnApp->mBoard : nullptr), 92, 22); }   // under LEVELS
static bool      gKeepPlants = false;   // the Sandbox was made again for its new size: what was planted goes back on
static CustomMap gKeptLawn;

static void DrawSizeButton(Board* theBoard, Graphics* g)
{
    if (!LevelsButtonShown(theBoard) || gLevelPanel)
        return;
    Rect aRect = SizeButtonRect();
    bool aOn = LongLawn_Scrolls();
    DrawButtonBox(g, aRect.mX, aRect.mY, aRect.mWidth, aRect.mHeight, aOn, aOn ? Color(255, 200, 120) : Color(200, 200, 200));
    PvzpDrawString(g, std::format("SIZE {}x{}", LawnCols(), LawnLanes(theBoard->StageHas6Rows())), aRect.mX + aRect.mWidth / 2, aRect.mY + 16,
        FONT_BRIANNETOD12, aOn ? Color(255, 225, 170) : Color(235, 235, 235), DS_ALIGN_CENTER);
}

static bool ClickSize(Board* theBoard, int x, int y, int theClickCount)
{
    if (LongLawn_SizeMouseDown(theBoard, x, y, theClickCount))
        return true;
    if (!LevelsButtonShown(theBoard) || gLevelPanel || !SizeButtonRect().Contains(x, y))
        return false;
    if (theClickCount > 0)
    {
        LongLawn_OpenSize(theBoard);
        theBoard->mApp->PlaySample(SOUND_TAP);
    }
    return true;
}

bool Cheats_PanelOpen()
{
    return gSandbox.mActive && (gLevelPanel || LongLawn_SizeOpen() || CustomMaps_PanelOpen());
}

void Cheats_PickedLawnSize(int& theCols, int& theRows)
{
    if (gSandbox.mActive && !CustomMaps_EditorActive())
    {
        theCols = gSandbox.mCols;
        theRows = gSandbox.mRows;
    }
    else if (CustomMaps_EditorActive() || CustomMaps_IsPlaying())
    {
        const CustomMap& aMap = CustomMaps_EditorActive() ? CustomMaps_EditMap() : CustomMaps_PlayMap();
        theCols = aMap.mCols;
        theRows = aMap.mRows;
    }
}

void Cheats_SetLawnSize(Board* theBoard, int theCols, int theRows)
{
    if (CustomMaps_EditorActive())
        CustomMaps_Resize(theBoard, CustomMaps_EditMap(), theCols, theRows);
    else
    {
        CustomMaps_Resize(theBoard, gKeptLawn, theCols, theRows);
        gKeepPlants = true;
        gSandbox.mCols = theCols;
        gSandbox.mRows = theRows;
    }
    gSandbox.mPendingStart = true;   // rebuilt next frame, then what was on it goes back
}

static void StartLevelRun(Board* theBoard, int theWave)
{
    gLevelRun = SandboxLevelRun();
    gLevelRun.mLevel = gPickLevel;
    gLevelRun.mOnlyWave = theWave;
    gLevelRun.mWaves = gPickWaves;
    gLevelPanel = false;
    BeginLevelRun(theBoard);   // v2.37: on the lawn as it is, plants kept (it used to switch to the level's own lawn)
}

static bool ClickLevels(Board* theBoard, int x, int y, int theClickCount)
{
    if (!LevelsButtonShown(theBoard))
        return false;
    if (!gLevelPanel)
    {
        if (!LevelsButtonRect().Contains(x, y))
            return false;
        if (theClickCount > 0)
        {
            gLevelPanel = true;
            theBoard->mApp->PlaySample(SOUND_TAP);
        }
        return true;
    }
    if (theClickCount < 0)
        return true;   // the panel takes every click while it's open
    LawnApp* aApp = theBoard->mApp;
    if (LevelPanelClose().Contains(x, y) || !LevelPanelRect().Contains(x, y))
    {
        gLevelPanel = false;
        aApp->PlaySample(SOUND_TAP);
        return true;
    }
    if (gLevelRun.mActive && LevelPanelStop().Contains(x, y))
    {
        gLevelRun.mActive = false;
        LevelMessage("LEVEL STOPPED", false);
        aApp->PlaySample(SOUND_TAP);
        return true;
    }
    for (int i = 0; i < 50; i++)
    {
        if (!LevelPickRect(i).Contains(x, y))
            continue;
        gPickLevel = i + 1;
        gPickWaves = LevelWaves(theBoard, gPickLevel);
        aApp->PlaySample(SOUND_TAP);
        return true;
    }
    if (gPickLevel > 0 && !gPickWaves.empty())
    {
        if (LevelFullRect().Contains(x, y))
        {
            aApp->PlaySample(SOUND_GRAVEBUTTON);
            StartLevelRun(theBoard, -1);
            return true;
        }
        for (int i = 0; i < std::min(static_cast<int>(gPickWaves.size()), 48); i++)
        {
            if (!LevelWaveRect(i).Contains(x, y))
                continue;
            aApp->PlaySample(SOUND_GRAVEBUTTON);
            StartLevelRun(theBoard, i);
            return true;
        }
    }
    return true;
}

void Cheats_RequestSandbox(LawnApp* theApp)
{
    (void)theApp;
    gSandbox.mPendingStart = true;
    gSandbox.mMap = 0;
    gSandbox.mCols = MAX_GRID_SIZE_X;   // v4.80
    gSandbox.mRows = 0;
    gKeepPlants = false;
    gSandbox.mHeldZombie = -1;
    CustomMaps_SetEditor(false);
    gSandboxWeather = WEATHER_CLEAR;   // a new Sandbox starts clear and moving
    gSandboxFrozen = false;
    gLevelRun = SandboxLevelRun();     // v2.36
    gLevelPanel = false;
    gPickLevel = 0;
}

void Cheats_SetSandboxMap(int theMap)
{
    gSandbox.mMap = theMap;   // v3.95: the Zombie Lab page's LAB SANDBOX
}

// PvZ 1.5: the Map Editor is the Sandbox on the map's lawn, with the map put on it
static void RequestMapEditor(LawnApp* theApp, const CustomMap& theMap)
{
    (void)theApp;
    CustomMaps_EditMap() = theMap;
    CustomMaps_SetEditor(true);
    gSandboxWeather = std::clamp(theMap.mWeather, 0, NUM_WEATHERS - 1);
    gSandboxFrozen = false;
    gSandbox.mPendingStart = true;
    gSandbox.mMap = theMap.mLawn;
    gSandbox.mHeldZombie = -1;
}

void Cheats_EditorChangeLawn(LawnApp* theApp, int theDir)
{
    CustomMap& aMap = CustomMaps_EditMap();
    aMap.mLawn = theDir < 0 ? PrevSandboxMap(theApp, aMap.mLawn) : NextSandboxMap(theApp, aMap.mLawn);
    gSandbox.mMap = aMap.mLawn;
    gSandbox.mPendingStart = true;   // rebuilt next frame, then the map goes back on
}

static bool PlayCustomMap(LawnApp* theApp, const std::string& theName)
{
    CustomMap aMap;
    if (!CustomMaps_Load(theName, aMap))
        return false;
    if (!SandboxMapOpen(theApp, aMap.mLawn))
        aMap.mLawn = 0;   // a lawn this save hasn't opened yet: play it on Day
    CustomMaps_PlayMap() = aMap;
    CustomMaps_SetPlaying(true);
    gChallenge.mPendingType = CHALLENGE_CUSTOM_MAP;
    gChallenge.mPendingLevel = CustomMaps_LevelForLawn(aMap.mLawn);
    return true;
}

static int PlantScrollMax(Board* theBoard)
{
    return std::max(0, static_cast<int>(PlantBankEntries(gSandbox.mPlantTab).size()) - theBoard->mSeedBank->mNumPackets);
}

static void FillSeedBank(Board* theBoard)
{
    std::vector<int> aList = PlantBankEntries(gSandbox.mPlantTab);
    gSandbox.mPlantScroll = std::clamp(gSandbox.mPlantScroll, 0, PlantScrollMax(theBoard));
    for (int i = 0; i < theBoard->mSeedBank->mNumPackets; i++)
    {
        int aIndex = gSandbox.mPlantScroll + i;
        int aEntry = aIndex < static_cast<int>(aList.size()) ? aList[aIndex] : -1;
        // Item slots are empty packets; the sandbox draws the rake or vase on them and handles their clicks
        theBoard->mSeedBank->mSeedPackets[i].SetPacketType(aEntry >= 0 && aEntry < ITEM_ENTRY ? SandboxPlantAt(aEntry) : SeedType::SEED_NONE, SeedType::SEED_NONE);
    }
}

static void StartSandbox(LawnApp* theApp)
{
    if (!gSandbox.mActive)
        gSandbox.mPrevEasyPlanting = theApp->mEasyPlantingCheat;
    gBalls.clear();
    gVans.clear();
    DinoMarsh_Reset();
    SandboxTiles_Reset();   // PvZ 1.5: a new lawn starts with no tiles
    gSandbox.mActive = true;
    gSandbox.mHeldZombie = -1;
    theApp->mEasyPlantingCheat = true;   // free planting, no recharge

    theApp->KillGameSelector();
    theApp->mGameMode = GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_1;
    theApp->mFirstTimeGameSelector = false;
    theApp->MakeNewBoard();

    Board* aBoard = theApp->mBoard;
    aBoard->InitLevel();
    theApp->mBoardResult = BoardResult::BOARDRESULT_NONE;
    theApp->mGameScene = GameScenes::SCENE_LEVEL_INTRO;

    // Skip the seed chooser and the intro
    FillSeedBank(aBoard);
    aBoard->mSeedBank->Move(SEED_BANK_OFFSET_X_END, 0);
    aBoard->mShowShovel = true;
    aBoard->mEnableGraveStones = true;
    aBoard->mMenuButton->mBtnNoDraw = false;
    aBoard->mSunMoney = 9990;

    theApp->StartPlaying();

    // v2.36: a level picked from LEVELS on another lawn starts once its lawn is up; any other rebuild stops it
    if (gLevelRun.mWaitingForLawn && !CustomMaps_EditorActive())
    {
        gLevelRun.mWaitingForLawn = false;
        BeginLevelRun(aBoard);
    }
    else
        gLevelRun = SandboxLevelRun();

    if (CustomMaps_EditorActive())   // PvZ 1.5: the Map Editor puts the map on the lawn
    {
        if (gPresetLevel > 0)   // v2.36: a NEW MAP copied from a level gets that level's waves
        {
            std::vector<std::vector<int>> aWaves = LevelWaves(aBoard, gPresetLevel);
            if (aWaves.size() > 50)
                aWaves.resize(50);
            if (!aWaves.empty())
                CustomMaps_EditMap().mWaves = aWaves;
            gPresetLevel = 0;
        }
        CustomMaps_ApplyLawn(aBoard, CustomMaps_EditMap());
        CustomMaps_ApplyZombies(aBoard, CustomMaps_EditMap());
    }
    else if (gKeepPlants)
        CustomMaps_ApplyLawn(aBoard, gKeptLawn);   // v4.80
    gKeepPlants = false;
}

void Cheats_UpdateApp(LawnApp* theApp)
{
    {
        // v2.28: a full-unlock profile made by an older version gets the newer unlocks (once each time one is loaded)
        static uint32_t sToppedUpId = 0xFFFFFFFFu;
        PlayerInfo* aPlayer = theApp->mPlayerInfo;
        if (aPlayer != nullptr && aPlayer->mId != sToppedUpId)
        {
            sToppedUpId = aPlayer->mId;
            if ((aPlayer->mPurchases[PURCHASE_GREAT_WALL_BEATEN] & BLOOM_MOVED) == 0)
            {
                // v4.55: the Bloom-o-rang is a Zombie Lab Endless reward now; whoever won her on Moon 1 keeps her
                aPlayer->mPurchases[PURCHASE_GREAT_WALL_BEATEN] |= BLOOM_MOVED;
                if (MoonLevelsBeaten(aPlayer) >= 1)
                    Gods_KeepBloomORang(aPlayer);
                aPlayer->SaveDetails();
            }
            if (uint32_t aBits = aPlayer->mPurchases[PURCHASE_GREAT_WALL_BEATEN]; (aBits & BULB_MOVED) == 0)
            {
                // v4.68: the Bowling Bulb moved from Moon 3 to Moon 8; whoever won him in v4.66 keeps him
                aPlayer->mPurchases[PURCHASE_GREAT_WALL_BEATEN] |= BULB_MOVED | ((aBits & SEEN_V466) != 0 && MoonLevelsBeaten(aPlayer) >= 3 ? BULB_KEPT : 0u);
                aPlayer->SaveDetails();
            }
            if ((aPlayer->mPurchases[DAVE_SLOT] & ACID_MOVED) == 0)
            {
                // v5.20: the Acid-shroom is a Zombie Lab Endless reward now; whoever beat Pot Fight before that keeps him
                aPlayer->mPurchases[DAVE_SLOT] |= ACID_MOVED;
                if (PotFight_Beaten(theApp))
                    Gods_KeepAcidShroom(aPlayer);
                aPlayer->SaveDetails();
            }
            if (Cheats_IsFullUnlockProfile(aPlayer))
            {
                ApplyFullUnlockMod(aPlayer);
                aPlayer->SaveDetails();
            }
        }
    }
    CheckHolidayUnlock(theApp);   // v2.22: playing in December unlocks the Blizzard holiday special
    Badges_Check(theApp);         // v2.24: badges that follow from the save
    GiveFirePeaToGarden(theApp);  // v4.10: a Fire Pea for the Zen Garden, once she's earned
    int aAuto = AutoBattle_TakeAction();
    if (aAuto == 0)
        aAuto = Versus_TakeAction();   // v4.29: PLAY AGAIN / MENU after a match
    if (aAuto == 0)
        aAuto = NotZen_TakeAction();   // v5.47
    if (aAuto != 0)
    {
        // v4.13: the AUTO levels' WATCH AGAIN / MENU buttons
        if (aAuto == 1 && (AutoBattle_Active() || Versus_Active() || NotZen_Active()))
        {
            gChallenge.mPendingType = gChallenge.mType;
            gChallenge.mPendingLevel = gChallenge.mLevel;
        }
        else
        {
            theApp->ShowGameSelector();
            return;
        }
    }
    if (gPendingLabEndless)
    {
        gPendingLabEndless = false;   // v3.94: Zombie Lab Endless, picked on the ZOMBIE LAB page
        if (theApp->mPlayerInfo)
            ZombieLab_StartEndless(theApp);
        return;
    }
    if (gPendingPurgatory)
    {
        gPendingPurgatory = false;   // v4.17: Zombie Purgatory, picked on the ZOMBIE LAB page
        if (theApp->mPlayerInfo)
            ZombieLab_StartEndless(theApp, false, true);
        return;
    }
    if (gPendingGods)
    {
        gPendingGods = false;   // v4.01: The Gods, picked on the ZOMBIE LAB page
        if (theApp->mPlayerInfo)
            ZombieLab_StartEndless(theApp, true);
        return;
    }
    if (gPendingDarkEndless)
    {
        gPendingDarkEndless = false;   // v3.76: Deep Dark Sea Endless, picked on the DEEP SEA tab
        if (theApp->mPlayerInfo)
            DeepSea_StartDarkEndless(theApp);
        return;
    }
    if (gChallenge.mPendingType != CHALLENGE_NONE)
    {
        gChallenge.mType = gChallenge.mPendingType;
        gChallenge.mLevel = gChallenge.mPendingLevel;
        gChallenge.mExtraLevel = gChallenge.mPendingExtraLevel;
        gChallenge.mPendingExtraLevel = 0;
        gChallenge.mWorld = gChallenge.mPendingWorld;
        gChallenge.mPendingWorld = CHALLENGE_NONE;
        gChallenge.mDark = gChallenge.mPendingDark;   // v3.54
        gChallenge.mPendingDark = false;
        gChallenge.mPendingType = CHALLENGE_NONE;
        if (theApp->mPlayerInfo)
            StartChallenge(theApp);
        else
            gChallenge = ModChallengeState();
        return;
    }

    if (!gSandbox.mPendingStart)
        return;
    if (theApp->mPlayerInfo == nullptr)
    {
        gSandbox.mPendingStart = false;
        return;
    }

    gSandbox.mPendingStart = false;
    StartSandbox(theApp);
}

void Cheats_LeaveSandbox(LawnApp* theApp)
{
    if (!gSandbox.mActive)
        return;
    gSandbox.mActive = false;
    gSandbox.mHeldZombie = -1;
    gBalls.clear();
    gVans.clear();
    SandboxTiles_Reset();   // PvZ 1.5
    CustomMaps_SetEditor(false);
    gSandboxFrozen = false;
    gLevelRun = SandboxLevelRun();   // v2.36
    gLevelPanel = false;
    theApp->mEasyPlantingCheat = gSandbox.mPrevEasyPlanting;
}

void Cheats_PickBackground(Board* theBoard)
{
    if (gSandbox.mActive)
        theBoard->mBackground = gSandboxMaps[gSandbox.mMap % SANDBOX_NUM_MAPS];
    else if (CustomMaps_IsPlaying())
        theBoard->mBackground = gSandboxMaps[CustomMaps_PlayingLawn() % SANDBOX_NUM_MAPS];   // PvZ 1.5: a custom map's lawn
    else if (Versus_Active())
        theBoard->mBackground = static_cast<BackgroundType>(Versus_Background());   // v4.64
    else if (AbandonedDave_Background() >= 0)
        theBoard->mBackground = static_cast<BackgroundType>(AbandonedDave_Background());   // v5.10
    else if (Cheats_MoonLevel() > 0)
        theBoard->mBackground = BackgroundType::BACKGROUND_6_BOSS;  // v4.49 (Bubba: "use the moon backdrop", "make it roof"): Sandbox's Moon
    else if (Cheats_IsNotZen())
        theBoard->mBackground = NotZen_Background();   // v5.47: 4 lanes (set in PickBackground); v5.80: the garden you picked
    else if (Cheats_IsThunderstrike())
        theBoard->mBackground = BackgroundType::BACKGROUND_2_NIGHT;   // v4.95 (Bubba): at night (v4.99: under the forest picture)
    else if (Cheats_IsDinoMarsh())
        theBoard->mBackground = BackgroundType::BACKGROUND_1_DAY;   // a plain 5-lane lawn under the marsh picture
    else if (Cheats_LastStandBoard() > 0)
    {
        // v2.75: Last Stand on another board (Blizzard is the day roof, with the snowy roof picture and the weather)
        static const BackgroundType kBoards[] = { BackgroundType::BACKGROUND_3_POOL, BackgroundType::BACKGROUND_1_DAY,
            BackgroundType::BACKGROUND_2_NIGHT, BackgroundType::BACKGROUND_4_FOG, BackgroundType::BACKGROUND_5_ROOF, BackgroundType::BACKGROUND_5_ROOF };
        theBoard->mBackground = kBoards[Cheats_LastStandBoard()];
    }
    else if (PuzzleWorlds_Background() >= 0)
        theBoard->mBackground = static_cast<BackgroundType>(PuzzleWorlds_Background());   // v2.79: a puzzle on another world
    else if (SurvivalDeluxe_Background() >= 0)
        theBoard->mBackground = static_cast<BackgroundType>(SurvivalDeluxe_Background());   // v3.03: this round's world
}

void Cheats_UpdateBoard(Board* theBoard)
{
    PlantFood_UpdateHotKey();   // v5.67
    if (gChallenge.mType != CHALLENGE_NONE)
        UpdateChallengeBoard(theBoard);
    DeepSea_UpdateBoard(theBoard);       // v3.26: Deep Sea 5's Giga Poseidon
    FootballMech_UpdateBoard(theBoard);  // v3.46: the Football Mech's boss fight
    Gladiantuar_UpdateBoard(theBoard);   // v2.84: the boss fight (v2.85: and Double Trouble; v2.91: any board he's been put on)
    Forest_UpdateBoard(theBoard);        // v4.36
    Moon_UpdateBoard(theBoard);          // v4.49: the blood moon
    AbandonedDave_Update(theBoard);      // v5.10: the vines
    LightsOut_UpdateBoard(theBoard);     // v4.44
    LightningReed_UpdateBolts(theBoard); // v4.62
    GloveShot_Update(theBoard);          // v5.90
    JackBalloon_Update(theBoard);        // v3.89: the Jack in the Ball-oon Zombie's balloons
    ZombieLab_Update(theBoard);          // v3.93: the Zombie Lab's portals, shields and energy
    Purgatory_Update(theBoard);          // v4.19: Crazy Dave's shop (v4.21: also the Sandbox's free one)
    Gods_UpdateBoard(theBoard);          // v4.01: the Solar Pea's sun balls, Plant Food and fire patches
    Versus_Update(theBoard);             // v4.29
    NotZen_Update(theBoard);             // v5.47
    AutoBattle_Update(theBoard);         // v4.13: the AUTO levels' plant and zombie AIs
    if (Cheats_IsZombieLab() || AbandonedDave_NoPool())
        SandboxTiles_Update(theBoard);   // v3.94: the tide and the fog machine's fog (v5.13: Abandoned Dave's Concrete Pit)
    else if (SandboxTiles_OnlyButter() && !CustomMaps_IsPlaying() && !gSandbox.mActive)
        SandboxTiles_Update(theBoard);   // v5.84: a Butter Pumpkin's butter tile, on any other lawn
    if (CustomMaps_IsPlaying())
    {
        SandboxTiles_Update(theBoard);       // PvZ 1.5: a custom map's tiles
        UpdateWeather(theBoard);             // and its weather
        CustomMaps_UpdatePlaying(theBoard);  // and its zombies
    }
    Thunderstrike_Update(theBoard);          // v4.92
    if (gChallenge.mType == CHALLENGE_HOLIDAY_BLIZZARD || Cheats_BlizzardWeatherBoard() || Cheats_IsThunderstrike() || AbandonedDave_Lightning())
        UpdateWeather(theBoard);             // v2.22: the Blizzard holiday special (v2.70: and Blizzard Survival)
    if (!gSandbox.mActive)
        return;

    DinoMarsh_Update(theBoard);   // PvZ 1.5: dinosaurs placed from the Hazards tab
    UpdateLevelRun(theBoard);     // v2.36: a level's waves sent from LEVELS
    SandboxTiles_Update(theBoard);   // PvZ 1.5: fog, mining zones
    UpdateWeather(theBoard);         // v2.19
    CustomMaps_PruneFrozen(theBoard);
    CustomMaps_UpdateEditor(theBoard);
    {
        // PvZ 1.5: holding a tile and dragging with the left button paints every tile passed over
        WidgetManager* aWM = theBoard->mApp->mWidgetManager.get();
        int aMouseX = aWM->mLastMouseX - theBoard->mX, aMouseY = aWM->mLastMouseY - theBoard->mY;
        if (IsTileObject(gSandbox.mHeldZombie) && (aWM->mDownButtons & 1) && aMouseY >= 90 && aMouseY < BAR_Y - 4 && !Cheats_PanelOpen() && !LongLawn_OnMap(theBoard, aMouseX, aMouseY) &&
            gSandbox.mStatusMenuOpen == MENU_NONE)
        {
            aMouseX += LawnCam();   // v4.80
            aMouseY += LawnCamY();
            int aCol = theBoard->PixelToGridX(aMouseX, aMouseY), aRow = theBoard->PixelToGridY(aMouseX, aMouseY);
            if (aCol >= 0 && aRow >= 0)
                SandboxTiles_Apply(theBoard, aCol, aRow, gSandbox.mHeldZombie - OBJ_TILE_FIRST);
        }
    }
    theBoard->mSunMoney = 9990;
    theBoard->mPlantFood.mCount = PlantFood_GetMaxSlots(theBoard->mApp);
    theBoard->mPlantFood.mGlowQueue = 0;

    LawnApp* aApp = theBoard->mApp;

    // Rolling fire/ice balls (like Dr. Zomboss's)
    for (size_t i = 0; i < gBalls.size();)
    {
        SandboxBall& aBall = gBalls[i];
        Reanimation* aReanim = aApp->ReanimationTryToGet(aBall.mReanimID);
        if (aReanim == nullptr)
        {
            gBalls.erase(gBalls.begin() + i);
            continue;
        }

        if (aReanim->mLoopType == ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD && aReanim->mLoopCount > 0)
        {
            aReanim->PlayReanim("anim_role", ReanimLoopType::REANIM_LOOP, 0, 2.0f);
            aReanim->mRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, aBall.mRow, 0);
        }

        if (aReanim->mLoopType == ReanimLoopType::REANIM_LOOP)
        {
            aReanim->mOverlayMatrix.m02 -= aReanim->GetTrackVelocity("_ground");
            float aPosX = aReanim->mOverlayMatrix.m02;
            float aPosY = theBoard->GetPosYBasedOnRow(aPosX + 75.0f, aBall.mRow) - 90.0f;
            float aCenterX = aPosX + (aBall.mGiant ? 112.0f : 75.0f);   // a giant snowball is drawn 1.5x from its corner
            aReanim->mOverlayMatrix.m12 = aBall.mGiant ? aPosY - 50.0f : aPosY;

            int aCol = theBoard->PixelToGridX(static_cast<int>(aCenterX), static_cast<int>(aPosY));
            if (aCol >= 0)
            {
                // PvZ 1.5 (v2.21): an ice ball rolling over snow scoops it up and becomes a giant snowball
                if (!aBall.mFire && Blizzard_TakeSnow(theBoard, aCol, aBall.mRow) > 0 && !aBall.mGiant)
                {
                    aBall.mGiant = true;
                    aReanim->OverrideScale(1.5f, 1.5f);
                    aReanim->mExtraAdditiveColor = Color(110, 110, 110);   // whiter
                    aReanim->mEnableExtraAdditiveDraw = true;
                    aApp->PlaySample(SOUND_FROZEN);
                }
                for (Plant* aPlant : theBoard->mPlants)
                {
                    if (!aPlant->mDead && !aPlant->mSquished && aPlant->mPlantCol == aCol && aPlant->mRow == aBall.mRow)
                    {
                        aPlant->Squish();
                        if (aBall.mGiant)   // every plant it crushes: 5 snowballs fly out ahead of it
                            Blizzard_SnowSpray(theBoard, aCenterX, aPosY + 60.0f, aCol, aBall.mRow);
                    }
                }
            }

            if (Rand(10) == 0)
            {
                float aTrailX = aPosX + 100.0f + RandRangeFloat(0.0f, 20.0f);
                float aTrailY = theBoard->GetPosYBasedOnRow(aTrailX - 40.0f, aBall.mRow) + 90.0f + RandRangeFloat(-50.0f, 0.0f);
                int aRenderPosition = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_GRAVE_STONE, aBall.mRow, 6);
                aApp->AddPvzpParticle(aTrailX, aTrailY, aRenderPosition, aBall.mFire ? ParticleEffect::PARTICLE_FIREBALL_TRAIL : ParticleEffect::PARTICLE_ICEBALL_TRAIL);
            }

            if (aPosX < -180.0f)
            {
                aReanim->ReanimationDie();
                gBalls.erase(gBalls.begin() + i);
                continue;
            }
        }
        i++;
    }

    // Camper vans dropping onto the lawn
    for (size_t i = 0; i < gVans.size();)
    {
        SandboxVan& aVan = gVans[i];
        Reanimation* aReanim = aApp->ReanimationTryToGet(aVan.mReanimID);
        if (aReanim == nullptr)
        {
            gVans.erase(gVans.begin() + i);
            continue;
        }

        if (!aVan.mLanded && aReanim->mAnimTime >= 0.65f)
        {
            aVan.mLanded = true;
            for (Plant* aPlant : theBoard->mPlants)
            {
                if (aPlant->mDead || aPlant->mSquished)
                    continue;
                if (aPlant->mRow >= aVan.mRow && aPlant->mRow <= aVan.mRow + 1 && aPlant->mPlantCol >= aVan.mCol && aPlant->mPlantCol <= aVan.mCol + 2)
                    aPlant->Squish();
            }
            theBoard->ShakeBoard(1, 2);
            aApp->PlaySample(SOUND_RVTHROW);
        }

        if (aReanim->mLoopCount > 0)
        {
            aReanim->ReanimationDie();
            gVans.erase(gVans.begin() + i);
            continue;
        }
        i++;
    }
}

// ---- Lawn objects --------------------------------------------------------------------

static int RowMax(Board* theBoard)
{
    return LawnLanes(theBoard->StageHas6Rows());
}

static void SpawnBall(Board* theBoard, int theX, int theRow, bool theFire)
{
    float aPosX = static_cast<float>(theX) - 75.0f;
    float aPosY = theBoard->GetPosYBasedOnRow(aPosX + 75.0f, theRow) - 90.0f;
    Reanimation* aReanim = theBoard->mApp->AddReanimation(aPosX, aPosY, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, theRow, 0),
        theFire ? ReanimationType::REANIM_BOSS_FIREBALL : ReanimationType::REANIM_BOSS_ICEBALL);
    aReanim->PlayReanim("anim_form", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 0, 16.0f);
    if (theFire)
        aReanim->AssignRenderGroupToTrack("superglow", RENDER_GROUP_HIDDEN);
    gBalls.push_back({ theBoard->mApp->ReanimationGetID(aReanim), theRow, theFire });
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_HYDRAULIC_SHORT);
}

static void SpawnVan(Board* theBoard, int theCol, int theRow)
{
    int aCol = std::clamp(theCol - 1, 0, LawnCols() - 3);
    int aRow = std::clamp(theRow, 0, RowMax(theBoard) - 2);
    float aOffsetX = static_cast<float>(theBoard->GridToPixelX(aCol, aRow) - LAWN_XMIN);
    float aOffsetY = static_cast<float>(theBoard->GridToPixelY(aCol, aRow) - (LAWN_YMIN + 175));  // lines up with Dr. Zomboss's own throw
    Reanimation* aReanim = theBoard->mApp->AddReanimation(aOffsetX, aOffsetY, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 0), ReanimationType::REANIM_BOSS);
    aReanim->PlayReanim("anim_RV_1", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 0, 16.0f);
    aReanim->AssignRenderGroupToPrefix("", RENDER_GROUP_HIDDEN);       // just the camper van, not the robot
    aReanim->AssignRenderGroupToPrefix("Boss_RV", RENDER_GROUP_NORMAL);
    gVans.push_back({ theBoard->mApp->ReanimationGetID(aReanim), aCol, aRow, false });
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_HYDRAULIC_SHORT);
}

static bool IsLandTile(Board* theBoard, int theCol, int theRow)
{
    return theBoard->mPlantRow[theRow] != PlantRowType::PLANTROW_POOL && theBoard->mPlantRow[theRow] != PlantRowType::PLANTROW_DIRT;
}

static void PlaceGraveStone(Board* theBoard, int theCol, int theRow)
{
    if (!IsLandTile(theBoard, theCol, theRow) || theBoard->GetGraveStoneAt(theCol, theRow))
        return;
    if (GridItem* aScarecrow = Scarecrow_TileAt(theBoard, theCol, theRow))
        aScarecrow->GridItemDie();   // v4.61
    for (Plant* aPlant : theBoard->mPlants)
    {
        if (!aPlant->mDead && aPlant->mPlantCol == theCol && aPlant->mRow == theRow)
            aPlant->Die();
    }
    GridItem* aCrater = theBoard->GetCraterAt(theCol, theRow);
    if (aCrater)
        aCrater->GridItemDie();
    if (GridItem* aBush = Forest_BushAt(theBoard, theCol, theRow))
        aBush->GridItemDie();   // v4.37
    if (GridItem* aLog = Lumberjack_LogAt(theBoard, theCol, theRow))
        aLog->GridItemDie();    // v4.42
    theBoard->AddAGraveStone(theCol, theRow);
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_GRAVESTONE_RUMBLE);
}

static void PlaceRake(Board* theBoard, int theCol, int theRow)
{
    if (!IsLandTile(theBoard, theCol, theRow))
        return;
    GridItem* aRake = theBoard->mGridItems.DataArrayAlloc();
    aRake->mGridItemType = GridItemType::GRIDITEM_RAKE;
    aRake->mGridX = theCol;
    aRake->mGridY = theRow;
    aRake->mPosX = theBoard->GridToPixelX(theCol, theRow);
    aRake->mPosY = theBoard->GridToPixelY(theCol, theRow);
    aRake->mRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_GRAVE_STONE, theRow, 9);
    aRake->mGridItemReanimID = theBoard->mApp->ReanimationGetID(theBoard->CreateRakeReanim(aRake->mPosX, aRake->mPosY, 0));
    aRake->mGridItemState = GridItemState::GRIDITEM_STATE_RAKE_ATTRACTING;
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_PLANT);
}

// ---- Vases (Vasebreaker) --------------------------------------------------------------

static void ApplySpawnToggles(Zombie* theZombie);

static void PlaceVase(Board* theBoard, int theCol, int theRow, int theKind)
{
    bool aWater = theBoard->IsPoolSquare(theCol, theRow);
    if ((!IsLandTile(theBoard, theCol, theRow) && !aWater) || theBoard->GetScaryPotAt(theCol, theRow) ||
        theBoard->GetTopPlantAt(theCol, theRow, PlantPriority::TOPPLANT_ANY) || theBoard->GetGraveStoneAt(theCol, theRow) ||
        Forest_BushAt(theBoard, theCol, theRow) || Lumberjack_LogAt(theBoard, theCol, theRow) || Scarecrow_TileAt(theBoard, theCol, theRow))   // v4.37, v4.42, v4.61
        return;
    if (aWater)
        ReanimatorEnsureDefinitionLoaded(ReanimationType::REANIM_TANGLEKELP, true);   // its waterline goes around the vase

    static const ZombieType kZombies[] = {
        ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_TRAFFIC_CONE, ZombieType::ZOMBIE_PAIL, ZombieType::ZOMBIE_FOOTBALL,
        ZombieType::ZOMBIE_NEWSPAPER, ZombieType::ZOMBIE_DOOR, ZombieType::ZOMBIE_POLEVAULTER, ZombieType::ZOMBIE_DANCER,
        ZombieType::ZOMBIE_JACK_IN_THE_BOX, ZombieType::ZOMBIE_DIGGER, ZombieType::ZOMBIE_LADDER, ZombieType::ZOMBIE_GARGANTUAR,
    };
    bool aZombie = theKind == OBJ_ZOMBIE_VASE || (theKind == OBJ_VASE && Rand(2) == 0);

    GridItem* aVase = theBoard->mGridItems.DataArrayAlloc();
    aVase->mGridItemType = GridItemType::GRIDITEM_SCARY_POT;
    aVase->mGridItemState = theKind == OBJ_PLANT_VASE ? GridItemState::GRIDITEM_STATE_SCARY_POT_LEAF :
                            theKind == OBJ_ZOMBIE_VASE ? GridItemState::GRIDITEM_STATE_SCARY_POT_ZOMBIE : GridItemState::GRIDITEM_STATE_SCARY_POT_QUESTION;
    aVase->mGridX = theCol;
    aVase->mGridY = theRow;
    aVase->mRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PLANT, theRow, 0);
    if (aZombie)
    {
        aVase->mScaryPotType = ScaryPotType::SCARYPOT_ZOMBIE;
        // only zombies that can swim come out of a vase in the pool
        aVase->mZombieType = kZombies[Rand(aWater ? 3 : static_cast<int>(std::size(kZombies)))];
        aVase->mSeedType = SeedType::SEED_NONE;
    }
    else
    {
        aVase->mScaryPotType = ScaryPotType::SCARYPOT_SEED;
        aVase->mSeedType = static_cast<SeedType>(Rand(static_cast<int>(SeedType::SEED_IMITATER)));   // any original plant
        aVase->mZombieType = ZombieType::ZOMBIE_INVALID;
    }
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_PLANT);
}

// Like Vasebreaker's, but without ending the level when the last vase breaks
static void OpenVase(Board* theBoard, GridItem* theVase)
{
    int aX = theBoard->GridToPixelX(theVase->mGridX, theVase->mGridY);
    int aY = theBoard->GridToPixelY(theVase->mGridX, theVase->mGridY);
    if (theVase->mScaryPotType == ScaryPotType::SCARYPOT_SEED)
    {
        theBoard->AddCoin(aX + 20, aY, CoinType::COIN_USABLE_SEED_PACKET, CoinMotion::COIN_MOTION_FROM_PLANT)->mUsableSeedType = theVase->mSeedType;
    }
    else if (theVase->mScaryPotType == ScaryPotType::SCARYPOT_ZOMBIE)
    {
        Zombie* aZombie = theBoard->AddZombieInRow(theVase->mZombieType, theVase->mGridY, 0);
        if (aZombie)
        {
            if (theBoard->IsPoolSquare(theVase->mGridX, theVase->mGridY))
                aZombie->RiseFromGrave(theVase->mGridX, theVase->mGridY);   // comes up out of the water, swimming
            else
                aZombie->mPosX = static_cast<float>(aX);
            ApplySpawnToggles(aZombie);   // zombie modifiers apply to what comes out
        }
    }
    ParticleEffect aEffect =
        theVase->mGridItemState == GridItemState::GRIDITEM_STATE_SCARY_POT_LEAF ? ParticleEffect::PARTICLE_VASE_SHATTER_LEAF :
        theVase->mGridItemState == GridItemState::GRIDITEM_STATE_SCARY_POT_ZOMBIE ? ParticleEffect::PARTICLE_VASE_SHATTER_ZOMBIE :
        ParticleEffect::PARTICLE_VASE_SHATTER;
    theVase->GridItemDie();
    theBoard->mApp->PlaySample(SOUND_BONK);
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_VASE_BREAKING);
    theBoard->mApp->AddPvzpParticle(aX + 20, aY, static_cast<int>(RenderLayer::RENDER_LAYER_GROUND), aEffect);
}

static void PlaceLadder(Board* theBoard, int theCol, int theRow)
{
    if (!IsLandTile(theBoard, theCol, theRow) || theBoard->GetLadderAt(theCol, theRow))
        return;
    theBoard->AddALadder(theCol, theRow);
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_PLANT);
}

static void ApplySpawnToggles(Zombie* theZombie);

static void SpawnAmbush(Board* theBoard, int theCol, int theRow, bool theUseToggles = true)
{
    static const ZombieType kTypes[] = { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_TRAFFIC_CONE, ZombieType::ZOMBIE_PAIL };
    ZombieType aType = kTypes[Rand(3)];

    if (theBoard->StageHasRoof())
    {
        // Roof: the ambush comes from the sky, a Bungee Zombie drops the zombie onto the tile
        Zombie* aBungee = theBoard->AddZombie(ZombieType::ZOMBIE_BUNGEE, Zombie::ZOMBIE_WAVE_DEBUG);
        Zombie* aDropped = theBoard->AddZombie(aType, Zombie::ZOMBIE_WAVE_DEBUG);
        if (aBungee == nullptr || aDropped == nullptr)
        {
            if (aBungee) aBungee->DieNoLoot();
            if (aDropped) aDropped->DieNoLoot();
            return;
        }
        aBungee->BungeeDropZombie(aDropped, theCol, theRow);
        if (theUseToggles)
            ApplySpawnToggles(aDropped);
        return;
    }

    if (GridItem* aBush = Forest_BushAt(theBoard, theCol, theRow); aBush != nullptr && !Forest_IsCharred(aBush))
    {
        Zombie* aHidden = Forest_StepOut(aBush, static_cast<int>(aType), Zombie::ZOMBIE_WAVE_DEBUG);   // v4.41: out of the bush
        if (aHidden && theUseToggles)
            ApplySpawnToggles(aHidden);
        return;
    }

    Zombie* aZombie = theBoard->AddZombieInRow(aType, theRow, Zombie::ZOMBIE_WAVE_DEBUG);
    if (aZombie == nullptr)
        return;

    if (!theBoard->StageHasPool() || theBoard->mPlantRow[theRow] == PlantRowType::PLANTROW_POOL)
    {
        aZombie->RiseFromGrave(theCol, theRow);   // out of the ground, or out of the water in the pool
    }
    else
    {
        // Land lane of a pool lawn: rise out of the dirt
        aZombie->mPosX = theBoard->GridToPixelX(theCol, theRow) - 25;
        aZombie->mPosY = aZombie->GetPosYBasedOnRow(theRow);
        aZombie->SetRow(theRow);
        aZombie->mX = static_cast<int>(aZombie->mPosX);
        aZombie->mY = static_cast<int>(aZombie->mPosY);
        aZombie->mAltitude = -200.0f;
        aZombie->mZombiePhase = ZombiePhase::PHASE_RISING_FROM_GRAVE;
        aZombie->mPhaseCounter = 150;
        int aRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, theRow, 0);
        theBoard->mApp->PlayFoley(FoleyType::FOLEY_GRAVESTONE_RUMBLE);
        theBoard->mApp->AddPvzpParticle(aZombie->mPosX + 60, aZombie->mPosY + 110, aRenderOrder, ParticleEffect::PARTICLE_ZOMBIE_RISE);
    }
    if (theUseToggles)
        ApplySpawnToggles(aZombie);
}

static void ClearZombies(Board* theBoard)
{
    DinoMarsh_Reset();   // the dinosaurs go too
    theBoard->RemoveAllZombies();
    for (SandboxBall& aBall : gBalls)
    {
        Reanimation* aReanim = theBoard->mApp->ReanimationTryToGet(aBall.mReanimID);
        if (aReanim)
            aReanim->ReanimationDie();
    }
    gBalls.clear();
}

static void ClearPlants(Board* theBoard)
{
    for (Plant* aPlant : theBoard->mPlants)
    {
        if (!aPlant->mDead)
            aPlant->Die();
    }
    if (theBoard->mCursorObject->mCursorType != CursorType::CURSOR_TYPE_NORMAL)
        theBoard->ClearCursor();
}

static void ClearLawn(Board* theBoard)
{
    ClearZombies(theBoard);
    ClearPlants(theBoard);
    for (GridItem* aGridItem : theBoard->mGridItems)
    {
        if (aGridItem->mDead)
            continue;
        if (aGridItem->mGridItemType == GridItemType::GRIDITEM_GRAVESTONE || aGridItem->mGridItemType == GridItemType::GRIDITEM_CRATER ||
            aGridItem->mGridItemType == GridItemType::GRIDITEM_LADDER || aGridItem->mGridItemType == GridItemType::GRIDITEM_RAKE ||
            aGridItem->mGridItemType == GridItemType::GRIDITEM_LOG || aGridItem->mGridItemType == GridItemType::GRIDITEM_SCARECROW)
            aGridItem->GridItemDie();
    }
    for (SandboxVan& aVan : gVans)
    {
        Reanimation* aReanim = theBoard->mApp->ReanimationTryToGet(aVan.mReanimID);
        if (aReanim)
            aReanim->ReanimationDie();
    }
    gVans.clear();
}

static void SpawnRandomWave(Board* theBoard)
{
    // A surprise wave from the right: a flag zombie leading a random crowd
    static const ZombieType kLand[] = {
        ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_TRAFFIC_CONE, ZombieType::ZOMBIE_TRAFFIC_CONE,
        ZombieType::ZOMBIE_PAIL, ZombieType::ZOMBIE_POLEVAULTER, ZombieType::ZOMBIE_NEWSPAPER, ZombieType::ZOMBIE_DOOR,
        ZombieType::ZOMBIE_FOOTBALL, ZombieType::ZOMBIE_DANCER, ZombieType::ZOMBIE_JACK_IN_THE_BOX, ZombieType::ZOMBIE_BALLOON,
        ZombieType::ZOMBIE_DIGGER, ZombieType::ZOMBIE_POGO, ZombieType::ZOMBIE_LADDER, ZombieType::ZOMBIE_GARGANTUAR,
        ZombieType::ZOMBIE_BUNGEE, ZombieType::ZOMBIE_ZAMBONI, ZombieType::ZOMBIE_CATAPULT, ZombieType::ZOMBIE_PEA_HEAD,
        ZombieType::ZOMBIE_WALLNUT_HEAD, ZombieType::ZOMBIE_SQUASH_HEAD, ZombieType::ZOMBIE_JALAPENO_HEAD, ZombieType::ZOMBIE_GATLING_HEAD
    };
    static const ZombieType kPool[] = { ZombieType::ZOMBIE_SNORKEL, ZombieType::ZOMBIE_DOLPHIN_RIDER };

    theBoard->AddZombie(ZombieType::ZOMBIE_FLAG, Zombie::ZOMBIE_WAVE_DEBUG);
    int aCount = 8 + Rand(6);
    for (int i = 0; i < aCount; i++)
    {
        ZombieType aType = kLand[Rand(static_cast<int>(std::size(kLand)))];
        if (theBoard->StageHasPool() && Rand(4) == 0)
            aType = kPool[Rand(2)];
        if (theBoard->StageHasRoof() && (aType == ZombieType::ZOMBIE_DIGGER || aType == ZombieType::ZOMBIE_DANCER || aType == ZombieType::ZOMBIE_ZAMBONI))
            aType = ZombieType::ZOMBIE_PAIL;   // these can't work on the roof
        theBoard->AddZombie(aType, Zombie::ZOMBIE_WAVE_DEBUG);
    }
    // Zombies also climb out of every gravestone, like the final wave of a night level
    for (GridItem* aGridItem : theBoard->mGridItems)
    {
        if (!aGridItem->mDead && aGridItem->mGridItemType == GridItemType::GRIDITEM_GRAVESTONE && aGridItem->mGridItemCounter >= 100)
            SpawnAmbush(theBoard, aGridItem->mGridX, aGridItem->mGridY, false);
    }
    theBoard->mApp->PlaySample(SOUND_AWOOGA);
}


// ---- Skip Wave (Full Unlock saves, normal levels) ---------------------------------------

static const int SKIP_X = 668, SKIP_Y = 548, SKIP_W = 124, SKIP_H = 24;

// ---- Speed button: 1x, 2x or 3x, under the Menu button -------------------------------
static const int SPEED_X = 700, SPEED_W = 92, SPEED_H = 22;
#define SPEED_Y (42 + PlantFood_ButtonShift(gLawnApp ? gLawnApp->mBoard : nullptr))   // PvZ 1.5 (v3.62): under the Plant Food bank
static void DrawButtonBox(Graphics* g, int x, int y, int w, int h, bool theLit, const Color& theEdge);
static int gGameSpeed = 1;

static bool CanChangeSpeed(Board* theBoard)
{
    LawnApp* aApp = theBoard->mApp;
    return aApp->mBoard == theBoard && aApp->mGameScene == GameScenes::SCENE_PLAYING && aApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN &&
        !CustomMaps_EditorActive() &&   // PvZ 1.5: the WAVES button sits there
        aApp->mGameMode != GameMode::GAMEMODE_TREE_OF_WISDOM;
}

int Cheats_GameSpeed(LawnApp* theApp)
{
    Board* aBoard = theApp->mBoard;
    if (aBoard == nullptr || gGameSpeed <= 1 || !CanChangeSpeed(aBoard) || aBoard->mPaused || theApp->GetDialogCount() > 0)
        return 1;
    return gGameSpeed;
}

static void DrawSpeedButton(Board* theBoard, Graphics* g)
{
    if (!CanChangeSpeed(theBoard))
        return;
    DrawButtonBox(g, SPEED_X, SPEED_Y, SPEED_W, SPEED_H, gGameSpeed > 1, gGameSpeed > 1 ? Color(120, 230, 120) : Color(200, 200, 200));
    PvzpDrawString(g, std::format("SPEED  {}x", gGameSpeed), SPEED_X + SPEED_W / 2, SPEED_Y + 16, FONT_BRIANNETOD12,
        gGameSpeed > 1 ? Color(180, 255, 170) : Color(235, 235, 235), DS_ALIGN_CENTER);
}

static bool ClickSpeedButton(Board* theBoard, int x, int y)
{
    if (!CanChangeSpeed(theBoard) || x < SPEED_X || x >= SPEED_X + SPEED_W || y < SPEED_Y || y >= SPEED_Y + SPEED_H)
        return false;
    gGameSpeed = gGameSpeed % 3 + 1;   // 1x -> 2x -> 3x -> 1x
    theBoard->mApp->PlaySample(SOUND_TAP);
    return true;
}

bool Cheats_ClickSpeedButton(Board* theBoard, int x, int y)
{
    return ClickSpeedButton(theBoard, x, y);   // v4.13
}

static bool CanSkipWave(Board* theBoard)
{
    LawnApp* aApp = theBoard->mApp;
    // Every Adventure level gets the button; Full Unlock saves also get it in the other modes
    if (gSandbox.mActive || gChallenge.mType == CHALLENGE_REBELLION || AutoBattle_Active() || Versus_Active() || NotZen_Active() || (!aApp->IsAdventureMode() && !Cheats_IsFullUnlockProfile(aApp->mPlayerInfo)))
        return false;
    if (aApp->mGameScene != GameScenes::SCENE_PLAYING || theBoard->HasLevelAwardDropped())
        return false;
    if (aApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || aApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
        return false;
    if (theBoard->mNumWaves <= 0 || theBoard->mCurrentWave >= theBoard->mNumWaves)
        return false;
    return true;
}

static void SkipWave(Board* theBoard)
{
    if (theBoard->mHugeWaveCountDown > 1)
        theBoard->mHugeWaveCountDown = 1;          // skip the "huge wave" warning
    else if (theBoard->mZombieCountDown > 6)
        theBoard->mZombieCountDown = 6;            // next wave comes right now
    theBoard->mApp->PlaySample(SOUND_TAP);
}

// The seed packet slot showing an extra (rake or vase), or -1 when it's scrolled out of view
static int ExtraPacketIndex(Board* theBoard, int theObject)
{
    std::vector<int> aList = PlantBankEntries(gSandbox.mPlantTab);
    auto aIt = std::find(aList.begin(), aList.end(), ITEM_ENTRY + theObject);
    if (aIt == aList.end())
        return -1;
    int aIndex = static_cast<int>(aIt - aList.begin()) - gSandbox.mPlantScroll;
    return (aIndex >= 0 && aIndex < theBoard->mSeedBank->mNumPackets) ? aIndex : -1;
}

static Rect RakePacketRect(Board* theBoard, int theIndex)
{
    SeedPacket* aPacket = &theBoard->mSeedBank->mSeedPackets[theIndex];
    return Rect(theBoard->mSeedBank->mX + aPacket->mX, theBoard->mSeedBank->mY + aPacket->mY, aPacket->mWidth, aPacket->mHeight);
}

// ---- Drawing -------------------------------------------------------------------------

static void DrawArrow(Graphics* g, int theCenterX, int theCenterY, bool thePointLeft, const Color& theColor)
{
    g->SetColor(theColor);
    int aDir = thePointLeft ? -1 : 1;
    // shaft
    g->FillRect(thePointLeft ? theCenterX - 2 : theCenterX - 14, theCenterY - 4, 16, 8);
    // head: stacked columns that shrink toward the tip
    for (int i = 0; i < 12; i++)
    {
        int aX = theCenterX + aDir * (2 + i);
        int aHalf = 11 - i;
        g->FillRect(aX, theCenterY - aHalf, 1, aHalf * 2 + 1);
    }
}

static void DrawButtonBox(Graphics* g, int x, int y, int w, int h, bool theLit, const Color& theEdge)
{
    g->SetColor(theLit ? Color(60, 60, 60, 230) : Color(25, 25, 25, 210));
    g->FillRect(x, y, w, h);
    g->SetColor(theEdge);
    g->DrawRect(x, y, w - 1, h - 1);
}

static void FillCircle(Graphics* g, float theCX, float theCY, float theR)
{
    for (int dy = -static_cast<int>(theR); dy <= static_cast<int>(theR); dy++)
    {
        float aHalf = sqrtf(theR * theR - static_cast<float>(dy * dy));
        g->FillRect(static_cast<int>(theCX - aHalf), static_cast<int>(theCY) + dy, static_cast<int>(aHalf * 2.0f) + 1, 1);
    }
}

static const char* ObjectLabel(int theObject)
{
    if (IsTileObject(theObject))
        return SandboxTiles_ToolLabel(theObject - OBJ_TILE_FIRST);
    if (IsDebugObject(theObject))   // v4.95
        return DebugPlants_Label(theObject - OBJ_DEBUG_FIRST);
    if (theObject >= OBJ_ZTD_FIRST && theObject <= OBJ_ZTD_LAST)   // PvZ 1.5 (v3.39)
        return ZombotanyDeluxe_Short(theObject - OBJ_ZTD_FIRST + 1);
    if (theObject >= OBJ_MADE_FIRST && theObject <= OBJ_MADE_LAST)   // PvZ 1.5 (v3.96): a made zombie's name
    {
        static std::string sLabels[ZOMBIE_MAKER_MAX];
        std::string& aLabel = sLabels[theObject - OBJ_MADE_FIRST];
        aLabel = ZombieMaker_Name(theObject - OBJ_MADE_FIRST).substr(0, 9);
        std::transform(aLabel.begin(), aLabel.end(), aLabel.begin(), ::toupper);
        return aLabel.c_str();
    }
    switch (theObject)
    {
    case OBJ_GRAVESTONE: return "GRAVE";
    case OBJ_AMBUSH:     return "AMBUSH";
    case OBJ_CAMPER_VAN: return "RV";
    case OBJ_FIREBALL:   return "FIRE";
    case OBJ_ICEBALL:    return "ICE";
    case OBJ_LADDER:     return "LADDER";
    case OBJ_CLOAK_ZOMBIE: return "CLOAK";
    case OBJ_IMP_ATTACKER: return "ATTACK";
    case OBJ_IMP_CARRIER:  return "CARRIER";
    case OBJ_DARK_DRAGON:  return "DRAGON";
    case OBJ_BULLY:        return "BULLY";
    case OBJ_MECHASAUR:    return "ZOMBOT";
    case OBJ_OX_ZOMBOSS:   return "OX KING";
    case OBJ_BRONTO_STOMP: return "STOMP";
    case OBJ_CONE_10:      return "10 CONE";
    case OBJ_BUCKET_20:    return "20 BUCKET";
    case OBJ_GLADIANTUAR:  return "GIGA";
    case OBJ_GLAD_PLAIN:   return "GLADI";
    case OBJ_RALLY:        return "RALLY";
    case OBJ_SURFER:       return "SURFER";
    case OBJ_SEAWEED:      return "SEAWEED";
    case OBJ_KELP:         return "KELP";
    case OBJ_JELLY:        return "JELLY";
    case OBJ_SWAN:         return "SWAN";        // v3.61
    case OBJ_LIFEGUARD:    return "LIFEGUARD";
    case OBJ_FISHERMAN:    return "FISHER";      // v3.62
    case OBJ_TRIDENT_CART: return "TRIDENT";
    case OBJ_JACK_BALLOON: return "JACK";        // v3.89
    case OBJ_CHRONO:       return "CHRONO";      // v3.91
    case OBJ_LEAF_BLOWER:  return "BLOWER";      // v4.40
    case OBJ_LUMBERJACK:   return "LUMBER";      // v4.42
    case OBJ_BIGFOOT:      return "BIGFOOT";     // v4.45
    case OBJ_HUNTER:       return "HUNTER";      // v4.47
    case OBJ_VAMPIRE:      return "VAMPIRE";     // v4.50
    case OBJ_SKELETON:     return "SKELETON";    // v4.58
    case OBJ_SCARECROW:    return "SCARECROW";   // v4.61
    case OBJ_CROW:         return "CROW";
    case OBJ_PHANTOM_KNIGHT: return "PHANTOM";   // v4.63
    case OBJ_METAL_CONE:   return "METAL";       // v5.06
    case OBJ_RUBBER_BUCKET: return "RUBBER";
    case OBJ_GIGA_DANCER:  return "DANCER";
    case OBJ_TEST_ZOMBIE:  return "TEST";
    case OBJ_FOG_MACHINE:  return "FOG MACH";    // v3.95
    case OBJ_LAB_EVENT:    return "EVENT";
    case OBJ_LIGHTNING:    return "BOLT";   // v5.02
    case OBJ_POSEIDON:     return "POSEIDON";
    case OBJ_FB_FIRST: case OBJ_FB_FIRST + 1: case OBJ_FB_FIRST + 2: case OBJ_FB_FIRST + 3: case OBJ_FB_FIRST + 4: case OBJ_FB_FIRST + 5:
        return Football_ShortName(theObject - OBJ_FB_FIRST + 1);   // v2.99
    case OBJ_ZT3_FIRST:     return "UMBRELLA";   // v2.76
    case OBJ_ZT3_FIRST + 1: return "PUFF";
    case OBJ_ZT3_FIRST + 2: return "LEGEND";
    case OBJ_ZT3_FIRST + 3: return "IMITATER";
    case OBJ_DINO_RAPTOR: case OBJ_DINO_RAPTOR + 1: case OBJ_DINO_RAPTOR + 2: case OBJ_DINO_RAPTOR + 3: case OBJ_DINO_LAST:
        return DinoMarsh_KindLabel(theObject - OBJ_DINO_RAPTOR);
    case OBJ_SHOP_FIRST + PURGATORY_SANDBOX_DAVE:       return "DAVE";   // v4.21
    case OBJ_SHOP_FIRST + PURGATORY_SANDBOX_SUN:        return "SUN";
    case OBJ_SHOP_FIRST + PURGATORY_SANDBOX_MOWERS:     return "MOWERS";
    case OBJ_SHOP_FIRST + PURGATORY_SANDBOX_PLANT_FOOD: return "FOOD";
    case OBJ_SHOP_FIRST + PURGATORY_SANDBOX_FLY_TRAP:   return "TRAP";   // v4.24
    case OBJ_SHOP_FIRST + PURGATORY_SANDBOX_CHERRY:     return "CHERRY"; // v5.07
    case OBJ_RAKE:       return "RAKE";
    case OBJ_VASE:       return "VASE";
    case OBJ_PLANT_VASE: return "PLANT";
    case OBJ_ZOMBIE_VASE: return "ZOMBIE";
    default:             return "";
    }
}

// Icon for a non-zombie bar entry, drawn inside a box whose top-left is (x, y) and size theSize
static void DrawArtFit(Graphics* g, const char* theName, float x, float y, float theSize)
{
    Image* aImage = ModArt_Get(theName);
    if (aImage == nullptr || aImage->mWidth <= 0 || aImage->mHeight <= 0)
        return;
    float aScale = theSize / static_cast<float>(std::max(aImage->mWidth, aImage->mHeight));
    float aW = aImage->mWidth * aScale, aH = aImage->mHeight * aScale;
    ModArt_DrawScaled(g, theName, x + (theSize - aW) / 2, y + (theSize - aH) / 2, aScale);
}

// A vanilla zombie's picture in a 46x46 box at (x, y), times theS (v2.93: pulled out of the Sandbox bar for I, Zombie Endless Deluxe)
static void DrawZombieTypeIcon(Graphics* g, LawnApp* theApp, int theType, float x, float y, float theS)
{
    Graphics aSlotG(*g);
    float aScale = 0.3f;
    float aOffX = -6.0f, aOffY = -10.0f;
    if (theType == ZombieType::ZOMBIE_BOSS)
    {
        aScale = 0.16f;
        aOffX = -2.0f;
        aOffY = -2.0f;
    }
    else if (theType == ZombieType::ZOMBIE_GARGANTUAR || theType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR || theType == ZombieType::ZOMBIE_ZAMBONI || theType == ZombieType::ZOMBIE_CATAPULT)
    {
        aScale = 0.22f;
        aOffX = -2.0f;
        aOffY = -4.0f;
    }
    aSlotG.mScaleX = aScale * theS;
    aSlotG.mScaleY = aScale * theS;
    theApp->mReanimatorCache->DrawCachedZombie(&aSlotG, x + aOffX * theS, y + aOffY * theS, static_cast<ZombieType>(theType));

    // Zombotany heads are separate animations the icon cache leaves out, so draw the plant head on top
    SeedType aHeadSeed = SeedType::SEED_NONE;
    switch (theType)
    {
    case ZombieType::ZOMBIE_PEA_HEAD:      aHeadSeed = SeedType::SEED_PEASHOOTER; break;
    case ZombieType::ZOMBIE_WALLNUT_HEAD:  aHeadSeed = SeedType::SEED_WALLNUT;    break;
    case ZombieType::ZOMBIE_JALAPENO_HEAD: aHeadSeed = SeedType::SEED_JALAPENO;   break;
    case ZombieType::ZOMBIE_GATLING_HEAD:  aHeadSeed = SeedType::SEED_GATLINGPEA; break;
    case ZombieType::ZOMBIE_SQUASH_HEAD:   aHeadSeed = SeedType::SEED_SQUASH;     break;
    case ZombieType::ZOMBIE_TALLNUT_HEAD:  aHeadSeed = SeedType::SEED_TALLNUT;    break;
    default: break;
    }
    if (aHeadSeed != SeedType::SEED_NONE)
    {
        Graphics aHeadG(aSlotG);
        aHeadG.mScaleX = -0.24f * theS;   // mirrored: zombies face left
        aHeadG.mScaleY = 0.24f * theS;
        theApp->mReanimatorCache->DrawCachedPlant(&aHeadG, x + (6.0f + 0.24f * 80.0f) * theS, y - 2.0f * theS, aHeadSeed, DrawVariation::VARIATION_NORMAL);
    }
}

static void DrawObjectIcon(Graphics* g, LawnApp* theApp, int theObject, float x, float y, float theSize)
{
    if (IsDebugObject(theObject))
    {
        DebugPlants_DrawIcon(g, theApp, theObject - OBJ_DEBUG_FIRST, x, y, theSize);   // v4.95
        return;
    }
    if (IsShopObject(theObject))
    {
        Purgatory_DrawSandboxIcon(g, theObject - OBJ_SHOP_FIRST, x, y, theSize / 46.0f);   // v4.21
        return;
    }
    if (IsTileObject(theObject))
    {
        SandboxTiles_DrawToolIcon(g, theObject - OBJ_TILE_FIRST, x, y, theSize);
        return;
    }
    if (theObject >= OBJ_MADE_FIRST && theObject <= OBJ_MADE_LAST)   // PvZ 1.5 (v3.96)
    {
        ZombieMaker_DrawIcon(g, theObject - OBJ_MADE_FIRST, x, y, theSize / 46.0f);
        return;
    }
    float aS = theSize / 46.0f;
    if (theObject >= OBJ_ZTD_FIRST && theObject <= OBJ_ZTD_LAST)   // PvZ 1.5 (v3.39)
    {
        ZombotanyDeluxe_DrawIcon(g, theApp, theObject - OBJ_ZTD_FIRST + 1, x, y, aS);
        return;
    }
    switch (theObject)
    {
    case OBJ_CLOAK_ZOMBIE:
        DrawArtFit(g, "zombie_cloak", x + 4 * aS, y, 36 * aS);
        break;
    case OBJ_IMP_ATTACKER:
        DrawArtFit(g, "imp_ship", x + 4 * aS, y, 36 * aS);
        break;
    case OBJ_IMP_CARRIER:
        DrawArtFit(g, "imp_carrier_cannon", x + 4 * aS, y, 36 * aS);
        break;
    case OBJ_DARK_DRAGON:
        DrawArtFit(g, "sky_dragon", x + 2 * aS, y, 40 * aS);
        break;
    case OBJ_MECHASAUR:
        DrawArtFit(g, "jurassic_zombot", x + 2 * aS, y, 40 * aS);
        break;
    case OBJ_OX_ZOMBOSS:
        DrawArtFit(g, "gw_ox_head", x + 2 * aS, y, 40 * aS);
        break;
    case OBJ_GLADIANTUAR:   // v2.91: Bubba's picture
        Gladiantuar_DrawPortrait(g, static_cast<int>(x + 2 * aS), static_cast<int>(y), static_cast<int>(40 * aS));
        break;
    case OBJ_FB_FIRST: case OBJ_FB_FIRST + 1: case OBJ_FB_FIRST + 2: case OBJ_FB_FIRST + 3: case OBJ_FB_FIRST + 4: case OBJ_FB_FIRST + 5:
    {
        // v2.99: the football zombie, tinted its color
        int aKind = theObject - OBJ_FB_FIRST + 1;
        const char* aLook = aKind == FB_BLITZER ? "blitzer_0" : aKind == FB_BLITZER_IMP ? "blitzer_imp_icon" : nullptr;   // v5.00: Bubba's new looks
        if (aLook && ModArt_Known(aLook))
        {
            DrawArtFit(g, aLook, x + 2 * aS, y + 4 * aS, (aKind == FB_BLITZER ? 44 : 34) * aS);
            break;
        }
        Color aTint;
        Football_Tint(aKind, aTint);
        Graphics aG(*g);
        aG.SetColorizeImages(true);
        aG.SetColor(aTint);
        DrawZombieTypeIcon(&aG, theApp, Football_BaseType(aKind), x, y, aS);
        break;
    }
    case OBJ_FOG_MACHINE:   // v3.95: a steel box with a puff
        g->SetColor(Color(95, 100, 110));
        g->FillRect(static_cast<int>(x + 14 * aS), static_cast<int>(y + 12 * aS), static_cast<int>(26 * aS), static_cast<int>(24 * aS));
        g->SetColor(Color(60, 64, 72));
        g->FillRect(static_cast<int>(x + 6 * aS), static_cast<int>(y + 20 * aS), static_cast<int>(9 * aS), static_cast<int>(9 * aS));
        g->SetColor(Color(255, 60, 50));
        g->FillRect(static_cast<int>(x + 30 * aS), static_cast<int>(y + 8 * aS), static_cast<int>(5 * aS) + 1, static_cast<int>(5 * aS) + 1);
        g->SetColor(Color(225, 230, 240, 200));
        FillCircle(g, x + 5 * aS, y + 14 * aS, 6 * aS);
        break;
    case OBJ_LIGHTNING:     // v5.02: a dark cloud and a bolt
        g->SetColor(Color(105, 115, 145));
        FillCircle(g, x + 15 * aS, y + 14 * aS, 8 * aS);
        FillCircle(g, x + 25 * aS, y + 11 * aS, 10 * aS);
        FillCircle(g, x + 35 * aS, y + 14 * aS, 8 * aS);
        g->SetColor(Color(255, 235, 80));
        for (int i = 0; i < 24; i++)   // two slanted halves, the lower one starting further right
        {
            float aLeft = i < 12 ? 27.0f - i * 0.6f : 27.0f - (i - 12) * 0.8f;
            float aWide = i < 12 ? 6.0f : 6.0f * (24 - i) / 12.0f;
            g->FillRect(static_cast<int>(x + aLeft * aS), static_cast<int>(y + (19 + i) * aS), static_cast<int>(aWide * aS) + 1, static_cast<int>(aS) + 1);
        }
        break;
    case OBJ_LAB_EVENT:     // v3.95: a "?" on a purple disc
        g->SetColor(Color(130, 60, 190));
        FillCircle(g, x + 25 * aS, y + 25 * aS, 16 * aS);
        PvzpDrawString(g, "?", static_cast<int>(x + 25 * aS), static_cast<int>(y + 33 * aS), Sexy::FONT_HOUSEOFTERROR20, Color(255, 230, 120), DS_ALIGN_CENTER);
        break;
    case OBJ_SWAN:          // v3.61: Bubba's pictures, else a Basic Zombie
    case OBJ_LIFEGUARD:
    case OBJ_CHRONO:        // v3.91
    case OBJ_LEAF_BLOWER:   // v4.40
    case OBJ_LUMBERJACK:    // v4.42
    case OBJ_BIGFOOT:       // v4.45
    case OBJ_HUNTER:        // v4.47
    case OBJ_VAMPIRE:       // v4.50
    case OBJ_SKELETON:      // v4.58
    case OBJ_SCARECROW:     // v4.61
    case OBJ_CROW:
    case OBJ_PHANTOM_KNIGHT:   // v4.63
    case OBJ_GIGA_DANCER:
    {
        if (Image* aArt = ModArt_Get(theObject == OBJ_SWAN ? "swan_tube_zombie" : theObject == OBJ_CHRONO ? "chrono_zombie" : theObject == OBJ_LEAF_BLOWER ? "leaf_blower_0" : theObject == OBJ_LUMBERJACK ? "lumberjack_0" : theObject == OBJ_BIGFOOT ? "bigfoot_0" : theObject == OBJ_HUNTER ? "hunter_0" : theObject == OBJ_VAMPIRE ? "vampire_0" : theObject == OBJ_SKELETON ? "skeleton_0" : theObject == OBJ_SCARECROW ? "scarecrow_zombie_0" : theObject == OBJ_CROW ? "crow_stand" : theObject == OBJ_PHANTOM_KNIGHT ? "phantom_knight_0_0" : theObject == OBJ_GIGA_DANCER ? "giga_dancer_0" : "lifeguard_zombie"))
        {
            Graphics aG(*g);
            aG.SetColorizeImages(false);
            float aSc = 46.0f * aS / std::max(aArt->GetWidth(), aArt->GetHeight());   // about a slot (a guess)
            aG.DrawImage(aArt, Rect(static_cast<int>(x + 2 * aS), static_cast<int>(y + 10 * aS), static_cast<int>(aArt->GetWidth() * aSc), static_cast<int>(aArt->GetHeight() * aSc)),
                Rect(0, 0, aArt->GetWidth(), aArt->GetHeight()));
            break;
        }
        DrawZombieTypeIcon(g, theApp, ZombieType::ZOMBIE_NORMAL, x, y, aS);
        break;
    }
    case OBJ_FISHERMAN:     // v3.62: a Basic Zombie with a drawn rod (no art)
    {
        DrawZombieTypeIcon(g, theApp, ZombieType::ZOMBIE_NORMAL, x, y, aS);
        Graphics aG(*g);
        aG.SetColorizeImages(false);
        aG.SetColor(Color(110, 70, 30));
        aG.DrawLine(static_cast<int>(x + 14 * aS), static_cast<int>(y + 36 * aS), static_cast<int>(x + 2 * aS), static_cast<int>(y + 8 * aS));
        aG.SetColor(Color(230, 230, 230));
        aG.DrawLine(static_cast<int>(x + 2 * aS), static_cast<int>(y + 8 * aS), static_cast<int>(x + 2 * aS), static_cast<int>(y + 30 * aS));
        break;
    }
    case OBJ_TRIDENT_CART:  // v3.23: Bubba's picture, else a sea-blue Catapult Zombie
    case OBJ_POSEIDON:
    case OBJ_JACK_BALLOON:  // v3.89: Bubba's picture
    {
        if (Image* aArt = ModArt_Get(theObject == OBJ_POSEIDON ? "poseidon" : theObject == OBJ_JACK_BALLOON ? "jack_balloon" : "trident_cart"))
        {
            Graphics aG(*g);
            aG.SetColorizeImages(false);
            float aSc = 50.0f * aS / aArt->GetWidth();   // about a slot wide (a guess)
            aG.DrawImage(aArt, Rect(static_cast<int>(x), static_cast<int>(y + 8 * aS), static_cast<int>(aArt->GetWidth() * aSc), static_cast<int>(aArt->GetHeight() * aSc)),
                Rect(0, 0, aArt->GetWidth(), aArt->GetHeight()));
            break;
        }
        Graphics aG(*g);
        aG.SetColorizeImages(true);
        aG.SetColor(Color(130, 210, 255));
        DrawZombieTypeIcon(&aG, theApp, theObject == OBJ_POSEIDON ? ZombieType::ZOMBIE_GARGANTUAR : ZombieType::ZOMBIE_CATAPULT, x, y, aS);
        break;
    }
    case OBJ_SEAWEED:       // v3.14: green Basic Zombies (no art yet)
    case OBJ_KELP:
    case OBJ_JELLY:         // v3.15: pink
    {
        Graphics aG(*g);
        aG.SetColorizeImages(true);
        aG.SetColor(theObject == OBJ_SEAWEED ? Color(140, 235, 120) : theObject == OBJ_KELP ? Color(70, 140, 80) : Color(235, 150, 255));
        DrawZombieTypeIcon(&aG, theApp, ZombieType::ZOMBIE_NORMAL, x, y, aS);
        break;
    }
    case OBJ_SURFER:        // v3.13: a Basic Zombie on a yellow board
    {
        DrawZombieTypeIcon(g, theApp, ZombieType::ZOMBIE_NORMAL, x, y, aS);
        g->SetColor(Color(120, 70, 20));
        g->FillRect(static_cast<int>(x + 4 * aS), static_cast<int>(y + 38 * aS), static_cast<int>(40 * aS), static_cast<int>(6 * aS));
        g->SetColor(Color(255, 210, 60));
        g->FillRect(static_cast<int>(x + 5 * aS), static_cast<int>(y + 39 * aS), static_cast<int>(38 * aS), static_cast<int>(4 * aS));
        break;
    }
    case OBJ_TEST_ZOMBIE:   // v5.69: a Basic Zombie with a damage number
        DrawZombieTypeIcon(g, theApp, ZombieType::ZOMBIE_NORMAL, x, y, aS);
        for (int aRim : { 1, 0 })
            PvzpDrawString(g, "123", static_cast<int>(x + 25 * aS) + aRim, static_cast<int>(y + 20 * aS) + aRim, FONT_BRIANNETOD16, aRim ? Color(0, 0, 0) : Color(255, 230, 90), DS_ALIGN_CENTER);
        break;
    case OBJ_RALLY:         // v2.94: a Flag Zombie with a "!" (v2.95: purple, like his flag)
    {
        DrawZombieTypeIcon(g, theApp, ZombieType::ZOMBIE_FLAG, x, y, aS);
        PvzpDrawString(g, "!", static_cast<int>(x + 38 * aS), static_cast<int>(y + 22 * aS), FONT_HOUSEOFTERROR20, Color(190, 90, 255), DS_ALIGN_CENTER);
        break;
    }
    case OBJ_GLAD_PLAIN:    // v2.93: Bubba's picture with the helmet on
        Gladiantuar_DrawPlainPortrait(g, static_cast<int>(x + 2 * aS), static_cast<int>(y), static_cast<int>(40 * aS));
        break;
    case OBJ_BULLY:
        DinoMarsh_DrawBullyIcon(g, theApp, x, y, theSize);
        break;
    case OBJ_METAL_CONE:    // v5.06
    case OBJ_RUBBER_BUCKET:
    {
        Graphics aG(*g);
        aG.mScaleX = aG.mScaleY = 0.3f * aS;
        OddHats_DrawIcon(&aG, theObject == OBJ_METAL_CONE ? ODD_HAT_METAL_CONE : ODD_HAT_RUBBER_BUCKET, x - 6 * aS, y - 10 * aS);
        break;
    }
    case OBJ_CONE_10:
    case OBJ_BUCKET_20:
    {
        // v2.65: the zombie with a tall pile on his head
        bool aCone = theObject == OBJ_CONE_10;
        Graphics aG(*g);
        aG.ClipRect(static_cast<int>(x), static_cast<int>(y), static_cast<int>(theSize), static_cast<int>(30 * aS));
        aG.mScaleX = 0.3f * aS;
        aG.mScaleY = 0.3f * aS;
        theApp->mReanimatorCache->DrawCachedZombie(&aG, x - 6 * aS, y + 4 * aS, aCone ? ZombieType::ZOMBIE_TRAFFIC_CONE : ZombieType::ZOMBIE_PAIL);
        for (int i = 0; i < 5; i++)
        {
            g->SetColor(aCone ? (i % 2 ? Color(255, 150, 40) : Color(235, 105, 20)) : (i % 2 ? Color(205, 205, 215) : Color(150, 150, 165)));
            g->FillRect(static_cast<int>(x + (aCone ? 12 + i : 11) * aS), static_cast<int>(y + (12 - i * 3) * aS), static_cast<int>((aCone ? 10 - i * 2 : 10) * aS), std::max(1, static_cast<int>(3 * aS)));
        }
        PvzpDrawString(g, aCone ? "x10" : "x20", static_cast<int>(x + theSize - 2), static_cast<int>(y + 28 * aS), FONT_BRIANNETOD12, Color(255, 255, 160), DS_ALIGN_RIGHT);
        break;
    }
    case OBJ_BRONTO_STOMP:
        DinoMarsh_DrawStompIcon(g, x, y, theSize);
        break;
    case OBJ_ZT3_FIRST: case OBJ_ZT3_FIRST + 1: case OBJ_ZT3_FIRST + 2: case OBJ_ZT3_FIRST + 3:   // v2.76
        Zombotany3_DrawIcon(g, theApp, theObject - OBJ_ZT3_FIRST + 1, x, y, aS);
        break;
    case OBJ_DINO_RAPTOR: case OBJ_DINO_RAPTOR + 1: case OBJ_DINO_RAPTOR + 2: case OBJ_DINO_RAPTOR + 3: case OBJ_DINO_LAST:
        DinoMarsh_DrawKindIcon(g, theObject - OBJ_DINO_RAPTOR, x, y, theSize);
        break;
    case OBJ_GRAVESTONE:
        PvzpDrawImageCelScaledF(g, IMAGE_TOMBSTONES, x + 4 * aS, y + 2 * aS, 0, 0, 0.45f * aS, 0.45f * aS);
        break;
    case OBJ_AMBUSH:
    {
        Graphics aG(*g);
        aG.ClipRect(static_cast<int>(x), static_cast<int>(y), static_cast<int>(theSize), static_cast<int>(30 * aS));
        aG.mScaleX = 0.3f * aS;
        aG.mScaleY = 0.3f * aS;
        theApp->mReanimatorCache->DrawCachedZombie(&aG, x - 6 * aS, y + 4 * aS, ZombieType::ZOMBIE_NORMAL);
        g->SetColor(Color(110, 75, 40));
        FillCircle(g, x + theSize / 2, y + 34 * aS, 12 * aS);
        break;
    }
    case OBJ_CAMPER_VAN:
        g->SetColor(Color(235, 235, 220));
        g->FillRect(static_cast<int>(x + 4 * aS), static_cast<int>(y + 10 * aS), static_cast<int>(38 * aS), static_cast<int>(20 * aS));
        g->SetColor(Color(200, 70, 60));
        g->FillRect(static_cast<int>(x + 4 * aS), static_cast<int>(y + 21 * aS), static_cast<int>(38 * aS), static_cast<int>(4 * aS));
        g->SetColor(Color(110, 170, 220));
        g->FillRect(static_cast<int>(x + 8 * aS), static_cast<int>(y + 13 * aS), static_cast<int>(8 * aS), static_cast<int>(6 * aS));
        g->FillRect(static_cast<int>(x + 32 * aS), static_cast<int>(y + 13 * aS), static_cast<int>(8 * aS), static_cast<int>(6 * aS));
        g->SetColor(Color(30, 30, 30));
        FillCircle(g, x + 13 * aS, y + 31 * aS, 4 * aS);
        FillCircle(g, x + 33 * aS, y + 31 * aS, 4 * aS);
        break;
    case OBJ_FIREBALL:
        g->SetColor(Color(255, 120, 20));
        FillCircle(g, x + theSize / 2, y + 20 * aS, 14 * aS);
        g->SetColor(Color(255, 230, 80));
        FillCircle(g, x + theSize / 2 - 3 * aS, y + 17 * aS, 7 * aS);
        break;
    case OBJ_ICEBALL:
        g->SetColor(Color(90, 170, 255));
        FillCircle(g, x + theSize / 2, y + 20 * aS, 14 * aS);
        g->SetColor(Color(220, 245, 255));
        FillCircle(g, x + theSize / 2 - 3 * aS, y + 17 * aS, 6 * aS);
        break;
    case OBJ_LADDER:
        g->SetColor(Color(150, 105, 55));
        g->FillRect(static_cast<int>(x + 12 * aS), static_cast<int>(y + 4 * aS), static_cast<int>(4 * aS) + 1, static_cast<int>(34 * aS));
        g->FillRect(static_cast<int>(x + 30 * aS), static_cast<int>(y + 4 * aS), static_cast<int>(4 * aS) + 1, static_cast<int>(34 * aS));
        for (int r = 0; r < 5; r++)
            g->FillRect(static_cast<int>(x + 12 * aS), static_cast<int>(y + (8 + r * 7) * aS), static_cast<int>(22 * aS), static_cast<int>(3 * aS) + 1);
        break;
    case OBJ_RAKE:
        g->SetColor(Color(160, 110, 60));
        for (int i = 0; i < 26; i++)
            g->FillRect(static_cast<int>(x + (8 + i) * aS), static_cast<int>(y + (32 - i) * aS), static_cast<int>(3 * aS) + 1, static_cast<int>(3 * aS) + 1);
        g->SetColor(Color(150, 150, 160));
        g->FillRect(static_cast<int>(x + 4 * aS), static_cast<int>(y + 30 * aS), static_cast<int>(16 * aS), static_cast<int>(3 * aS) + 1);
        for (int t = 0; t < 5; t++)
            g->FillRect(static_cast<int>(x + (4 + t * 4) * aS), static_cast<int>(y + 33 * aS), static_cast<int>(2 * aS) + 1, static_cast<int>(5 * aS));
        break;
    case OBJ_VASE:
    case OBJ_PLANT_VASE:
    case OBJ_ZOMBIE_VASE:
        if (IMAGE_SCARY_POT)
            PvzpDrawImageCelScaledF(g, IMAGE_SCARY_POT, x + 3 * aS, y, theObject - OBJ_VASE, 0, 0.5f * aS, 0.5f * aS);
        break;
    default:
        break;
    }
}

// Tooltip in the game's own style (pale yellow box, bold title, small red note).
// theAnchorY is the top edge when theAbove is false, or the bottom edge when theAbove is true.
static void DrawSandboxTooltip(Graphics* g, int theCenterX, int theAnchorY, bool theAbove, const std::string& theTitle, const std::string& theNote)
{
    if (FONT_TINYBOLD == nullptr || FONT_PICO129 == nullptr)
        return;

    int aWidth = FONT_TINYBOLD->StringWidth(theTitle);
    if (!theNote.empty())
        aWidth = std::max(aWidth, FONT_PICO129->StringWidth(theNote));
    aWidth += 10;
    int aHeight = FONT_TINYBOLD->GetAscent() + 5;
    if (!theNote.empty())
        aHeight += FONT_PICO129->GetAscent() + 2;

    int aX = std::clamp(theCenterX - aWidth / 2, 2, BOARD_WIDTH - aWidth - 2);
    int aY = theAbove ? theAnchorY - aHeight : theAnchorY;

    g->SetColor(Color(255, 255, 200, 255));
    g->FillRect(aX, aY, aWidth, aHeight);
    g->SetColor(Color::Black);
    g->DrawRect(aX, aY, aWidth - 1, aHeight - 1);

    int aTextY = aY + 1;
    if (!theNote.empty())
    {
        g->SetFont(FONT_PICO129);
        g->SetColor(Color(255, 0, 0));
        g->DrawString(theNote, aX + (aWidth - FONT_PICO129->StringWidth(theNote)) / 2, aTextY + FONT_PICO129->GetAscent());
        aTextY += FONT_PICO129->GetAscent() + 2;
    }
    g->SetFont(FONT_TINYBOLD);
    g->SetColor(Color::Black);
    g->DrawString(theTitle, aX + (aWidth - FONT_TINYBOLD->StringWidth(theTitle)) / 2, aTextY + FONT_TINYBOLD->GetAscent());
}

static std::string BarEntryName(int theEntry)
{
    if (IsTileObject(theEntry))
        return SandboxTiles_ToolName(theEntry - OBJ_TILE_FIRST);
    if (IsDebugObject(theEntry))   // v4.95
        return DebugPlants_Name(theEntry - OBJ_DEBUG_FIRST);
    if (theEntry >= OBJ_ZTD_FIRST && theEntry <= OBJ_ZTD_LAST)   // PvZ 1.5 (v3.39)
        return ZombotanyDeluxe_Name(theEntry - OBJ_ZTD_FIRST + 1);
    if (theEntry >= OBJ_MADE_FIRST && theEntry <= OBJ_MADE_LAST)   // PvZ 1.5 (v3.96)
        return ZombieMaker_Name(theEntry - OBJ_MADE_FIRST) + " (made in the Zombie Maker)";
    switch (theEntry)
    {
    case OBJ_GRAVESTONE: return "Gravestone";
    case OBJ_AMBUSH:     return "Ambush (rises from the ground)";
    case OBJ_CAMPER_VAN: return "Camper Van";
    case OBJ_FIREBALL:   return "Zomboss Fire Ball";
    case OBJ_ICEBALL:    return "Zomboss Ice Ball";
    case OBJ_LADDER:     return "Ladder";
    case OBJ_CLOAK_ZOMBIE: return "Cloak Zombie";
    case OBJ_IMP_ATTACKER: return "Imp Attacker";
    case OBJ_IMP_CARRIER:  return "Imp Carrier";
    case OBJ_DARK_DRAGON:  return "Zombot Dark Dragon";
    case OBJ_BULLY:        return "Bully Zombie";
    case OBJ_MECHASAUR:    return "Zombot Dinotronic Mechasaur";
    case OBJ_OX_ZOMBOSS:   return "Dr. Zomboss: Ox-Demon King";
    case OBJ_GLADIANTUAR:  return "Giga-Gladiantuar";
    case OBJ_GLAD_PLAIN:   return "Gladiantuar";
    case OBJ_RALLY:        return "Rally Zombie (calls a huge wave)";
    case OBJ_SURFER:       return "Surfboard Zombie (surfs over 2 plants)";
    case OBJ_SEAWEED:      return "Seaweed Zombie (calls Kelp Zombies)";
    case OBJ_KELP:         return "Kelp Zombie";
    case OBJ_JELLY:        return "Jellyfish Zombie (zaps and freezes plants)";
    case OBJ_SWAN:         return "Swan Tube Zombie (rushes you when his swan pops)";   // v3.61
    case OBJ_LIFEGUARD:    return "Lifeguard Zombie (boosts zombies, gives out swans)";
    case OBJ_FISHERMAN:    return "Fisherman Zombie (reels plants off their Lily Pads)";   // v3.62
    case OBJ_TRIDENT_CART: return "Trident Cart Zombie (throws tridents, 450 damage)";
    case OBJ_JACK_BALLOON: return "Jack in the Ball-oon Zombie (balloons that blow up plants)";   // v3.89
    case OBJ_CHRONO:       return "Chrono Zombie (chrono peas, zombies from his portal)";   // v3.91
    case OBJ_LEAF_BLOWER:  return "Leaf Blower Zombie (blows his whole lane of plants back a tile)";   // v4.40
    case OBJ_LUMBERJACK:   return "Lumberjack Zombie (drops his log, then one huge axe swing)";   // v4.42
    case OBJ_BIGFOOT:      return "Bigfoot Zombie (a big Yeti who changes lanes, then runs away)";   // v4.45
    case OBJ_HUNTER:       return "Hunter Zombie (shoots the front plant every 13 seconds; a magnet takes his rifle)";   // v4.47
    case OBJ_VAMPIRE:      return "Vampire Zombie (eating heals him; Garlic, daylight and Lume-shrooms kill him)";   // v4.50
    case OBJ_SKELETON:     return "Skeleton Zombie (falls into a pile of bones, gets up after 7 seconds; destroy the bones)";   // v4.58
    case OBJ_SCARECROW:    return "Scarecrow Zombie (six crows swarm him and peck the plants near him)";   // v4.61
    case OBJ_METAL_CONE:   return "Metal Conehead (a magnet can take his cone)";   // v5.06
    case OBJ_GIGA_DANCER:  return "Giga Dancer (calls a square of 8 Dancing Zombies around him, and they call Backup Dancers)";
    case OBJ_TEST_ZOMBIE:  return "Test Zombie (never dies, shows all the damage he took; right click him to remove him)";
    case OBJ_RUBBER_BUCKET: return "Rubber Buckethead (no magnet can take his bucket)";
    case OBJ_CROW:         return "Zombie Crow (pecks the front plant of a lane; a Blover blows it away)";
    case OBJ_PHANTOM_KNIGHT: return "Phantom Knight (punches plants; his ghost doubles a zombie's health; magnets take his armor)";   // v4.63
    case OBJ_FOG_MACHINE:  return "Fog Machine (only a Plantern clears it; click it again to remove)";   // v3.95
    case OBJ_LIGHTNING:    return "Lightning (hits every plant and zombie on the tile; powers up a Lightning Reed)";   // v5.02
    case OBJ_LAB_EVENT:    return "Random Event (tide or fog machine; click again to stop it)";
    case OBJ_POSEIDON:     return "Poseidon (throws his trident at half health)";
    case OBJ_FB_FIRST: case OBJ_FB_FIRST + 1: case OBJ_FB_FIRST + 2: case OBJ_FB_FIRST + 3: case OBJ_FB_FIRST + 4: case OBJ_FB_FIRST + 5:
        return Football_Name(theEntry - OBJ_FB_FIRST + 1);   // v2.99
    case OBJ_BRONTO_STOMP: return "Brontosaurus Stomp (3x3)";
    case OBJ_CONE_10:      return "Conehead with 10 cones";
    case OBJ_BUCKET_20:    return "Buckethead with 20 buckets";
    case OBJ_ZT3_FIRST: case OBJ_ZT3_FIRST + 1: case OBJ_ZT3_FIRST + 2: case OBJ_ZT3_FIRST + 3:
        return Zombotany3_Name(theEntry - OBJ_ZT3_FIRST + 1);   // v2.76
    case OBJ_DINO_RAPTOR: case OBJ_DINO_RAPTOR + 1: case OBJ_DINO_RAPTOR + 2: case OBJ_DINO_RAPTOR + 3: case OBJ_DINO_LAST:
        return DinoMarsh_KindName(theEntry - OBJ_DINO_RAPTOR);
    case OBJ_SHOP_FIRST + PURGATORY_SANDBOX_DAVE:       return "Crazy Dave's shop (free here)";   // v4.21
    case OBJ_SHOP_FIRST + PURGATORY_SANDBOX_SUN:        return "Sun Stash: +150 sun";
    case OBJ_SHOP_FIRST + PURGATORY_SANDBOX_MOWERS:     return "Mower Repair";
    case OBJ_SHOP_FIRST + PURGATORY_SANDBOX_PLANT_FOOD: return "+1 Plant Food";
    case OBJ_SHOP_FIRST + PURGATORY_SANDBOX_CHERRY:     return "Ultra Cherry Bomber: 6 cherries, 900 damage each";   // v5.07
    case OBJ_RAKE:       return "Rake";
    case OBJ_VASE:       return "Vase (random plant or zombie inside)";
    case OBJ_PLANT_VASE: return "Plant Vase";
    case OBJ_ZOMBIE_VASE: return "Zombie Vase";
    case ZombieType::ZOMBIE_PEA_HEAD:      return "Peashooter Zombie";
    case ZombieType::ZOMBIE_WALLNUT_HEAD:  return "Wall-nut Zombie";
    case ZombieType::ZOMBIE_JALAPENO_HEAD: return "Jalapeno Zombie";
    case ZombieType::ZOMBIE_GATLING_HEAD:  return "Gatling Pea Zombie";
    case ZombieType::ZOMBIE_SQUASH_HEAD:   return "Squash Zombie";
    case ZombieType::ZOMBIE_TALLNUT_HEAD:  return "Tall-nut Zombie";
    default:
    {
        std::string aKey = std::format("[{}]", GetZombieDefinition(static_cast<ZombieType>(theEntry)).mZombieName);
        return std::string(PvzpStringTranslate(aKey));
    }
    }
}

static std::string SpawnNote(bool thePlant);

std::string Cheats_SpawnNote()
{
    return SpawnNote(true);   // the seed packet tooltip: how a plant will be placed
}

static std::string SpawnNote(bool thePlant = false)
{
    static const char* kShort[NUM_SANDBOX_STATUSES] = { "INVISIBLE", "TINY", "PLANT FOOD", "CHILLED", "FROZEN", "BUTTERED", "x2 HEALTH", "JETPACK" };
    static const char* kPlantShort[NUM_PLANT_STATUSES] = { "WHOLE COLUMN", "ROLLING", "CARDBOARD", "DELUXE PLANTING" };
    std::string aNote;
    auto aAdd = [&aNote](const char* theText) {
        if (!aNote.empty())
            aNote += ", ";
        aNote += theText;
    };
    if (gSandbox.mHypno)
        aAdd("HYPNOTIZED");
    if (gSandbox.mBackward)
        aAdd("BACKWARD");
    if (thePlant)
    {
        for (int i = 0; i < NUM_PLANT_STATUSES; i++)
        {
            if (gSandbox.mPlantStatus[i])
                aAdd(kPlantShort[i]);
        }
    }
    else
    {
        for (int i = 0; i < NUM_SANDBOX_STATUSES; i++)
        {
            if (gSandbox.mStatus[i])
                aAdd(kShort[i]);
        }
    }
    return aNote;
}

static void DrawBoardInner(Board* theBoard, Graphics* g);
void Cheats_DrawBoard(Board* theBoard, Graphics* g)
{
    DrawBoardInner(theBoard, g);
    SandboxTiles_DrawOverlay(theBoard, g);   // PvZ 1.5: the Endangered warning
    if (gSandbox.mActive)
        TestZombie_DrawNumbers(theBoard, g);   // v5.69
        SandboxStats_Draw(theBoard, g);      // v4.52: health bars and timers
    DrawWeatherButton(theBoard, g);          // v2.19
    DrawLevelsButton(theBoard, g);           // v2.36: LEVELS, its panel and wave messages
    DrawSizeButton(theBoard, g);             // v4.80: SIZE
    CustomMaps_DrawEditor(theBoard, g);      // and the Map Editor's buttons and panels
    LongLawn_DrawSize(theBoard, g);          // v4.80: the LAWN SIZE panel, over all of it
}

static void DrawBoardInner(Board* theBoard, Graphics* g)
{
    Graphics aLawnG(*g);                    // v4.80: these are on the lawn, so they scroll with it (their health bars don't)
    aLawnG.mTransX -= LawnCam();
    aLawnG.mTransY -= LawnCamY();
    DeepSea_DrawOverlay(theBoard, &aLawnG);       // v3.26: Giga Poseidon's health bar
    FootballMech_DrawOverlay(theBoard, &aLawnG);  // v3.46: the Football Mech's countdown, stars and health bar
    Gladiantuar_DrawOverlay(theBoard, &aLawnG);   // v2.84: shockwaves, vases, the boss's health bar
    DrawGargFeast(theBoard, g);             // v2.92: Gargantuar's Feast countdown and count
    ModArt_DrawProblems(g);   // PvZ 1.5: if any of Bubba's pictures failed to load, say which
    SkyCity_DrawBossOverlay(theBoard, &aLawnG);   // the dragon's lightning and health bar (only if it's here)
    DinoMarsh_DrawOverlay(theBoard, &aLawnG);     // PvZ 1.5: flying Pterodactyls
    LawnApp* aApp = theBoard->mApp;
    DrawSpeedButton(theBoard, g);
    if (!gSandbox.mActive)
    {
        if (gChallenge.mType == CHALLENGE_REBELLION && gChallenge.mRebellionBoard == theBoard)
            DrawRebellionBars(theBoard, g);
        if (Cheats_IsSkyCity() && gChallenge.mSkyBoard == theBoard)
            DrawShipBar(g);
        if (CanSkipWave(theBoard))
        {
            DrawButtonBox(g, SKIP_X, SKIP_Y, SKIP_W, SKIP_H, true, Color(255, 200, 80));
            PvzpDrawString(g, std::format("SKIP WAVE  ({}/{})", theBoard->mCurrentWave, theBoard->mNumWaves), SKIP_X + SKIP_W / 2, SKIP_Y + 17, FONT_BRIANNETOD12, Color(255, 230, 140), DS_ALIGN_CENTER);
        }
        Cheats_DrawFlexText(g, aApp, 795, 572 - (CanSkipWave(theBoard) ? 30 : 0));
        return;
    }

    Graphics aG(*g);
    aG.SetColorizeImages(false);

    // Bar background
    aG.SetColor(Color(0, 0, 0, 160));
    aG.FillRect(4, BAR_Y - 2, 792, BAR_H + 2);
    aG.SetColor(Color(120, 200, 90, 200));
    aG.DrawRect(4, BAR_Y - 2, 791, BAR_H + 1);

    // Arrow 1 (green): facing
    DrawButtonBox(&aG, ARROW1_X, BAR_Y + 1, ARROW_W, BAR_H - 4, true, Color(90, 230, 90));
    DrawArrow(&aG, ARROW1_X + ARROW_W / 2, BAR_Y + 18, gSandbox.mBackward, Color(90, 240, 90));
    PvzpDrawString(&aG, gSandbox.mBackward ? "BACK" : "FWD", ARROW1_X + ARROW_W / 2, BAR_Y + 42, FONT_BRIANNETOD12, Color(200, 255, 200), DS_ALIGN_CENTER);

    // Arrow 2 (red): hypnotized
    DrawButtonBox(&aG, ARROW2_X, BAR_Y + 1, ARROW_W, BAR_H - 4, gSandbox.mHypno, gSandbox.mHypno ? Color(255, 70, 70) : Color(110, 60, 60));
    DrawArrow(&aG, ARROW2_X + ARROW_W / 2, BAR_Y + 18, gSandbox.mBackward, gSandbox.mHypno ? Color(255, 60, 60) : Color(90, 50, 50));
    PvzpDrawString(&aG, gSandbox.mHypno ? "HYPNO" : "NORMAL", ARROW2_X + ARROW_W / 2, BAR_Y + 42, FONT_BRIANNETOD12, gSandbox.mHypno ? Color(255, 190, 190) : Color(170, 140, 140), DS_ALIGN_CENTER);

    // Buttons 3 and 4: zombie and plant modifier menus
    for (int aMenu = MENU_ZOMBIE; aMenu <= MENU_PLANT; aMenu++)
    {
        int aCount = 0;
        for (int i = 0; i < MenuRows(aMenu); i++)
            aCount += (aMenu == MENU_PLANT ? gSandbox.mPlantStatus[i] : gSandbox.mStatus[i]) ? 1 : 0;
        int aBX = MenuButtonX(aMenu);
        bool aPlant = aMenu == MENU_PLANT;
        Color aEdge = aCount > 0 ? (aPlant ? Color(130, 230, 90) : Color(110, 200, 255)) : (aPlant ? Color(70, 100, 60) : Color(70, 90, 110));
        DrawButtonBox(&aG, aBX, BAR_Y + 1, ARROW_W, BAR_H - 4, gSandbox.mStatusMenuOpen == aMenu || aCount > 0, aEdge);
        PvzpDrawString(&aG, aCount > 0 ? std::to_string(aCount) : "+", aBX + ARROW_W / 2, BAR_Y + 22, FONT_BRIANNETOD12,
            aPlant ? Color(190, 250, 160) : Color(170, 230, 255), DS_ALIGN_CENTER);
        _Font* aSmall = FONT_PICO129 ? FONT_PICO129 : FONT_BRIANNETOD12;
        PvzpDrawString(&aG, aPlant ? "PLANT" : "ZOMBIE", aBX + ARROW_W / 2, BAR_Y + 34, aSmall, aPlant ? Color(190, 250, 160) : Color(170, 210, 240), DS_ALIGN_CENTER);
        PvzpDrawString(&aG, "STATUS", aBX + ARROW_W / 2, BAR_Y + 43, aSmall, Color(220, 220, 220), DS_ALIGN_CENTER);
    }

    // Tabs: Zombies / Hazards above the bar, Plants / Upgrades / Items under the seed bank
    for (int t = 0; t < static_cast<int>(NUM_ZOMBIE_TABS) + static_cast<int>(NUM_PLANT_TABS); t++)
    {
        bool aPlantTab = t >= NUM_ZOMBIE_TABS;
        int aTab = aPlantTab ? t - NUM_ZOMBIE_TABS : t;
        Rect aRect = aPlantTab ? PlantTabRect(theBoard, aTab) : ZombieTabRect(aTab);
        bool aOn = (aPlantTab ? gSandbox.mPlantTab : gSandbox.mZombieTab) == aTab;
        DrawButtonBox(&aG, aRect.mX, aRect.mY, aRect.mWidth, aRect.mHeight, aOn,
            aOn ? Color(255, 240, 120) : (aPlantTab ? Color(70, 100, 60) : Color(100, 120, 90)));
        PvzpDrawString(&aG, aPlantTab ? kPlantTabNames[aTab] : kZombieTabNames[aTab], aRect.mX + aRect.mWidth / 2, aRect.mY + 14,
            FONT_BRIANNETOD12, aOn ? Color(255, 240, 150) : Color(190, 190, 190), DS_ALIGN_CENTER);
    }

    // Zombie slots
    std::vector<int> aBar = ZombieBarEntries(gSandbox.mZombieTab);
    gSandbox.mZombieScroll = std::clamp(gSandbox.mZombieScroll, 0, ZombieScrollMax());
    for (int s = 0; s < NUM_SLOTS; s++)
    {
        int aBarIndex = gSandbox.mZombieScroll + s;
        if (aBarIndex >= static_cast<int>(aBar.size()))
            break;
        int aType = aBar[aBarIndex];

        int aSlotX = SLOTS_X + s * SLOT_W;
        bool aHeld = gSandbox.mHeldZombie == aType;
        DrawButtonBox(&aG, aSlotX, BAR_Y + 1, SLOT_W - 2, BAR_H - 4, aHeld, aHeld ? Color(255, 240, 120) : Color(100, 120, 90));

        Graphics aSlotG(aG);
        aSlotG.ClipRect(aSlotX + 1, BAR_Y + 2, SLOT_W - 4, BAR_H - 6);
        if (EntryLocked(aApp, aType))
        {
            aSlotG.SetColor(Color(0, 0, 0, 140));
            aSlotG.FillRect(aSlotX + 1, BAR_Y + 2, SLOT_W - 4, BAR_H - 6);
            PvzpDrawString(&aSlotG, "?", aSlotX + (SLOT_W - 2) / 2, BAR_Y + 32, FONT_HOUSEOFTERROR28, Color(160, 160, 160), DS_ALIGN_CENTER);
            continue;
        }
        if (aType >= OBJ_GRAVESTONE)
        {
            DrawObjectIcon(&aSlotG, aApp, aType, static_cast<float>(aSlotX + 1), static_cast<float>(BAR_Y + 1), 46.0f);
            // Small label so longer names like AMBUSH fit inside the slot
            _Font* aLabelFont = FONT_PICO129 ? FONT_PICO129 : FONT_BRIANNETOD12;
            PvzpDrawString(&aSlotG, ObjectLabel(aType), aSlotX + (SLOT_W - 2) / 2, BAR_Y + 43, aLabelFont, Color(255, 255, 255), DS_ALIGN_CENTER);
            continue;
        }
        DrawZombieTypeIcon(&aSlotG, aApp, aType, static_cast<float>(aSlotX), static_cast<float>(BAR_Y), 1.0f);
    }

    // Rake and vase packets at the end of the plants
    for (int aObj = OBJ_RAKE; aObj < OBJ_RAKE + SANDBOX_NUM_EXTRAS; aObj++)
    {
        int aIndex = ExtraPacketIndex(theBoard, aObj);
        if (aIndex < 0)
            continue;
        Rect aRect = RakePacketRect(theBoard, aIndex);
        Graphics aPacketG(aG);
        aPacketG.DrawImageCel(IMAGE_SEEDS, aRect.mX, aRect.mY, 0);
        if (gSandbox.mHeldZombie == aObj)
        {
            aPacketG.SetColor(Color(0, 0, 0, 120));
            aPacketG.FillRect(aRect);
        }
        DrawObjectIcon(&aPacketG, aApp, aObj, static_cast<float>(aRect.mX + 4), static_cast<float>(aRect.mY + 8), 42.0f);
        _Font* aLabelFont = FONT_PICO129 ? FONT_PICO129 : FONT_BRIANNETOD12;
        PvzpDrawString(&aPacketG, ObjectLabel(aObj), aRect.mX + aRect.mWidth / 2, aRect.mY + 64, aLabelFont, Color(0, 0, 0), DS_ALIGN_CENTER);
    }

    // Label
    bool aEditor = CustomMaps_EditorActive();   // PvZ 1.5
    bool aMapButton = MAP_BUTTON && !Cheats_IsLabMap();   // v5.27
    if (aMapButton)
        DrawButtonBox(&aG, MapButtonRect().mX, MapButtonRect().mY, MapButtonRect().mWidth, MapButtonRect().mHeight, true, Color(140, 190, 255));
    PvzpDrawString(&aG, aEditor ? "MAP EDITOR" : "SANDBOX", 752, BAR_Y + 18, FONT_BRIANNETOD12, Color(255, 236, 90), DS_ALIGN_CENTER);
    PvzpDrawString(&aG, gSandboxMapNames[gSandbox.mMap % SANDBOX_NUM_MAPS], 752, BAR_Y + 32, FONT_BRIANNETOD12, Color(255, 255, 255), DS_ALIGN_CENTER);
    PvzpDrawString(&aG, aMapButton ? "NEXT MAP" : aEditor ? "SETTINGS: lawn" : (Cheats_IsLabMap() ? "lab only" : "Shift+F5"), 752, BAR_Y + 45, FONT_BRIANNETOD12, Color(180, 180, 180), DS_ALIGN_CENTER);

    // Modifier menu pops up above its button
    if (gSandbox.mStatusMenuOpen != MENU_NONE)
    {
        int aWhich = gSandbox.mStatusMenuOpen;
        bool aPlant = aWhich == MENU_PLANT;
        bool* aFlags = aPlant ? gSandbox.mPlantStatus : gSandbox.mStatus;
        Rect aMenu = StatusMenuRect(aWhich);
        aG.SetColor(Color(20, 30, 40, 225));
        aG.FillRect(aMenu);
        aG.SetColor(aPlant ? Color(130, 230, 90) : Color(110, 200, 255));
        aG.DrawRect(aMenu.mX, aMenu.mY, aMenu.mWidth - 1, aMenu.mHeight - 1);
        PvzpDrawString(&aG, aPlant ? "PLANT MODIFIERS (new plants)" : "ZOMBIE MODIFIERS (new zombies)", aMenu.mX + aMenu.mWidth / 2, aMenu.mY + 19,
            FONT_BRIANNETOD12, aPlant ? Color(190, 250, 160) : Color(170, 230, 255), DS_ALIGN_CENTER);
        int aMouseX = aApp->mWidgetManager->mLastMouseX - theBoard->mX;
        int aMouseY = aApp->mWidgetManager->mLastMouseY - theBoard->mY;
        for (int i = 0; i < MenuRows(aWhich); i++)
        {
            Rect aRow = StatusRowRect(aWhich, i);
            if (aRow.Contains(aMouseX, aMouseY))
            {
                aG.SetColor(Color(60, 90, 120, 200));
                aG.FillRect(aRow);
            }
            Rect aBox(aRow.mX + 4, aRow.mY + 4, 14, 14);
            aG.SetColor(Color(200, 220, 240));
            aG.DrawRect(aBox.mX, aBox.mY, aBox.mWidth - 1, aBox.mHeight - 1);
            if (aFlags[i])
            {
                aG.SetColor(Color(120, 230, 120));
                aG.FillRect(aBox.mX + 3, aBox.mY + 3, aBox.mWidth - 6, aBox.mHeight - 6);
            }
            PvzpDrawString(&aG, MenuName(aWhich, i), aRow.mX + 24, aRow.mY + 16, FONT_BRIANNETOD12,
                aFlags[i] ? Color(255, 255, 255) : Color(170, 180, 190), DS_ALIGN_LEFT);
        }
    }

    // Held zombie follows the mouse
    if (gSandbox.mHeldZombie >= 0)
    {
        int aMouseX = aApp->mWidgetManager->mLastMouseX - theBoard->mX;
        int aMouseY = aApp->mWidgetManager->mLastMouseY - theBoard->mY;
        if (aMouseY < BAR_Y - 2 && IsTileObject(gSandbox.mHeldZombie))
        {
            // PvZ 1.5 tiles: outline the tile under the mouse, small icon at the cursor
            Graphics aHeldG(*g);
            int aCol = theBoard->PixelToGridX(aMouseX + LawnCam(), aMouseY + LawnCamY()), aRow = theBoard->PixelToGridY(aMouseX + LawnCam(), aMouseY + LawnCamY());
            if (aCol >= 0 && aRow >= 0 && aMouseY >= 80)
            {
                int aTileH = (theBoard->StageHasPool() || theBoard->StageHasRoof()) ? 85 : 100;
                int aTX = theBoard->GridToPixelX(aCol, aRow) - LawnCam(), aTY = theBoard->GridToPixelY(aCol, aRow) - LawnCamY();
                aHeldG.SetColor(gSandbox.mHeldZombie == OBJ_TILE_FIRST + TILE_TOOL_DELETE ? Color(255, 90, 80, 220) : Color(255, 240, 120, 220));
                aHeldG.DrawRect(aTX, aTY, 79, aTileH - 1);
                aHeldG.DrawRect(aTX + 1, aTY + 1, 77, aTileH - 3);
            }
            DrawObjectIcon(&aHeldG, aApp, gSandbox.mHeldZombie, static_cast<float>(aMouseX + 6), static_cast<float>(aMouseY + 6), 34.0f);
        }
        else if (aMouseY < BAR_Y - 2 && gSandbox.mHeldZombie >= OBJ_GRAVESTONE)
        {
            Graphics aHeldG(*g);
            DrawObjectIcon(&aHeldG, aApp, gSandbox.mHeldZombie, static_cast<float>(aMouseX - 35), static_cast<float>(aMouseY - 35), 70.0f);
        }
        else if (aMouseY < BAR_Y - 2)
        {
            Graphics aHeldG(*g);
            aHeldG.SetColorizeImages(true);
            aHeldG.SetColor(gSandbox.mHypno ? Color(255, 140, 255, 170) : Color(255, 255, 255, 170));
            aHeldG.mScaleX = gSandbox.mBackward != gSandbox.mHypno ? -0.6f : 0.6f;
            aHeldG.mScaleY = 0.6f;
            float aDrawX = aHeldG.mScaleX < 0 ? aMouseX + 50.0f : aMouseX - 50.0f;
            aApp->mReanimatorCache->DrawCachedZombie(&aHeldG, aDrawX, aMouseY - 70.0f, static_cast<ZombieType>(gSandbox.mHeldZombie));
        }
    }

    Cheats_DrawFlexText(g, aApp, 795, BAR_Y - 6);

    // Tooltips: above the bottom bar, below the seed bank (like the plant packets)
    int aHoverX = aApp->mWidgetManager->mLastMouseX - theBoard->mX;
    int aHoverY = aApp->mWidgetManager->mLastMouseY - theBoard->mY;
    if (aHoverY >= BAR_Y - 2 && aHoverY < BAR_Y + BAR_H)
    {
        if (aHoverX >= ARROW1_X && aHoverX < ARROW1_X + ARROW_W)
        {
            DrawSandboxTooltip(g, ARROW1_X + ARROW_W / 2, BAR_Y - 4, true, gSandbox.mBackward ? "Plants and zombies face backward" : "Plants and zombies face forward", "CLICK TO FLIP");
        }
        else if (aHoverX >= ARROW2_X && aHoverX < ARROW2_X + ARROW_W)
        {
            DrawSandboxTooltip(g, ARROW2_X + ARROW_W / 2, BAR_Y - 4, true, gSandbox.mHypno ? "Plants and zombies: hypnotized" : "Plants and zombies: normal", "CLICK TO SWITCH");
        }
        else if (aHoverX >= STATUS_X && aHoverX < STATUS_X + ARROW_W && gSandbox.mStatusMenuOpen == MENU_NONE)
        {
            DrawSandboxTooltip(g, STATUS_X + ARROW_W / 2, BAR_Y - 4, true, "Zombie modifiers", "FOR ZOMBIES YOU PLACE");
        }
        else if (aHoverX >= PLANT_STATUS_X && aHoverX < PLANT_STATUS_X + ARROW_W && gSandbox.mStatusMenuOpen == MENU_NONE)
        {
            DrawSandboxTooltip(g, PLANT_STATUS_X + ARROW_W / 2, BAR_Y - 4, true, "Plant modifiers", "FOR PLANTS YOU PLACE");
        }
        else if (aHoverX >= SLOTS_X && aHoverX < SLOTS_X + NUM_SLOTS * SLOT_W)
        {
            int aSlot = (aHoverX - SLOTS_X) / SLOT_W;
            int aBarIndex = gSandbox.mZombieScroll + aSlot;
            if (aBarIndex < static_cast<int>(aBar.size()))
            {
                int aEntry = aBar[aBarIndex];
                bool aIsZombie = aEntry < static_cast<int>(ZombieType::NUM_ZOMBIE_TYPES) || aEntry == OBJ_AMBUSH || aEntry == OBJ_BULLY || aEntry == OBJ_CONE_10 || aEntry == OBJ_BUCKET_20 || aEntry == OBJ_METAL_CONE || aEntry == OBJ_RUBBER_BUCKET || aEntry == OBJ_GIGA_DANCER || aEntry == OBJ_TEST_ZOMBIE ||
                    aEntry == OBJ_GLAD_PLAIN || aEntry == OBJ_RALLY || aEntry == OBJ_SURFER || aEntry == OBJ_SEAWEED || aEntry == OBJ_KELP || aEntry == OBJ_JELLY || aEntry == OBJ_SWAN || aEntry == OBJ_LIFEGUARD || aEntry == OBJ_FISHERMAN || aEntry == OBJ_TRIDENT_CART || aEntry == OBJ_JACK_BALLOON || aEntry == OBJ_CHRONO || aEntry == OBJ_LEAF_BLOWER || aEntry == OBJ_LUMBERJACK || aEntry == OBJ_BIGFOOT || aEntry == OBJ_HUNTER || aEntry == OBJ_VAMPIRE || aEntry == OBJ_SKELETON || aEntry == OBJ_SCARECROW || aEntry == OBJ_CROW || aEntry == OBJ_PHANTOM_KNIGHT || aEntry == OBJ_POSEIDON || (aEntry >= OBJ_FB_FIRST && aEntry <= OBJ_FB_LAST) ||
                    (aEntry >= OBJ_ZT3_FIRST && aEntry <= OBJ_ZT3_LAST) || (aEntry >= OBJ_ZTD_FIRST && aEntry <= OBJ_ZTD_LAST) ||
                    (IsAirEntry(aEntry) && aEntry != OBJ_DARK_DRAGON);
                std::string aNote = aIsZombie && aEntry != ZombieType::ZOMBIE_BOSS ? SpawnNote() : "";
                if (EntryLocked(theBoard->mApp, aEntry))
                    DrawSandboxTooltip(g, SLOTS_X + aSlot * SLOT_W + (SLOT_W - 2) / 2, BAR_Y - 4, true, "???",
                        aEntry == OBJ_DARK_DRAGON ? "BEAT SKY 5 TO UNLOCK" : aEntry == OBJ_MECHASAUR ? "BEAT JURASSIC MARSH 5 TO UNLOCK" : aEntry == OBJ_OX_ZOMBOSS ? "BEAT GREAT WALL 5 TO UNLOCK" :
                        aEntry == OBJ_BULLY ? "MEET ONE IN DINO MARSH TO UNLOCK" : aEntry == OBJ_BRONTO_STOMP ? "SEE IT IN JURASSIC MARSH 5 TO UNLOCK" :
                        IsDinoEntry(aEntry) ? "SEE IT IN DINO MARSH TO UNLOCK" : "MEET IT IN EXTRA LEVELS TO UNLOCK");
                else
                    DrawSandboxTooltip(g, SLOTS_X + aSlot * SLOT_W + (SLOT_W - 2) / 2, BAR_Y - 4, true, BarEntryName(aEntry), aNote);
            }
        }
    }
    else
    {
        for (int aObj = OBJ_RAKE; aObj < OBJ_RAKE + SANDBOX_NUM_EXTRAS; aObj++)
        {
            int aIndex = ExtraPacketIndex(theBoard, aObj);
            if (aIndex >= 0 && RakePacketRect(theBoard, aIndex).Contains(aHoverX, aHoverY))
            {
                Rect aRect = RakePacketRect(theBoard, aIndex);
                DrawSandboxTooltip(g, aRect.mX + aRect.mWidth / 2, aRect.mY + aRect.mHeight + 2, false, BarEntryName(aObj),
                    IsTileObject(aObj) ? SandboxTiles_ToolNote(aObj - OBJ_TILE_FIRST) : IsShopObject(aObj) ? "CLICK IT, FREE (FROM ZOMBIE PURGATORY'S SHOPS)" : aObj == OBJ_RAKE || IsDebugObject(aObj) ? "" : "CLICK A VASE ON THE LAWN TO BREAK IT");
            }
        }
    }
}

// ---- Input ---------------------------------------------------------------------------

static void SpawnZombie(Board* theBoard, ZombieType theType, int theRow, int theX)
{
    if (theType == ZombieType::ZOMBIE_BOSS)
    {
        for (Zombie* aZombie : theBoard->mZombies)
        {
            if (!aZombie->mDead && aZombie->mZombieType == ZombieType::ZOMBIE_BOSS)
                return;  // one Zomboss at a time
        }
        theRow = 0;
    }

    Zombie* aZombie = theBoard->AddZombieInRow(theType, theRow, Zombie::ZOMBIE_WAVE_DEBUG);
    if (aZombie == nullptr)
        return;

    if (theType != ZombieType::ZOMBIE_BOSS && theType != ZombieType::ZOMBIE_BUNGEE && theType != ZombieType::ZOMBIE_BOBSLED)
    {
        aZombie->mPosX = std::clamp(static_cast<float>(theX - 60), -40.0f, 760.0f + LawnExtra());
        aZombie->mX = static_cast<int>(aZombie->mPosX);
    }

    if (theType == ZombieType::ZOMBIE_BOSS)
        return;  // Dr. Zomboss can't be hypnotized or turned around (his robot only works facing the house)
    ApplySpawnToggles(aZombie);
}

// PvZ 1.5 air zombies from the Sandbox bar
static void SpawnAirZombie(Board* theBoard, int theEntry, int theRow, int theX)
{
    if (theEntry == OBJ_DARK_DRAGON)
    {
        for (Zombie* aZombie : theBoard->mZombies)
        {
            if (!aZombie->mDead && aZombie->mSkyDragon)
                return;   // one dragon at a time
        }
        if (Zombie* aDragon = theBoard->AddZombieInRow(ZombieType::ZOMBIE_NORMAL, 2, Zombie::ZOMBIE_WAVE_DEBUG))
            SkyCity_MakeDragon(aDragon);
        return;
    }
    ZombieType aType = theEntry == OBJ_IMP_ATTACKER ? ZombieType::ZOMBIE_IMP : ZombieType::ZOMBIE_NORMAL;
    Zombie* aZombie = theBoard->AddZombieInRow(aType, theRow, Zombie::ZOMBIE_WAVE_DEBUG);
    if (aZombie == nullptr)
        return;
    aZombie->mPosX = std::clamp(static_cast<float>(theX - 60), -40.0f, 760.0f + LawnExtra());
    aZombie->mX = static_cast<int>(aZombie->mPosX);
    aZombie->mSkyCloakHP = 0;
    if (theEntry == OBJ_CLOAK_ZOMBIE)
        SkyCity_MakeCloak(aZombie);
    else if (theEntry == OBJ_IMP_ATTACKER)
        SkyCity_MakeAttacker(aZombie);
    else
    {
        aZombie->mSandboxJetpack = true;
        SkyCity_MakeCarrier(aZombie);
    }
    if (!aZombie->mIsEating && aZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_NORMAL)
        aZombie->StartWalkAnim(0);   // hover instead of walk
    ApplySpawnToggles(aZombie);
}

static void ApplySpawnToggles(Zombie* theZombie)
{
    if (gSandbox.mStatus[STATUS_TINY] && theZombie->mScaleZombie >= 1.0f)
    {
        theZombie->mScaleZombie = 0.5f;
        theZombie->mBodyHealth /= 4;    theZombie->mBodyMaxHealth /= 4;
        theZombie->mHelmHealth /= 4;    theZombie->mHelmMaxHealth /= 4;
        theZombie->mShieldHealth /= 4;  theZombie->mShieldMaxHealth /= 4;
        theZombie->mFlyingHealth /= 4;  theZombie->mFlyingMaxHealth /= 4;
    }
    if (gSandbox.mStatus[STATUS_DOUBLE_HP])
    {
        theZombie->mBodyHealth *= 2;    theZombie->mBodyMaxHealth *= 2;
        theZombie->mHelmHealth *= 2;    theZombie->mHelmMaxHealth *= 2;
        theZombie->mShieldHealth *= 2;  theZombie->mShieldMaxHealth *= 2;
        theZombie->mFlyingHealth *= 2;  theZombie->mFlyingMaxHealth *= 2;
    }
    if (gSandbox.mStatus[STATUS_INVISIBLE])
        theZombie->mSandboxInvisible = true;
    if (gSandbox.mStatus[STATUS_JETPACK] && !theZombie->mSandboxJetpack)
    {
        theZombie->mSandboxJetpack = true;
        if (!theZombie->mIsEating && theZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_NORMAL)
            theZombie->StartWalkAnim(0);   // hover instead of walk
    }
    if (gSandbox.mStatus[STATUS_PLANT_FOOD])
        theZombie->mHasPlantFood = true;
    if (gSandbox.mHypno)
        theZombie->StartMindControlled();
    if (gSandbox.mBackward)
        theZombie->mSandboxFlip = true;
    if (gSandbox.mStatus[STATUS_BUTTERED])
        theZombie->ApplyButter();
    if (gSandbox.mStatus[STATUS_FROZEN])
        theZombie->HitIceTrap();
    else if (gSandbox.mStatus[STATUS_CHILLED])
        theZombie->ApplyChill(false);
}

bool Cheats_BoardMouseDown(Board* theBoard, int x, int y, int theClickCount)
{
    if (ClickSize(theBoard, x, y, theClickCount))
        return true;   // v4.80: SIZE and its panel
    if (CustomMaps_EditorMouseDown(theBoard, x, y, theClickCount))
        return true;   // PvZ 1.5: the Map Editor's buttons and panels
    if (ClickLevels(theBoard, x, y, theClickCount))
        return true;   // v2.36: the LEVELS panel
    if (ClickWeatherButton(theBoard, x, y, theClickCount))
        return true;   // v2.19
    if (ClickMapButton(theBoard, x, y, theClickCount))
        return true;   // v5.27
    // v2.72: clicking snow no longer shovels it away (Bubba's ask); Blizzard_MouseDown is left unused
    if (SandboxTiles_MouseDown(theBoard, x, y, theClickCount))
        return true;   // v2.53: grab a Dave's plant
    if (theClickCount > 0 && ClickSpeedButton(theBoard, x, y))
        return true;
    if (!gSandbox.mActive)
    {
        if (theClickCount > 0 && CanSkipWave(theBoard) && x >= SKIP_X && x < SKIP_X + SKIP_W && y >= SKIP_Y && y < SKIP_Y + SKIP_H)
        {
            SkipWave(theBoard);
            return true;
        }
        return false;
    }

    LawnApp* aApp = theBoard->mApp;

    // v5.75 (Bubba): a right click on a Test Zombie removes him
    if (theClickCount < 0 && gSandbox.mStatusMenuOpen == MENU_NONE && y >= 90 && y < BAR_Y - 4 &&
        TestZombie_RightClick(theBoard, x + LawnCam(), y + LawnCamY()))
        return true;

    // PvZ 1.5 tabs
    if (theClickCount > 0)
    {
        for (int t = 0; t < NUM_ZOMBIE_TABS; t++)
        {
            if (!ZombieTabRect(t).Contains(x, y))
                continue;
            if (gSandbox.mZombieTab != t)
            {
                gSandbox.mZombieTab = t;
                gSandbox.mZombieScroll = 0;
                if (gSandbox.mHeldZombie >= 0 && gSandbox.mHeldZombie < OBJ_RAKE)
                    gSandbox.mHeldZombie = -1;
                aApp->PlaySample(SOUND_TAP);
            }
            return true;
        }
        for (int t = 0; t < NUM_PLANT_TABS; t++)
        {
            if (!PlantTabRect(theBoard, t).Contains(x, y))
                continue;
            if (gSandbox.mPlantTab != t)
            {
                gSandbox.mPlantTab = t;
                gSandbox.mPlantScroll = 0;
                if (theBoard->mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_BANK)
                    theBoard->ClearCursor();
                if (gSandbox.mHeldZombie >= OBJ_RAKE)
                    gSandbox.mHeldZombie = -1;
                FillSeedBank(theBoard);
                aApp->PlaySample(SOUND_TAP);
            }
            return true;
        }
    }

    // The rake and vase packets in the seed bank
    for (int aObj = OBJ_RAKE; aObj < OBJ_RAKE + SANDBOX_NUM_EXTRAS; aObj++)
    {
        int aIndex = ExtraPacketIndex(theBoard, aObj);
        if (aIndex >= 0 && theClickCount > 0 && RakePacketRect(theBoard, aIndex).Contains(x, y))
        {
            if (IsShopObject(aObj))
            {
                Purgatory_SandboxItem(theBoard, aObj - OBJ_SHOP_FIRST);   // v4.21: works at once, nothing to hold
                return true;
            }
            gSandbox.mHeldZombie = (gSandbox.mHeldZombie == aObj) ? -1 : aObj;
            theBoard->ClearCursor();
            aApp->PlaySample(SOUND_SEEDLIFT);
            return true;
        }
    }

    // Clicking a vase on the lawn (with nothing held) breaks it open
    if (gSandbox.mHeldZombie < 0 && theClickCount > 0 && theBoard->mCursorObject->mCursorType == CursorType::CURSOR_TYPE_NORMAL)
    {
        GridItem* aVase = theBoard->GetScaryPotAt(theBoard->PixelToGridX(x + LawnCam(), y + LawnCamY()), theBoard->PixelToGridY(x + LawnCam(), y + LawnCamY()));
        if (aVase && y >= 90 && y < BAR_Y - 4)
        {
            OpenVase(theBoard, aVase);
            return true;
        }
    }

    // Modifier menu: tick boxes, anywhere else closes it
    if (gSandbox.mStatusMenuOpen != MENU_NONE && theClickCount > 0)
    {
        int aWhich = gSandbox.mStatusMenuOpen;
        for (int i = 0; i < MenuRows(aWhich); i++)
        {
            if (StatusRowRect(aWhich, i).Contains(x, y))
            {
                if (aWhich == MENU_PLANT)
                {
                    gSandbox.mPlantStatus[i] = !gSandbox.mPlantStatus[i];
                }
                else
                {
                    gSandbox.mStatus[i] = !gSandbox.mStatus[i];
                    if (i == STATUS_FROZEN && gSandbox.mStatus[i])
                        gSandbox.mStatus[STATUS_CHILLED] = false;
                    if (i == STATUS_CHILLED && gSandbox.mStatus[i])
                        gSandbox.mStatus[STATUS_FROZEN] = false;
                }
                aApp->PlaySample(SOUND_TAP);
                return true;
            }
        }
        int aButtonX = MenuButtonX(aWhich);
        bool aOnButton = y >= BAR_Y - 2 && y < BAR_Y + BAR_H && x >= aButtonX && x < aButtonX + ARROW_W;
        if (!aOnButton)
        {
            gSandbox.mStatusMenuOpen = MENU_NONE;
            if (StatusMenuRect(aWhich).Contains(x, y))
                return true;
        }
    }

    if (y >= BAR_Y - 2 && y < BAR_Y + BAR_H)
    {
        if (x >= STATUS_X && x < STATUS_X + ARROW_W)
        {
            gSandbox.mStatusMenuOpen = gSandbox.mStatusMenuOpen == MENU_ZOMBIE ? MENU_NONE : MENU_ZOMBIE;
            aApp->PlaySample(SOUND_TAP);
        }
        else if (x >= PLANT_STATUS_X && x < PLANT_STATUS_X + ARROW_W)
        {
            gSandbox.mStatusMenuOpen = gSandbox.mStatusMenuOpen == MENU_PLANT ? MENU_NONE : MENU_PLANT;
            aApp->PlaySample(SOUND_TAP);
        }
        else if (x >= ARROW1_X && x < ARROW1_X + ARROW_W)
        {
            gSandbox.mBackward = !gSandbox.mBackward;
            aApp->PlaySample(SOUND_TAP);
        }
        else if (x >= ARROW2_X && x < ARROW2_X + ARROW_W)
        {
            gSandbox.mHypno = !gSandbox.mHypno;
            aApp->PlaySample(gSandbox.mHypno ? SOUND_MINDCONTROLLED : SOUND_TAP);
        }
        else if (x >= SLOTS_X && x < SLOTS_X + NUM_SLOTS * SLOT_W)
        {
            std::vector<int> aBar = ZombieBarEntries(gSandbox.mZombieTab);
            int aBarIndex = gSandbox.mZombieScroll + (x - SLOTS_X) / SLOT_W;
            int aType = aBarIndex < static_cast<int>(aBar.size()) ? aBar[aBarIndex] : -1;
            if (aType >= 0 && EntryLocked(aApp, aType))
                aApp->PlaySample(SOUND_BUZZER);
            else if (aType >= 0)
            {
                gSandbox.mHeldZombie = (gSandbox.mHeldZombie == aType) ? -1 : aType;
                theBoard->ClearCursor();
                aApp->PlaySample(SOUND_SEEDLIFT);
            }
        }
        return true;  // the bar eats its clicks
    }

    if (gSandbox.mHeldZombie >= 0)
    {
        if (theClickCount < 0)
        {
            gSandbox.mHeldZombie = -1;  // right click drops the zombie
            return true;
        }
        if (y < 90)
        {
            gSandbox.mHeldZombie = -1;  // clicking the seed bank switches back to plants
            return false;
        }

        x += LawnCam();   // v4.80: from here on it's a spot on the lawn
        y += LawnCamY();
        int aRow = theBoard->PixelToGridY(x, y);
        int aCol = theBoard->PixelToGridX(x, y);
        if (IsTileObject(gSandbox.mHeldZombie))   // PvZ 1.5: paint a tile (dragging keeps painting, see Cheats_UpdateBoard)
        {
            SandboxTiles_NewStroke();   // v2.21: a new click adds another snow layer
            if (aCol >= 0 && aRow >= 0)
                SandboxTiles_Apply(theBoard, aCol, aRow, gSandbox.mHeldZombie - OBJ_TILE_FIRST);
            return true;
        }
        if (IsDebugObject(gSandbox.mHeldZombie))   // v4.95 (Bubba): a special plant from the DEBUG tab
        {
            bool aPlaced = false;
            for (int r = 0; r < LawnRows() && aCol >= 0 && aRow >= 0; r++)
                if (r == aRow || Cheats_PlantColumn())
                    aPlaced |= DebugPlants_Place(theBoard, gSandbox.mHeldZombie - OBJ_DEBUG_FIRST, aCol, r) != nullptr;
            if (!aPlaced)
                aApp->PlaySample(SOUND_BUZZER);
            return true;
        }
        if (aRow < 0 || aRow >= LawnRows() || !theBoard->RowCanHaveZombies(aRow))
            return true;

        if (gSandbox.mHeldZombie >= OBJ_MADE_FIRST && gSandbox.mHeldZombie <= OBJ_MADE_LAST)   // PvZ 1.5 (v3.96): a Zombie Maker zombie
        {
            if (Zombie* aMade = ZombieMaker_Spawn(theBoard, gSandbox.mHeldZombie - OBJ_MADE_FIRST, aRow, static_cast<float>(x - 60)))
                ApplySpawnToggles(aMade);
            aApp->PlaySample(SOUND_PLANT);
            return true;
        }
        if (gSandbox.mHeldZombie >= OBJ_ZTD_FIRST && gSandbox.mHeldZombie <= OBJ_ZTD_LAST)   // PvZ 1.5 (v3.39): Zombotany Deluxe zombies
        {
            Zombie* aZD = ZombotanyDeluxe_Spawn(theBoard, gSandbox.mHeldZombie - OBJ_ZTD_FIRST + 1, aRow, Zombie::ZOMBIE_WAVE_DEBUG);
            if (aZD)
            {
                aZD->mPosX = std::clamp(static_cast<float>(x - 60), -40.0f, 760.0f + LawnExtra());
                aZD->mX = static_cast<int>(aZD->mPosX);
                ApplySpawnToggles(aZD);
            }
            aApp->PlaySample(SOUND_PLANT);
            return true;
        }
        switch (gSandbox.mHeldZombie)
        {
        case OBJ_GRAVESTONE: if (aCol >= 0) PlaceGraveStone(theBoard, aCol, aRow); break;
        case OBJ_AMBUSH:     if (aCol >= 0) SpawnAmbush(theBoard, aCol, aRow);     break;
        case OBJ_CAMPER_VAN: if (aCol >= 0) SpawnVan(theBoard, aCol, aRow);        break;
        case OBJ_FIREBALL:   SpawnBall(theBoard, x, aRow, true);                   break;
        case OBJ_ICEBALL:    SpawnBall(theBoard, x, aRow, false);                  break;
        case OBJ_RAKE:       if (aCol >= 0) PlaceRake(theBoard, aCol, aRow);       break;
        case OBJ_VASE:
        case OBJ_PLANT_VASE:
        case OBJ_ZOMBIE_VASE: if (aCol >= 0) PlaceVase(theBoard, aCol, aRow, gSandbox.mHeldZombie); break;
        case OBJ_LADDER:     if (aCol >= 0) PlaceLadder(theBoard, aCol, aRow);     break;
        case OBJ_FOG_MACHINE: ZombieLab_ToggleFogMachine(theBoard, aRow); break;   // v3.95
        case OBJ_LIGHTNING:   if (aCol >= 0) Thunderstrike_StrikeTile(theBoard, aCol, aRow); break;   // v5.02
        case OBJ_LAB_EVENT:   ZombieLab_SandboxEvent(theBoard);           break;
        case OBJ_CLOAK_ZOMBIE:
        case OBJ_IMP_ATTACKER:
        case OBJ_IMP_CARRIER:
        case OBJ_DARK_DRAGON:
            SpawnAirZombie(theBoard, gSandbox.mHeldZombie, aRow, x);
            aApp->PlaySample(SOUND_PLANT);
            break;
        case OBJ_DINO_RAPTOR: case OBJ_DINO_RAPTOR + 1: case OBJ_DINO_RAPTOR + 2: case OBJ_DINO_RAPTOR + 3: case OBJ_DINO_LAST:
            DinoMarsh_SandboxSpawn(theBoard, gSandbox.mHeldZombie - OBJ_DINO_RAPTOR, aRow, x);
            break;
        case OBJ_BULLY:
        {
            Zombie* aBully = theBoard->AddZombieInRow(ZombieType::ZOMBIE_NORMAL, aRow, Zombie::ZOMBIE_WAVE_DEBUG);
            if (aBully)
            {
                aBully->mPosX = std::clamp(static_cast<float>(x - 60), -40.0f, 760.0f + LawnExtra());
                aBully->mX = static_cast<int>(aBully->mPosX);
                DinoMarsh_MakeBully(aBully);
                ApplySpawnToggles(aBully);
            }
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        case OBJ_ZT3_FIRST: case OBJ_ZT3_FIRST + 1: case OBJ_ZT3_FIRST + 2: case OBJ_ZT3_FIRST + 3:   // v2.76
        {
            Zombie* aZ3 = Zombotany3_Spawn(theBoard, gSandbox.mHeldZombie - OBJ_ZT3_FIRST + 1, aRow, Zombie::ZOMBIE_WAVE_DEBUG);
            if (aZ3)
            {
                aZ3->mPosX = std::clamp(static_cast<float>(x - 60), -40.0f, 760.0f + LawnExtra());
                aZ3->mX = static_cast<int>(aZ3->mPosX);
                ApplySpawnToggles(aZ3);
            }
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        case OBJ_GIGA_DANCER:
        {
            Zombie* aDancer = theBoard->AddZombieInRow(ZombieType::ZOMBIE_DANCER, aRow, Zombie::ZOMBIE_WAVE_DEBUG);
            if (aDancer)
            {
                aDancer->mPosX = std::clamp(static_cast<float>(x - 60), -40.0f, 760.0f + LawnExtra());
                aDancer->mX = static_cast<int>(aDancer->mPosX);
                GigaDancer_Make(aDancer);
                ApplySpawnToggles(aDancer);
            }
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        case OBJ_METAL_CONE:     // v5.06
        case OBJ_RUBBER_BUCKET:
        {
            int aKind = gSandbox.mHeldZombie == OBJ_METAL_CONE ? ODD_HAT_METAL_CONE : ODD_HAT_RUBBER_BUCKET;
            Zombie* aHat = theBoard->AddZombieInRow(static_cast<ZombieType>(OddHats_BaseType(aKind)), aRow, Zombie::ZOMBIE_WAVE_DEBUG);
            if (aHat)
            {
                aHat->mPosX = std::clamp(static_cast<float>(x - 60), -40.0f, 760.0f + LawnExtra());
                aHat->mX = static_cast<int>(aHat->mPosX);
                OddHats_Make(aHat, aKind);
                ApplySpawnToggles(aHat);
            }
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        case OBJ_CONE_10:     // v2.65
        case OBJ_BUCKET_20:
        {
            Zombie* aStack = theBoard->AddZombieInRow(gSandbox.mHeldZombie == OBJ_CONE_10 ? ZombieType::ZOMBIE_TRAFFIC_CONE : ZombieType::ZOMBIE_PAIL, aRow, Zombie::ZOMBIE_WAVE_DEBUG);
            if (aStack)
            {
                aStack->mPosX = std::clamp(static_cast<float>(x - 60), -40.0f, 760.0f + LawnExtra());
                aStack->mX = static_cast<int>(aStack->mPosX);
                MakeAprilStack(aStack);
                ApplySpawnToggles(aStack);
            }
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        case OBJ_OX_ZOMBOSS:
        {
            bool aHasBoss = false;
            for (Zombie* aZombie : theBoard->mZombies)
                if (!aZombie->mDead && aZombie->mZombieType == ZombieType::ZOMBIE_BOSS)
                    aHasBoss = true;   // one Zomboss at a time
            if (!aHasBoss)
            {
                if (Zombie* aBoss = theBoard->AddZombieInRow(ZombieType::ZOMBIE_BOSS, 0, Zombie::ZOMBIE_WAVE_DEBUG))
                {
                    aBoss->mJurassicBully = true;   // (on Dr. Zomboss this marks the Ox-Demon King look)
                    Cheats_GreatWallBossLook(aBoss);
                }
            }
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        case OBJ_MECHASAUR:
        {
            bool aHasBoss = false;
            for (Zombie* aZombie : theBoard->mZombies)
                if (!aZombie->mDead && aZombie->mSkyDragon)
                    aHasBoss = true;   // one boss at a time
            if (!aHasBoss)
            {
                if (Zombie* aMech = theBoard->AddZombieInRow(ZombieType::ZOMBIE_NORMAL, 2, Zombie::ZOMBIE_WAVE_DEBUG))
                    SkyCity_MakeMechasaur(aMech);
            }
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        case OBJ_BRONTO_STOMP:
            if (aCol >= 0)
                DinoMarsh_SandboxStomp(theBoard, aCol, aRow);
            break;
        case OBJ_FB_FIRST: case OBJ_FB_FIRST + 1: case OBJ_FB_FIRST + 2: case OBJ_FB_FIRST + 3: case OBJ_FB_FIRST + 4: case OBJ_FB_FIRST + 5:
        {
            // v2.99: Bubba's football zombies
            Zombie* aFB = Football_Spawn(theBoard, gSandbox.mHeldZombie - OBJ_FB_FIRST + 1, aRow, Zombie::ZOMBIE_WAVE_DEBUG);
            if (aFB)
            {
                aFB->mPosX = std::clamp(static_cast<float>(x - 60), -40.0f, 760.0f + LawnExtra());
                aFB->mX = static_cast<int>(aFB->mPosX);
                ApplySpawnToggles(aFB);
            }
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        case OBJ_TRIDENT_CART:  // v3.23
        case OBJ_POSEIDON:
        case OBJ_JACK_BALLOON:  // v3.89
        {
            bool aSea = gSandbox.mHeldZombie == OBJ_POSEIDON;
            Zombie* aCart = theBoard->AddZombieInRow(aSea ? ZombieType::ZOMBIE_GARGANTUAR : ZombieType::ZOMBIE_CATAPULT, aRow, Zombie::ZOMBIE_WAVE_DEBUG);
            if (aCart)
            {
                aCart->mPosX = std::clamp(static_cast<float>(x - 60), -40.0f, 760.0f + LawnExtra());
                aCart->mX = static_cast<int>(aCart->mPosX);
                if (aSea)
                    DeepSea_MakePoseidon(aCart);
                else if (gSandbox.mHeldZombie == OBJ_JACK_BALLOON)
                    JackBalloon_Make(aCart);
                else
                    DeepSea_MakeTridentCart(aCart);
                ApplySpawnToggles(aCart);
            }
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        case OBJ_SWAN:          // v3.61
        case OBJ_LIFEGUARD:
        case OBJ_FISHERMAN:     // v3.62
        case OBJ_CHRONO:        // v3.91
        case OBJ_LEAF_BLOWER:   // v4.40
        case OBJ_LUMBERJACK:    // v4.42
        case OBJ_BIGFOOT:       // v4.45
        case OBJ_HUNTER:        // v4.47
        case OBJ_VAMPIRE:       // v4.50
        case OBJ_SKELETON:      // v4.58
        case OBJ_SCARECROW:     // v4.61
        case OBJ_CROW:
        case OBJ_PHANTOM_KNIGHT:   // v4.63
        {
            Zombie* aSea = theBoard->AddZombieInRow(gSandbox.mHeldZombie == OBJ_BIGFOOT ? ZombieType::ZOMBIE_YETI : ZombieType::ZOMBIE_NORMAL, aRow, Zombie::ZOMBIE_WAVE_DEBUG);
            if (aSea)
            {
                aSea->mPosX = std::clamp(static_cast<float>(x - 60), -40.0f, 760.0f + LawnExtra());
                aSea->mX = static_cast<int>(aSea->mPosX);
                if (gSandbox.mHeldZombie == OBJ_SWAN)
                    DeepSea_MakeSwan(aSea);
                else if (gSandbox.mHeldZombie == OBJ_FISHERMAN)
                    DeepSea_MakeFisherman(aSea);
                else if (gSandbox.mHeldZombie == OBJ_CHRONO)
                    Chrono_Make(aSea);
                else if (gSandbox.mHeldZombie == OBJ_LEAF_BLOWER)
                    LeafBlower_Make(aSea);
                else if (gSandbox.mHeldZombie == OBJ_LUMBERJACK)
                    Lumberjack_Make(aSea);
                else if (gSandbox.mHeldZombie == OBJ_BIGFOOT)
                    Bigfoot_Make(aSea);
                else if (gSandbox.mHeldZombie == OBJ_HUNTER)
                    Hunter_Make(aSea);
                else if (gSandbox.mHeldZombie == OBJ_VAMPIRE)
                    Vampire_Make(aSea);
                else if (gSandbox.mHeldZombie == OBJ_SKELETON)
                    Skeleton_Make(aSea);
                else if (gSandbox.mHeldZombie == OBJ_SCARECROW)
                    Scarecrow_Make(aSea);
                else if (gSandbox.mHeldZombie == OBJ_CROW)
                    Scarecrow_MakeCrow(aSea);
                else if (gSandbox.mHeldZombie == OBJ_PHANTOM_KNIGHT)
                    PhantomKnight_Make(aSea);
                else
                    DeepSea_MakeLifeguard(aSea);
                ApplySpawnToggles(aSea);
            }
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        case OBJ_JELLY:         // v3.15
        {
            Zombie* aJelly = theBoard->AddZombieInRow(ZombieType::ZOMBIE_NORMAL, aRow, Zombie::ZOMBIE_WAVE_DEBUG);
            if (aJelly)
            {
                aJelly->mPosX = std::clamp(static_cast<float>(x - 60), -40.0f, 760.0f + LawnExtra());
                aJelly->mX = static_cast<int>(aJelly->mPosX);
                DeepSea_MakeJelly(aJelly);
                ApplySpawnToggles(aJelly);
            }
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        case OBJ_SEAWEED:       // v3.14
        case OBJ_KELP:
        {
            float aPosX = std::clamp(static_cast<float>(x - 60), -40.0f, 760.0f + LawnExtra());
            Zombie* aSea = nullptr;
            if (gSandbox.mHeldZombie == OBJ_KELP)
                aSea = DeepSea_SpawnKelp(theBoard, aRow, aPosX, nullptr);
            else if ((aSea = theBoard->AddZombieInRow(ZombieType::ZOMBIE_NORMAL, aRow, Zombie::ZOMBIE_WAVE_DEBUG)) != nullptr)
            {
                aSea->mPosX = aPosX;
                aSea->mX = static_cast<int>(aPosX);
                DeepSea_MakeSeaweed(aSea);
            }
            if (aSea)
                ApplySpawnToggles(aSea);
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        case OBJ_SURFER:        // v3.13
        {
            Zombie* aSurfer = theBoard->AddZombieInRow(ZombieType::ZOMBIE_NORMAL, aRow, Zombie::ZOMBIE_WAVE_DEBUG);
            if (aSurfer)
            {
                aSurfer->mPosX = std::clamp(static_cast<float>(x - 60), -40.0f, 760.0f + LawnExtra());
                aSurfer->mX = static_cast<int>(aSurfer->mPosX);
                DeepSea_MakeSurfer(aSurfer);
                ApplySpawnToggles(aSurfer);
            }
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        case OBJ_RALLY:         // v2.94
        {
            Zombie* aRally = theBoard->AddZombieInRow(ZombieType::ZOMBIE_FLAG, aRow, Zombie::ZOMBIE_WAVE_DEBUG);
            if (aRally)
            {
                aRally->mPosX = std::clamp(static_cast<float>(x - 60), -40.0f, 760.0f + LawnExtra());
                aRally->mX = static_cast<int>(aRally->mPosX);
                Cheats_MakeRally(aRally);
                ApplySpawnToggles(aRally);
            }
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        case OBJ_TEST_ZOMBIE:   // v5.69
        {
            Zombie* aTest = theBoard->AddZombieInRow(ZombieType::ZOMBIE_NORMAL, aRow, Zombie::ZOMBIE_WAVE_DEBUG);
            if (aTest)
            {
                aTest->mPosX = std::clamp(static_cast<float>(x - 60), -40.0f, 760.0f + LawnExtra());
                aTest->mX = static_cast<int>(aTest->mPosX);
                ApplySpawnToggles(aTest);
                TestZombie_Make(aTest);   // after the toggles: double health means nothing to him
            }
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        case OBJ_GLAD_PLAIN:    // v2.93: walks in like a Gargantuar
        {
            Zombie* aGlad = theBoard->AddZombieInRow(ZombieType::ZOMBIE_GARGANTUAR, aRow, Zombie::ZOMBIE_WAVE_DEBUG);
            if (aGlad)
            {
                aGlad->mPosX = std::clamp(static_cast<float>(x - 60), -40.0f, 760.0f + LawnExtra());
                aGlad->mX = static_cast<int>(aGlad->mPosX);
                Gladiantuar_MakePlain(aGlad);
                ApplySpawnToggles(aGlad);
            }
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        case OBJ_GLADIANTUAR:   // v2.91: one at a time, standing where he's put
            Gladiantuar_SpawnAnywhere(theBoard, aRow, x);
            aApp->PlaySample(SOUND_PLANT);
            break;
        default:
            SpawnZombie(theBoard, static_cast<ZombieType>(gSandbox.mHeldZombie), aRow, x);
            aApp->PlaySample(SOUND_PLANT);
            break;
        }
        return true;
    }

    return false;
}

void Cheats_BoardMouseWheel(Board* theBoard, int theDelta)
{
    if (CustomMaps_EditorWheel(theBoard, theDelta))
        return;   // PvZ 1.5
    if (!gSandbox.mActive || theDelta == 0)
        return;

    if (LongLawn_SizeOpen() || LongLawn_WheelOnLawn())
        return;   // v4.80: the wheel scrolls the lawn there

    int aStep = theDelta > 0 ? -1 : 1;
    int aMouseY = theBoard->mApp->mWidgetManager->mLastMouseY - theBoard->mY;
    if (aMouseY >= BAR_Y - 2)
    {
        gSandbox.mZombieScroll = std::clamp(gSandbox.mZombieScroll + aStep, 0, ZombieScrollMax());
    }
    else
    {
        int aOld = gSandbox.mPlantScroll;
        gSandbox.mPlantScroll = std::clamp(gSandbox.mPlantScroll + aStep, 0, PlantScrollMax(theBoard));
        if (aOld != gSandbox.mPlantScroll)
        {
            if (theBoard->mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_BANK)
                theBoard->ClearCursor();
            FillSeedBank(theBoard);
        }
    }
}

bool Cheats_BoardKeyDown(Board* theBoard, KeyCode theKey)
{
    if (LongLawn_SizeOpen() && theKey == KeyCode::KEYCODE_ESCAPE)
    {
        LongLawn_CloseSize();   // v4.80
        return true;
    }
    if (CustomMaps_EditorKeyDown(theBoard, theKey))
        return true;   // PvZ 1.5: a Map Editor panel is open
    if (!gSandbox.mActive)
        return false;

    LawnApp* aApp = theBoard->mApp;
    bool aShift = aApp->mWidgetManager->mKeyDown[KeyCode::KEYCODE_SHIFT];
    if (SandboxStats_KeyDown(theBoard, theKey, aShift))
        return true;   // v4.52: Shift+F7 / F8 / F9 stat displays
    if (aShift && theKey == KeyCode::KEYCODE_F1) { SpawnRandomWave(theBoard); return true; }
    if (aShift && theKey == KeyCode::KEYCODE_F2) { ClearLawn(theBoard);       return true; }
    if (aShift && theKey == KeyCode::KEYCODE_F3) { ClearPlants(theBoard);     return true; }
    if (aShift && theKey == KeyCode::KEYCODE_F4) { ClearZombies(theBoard);    return true; }
    if (theKey == KeyCode::KEYCODE_F6 && aShift && !CustomMaps_EditorActive())
    {
        gSandboxFrozen = !gSandboxFrozen;   // v2.19: freeze / unfreeze the lawn
        CustomMaps_ClearFrozen();
        aApp->PlaySample(gSandboxFrozen ? SOUND_FROZEN : SOUND_TAP);
        return true;
    }
    if (theKey == KeyCode::KEYCODE_F5 && aShift)
    {
        SwitchSandboxMap(theBoard, 1);
        return true;
    }
    if (theKey == KeyCode::KEYCODE_ESCAPE && gSandbox.mHeldZombie >= 0)
    {
        gSandbox.mHeldZombie = -1;
        return true;
    }
    return false;
}

// ---- Plants ----------------------------------------------------------------------------

static bool IsNeutralPlant(Plant* thePlant)
{
    // Lily pads and pots just hold other plants; they don't take sides
    return thePlant->mSeedType == SeedType::SEED_LILYPAD || thePlant->mSeedType == SeedType::SEED_FLOWERPOT;
}

void Cheats_OnPlantAdded(Board* theBoard, Plant* thePlant)
{
    if (!gSandbox.mActive || thePlant == nullptr || IsNeutralPlant(thePlant))
        return;
    thePlant->mSandboxBackward = gSandbox.mBackward;
    thePlant->mSandboxHypno = gSandbox.mHypno;
    thePlant->mSandboxCardboard = gSandbox.mPlantStatus[PSTATUS_CARDBOARD];
    if (gSandbox.mPlantStatus[PSTATUS_BOWLING] && !Family_IsMint(thePlant->mSeedType))
    {
        thePlant->mSandboxBowling = true;
        thePlant->mRenderOrder = thePlant->CalcRenderOrder();
        Reanimation* aBody = theBoard->mApp->ReanimationTryToGet(thePlant->mBodyReanimID);
        if (aBody && aBody->TrackExists("_ground"))
        {
            aBody->SetFramesForLayer("_ground");
            aBody->mAnimRate = RandRangeFloat(12.0f, 18.0f);
        }
        theBoard->mApp->PlaySample(SOUND_BOWLING);
    }
}

// Mirror: the zombie worth what you just spent
void Cheats_MirrorPlant(Board* theBoard, SeedType theSeedType, SeedType theImitaterType, int theRow)
{
    if (Gloves_Rearranging())
        return;   // PvZ 1.5 (v5.86): the Separate glove put it back, nobody planted it
    SkyOnPlant(theBoard, theSeedType);
    if (gChallenge.mType != CHALLENGE_MIRROR || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    if (theRow < 0 || theRow >= LawnRows() || !theBoard->RowCanHaveZombies(theRow))
        return;

    int aCost = Plant::GetCost(theSeedType, theImitaterType);
    if (aCost <= 0)
        return;   // free plants are worth nothing

    ZombieType aType =
        aCost <= 50  ? ZombieType::ZOMBIE_IMP :
        aCost <= 100 ? ZombieType::ZOMBIE_NORMAL :
        aCost <= 125 ? ZombieType::ZOMBIE_TRAFFIC_CONE :
        aCost <= 150 ? ZombieType::ZOMBIE_POLEVAULTER :
        aCost <= 175 ? ZombieType::ZOMBIE_PAIL :
        aCost <= 200 ? ZombieType::ZOMBIE_DOOR :
        aCost <= 250 ? ZombieType::ZOMBIE_FOOTBALL :
        aCost <= 325 ? ZombieType::ZOMBIE_DANCER :
                       ZombieType::ZOMBIE_GARGANTUAR;

    if (theBoard->mPlantRow[theRow] == PlantRowType::PLANTROW_POOL)
    {
        // only swimmers in the water, closest in worth
        aType = aCost <= 100 ? ZombieType::ZOMBIE_NORMAL : aCost <= 150 ? ZombieType::ZOMBIE_TRAFFIC_CONE : ZombieType::ZOMBIE_PAIL;
    }
    else if (theBoard->StageHasRoof() && aType == ZombieType::ZOMBIE_DANCER)
    {
        aType = ZombieType::ZOMBIE_FOOTBALL;   // no dancing on the roof
    }

    theBoard->AddZombieInRow(aType, theRow, theBoard->mCurrentWave);
}

bool Cheats_PlantColumn()
{
    return (gSandbox.mActive && gSandbox.mPlantStatus[PSTATUS_COLUMN]) ||
        CustomMaps_Rule(GameMode::GAMEMODE_CHALLENGE_COLUMN);   // v2.69: a Column Like You See 'Em custom map
}

static bool CanShootPlants(SeedType theSeedType)
{
    switch (theSeedType)
    {
    case SeedType::SEED_PEASHOOTER:
    case SeedType::SEED_SKYSHOOTER:
    case SeedType::SEED_SNOWPEA:
    case SeedType::SEED_REPEATER:
    case SeedType::SEED_SPLITPEA:
    case SeedType::SEED_GATLINGPEA:
    case SeedType::SEED_LEFTPEATER:
    case SeedType::SEED_PUFFSHROOM:
    case SeedType::SEED_SCAREDYSHROOM:
    case SeedType::SEED_SEASHROOM:
    case SeedType::SEED_CACTUS:
    case SeedType::SEED_CABBAGEPULT:
    case SeedType::SEED_COLDSLAW_PULT:
    case SeedType::SEED_KERNELPULT:
    case SeedType::SEED_MELONPULT:
    case SeedType::SEED_WINTERMELON:
        return true;
    default:
        return false;
    }
}

static Plant* FindEnemyPlantInRect(Board* theBoard, int theRow, const Rect& theRect, bool theAttackerHypno, int theMinOverlap)
{
    Plant* aBest = nullptr;
    for (Plant* aPlant : theBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->mSquished || aPlant->mRow != theRow)
            continue;
        if (aPlant->mSandboxHypno == theAttackerHypno || IsNeutralPlant(aPlant) || aPlant->NotOnGround())
            continue;
        if (GetRectOverlap(theRect, aPlant->GetPlantRect()) >= theMinOverlap)
        {
            if (!VersusTeams_PlantsFight())
            {
                aBest = aPlant;
                break;
            }
            // v4.57: Plants vs Plants takes the closest one, a Pumpkin before what's in it
            int aCloser = aBest == nullptr ? 1 : (theAttackerHypno ? 1 : -1) * (aPlant->mPlantCol - aBest->mPlantCol);
            if (aCloser > 0 || (aCloser == 0 && aPlant->mSeedType == SeedType::SEED_PUMPKINSHELL))
                aBest = aPlant;
        }
    }
    return aBest;
}

bool Cheats_ShovelGridItem(Board* theBoard, int x, int y)
{
    if (!gSandbox.mActive)
        return false;
    int aCol = theBoard->PixelToGridX(x, y);
    int aRow = theBoard->PixelToGridY(x, y);
    if (aCol < 0 || aRow < 0)
        return false;

    bool aDug = false;
    for (GridItem* aGridItem : theBoard->mGridItems)
    {
        if (aGridItem->mDead || aGridItem->mGridX != aCol || aGridItem->mGridY != aRow)
            continue;
        if (aGridItem->mGridItemType == GridItemType::GRIDITEM_GRAVESTONE || aGridItem->mGridItemType == GridItemType::GRIDITEM_CRATER ||
            aGridItem->mGridItemType == GridItemType::GRIDITEM_LADDER || aGridItem->mGridItemType == GridItemType::GRIDITEM_RAKE ||
            aGridItem->mGridItemType == GridItemType::GRIDITEM_LOG || aGridItem->mGridItemType == GridItemType::GRIDITEM_SCARECROW)
        {
            aGridItem->GridItemDie();
            aDug = true;
        }
    }
    return aDug;
}

Plant* Cheats_ChomperEnemyPlant(Plant* theChomper)
{
    if (!PvpActive())
        return nullptr;
    Rect aRect = theChomper->GetPlantAttackRect(TankMaw_KeepsHeads(theChomper) || CabbageMaw_Is(theChomper) || KernelMaw_Is(theChomper) ? PlantWeapon::WEAPON_SECONDARY : PlantWeapon::WEAPON_PRIMARY);   // (v5.25: his first weapon is his gun)
    return FindEnemyPlantInRect(theChomper->mBoard, theChomper->mRow, aRect, theChomper->mSandboxHypno, 0);
}

Plant* Cheats_ShooterEnemyPlant(Plant* thePlant, int theRow)
{
    if (!PvpActive())
        return nullptr;
    return FindEnemyPlantInRect(thePlant->mBoard, theRow, thePlant->GetPlantAttackRect(PlantWeapon::WEAPON_PRIMARY), thePlant->mSandboxHypno, 0);
}

bool Cheats_HasEnemyPlantTarget(Plant* thePlant, int theRow, PlantWeapon thePlantWeapon)
{
    if (!PvpActive() || (!CanShootPlants(thePlant->mSeedType) && !GatlingTurret_HasGun(thePlant) && !CabbageCannon_Lobs(thePlant) && !KernelMaw_Is(thePlant)))
        return false;
    Rect aRect = thePlant->GetPlantAttackRect(thePlantWeapon);
    if (FindEnemyPlantInRect(thePlant->mBoard, theRow, aRect, thePlant->mSandboxHypno, 0) != nullptr)
        return true;
    if (gChallenge.mType == CHALLENGE_REBELLION)
    {
        // Nothing of theirs in this lane: shoot straight at their side
        for (Plant* aPlant : thePlant->mBoard->mPlants)
        {
            if (!aPlant->mDead && aPlant->mRow == theRow && aPlant->mSandboxHypno != thePlant->mSandboxHypno && !IsNeutralPlant(aPlant))
                return false;
        }
        return true;
    }
    return false;
}

void Cheats_OnFire(Plant* thePlant, Projectile* theProjectile)
{
    if (theProjectile)
        theProjectile->mShooterCol = thePlant->mPlantCol;   // Friendly Fire: don't hit the plant that fired
    if (!PvpActive() || theProjectile == nullptr || (thePlant->mSeedType == SeedType::SEED_COBCANNON && !GatlingTurret_HasGun(thePlant) && !CabbageCannon_Lobs(thePlant) && !KernelMaw_Is(thePlant)))
        return;

    bool aLobbed = theProjectile->mMotionType == ProjectileMotion::MOTION_LOBBED;
    if (thePlant->mSandboxBackward)
    {
        theProjectile->mPosX = 2.0f * thePlant->mX + (GatlingTurret_HasGun(thePlant) || CabbageCannon_Lobs(thePlant) || KernelMaw_Is(thePlant) ? 160.0f : 80.0f) - theProjectile->mPosX - theProjectile->mWidth;   // (v5.21: the turret is 2 tiles wide)
        if (!aLobbed && theProjectile->mMotionType != ProjectileMotion::MOTION_HOMING)
            theProjectile->mCheatReversed = true;
    }

    if (aLobbed)
    {
        Zombie* aZombie = thePlant->FindTargetZombie(theProjectile->mRow, PlantWeapon::WEAPON_PRIMARY);
        Plant* aEnemy = nullptr;
        if (aZombie == nullptr)
        {
            aEnemy = FindEnemyPlantInRect(thePlant->mBoard, theProjectile->mRow, thePlant->GetPlantAttackRect(PlantWeapon::WEAPON_PRIMARY), thePlant->mSandboxHypno, 0);
        }

        if (!thePlant->mSandboxBackward && aEnemy == nullptr)
            return;  // the normal lob already aimed at the zombie

        float aTargetX;
        if (aZombie)
            aTargetX = aZombie->ZombieTargetLeadX(50.0f);
        else if (aEnemy)
            aTargetX = aEnemy->mX + 40.0f;
        else
            aTargetX = thePlant->mSandboxBackward ? 40.0f : 740.0f;

        float aRangeX = aTargetX - theProjectile->mPosX - 30.0f;
        if (thePlant->mSandboxBackward)
            aRangeX = std::min(aRangeX, -40.0f);
        else
            aRangeX = std::max(aRangeX, 40.0f);
        theProjectile->mVelX = aRangeX / PultShroom_LobTicks(thePlant);   // (v4.55)
    }
}

static bool BlocksShots(Plant* thePlant)
{
    if (PultShroom_Lobs(thePlant))
        return true;   // v4.55: taller than a Puff-shroom
    switch (thePlant->mSeedType)
    {
    // low plants that shots fly over, and Torchwood (shots are meant to go through it)
    case SeedType::SEED_PUFFSHROOM:
    case SeedType::SEED_SUNSHROOM:
    case SeedType::SEED_POTATOMINE:
    case SeedType::SEED_SPIKEWEED:
    case SeedType::SEED_SPIKEROCK:
    case SeedType::SEED_LILYPAD:
    case SeedType::SEED_FLOWERPOT:
    case SeedType::SEED_GRAVEBUSTER:
    case SeedType::SEED_TANGLEKELP:
    case SeedType::SEED_SEASHROOM:
    case SeedType::SEED_TORCHWOOD:
        return false;
    default:
        return !thePlant->NotOnGround();
    }
}

static Plant* FriendlyFireTarget(Projectile* theProjectile)
{
    if (theProjectile->mShooterCol < 0 || theProjectile->mMotionType == ProjectileMotion::MOTION_LOBBED || theProjectile->mMotionType == ProjectileMotion::MOTION_HOMING)
        return nullptr;

    bool aGoingLeft = (theProjectile->mMotionType == ProjectileMotion::MOTION_BACKWARDS) != theProjectile->mCheatReversed;
    Rect aRect = theProjectile->GetProjectileRect();
    for (Plant* aPlant : theProjectile->mBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->mSquished || aPlant->mRow != theProjectile->mRow || !BlocksShots(aPlant))
            continue;
        if (aGoingLeft ? aPlant->mPlantCol >= theProjectile->mShooterCol : aPlant->mPlantCol <= theProjectile->mShooterCol)
            continue;   // only plants in front of the shooter
        if (GetRectOverlap(aRect, aPlant->GetPlantRect()) > 8)
            return aPlant;
    }
    return nullptr;
}

Plant* Cheats_ProjectileEnemyPlant(Projectile* theProjectile)
{
    if (theProjectile->mProjectileType == ProjectileType::PROJECTILE_ZOMBIE_PEA ||
        theProjectile->mProjectileType == ProjectileType::PROJECTILE_BASKETBALL ||
        theProjectile->mProjectileType == ProjectileType::PROJECTILE_COBBIG)
        return nullptr;
    if (gChallenge.mType == CHALLENGE_FRIENDLY_FIRE)
        return FriendlyFireTarget(theProjectile);
    if (!PvpActive())
        return nullptr;
    if (theProjectile->mProjectileType == ProjectileType::PROJECTILE_ZOMBIE_PEA ||
        theProjectile->mProjectileType == ProjectileType::PROJECTILE_BASKETBALL ||
        theProjectile->mProjectileType == ProjectileType::PROJECTILE_COBBIG)
        return nullptr;

    bool aHypnoShot = (theProjectile->mDamageRangeFlags & (1 << static_cast<int>(DamageRangeFlags::DAMAGES_ONLY_MINDCONTROLLED))) != 0;
    return FindEnemyPlantInRect(theProjectile->mBoard, theProjectile->mRow, theProjectile->GetProjectileRect(), aHypnoShot, 8);
}

// PvZ 1.5: a knockback pea shoves an enemy (hypnotized or not) plant one tile back, with everything on its tile.
// With no room behind it (another plant, or the edge of the lawn) it's knocked right off the map.
static void KnockBackPlant(Projectile* theProjectile, Plant* thePlant)
{
    Board* aBoard = thePlant->mBoard;
    int aRow = thePlant->mRow, aCol = thePlant->mPlantCol;
    bool aGoingLeft = (theProjectile->mMotionType == ProjectileMotion::MOTION_BACKWARDS) != theProjectile->mCheatReversed;
    int aTo = aCol + (aGoingLeft ? -1 : 1);
    bool aRoom = aTo >= 0 && aTo < LawnCols();
    if (aRoom)
    {
        for (Plant* aPlant : aBoard->mPlants)
            if (!aPlant->mDead && aPlant->mRow == aRow && aPlant->mPlantCol == aTo)
                aRoom = false;
    }
    if (aRoom && aBoard->GetGridItemAt(GridItemType::GRIDITEM_GRAVESTONE, aTo, aRow) != nullptr)
        aRoom = false;
    for (Plant* aPlant : aBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->mRow != aRow || aPlant->mPlantCol != aCol)
            continue;
        if (!aRoom)
        {
            aBoard->mApp->AddPvzpParticle(aPlant->mX + 40, aPlant->mY + 60, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_PLANTING);
            aPlant->Die();
            continue;
        }
        aPlant->mPlantCol = aTo;
        aPlant->mX += aGoingLeft ? -80 : 80;
        aPlant->mRenderOrder = aPlant->CalcRenderOrder();
    }
    aBoard->mApp->PlayFoley(FoleyType::FOLEY_THUMP);
}

void Cheats_HitPlant(Projectile* theProjectile, Plant* thePlant)
{
    thePlant->mPlantHealth -= theProjectile->GetDamage();   // v5.74: the whole damage, as on a zombie (it was the plain shot's, whatever fired it)
    thePlant->mEatenFlashCountdown = std::max(thePlant->mEatenFlashCountdown, 25);
    theProjectile->mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
    if (theProjectile->mProjectileType == ProjectileType::PROJECTILE_SNOWPEA || theProjectile->mProjectileType == ProjectileType::PROJECTILE_WINTERMELON)
        Blizzard_SlowPlant(thePlant, 1000);   // v2.20: an enemy plant's frozen pea slows plants like zombies
    if (theProjectile->mKnockback && gChallenge.mType != CHALLENGE_FRIENDLY_FIRE && thePlant->mPlantHealth > 0 && !IsNeutralPlant(thePlant) && !VersusTeams_IsPrize(thePlant))
        KnockBackPlant(theProjectile, thePlant);
    theProjectile->Die();
}

bool Cheats_IsEnemyPlant(Plant* thePlant, bool theAttackerHypno)
{
    return PvpActive() && !thePlant->mDead && !thePlant->mSquished && thePlant->mSandboxHypno != theAttackerHypno && !IsNeutralPlant(thePlant);
}

// v5.74: how far a blast is from a plant: from the nearer half of a two-tile one
static float BlastDX(const Plant* thePlant, float theX)
{
    float aDX = thePlant->mX + 40 - theX;
    return thePlant->mSeedType == SeedType::SEED_COBCANNON && aDX < 0.0f ? std::min(aDX + 80.0f, 0.0f) : aDX;
}

// v5.63 (Bubba): like a Cherry Bomb, where the cob goes off
void Cheats_CobLanded(Projectile* theCob)
{
    bool aHypnoShot = (theCob->mDamageRangeFlags & (1 << static_cast<int>(DamageRangeFlags::DAMAGES_ONLY_MINDCONTROLLED))) != 0;
    float aX = theCob->mPosX + 80.0f, aY = theCob->mPosY + 40.0f;
    for (Plant* aPlant : theCob->mBoard->mPlants)
    {
        float aDX = BlastDX(aPlant, aX), aDY = aPlant->mY + 40 - aY;
        if (Cheats_IsEnemyPlant(aPlant, aHypnoShot) && aDX * aDX + aDY * aDY <= 115.0f * 115.0f && !VersusTeams_PrizeHit(aPlant))
            aPlant->Die();
    }
}

void Cheats_AfterSpecial(Plant* thePlant)
{
    if (!PvpActive())
        return;

    // Like the Zomboss fight: Jalapeno melts ice balls in its lane, Ice-shroom puts out fire balls
    if (thePlant->mSeedType == SeedType::SEED_JALAPENO || thePlant->mSeedType == SeedType::SEED_ICESHROOM)
    {
        bool aFire = thePlant->mSeedType == SeedType::SEED_ICESHROOM;
        for (size_t i = 0; i < gBalls.size();)
        {
            Reanimation* aReanim = thePlant->mApp->ReanimationTryToGet(gBalls[i].mReanimID);
            bool aInColumn = aReanim && MegaJalapeno_InColumn(thePlant, static_cast<int>(aReanim->mOverlayMatrix.m02) + 75);   // v4.48
            if (gBalls[i].mFire == aFire && (aFire || gBalls[i].mRow == thePlant->mRow || aInColumn))
            {
                if (aReanim)
                    aReanim->ReanimationDie();
                gBalls.erase(gBalls.begin() + i);
                continue;
            }
            i++;
        }
    }

    // Instant kills also hit the other side's plants
    int aRadius = 0;
    bool aWholeRow = false;
    switch (thePlant->mSeedType)
    {
    case SeedType::SEED_CHERRYBOMB:  aRadius = BloodOrange_Is(thePlant) && thePlant->mPlantFoodPowered ? 200 : 115; break;
    case SeedType::SEED_DOOMSHROOM:  aRadius = 250; break;
    case SeedType::SEED_POTATOMINE:  aRadius = 60;  break;
    case SeedType::SEED_JALAPENO:    aWholeRow = true; break;
    default:                         return;
    }

    int aCenterX = thePlant->mX + 40;
    int aCenterY = thePlant->mY + 40;
    for (Plant* aPlant : thePlant->mBoard->mPlants)
    {
        if (aPlant->mDead || aPlant == thePlant || aPlant->mSandboxHypno == thePlant->mSandboxHypno || IsNeutralPlant(aPlant))
            continue;

        bool aHit;
        if (aWholeRow)
        {
            aHit = aPlant->mRow == thePlant->mRow || (MegaJalapeno_Is(thePlant) && aPlant->mPlantCol == thePlant->mPlantCol);   // v4.48: his column too
        }
        else
        {
            int aDX = static_cast<int>(BlastDX(aPlant, static_cast<float>(aCenterX)));
            int aDY = aPlant->mY + 40 - aCenterY;
            aHit = aDX * aDX + aDY * aDY <= aRadius * aRadius;
        }
        if (aHit && !VersusTeams_PrizeHit(aPlant))   // v4.57
        {
            if (BloodOrange_Is(thePlant) && !thePlant->mPlantFoodPowered && aPlant->mPlantHealth > BLOOD_ORANGE_DAMAGE)
                aPlant->mPlantHealth -= BLOOD_ORANGE_DAMAGE;   // v4.60: half a Cherry Bomb, walls live
            else
                aPlant->Die();
        }
    }
}

// =====================================================================================
//  Last loadout per Adventure level (stored next to the save, one file per profile)
// =====================================================================================

struct LoadoutSeed
{
    SeedType mSeed;
    SeedType mImitater;
};

static std::string LoadoutFileName(LawnApp* theApp)
{
    return GetAppDataPath(std::format("userdata/pvz15_loadouts{}.txt", theApp->mPlayerInfo->mId));
}

// File format, one line per level:  <level> <seed>:<imitater> <seed>:<imitater> ...
static std::map<int, std::vector<LoadoutSeed>> ReadLoadouts(LawnApp* theApp)
{
    std::map<int, std::vector<LoadoutSeed>> aLoadouts;
    Buffer aBuffer;
    if (theApp->mPlayerInfo == nullptr || !theApp->ReadBufferFromFile(LoadoutFileName(theApp), &aBuffer, true))
        return aLoadouts;

    std::string aText(reinterpret_cast<const char*>(aBuffer.GetDataPtr()), aBuffer.GetDataLen());
    std::istringstream aLines(aText);
    std::string aLine;
    while (std::getline(aLines, aLine))
    {
        std::istringstream aFields(aLine);
        int aLevel = 0;
        if (!(aFields >> aLevel) || aLevel < 1 || aLevel > 50)
            continue;
        std::vector<LoadoutSeed> aSeeds;
        std::string aPair;
        while (aFields >> aPair)
        {
            int aSeed = -1, aImitater = -1;
            if (std::sscanf(aPair.c_str(), "%d:%d", &aSeed, &aImitater) == 2 && aSeed >= 0 && aSeed < static_cast<int>(SeedType::NUM_SEEDS_IN_CHOOSER))
                aSeeds.push_back({ static_cast<SeedType>(aSeed), static_cast<SeedType>(aImitater) });
        }
        if (!aSeeds.empty())
            aLoadouts[aLevel] = aSeeds;
    }
    return aLoadouts;
}

static void WriteLoadouts(LawnApp* theApp, const std::map<int, std::vector<LoadoutSeed>>& theLoadouts)
{
    std::string aText;
    for (const auto& [aLevel, aSeeds] : theLoadouts)
    {
        aText += std::to_string(aLevel);
        for (const LoadoutSeed& aSeed : aSeeds)
            aText += std::format(" {}:{}", static_cast<int>(aSeed.mSeed), static_cast<int>(aSeed.mImitater));
        aText += "\n";
    }
    MkDir(GetAppDataPath("userdata"));
    theApp->WriteBytesToFile(LoadoutFileName(theApp), aText.data(), aText.size());
}

static int LoadoutLevel(LawnApp* theApp)
{
    if (theApp->mPlayerInfo == nullptr || theApp->mBoard == nullptr || !theApp->IsAdventureMode())
        return 0;
    int aLevel = theApp->mBoard->mLevel;
    return (aLevel >= 1 && aLevel <= 50) ? aLevel : 0;
}

void Cheats_SaveLoadout(SeedChooserScreen* theChooser)
{
    LawnApp* aApp = theChooser->mApp;
    int aLevel = LoadoutLevel(aApp);
    if (aLevel == 0)
        return;

    std::vector<LoadoutSeed> aSeeds;
    for (int i = 0; i < theChooser->mBoard->mSeedBank->mNumPackets; i++)
    {
        SeedType aSeed = theChooser->FindSeedInBank(i);
        if (aSeed == SeedType::SEED_NONE)
            continue;
        aSeeds.push_back({ aSeed, theChooser->mChosenSeeds[aSeed].mImitaterType });
    }
    if (aSeeds.empty())
        return;

    auto aLoadouts = ReadLoadouts(aApp);
    aLoadouts[aLevel] = aSeeds;
    WriteLoadouts(aApp, aLoadouts);
}

void Cheats_SetupLoadoutButton(SeedChooserScreen* theChooser)
{
    LawnApp* aApp = theChooser->mApp;
    int aLevel = LoadoutLevel(aApp);
    if (aLevel == 0 || aApp->mCheatKeys)
        return;

    auto aLoadouts = ReadLoadouts(aApp);
    if (aLoadouts.find(aLevel) == aLoadouts.end())
        return;

    // The hidden debug button becomes "Last Loadout"
    GameButton* aButton = theChooser->mRandomButton.get();
    aButton->SetLabel("Last Loadout");
    aButton->SetFont(FONT_DWARVENTODCRAFT15);
    aButton->mBtnNoDraw = false;
    aButton->mDisabled = false;
    aButton->Resize(318, 549, 130, 34);
}

bool Cheats_ApplyLoadout(SeedChooserScreen* theChooser)
{
    LawnApp* aApp = theChooser->mApp;
    int aLevel = LoadoutLevel(aApp);
    if (aLevel == 0 || theChooser->mRandomButton->mBtnNoDraw)
        return false;

    auto aLoadouts = ReadLoadouts(aApp);
    auto aFound = aLoadouts.find(aLevel);
    if (aFound == aLoadouts.end())
        return false;

    int aNumPackets = theChooser->mBoard->mSeedBank->mNumPackets;
    for (const LoadoutSeed& aSaved : aFound->second)
    {
        if (theChooser->mSeedsInBank >= aNumPackets)
            break;
        if (!aApp->HasSeedType(aSaved.mSeed) || theChooser->SeedNotAllowedToPick(aSaved.mSeed))
            continue;

        ChosenSeed& aChosen = theChooser->mChosenSeeds[aSaved.mSeed];
        if (aChosen.mSeedState != ChosenSeedState::SEED_IN_CHOOSER)
            continue;

        if (aSaved.mSeed == SeedType::SEED_IMITATER)
            aChosen.mImitaterType = aSaved.mImitater;
        theChooser->ClickedSeedInChooser(aChosen);   // same as clicking it: the packet flies up into the bank
    }
    return true;
}

// =====================================================================================
//  PvZ 1.5 holiday special (v2.22): Blizzard. Dr. Zomboss (Adventure 5-10) in the Blizzard
//  weather, on the snowy night roof picture. Playing the game in December unlocks it for good.
// =====================================================================================

static void CheckHolidayUnlock(LawnApp* theApp)
{
    if (theApp->mPlayerInfo == nullptr)
        return;
    std::time_t aNow = std::time(nullptr);
    std::tm* aLocal = std::localtime(&aNow);
    if (aLocal == nullptr)
        return;
    for (int i = 0; i < NUM_HOLIDAYS; i++)
    {
        if (kHolidays[i].mMonth != aLocal->tm_mon || HolidayUnlocked(theApp, i))
            continue;
        theApp->mPlayerInfo->mPurchases[kHolidays[i].mSlot] |= kHolidays[i].mBit;   // played in its month: open for good
        theApp->mPlayerInfo->SaveDetails();
    }
}

static const int HOLIDAY_IMAGE_X = -BOARD_OFFSET;   // tools/pvz15/gen_holiday.py: 1400 x 600, like a lawn background
static std::unique_ptr<Image> gHolidayImage;
static bool gHolidayImageTried = false;

static const int PLANTOWEEN_IMAGE_X = -634;   // tools/pvz15/gen_plantoween.py: puts its first checkered tile on column 0, row 0
static const int PLANTOWEEN_IMAGE_Y = -326;
static std::unique_ptr<Image> gPlantoweenImage;
static bool gPlantoweenImageTried = false;

static const int FOOD_FIGHT_IMAGE_X = -478;   // tools/pvz15/gen_foodfight.py: puts its first checkered tile on column 0, row 0
static const int FOOD_FIGHT_IMAGE_Y = -116;
static std::unique_ptr<Image> gFoodFightImage;
static bool gFoodFightImageTried = false;

static const int ZOMBIE_LAB_IMAGE_X = -290;   // tools/pvz15/gen_zombielab.py: the lab floor's 2nd column on column 0, row 0
static const int ZOMBIE_LAB_IMAGE_Y = -26;
static std::unique_ptr<Image> gZombieLabImage;
static bool gZombieLabImageTried = false;

static std::unique_ptr<Image> gForestImage;   // v4.36: tools/pvz15/gen_forest.py: 1400 x 600, like a lawn background
static bool gForestImageTried = false;

bool Cheats_DrawHolidayBackdrop(Board* theBoard, Graphics* g)
{
    if (Cheats_IsForestMap())
    {
        // v4.36: Bubba's forest lawn; its grid is the day lawn's
        if (!gForestImageTried)
        {
            gForestImageTried = true;
            MkDir(GetAppDataPath("userdata"));
            std::string aPath = GetAppDataPath("userdata/pvz15_forest.jpg");
            {
                std::ofstream aFile(aPath, std::ios::binary | std::ios::trunc);
                aFile.write(reinterpret_cast<const char*>(kForestJpg), static_cast<std::streamsize>(kForestJpgSize));
            }
            InvalidateFileCache();
            gForestImage.reset(theBoard->mApp->GetImage(aPath));
        }
        if (gForestImage == nullptr)
            return false;   // fall back to the day lawn
        if (!LongLawn_DrawPicture(theBoard, g, gForestImage.get(), -BOARD_OFFSET, 0))   // (v4.80: a bigger lawn repeats it)
            g->DrawImage(gForestImage.get(), -BOARD_OFFSET, 0);
        if (Cheats_IsThunderstrike())
        {
            // v4.99 (Bubba: "Make thunderstrike woods"): the same picture at night
            g->SetColor(Color(8, 14, 45, 120));
            g->FillRect(-BOARD_OFFSET, 0, gForestImage->GetWidth(), gForestImage->GetHeight());
        }
        return true;
    }
    if (Cheats_IsZombieLab() || Cheats_IsLabMap())   // (v3.94: and Zombie Lab Endless; v4.00: and the Lab map, it showed the plain day lawn)
    {
        // v3.92: Bubba's lab picture, scaled so its floor tiles are the lawn's (its first column is under the mowers)
        if (!gZombieLabImageTried)
        {
            gZombieLabImageTried = true;
            MkDir(GetAppDataPath("userdata"));
            std::string aPath = GetAppDataPath("userdata/pvz15_zombie_lab.jpg");
            {
                std::ofstream aFile(aPath, std::ios::binary | std::ios::trunc);
                aFile.write(reinterpret_cast<const char*>(kZombieLabJpg), static_cast<std::streamsize>(kZombieLabJpgSize));
            }
            InvalidateFileCache();
            gZombieLabImage.reset(theBoard->mApp->GetImage(aPath));
        }
        if (gZombieLabImage == nullptr)
            return false;   // fall back to the day lawn
        g->SetColor(Color(12, 18, 34));
        g->FillRect(-BOARD_OFFSET, 0, 1400 + BOARD_OFFSET + LawnExtra(), LawnBottom() + 200);
        if (!LongLawn_DrawPicture(theBoard, g, gZombieLabImage.get(), ZOMBIE_LAB_IMAGE_X, ZOMBIE_LAB_IMAGE_Y))
            g->DrawImage(gZombieLabImage.get(), ZOMBIE_LAB_IMAGE_X, ZOMBIE_LAB_IMAGE_Y);
        return true;
    }
    if (gChallenge.mType == CHALLENGE_HOLIDAY_FOOD_FIGHT)
    {
        // v2.31: Danny's autumn lawn, scaled so its 9x5 grid is the lawn grid
        if (!gFoodFightImageTried)
        {
            gFoodFightImageTried = true;
            MkDir(GetAppDataPath("userdata"));
            std::string aPath = GetAppDataPath("userdata/pvz15_food_fight.jpg");
            {
                std::ofstream aFile(aPath, std::ios::binary | std::ios::trunc);
                aFile.write(reinterpret_cast<const char*>(kFoodFightJpg), static_cast<std::streamsize>(kFoodFightJpgSize));
            }
            InvalidateFileCache();
            gFoodFightImage.reset(theBoard->mApp->GetImage(aPath));
        }
        if (gFoodFightImage == nullptr)
            return false;   // fall back to the day lawn
        g->DrawImage(gFoodFightImage.get(), FOOD_FIGHT_IMAGE_X, FOOD_FIGHT_IMAGE_Y);
        return true;
    }
    if (gChallenge.mType == CHALLENGE_HOLIDAY_PLANTOWEEN)
    {
        if (!gPlantoweenImageTried)
        {
            gPlantoweenImageTried = true;
            MkDir(GetAppDataPath("userdata"));
            std::string aPath = GetAppDataPath("userdata/pvz15_plantoween.jpg");
            {
                std::ofstream aFile(aPath, std::ios::binary | std::ios::trunc);
                aFile.write(reinterpret_cast<const char*>(kPlantoweenJpg), static_cast<std::streamsize>(kPlantoweenJpgSize));
            }
            InvalidateFileCache();
            gPlantoweenImage.reset(theBoard->mApp->GetImage(aPath));
        }
        if (gPlantoweenImage == nullptr)
            return false;   // fall back to the night lawn
        g->SetColor(Color(40, 20, 60));
        g->FillRect(-BOARD_OFFSET, 0, 1400 + BOARD_OFFSET + LawnExtra(), LawnBottom() + 200);
        g->DrawImage(gPlantoweenImage.get(), PLANTOWEEN_IMAGE_X, PLANTOWEEN_IMAGE_Y);
        return true;
    }
    if (gChallenge.mType != CHALLENGE_HOLIDAY_BLIZZARD && !Cheats_IsSnowRoofMap() && !Cheats_BlizzardWeatherBoard())   // v2.36: and the Snow Roof map
        return false;
    if (!gHolidayImageTried)
    {
        gHolidayImageTried = true;
        MkDir(GetAppDataPath("userdata"));
        std::string aPath = GetAppDataPath("userdata/pvz15_holiday_blizzard.jpg");
        {
            std::ofstream aFile(aPath, std::ios::binary | std::ios::trunc);
            aFile.write(reinterpret_cast<const char*>(kHolidayJpg), static_cast<std::streamsize>(kHolidayJpgSize));
        }
        InvalidateFileCache();
        gHolidayImage.reset(theBoard->mApp->GetImage(aPath));
    }
    if (gHolidayImage == nullptr)
        return false;   // fall back to the Moon roof
    if (!LongLawn_DrawPicture(theBoard, g, gHolidayImage.get(), HOLIDAY_IMAGE_X, 0))
        g->DrawImage(gHolidayImage.get(), HOLIDAY_IMAGE_X, 0);
    return true;
}

// =====================================================================================
//  PvZ 1.5 Great Wall: the map picture, the Ox-Demon King, the Flower Pot skin
// =====================================================================================

static const int GREAT_WALL_IMAGE_X = -196;   // tools/pvz15/gen_greatwall.py: puts its first stone tile on column 0, row 0
static const int GREAT_WALL_IMAGE_Y = -127;
static std::unique_ptr<Image> gGreatWallImage;
static bool gGreatWallImageTried = false;

bool Cheats_DrawGreatWallBackdrop(Board* theBoard, Graphics* g)
{
    if (!Cheats_IsGreatWall())
        return false;
    if (!gGreatWallImageTried)
    {
        gGreatWallImageTried = true;
        MkDir(GetAppDataPath("userdata"));
        std::string aPath = GetAppDataPath("userdata/pvz15_greatwall.jpg");
        {
            std::ofstream aFile(aPath, std::ios::binary | std::ios::trunc);
            aFile.write(reinterpret_cast<const char*>(kGreatWallJpg), static_cast<std::streamsize>(kGreatWallJpgSize));
        }
        InvalidateFileCache();
        gGreatWallImage.reset(theBoard->mApp->GetImage(aPath));
    }
    g->SetColor(Color(200, 190, 160));
    g->FillRect(-BOARD_OFFSET, 0, 1400 + BOARD_OFFSET + LawnExtra(), LawnBottom() + 200);
    if (gGreatWallImage && !LongLawn_DrawPicture(theBoard, g, gGreatWallImage.get(), GREAT_WALL_IMAGE_X, GREAT_WALL_IMAGE_Y))
        g->DrawImage(gGreatWallImage.get(), GREAT_WALL_IMAGE_X, GREAT_WALL_IMAGE_Y);
    return true;
}

void Cheats_GreatWallBossLook(Zombie* theBoss)
{
    if (theBoss == nullptr || theBoss->mZombieType != ZombieType::ZOMBIE_BOSS || (!Cheats_IsGreatWall() && !theBoss->mJurassicBully))
        return;
    Reanimation* aBodyReanim = theBoss->mApp->ReanimationTryToGet(theBoss->mBodyReanimID);
    Image* aHead = ModArt_Get("gw_ox_head");
    Image* aBlank = ModArt_Get("gw_blank");
    if (aBodyReanim == nullptr || aHead == nullptr || aBlank == nullptr)
        return;
    // Danny's Ox-Demon King head (horns, crown and fangs) on the Zombot, in place of its skull, jaw and cockpit
    aBodyReanim->SetImageOverride("Boss_head", aHead);
    aBodyReanim->SetImageOverride("Boss_jaw", aBlank);
    aBodyReanim->SetImageOverride("Boss_innerjaw", aBlank);
    aBodyReanim->SetImageOverride("Boss_head2", aBlank);
    aBodyReanim->SetImageOverride("boss_antenna", aBlank);
    aBodyReanim->SetImageOverride("boss_antenna2", aBlank);
    if (Reanimation* aDriver = theBoss->mApp->ReanimationTryToGet(theBoss->mSpecialHeadReanimID))
        aDriver->mColorOverride = Color(255, 255, 255, 0);   // no Dr. Zomboss in a cockpit: the Ox-Demon King is the robot
}

void Cheats_GreatWallBossDied(Board* theBoard)
{
    if (theBoard == nullptr || (Cheats_GreatWallLevel() != 5 && !Cheats_MoonBoss()))   // v4.68: Moon 10 too
        return;
    Cheats_SetDragonDefeated();          // no more zombies: the level ends once the last one is gone
    theBoard->mCurrentWave = theBoard->mNumWaves;
}

void Cheats_SkinFlowerPot(Plant* thePlant)
{
    if (thePlant == nullptr || thePlant->mSeedType != SeedType::SEED_FLOWERPOT)
        return;
    if (!Cheats_IsGreatWall() && !Cheats_PotSkinOn(thePlant->mApp))
        return;
    Reanimation* aBodyReanim = thePlant->mApp->ReanimationTryToGet(thePlant->mBodyReanimID);
    Image* aPot = ModArt_Get("gw_pot");
    Image* aBlank = ModArt_Get("gw_blank");
    if (aBodyReanim == nullptr || aPot == nullptr || aBlank == nullptr)
        return;
    aBodyReanim->SetImageOverride("Pot_top", aPot);       // Danny's blue and white Great Wall pot, all in one picture
    aBodyReanim->SetImageOverride("Pot_bottom", aBlank);
}

// ---- PvZ 1.5 hotkeys (v2.17): 1-9 and 0 pick seed slots 1-10, S the shovel, F Plant Food ----
bool Cheats_HotKey(Board* theBoard, KeyCode theKey)
{
    LawnApp* aApp = theBoard->mApp;
    if (aApp->mGameScene != GameScenes::SCENE_PLAYING || theBoard->mPaused || aApp->GetDialogCount() > 0 ||
        aApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN || aApp->mGameMode == GameMode::GAMEMODE_TREE_OF_WISDOM)
        return false;
    if (aApp->mWidgetManager->mKeyDown[KeyCode::KEYCODE_SHIFT] || aApp->mWidgetManager->mKeyDown[KeyCode::KEYCODE_CONTROL])
        return false;   // Shift+keys are the Sandbox's
    CursorObject* aCursor = theBoard->mCursorObject.get();

    int aDigit = -1;
    if (theKey >= KeyCode::KEYCODE_ASCIIBEGIN && theKey <= static_cast<KeyCode>(0x39))
        aDigit = theKey - KeyCode::KEYCODE_ASCIIBEGIN;
    else if (theKey >= KeyCode::KEYCODE_NUMPAD0 && theKey <= static_cast<KeyCode>(0x69))
        aDigit = theKey - KeyCode::KEYCODE_NUMPAD0;
    if (aDigit >= 0)
    {
        int aSlot = aDigit == 0 ? 9 : aDigit - 1;
        SeedBank* aBank = theBoard->mSeedBank.get();
        if (aBank == nullptr || aSlot >= aBank->mNumPackets)
            return true;
        bool aHeldThis = theBoard->IsPlantInCursor() && aCursor->mSeedBankIndex == aSlot;
        if (aCursor->mCursorType != CursorType::CURSOR_TYPE_NORMAL)
        {
            theBoard->RefreshSeedPacketFromCursor();   // put back what was held
            theBoard->ClearCursor();
        }
        if (gSandbox.mActive && gSandbox.mHeldZombie >= 0 && IsTileObject(gSandbox.mHeldZombie))
            gSandbox.mHeldZombie = -1;
        if (aHeldThis)
        {
            aApp->PlayFoley(FoleyType::FOLEY_DROP);
            return true;   // the same key again puts it down
        }
        // the same as clicking the packet (so Sandbox items and conveyor packets work too)
        SeedPacket& aPacket = aBank->mSeedPackets[aSlot];
        int x = aBank->mX + aPacket.mX + aPacket.mOffsetX + aPacket.mWidth / 2;
        int y = aBank->mY + aPacket.mY + aPacket.mHeight / 2;
        theBoard->MouseDown(x, y, 1);
        return true;
    }
    if (theKey == static_cast<KeyCode>('S'))
    {
        if (aCursor->mCursorType == CursorType::CURSOR_TYPE_SHOVEL)
        {
            theBoard->ClearCursor();
            aApp->PlayFoley(FoleyType::FOLEY_DROP);
            return true;
        }
        if (!theBoard->mShowShovel || !theBoard->CanInteractWithBoardButtons())
            return false;
        if (aCursor->mCursorType != CursorType::CURSOR_TYPE_NORMAL)
        {
            theBoard->RefreshSeedPacketFromCursor();
            theBoard->ClearCursor();
        }
        theBoard->PickUpTool(GameObjectType::OBJECT_TYPE_SHOVEL);
        return true;
    }
    if ((theKey == static_cast<KeyCode>('A') || theKey == static_cast<KeyCode>('D')) && GloveShot_Holding(theBoard))
    {
        GloveShot_Turn(theBoard, theKey == static_cast<KeyCode>('A'));   // v5.90
        return true;
    }
    if (theKey == static_cast<KeyCode>('F'))
        return PlantFood_HotKey(theBoard);
    return false;
}
// ---- v2.93: Sandbox zombie entries for I, Zombie Endless Deluxe -------------------------------------
int Cheats_FootballEntry(int theKind)
{
    return OBJ_FB_FIRST + theKind - 1;
}

std::vector<int> Cheats_DeluxeZombieEntries()
{
    std::vector<int> aList;
    aList.push_back(static_cast<int>(ZombieType::ZOMBIE_BUNGEE));   // (the Sandbox keeps him on the Hazards tab; he's an I, Zombie classic)
    for (int aEntry : ZombieBarEntries(ZTAB_ZOMBIES))
    {
        if (aEntry == static_cast<int>(ZombieType::ZOMBIE_BOSS) || aEntry == OBJ_DARK_DRAGON || aEntry == OBJ_MECHASAUR ||
            aEntry == OBJ_OX_ZOMBOSS || aEntry == OBJ_GLADIANTUAR || aEntry == OBJ_CROW || aEntry == OBJ_TEST_ZOMBIE)
            continue;   // the bosses stay out (v4.61: and a crow on its own)
        aList.push_back(aEntry);
    }
    return aList;
}

bool Cheats_EntryOnlyPlaced(int theEntry)
{
    return theEntry == OBJ_JACK_BALLOON || theEntry == OBJ_CHRONO;   // v3.89 (v3.91: Chrono Zombie): Bubba: only in the modes where you put zombies down
}

bool Cheats_ZombieEntryLocked(LawnApp* theApp, int theEntry)
{
    return EntryLocked(theApp, theEntry);
}

std::string Cheats_ZombieEntryName(int theEntry)
{
    return BarEntryName(theEntry);
}

void Cheats_DrawZombieEntryIcon(Graphics* g, LawnApp* theApp, int theEntry, float x, float y, float theSize)
{
    Graphics aG(*g);
    aG.mScaleX = aG.mScaleY = 1.0f;
    if (theEntry >= OBJ_GRAVESTONE)
        DrawObjectIcon(&aG, theApp, theEntry, x, y, theSize);
    else
        DrawZombieTypeIcon(&aG, theApp, theEntry, x, y, theSize / 46.0f);
}

ZombieType Cheats_ZombieEntryBaseType(int theEntry)
{
    if (theEntry >= 0 && theEntry < static_cast<int>(ZombieType::NUM_ZOMBIE_TYPES))
        return static_cast<ZombieType>(theEntry);
    if (theEntry >= OBJ_ZTD_FIRST && theEntry <= OBJ_ZTD_LAST)   // PvZ 1.5 (v3.39)
        return static_cast<ZombieType>(ZombotanyDeluxe_BaseType(theEntry - OBJ_ZTD_FIRST + 1));
    switch (theEntry)
    {
    case OBJ_IMP_ATTACKER:  return ZombieType::ZOMBIE_IMP;
    case OBJ_METAL_CONE:    // v5.06
    case OBJ_CONE_10:       return ZombieType::ZOMBIE_TRAFFIC_CONE;
    case OBJ_RUBBER_BUCKET:
    case OBJ_BUCKET_20:     return ZombieType::ZOMBIE_PAIL;
    case OBJ_ZT3_FIRST:     return ZombieType::ZOMBIE_PEA_HEAD;
    case OBJ_ZT3_FIRST + 1: return ZombieType::ZOMBIE_IMP;
    case OBJ_ZT3_FIRST + 2: return ZombieType::ZOMBIE_PEA_HEAD;
    case OBJ_GLAD_PLAIN:    return ZombieType::ZOMBIE_GARGANTUAR;
    case OBJ_RALLY:         return ZombieType::ZOMBIE_FLAG;
    case OBJ_SURFER:        return ZombieType::ZOMBIE_NORMAL;
    case OBJ_SEAWEED:       return ZombieType::ZOMBIE_NORMAL;
    case OBJ_KELP:          return ZombieType::ZOMBIE_NORMAL;
    case OBJ_JELLY:         return ZombieType::ZOMBIE_NORMAL;
    case OBJ_SWAN:          return ZombieType::ZOMBIE_NORMAL;   // v3.61
    case OBJ_LIFEGUARD:     return ZombieType::ZOMBIE_NORMAL;
    case OBJ_FISHERMAN:     return ZombieType::ZOMBIE_NORMAL;   // v3.62
    case OBJ_CHRONO:        return ZombieType::ZOMBIE_NORMAL;   // v3.91
    case OBJ_LEAF_BLOWER:   return ZombieType::ZOMBIE_NORMAL;   // v4.40
    case OBJ_LUMBERJACK:    return ZombieType::ZOMBIE_NORMAL;   // v4.42
    case OBJ_BIGFOOT:       return ZombieType::ZOMBIE_YETI;     // v4.45
    case OBJ_GIGA_DANCER:   return ZombieType::ZOMBIE_DANCER;
    case OBJ_HUNTER:        return ZombieType::ZOMBIE_NORMAL;   // v4.47
    case OBJ_VAMPIRE:       return ZombieType::ZOMBIE_NORMAL;   // v4.50
    case OBJ_SKELETON:      return ZombieType::ZOMBIE_NORMAL;   // v4.58
    case OBJ_SCARECROW:     return ZombieType::ZOMBIE_NORMAL;   // v4.61
    case OBJ_CROW:          return ZombieType::ZOMBIE_NORMAL;
    case OBJ_PHANTOM_KNIGHT: return ZombieType::ZOMBIE_NORMAL;   // v4.63
    case OBJ_TRIDENT_CART:  return ZombieType::ZOMBIE_CATAPULT;
    case OBJ_JACK_BALLOON:  return ZombieType::ZOMBIE_CATAPULT;   // v3.89
    case OBJ_POSEIDON:      return ZombieType::ZOMBIE_GARGANTUAR;
    case OBJ_FB_FIRST: case OBJ_FB_FIRST + 1: case OBJ_FB_FIRST + 2: case OBJ_FB_FIRST + 3: case OBJ_FB_FIRST + 4: case OBJ_FB_FIRST + 5:
        return Football_BaseType(theEntry - OBJ_FB_FIRST + 1);   // v2.99
    default:                return ZombieType::ZOMBIE_NORMAL;
    }
}

SeedType Cheats_ZombieEntryVanillaSeed(int theEntry)
{
    switch (theEntry)
    {
    case ZombieType::ZOMBIE_NORMAL:        return SeedType::SEED_ZOMBIE_NORMAL;
    case ZombieType::ZOMBIE_TRAFFIC_CONE:  return SeedType::SEED_ZOMBIE_TRAFFIC_CONE;
    case ZombieType::ZOMBIE_POLEVAULTER:   return SeedType::SEED_ZOMBIE_POLEVAULTER;
    case ZombieType::ZOMBIE_PAIL:          return SeedType::SEED_ZOMBIE_PAIL;
    case ZombieType::ZOMBIE_LADDER:        return SeedType::SEED_ZOMBIE_LADDER;
    case ZombieType::ZOMBIE_DIGGER:        return SeedType::SEED_ZOMBIE_DIGGER;
    case ZombieType::ZOMBIE_BUNGEE:        return SeedType::SEED_ZOMBIE_BUNGEE;
    case ZombieType::ZOMBIE_FOOTBALL:      return SeedType::SEED_ZOMBIE_FOOTBALL;
    case ZombieType::ZOMBIE_BALLOON:       return SeedType::SEED_ZOMBIE_BALLOON;
    case ZombieType::ZOMBIE_DOOR:          return SeedType::SEED_ZOMBIE_SCREEN_DOOR;
    case ZombieType::ZOMBIE_ZAMBONI:       return SeedType::SEED_ZOMBONI;
    case ZombieType::ZOMBIE_POGO:          return SeedType::SEED_ZOMBIE_POGO;
    case ZombieType::ZOMBIE_DANCER:        return SeedType::SEED_ZOMBIE_DANCER;
    case ZombieType::ZOMBIE_GARGANTUAR:    return SeedType::SEED_ZOMBIE_GARGANTUAR;
    case ZombieType::ZOMBIE_IMP:           return SeedType::SEED_ZOMBIE_IMP;
    default:                               return SeedType::SEED_NONE;
    }
}

int Cheats_ZombieEntryCost(int theEntry)
{
    SeedType aVanilla = Cheats_ZombieEntryVanillaSeed(theEntry);
    if (aVanilla != SeedType::SEED_NONE)
        return Plant::GetCost(aVanilla, SeedType::SEED_NONE);
    if (theEntry >= OBJ_ZTD_FIRST && theEntry <= OBJ_ZTD_LAST)   // PvZ 1.5 (v3.39, a guess)
        return 150;
    switch (theEntry)
    {
    case ZombieType::ZOMBIE_FLAG:           return 50;
    case ZombieType::ZOMBIE_NEWSPAPER:      return 75;
    case ZombieType::ZOMBIE_BACKUP_DANCER:  return 50;
    case ZombieType::ZOMBIE_DUCKY_TUBE:     return 50;
    case ZombieType::ZOMBIE_SNORKEL:        return 100;
    case ZombieType::ZOMBIE_BOBSLED:        return 200;
    case ZombieType::ZOMBIE_DOLPHIN_RIDER:  return 150;
    case ZombieType::ZOMBIE_JACK_IN_THE_BOX: return 125;
    case ZombieType::ZOMBIE_YETI:           return 200;
    case ZombieType::ZOMBIE_CATAPULT:       return 200;
    case ZombieType::ZOMBIE_PEA_HEAD:       return 100;
    case ZombieType::ZOMBIE_WALLNUT_HEAD:   return 150;
    case ZombieType::ZOMBIE_JALAPENO_HEAD:  return 125;
    case ZombieType::ZOMBIE_GATLING_HEAD:   return 175;
    case ZombieType::ZOMBIE_SQUASH_HEAD:    return 150;
    case ZombieType::ZOMBIE_TALLNUT_HEAD:   return 225;
    case ZombieType::ZOMBIE_REDEYE_GARGANTUAR: return 500;
    case OBJ_CLOAK_ZOMBIE:  return 125;
    case OBJ_IMP_ATTACKER:  return 100;
    case OBJ_IMP_CARRIER:   return 225;
    case OBJ_BULLY:         return 150;
    case OBJ_METAL_CONE:    return 75;    // v5.06: a Conehead's
    case OBJ_RUBBER_BUCKET: return 150;   // a bit more than a Buckethead
    case OBJ_GIGA_DANCER:   return 750;   // a Dancing Zombie is 350 (a guess)
    case OBJ_CONE_10:       return 300;
    case OBJ_BUCKET_20:     return 500;
    case OBJ_ZT3_FIRST:     return 125;   // Umbrella Leaf Zombie
    case OBJ_ZT3_FIRST + 1: return 75;    // Puff-shroom Zombie
    case OBJ_ZT3_FIRST + 2: return 350;   // the Legendary
    case OBJ_ZT3_FIRST + 3: return 200;   // Imitater Zombie
    case OBJ_GLAD_PLAIN:    return 625;   // Bubba's stats: 625 in I, Zombie Endless Deluxe
    case OBJ_RALLY:         return 400;   // he brings a whole wave with him
    case OBJ_SURFER:        return 100;   // v3.13 (a guess)
    case OBJ_SEAWEED:       return 350;   // v3.14: he brings 4 more (like a Dancing Zombie)
    case OBJ_KELP:          return 50;
    case OBJ_JELLY:         return 175;   // v3.15
    case OBJ_SWAN:          return 150;   // v3.61 (guesses)
    case OBJ_LIFEGUARD:     return 300;
    case OBJ_FISHERMAN:     return 200;   // v3.62 (a guess)
    case OBJ_CHRONO:        return 400;   // v3.91 (a guess)
    case OBJ_LEAF_BLOWER:   return 300;   // v4.40 (a guess)
    case OBJ_LUMBERJACK:    return 300;   // v4.42 (a guess)
    case OBJ_BIGFOOT:       return 400;   // v4.45 (a guess)
    case OBJ_HUNTER:        return 400;   // v4.47 (a guess)
    case OBJ_VAMPIRE:       return 200;   // v4.50 (a guess)
    case OBJ_SKELETON:      return 200;   // v4.58 (a guess)
    case OBJ_SCARECROW:     return 300;   // v4.61 (a guess)
    case OBJ_PHANTOM_KNIGHT: return 200;  // v4.63 (Bubba)
    case OBJ_POSEIDON:      return 550;   // v3.23 (a guess, under the Gladiantuar's 625)
    case OBJ_TRIDENT_CART:  return 350;   // v3.23 (a guess; a Catapult Zombie's tridents hurt a lot)
    case OBJ_JACK_BALLOON:  return 450;   // v3.89 (a guess: each big balloon can blow up 3 plants)
    case OBJ_FB_FIRST: case OBJ_FB_FIRST + 1: case OBJ_FB_FIRST + 2: case OBJ_FB_FIRST + 3: case OBJ_FB_FIRST + 4: case OBJ_FB_FIRST + 5:
        return Football_Cost(theEntry - OBJ_FB_FIRST + 1);   // v2.99 (guesses)
    default:                return 100;
    }
}

// v4.32 (Bubba: the zombie player chooses their zombies): what each costs in Versus, by how strong it is there. Guesses.
int Cheats_VersusCost(int theEntry)
{
    if (theEntry >= OBJ_ZTD_FIRST && theEntry <= OBJ_ZTD_LAST)
        switch (theEntry - OBJ_ZTD_FIRST + 1)
        {
        case ZTD_SEASHROOM:                     return Versus_LawnHasPool() ? 125 : 0;   // water only
        case ZTD_CATTAIL:                       return Versus_LawnHasPool() ? 250 : 0;
        case ZTD_MARIGOLD:                      return 0;     // zombie coins do nothing here
        case ZTD_COBCANNON:                     return 550;
        case ZTD_DOOM:                          return 400;
        case ZTD_BLOVER: case ZTD_WINTERMELON:  return 350;
        case ZTD_TWIN_SUNFLOWER: case ZTD_ICE:   return 300;
        case ZTD_MELON: case ZTD_GLOOM: case ZTD_GOLDMAGNET: case ZTD_SPIKEROCK: return 275;
        case ZTD_SUNFLOWER: case ZTD_SUNSHROOM: case ZTD_HYPNO: case ZTD_CHOMPER: case ZTD_PUMPKIN: return 225;
        case ZTD_REPEATER: case ZTD_THREEPEATER: case ZTD_FUME: case ZTD_STARFRUIT: case ZTD_SPIKEWEED: case ZTD_CHERRY: return 175;
        case ZTD_COFFEE: case ZTD_GARLIC: case ZTD_PLANTERN: return 100;
        default:                                return 150;
        }
    switch (theEntry)
    {
    case ZombieType::ZOMBIE_BUNGEE:             // no lane
    case ZombieType::ZOMBIE_BOBSLED:            // needs ice
    case ZombieType::ZOMBIE_BACKUP_DANCER:      // comes with the Dancer
    case ZombieType::ZOMBIE_DUCKY_TUBE:         // water
    case ZombieType::ZOMBIE_FLAG:               // just a Zombie
    case ZombieType::ZOMBIE_BOSS:
    case OBJ_CLOAK_ZOMBIE:                      // made for the sky
    case OBJ_IMP_ATTACKER:
    case OBJ_IMP_CARRIER:
    case OBJ_KELP:                              // comes with the Seaweed Zombie
        return 0;
    case ZombieType::ZOMBIE_SNORKEL:            return Versus_LawnHasPool() ? 100 : 0;   // v4.64
    case ZombieType::ZOMBIE_DOLPHIN_RIDER:      return Versus_LawnHasPool() ? 175 : 0;
    case ZombieType::ZOMBIE_POLEVAULTER:        return 100;
    case ZombieType::ZOMBIE_NEWSPAPER:          return 100;
    case ZombieType::ZOMBIE_PAIL:               return 125;
    case ZombieType::ZOMBIE_DOOR:               return 125;
    case ZombieType::ZOMBIE_LADDER:             return 150;
    case ZombieType::ZOMBIE_JACK_IN_THE_BOX:    return 150;
    case ZombieType::ZOMBIE_DIGGER:             return Versus_LawnHasRoof() ? 0 : 175;   // v4.64: no digging, ice or dancing on a roof
    case ZombieType::ZOMBIE_FOOTBALL:           return 200;
    case ZombieType::ZOMBIE_POGO:               return 200;
    case ZombieType::ZOMBIE_ZAMBONI:            return Versus_LawnHasRoof() ? 0 : 250;
    case ZombieType::ZOMBIE_DANCER:             return Versus_LawnHasRoof() ? 0 : 250;
    case OBJ_GIGA_DANCER:                       return Versus_LawnHasRoof() ? 0 : 700;   // a guess
    case ZombieType::ZOMBIE_CATAPULT:           return 250;
    case ZombieType::ZOMBIE_GARGANTUAR:         return 450;
    case ZombieType::ZOMBIE_REDEYE_GARGANTUAR:  return 750;
    case OBJ_CONE_10:                           return 450;
    case OBJ_BUCKET_20:                         return 1200;   // 22,000 health
    case OBJ_GLAD_PLAIN:                        return 800;
    case OBJ_POSEIDON:                          return 600;
    case OBJ_RALLY:                             return 700;    // brings 14 more
    case OBJ_CROW:                              return 0;      // v4.61: only comes with the Scarecrow Zombie
    case OBJ_PHANTOM_KNIGHT:                    return 225;    // v4.63 (Bubba)
    case OBJ_VAMPIRE:                           return Versus_LawnIsNight() ? 200 : 0;   // v4.50: he'd burn up on a day lawn
    default:                                    return std::max(50, Cheats_ZombieEntryCost(theEntry));   // Jack in the Ball-oon 450, Chrono 400...
    }
}

// v4.64: can it be sent down this lane?
bool Cheats_EntryCanGoInRow(Board* theBoard, int theEntry, int theRow)
{
    if (!theBoard->RowCanHaveZombies(theRow))
        return false;
    ZombieType aBase = Cheats_ZombieEntryBaseType(theEntry);
    bool aSea = aBase == ZombieType::ZOMBIE_SNORKEL || aBase == ZombieType::ZOMBIE_DOLPHIN_RIDER ||
        theEntry == OBJ_ZTD_FIRST + ZTD_SEASHROOM - 1 || theEntry == OBJ_ZTD_FIRST + ZTD_CATTAIL - 1;
    if (theBoard->mPlantRow[theRow] != PlantRowType::PLANTROW_POOL)
        return !aSea;
    // a Lumberjack Zombie has nowhere to put his log on water
    return aSea || aBase == ZombieType::ZOMBIE_BALLOON || (Zombie::ZombieTypeCanGoInPool(aBase) && theEntry != OBJ_LUMBERJACK);
}

// v4.57: zombies that fight other zombies properly from both sides. Left out: the ones made for plants (diggers, pults,
// most Zombotany ones), the ones nothing can bite, and the ones that can't be hypnotized or act only for one side
bool Cheats_FightsZombies(int theEntry)
{
    switch (theEntry)
    {
    case ZombieType::ZOMBIE_NORMAL:
    case ZombieType::ZOMBIE_TRAFFIC_CONE:
    case ZombieType::ZOMBIE_PAIL:
    case ZombieType::ZOMBIE_NEWSPAPER:
    case ZombieType::ZOMBIE_DOOR:
    case ZombieType::ZOMBIE_FOOTBALL:
    case ZombieType::ZOMBIE_DANCER:
    case OBJ_GIGA_DANCER:
    case ZombieType::ZOMBIE_JACK_IN_THE_BOX:
    case ZombieType::ZOMBIE_LADDER:
    case ZombieType::ZOMBIE_GARGANTUAR:
    case ZombieType::ZOMBIE_REDEYE_GARGANTUAR:
    case ZombieType::ZOMBIE_IMP:
    case ZombieType::ZOMBIE_PEA_HEAD:
    case ZombieType::ZOMBIE_GATLING_HEAD:
    case ZombieType::ZOMBIE_WALLNUT_HEAD:
    case ZombieType::ZOMBIE_TALLNUT_HEAD:
    case OBJ_BULLY:
    case OBJ_CONE_10:
    case OBJ_BUCKET_20:
    case OBJ_METAL_CONE:    // v5.06
    case OBJ_RUBBER_BUCKET:
    case OBJ_CHRONO:
    case OBJ_VAMPIRE:   // v4.64: at night
        return true;
    default:
        return theEntry >= OBJ_FB_FIRST && theEntry <= OBJ_FB_LAST;
    }
}

Zombie* Cheats_SpawnZombieEntry(Board* theBoard, int theEntry, int theRow, float thePosX)
{
    Zombie* aZombie = nullptr;
    if (theEntry >= OBJ_ZTD_FIRST && theEntry <= OBJ_ZTD_LAST)   // PvZ 1.5 (v3.39)
        aZombie = ZombotanyDeluxe_Spawn(theBoard, theEntry - OBJ_ZTD_FIRST + 1, theRow, 0);
    else
    switch (theEntry)
    {
    case OBJ_CLOAK_ZOMBIE:
    case OBJ_IMP_ATTACKER:
    case OBJ_IMP_CARRIER:
        aZombie = theBoard->AddZombieInRow(theEntry == OBJ_IMP_ATTACKER ? ZombieType::ZOMBIE_IMP : ZombieType::ZOMBIE_NORMAL, theRow, 0);
        if (aZombie == nullptr)
            return nullptr;
        aZombie->mSkyCloakHP = 0;
        if (theEntry == OBJ_CLOAK_ZOMBIE)
            SkyCity_MakeCloak(aZombie);
        else if (theEntry == OBJ_IMP_ATTACKER)
            SkyCity_MakeAttacker(aZombie);
        else
        {
            aZombie->mSandboxJetpack = true;
            SkyCity_MakeCarrier(aZombie);
        }
        break;
    case OBJ_BULLY:
        aZombie = theBoard->AddZombieInRow(ZombieType::ZOMBIE_NORMAL, theRow, 0);
        if (aZombie)
            DinoMarsh_MakeBully(aZombie);
        break;
    case OBJ_METAL_CONE:    // v5.06
    case OBJ_RUBBER_BUCKET:
        aZombie = theBoard->AddZombieInRow(Cheats_ZombieEntryBaseType(theEntry), theRow, 0);
        OddHats_Make(aZombie, theEntry == OBJ_METAL_CONE ? ODD_HAT_METAL_CONE : ODD_HAT_RUBBER_BUCKET);
        break;
    case OBJ_GIGA_DANCER:
        aZombie = theBoard->AddZombieInRow(ZombieType::ZOMBIE_DANCER, theRow, 0);
        GigaDancer_Make(aZombie);
        break;
    case OBJ_CONE_10:
    case OBJ_BUCKET_20:
        aZombie = theBoard->AddZombieInRow(theEntry == OBJ_CONE_10 ? ZombieType::ZOMBIE_TRAFFIC_CONE : ZombieType::ZOMBIE_PAIL, theRow, 0);
        if (aZombie)
            MakeAprilStack(aZombie);
        break;
    case OBJ_ZT3_FIRST: case OBJ_ZT3_FIRST + 1: case OBJ_ZT3_FIRST + 2: case OBJ_ZT3_FIRST + 3:
        aZombie = Zombotany3_Spawn(theBoard, theEntry - OBJ_ZT3_FIRST + 1, theRow, 0);
        break;
    case OBJ_FB_FIRST: case OBJ_FB_FIRST + 1: case OBJ_FB_FIRST + 2: case OBJ_FB_FIRST + 3: case OBJ_FB_FIRST + 4: case OBJ_FB_FIRST + 5:
        aZombie = Football_Spawn(theBoard, theEntry - OBJ_FB_FIRST + 1, theRow, 0);   // v2.99
        break;
    case OBJ_SEAWEED:
        aZombie = theBoard->AddZombieInRow(ZombieType::ZOMBIE_NORMAL, theRow, 0);
        if (aZombie)
            DeepSea_MakeSeaweed(aZombie);   // v3.14
        break;
    case OBJ_JELLY:
        aZombie = theBoard->AddZombieInRow(ZombieType::ZOMBIE_NORMAL, theRow, 0);
        if (aZombie)
            DeepSea_MakeJelly(aZombie);   // v3.15
        break;
    case OBJ_SWAN:
    case OBJ_LIFEGUARD:
    case OBJ_FISHERMAN:
    case OBJ_CHRONO:
    case OBJ_LEAF_BLOWER:
    case OBJ_LUMBERJACK:
    case OBJ_HUNTER:
    case OBJ_VAMPIRE:
    case OBJ_SKELETON:
    case OBJ_SCARECROW:
    case OBJ_PHANTOM_KNIGHT:
        aZombie = theBoard->AddZombieInRow(ZombieType::ZOMBIE_NORMAL, theRow, 0);
        if (aZombie && theEntry == OBJ_SWAN)
            DeepSea_MakeSwan(aZombie);   // v3.61
        else if (aZombie && theEntry == OBJ_FISHERMAN)
            DeepSea_MakeFisherman(aZombie);   // v3.62
        else if (aZombie && theEntry == OBJ_CHRONO)
            Chrono_Make(aZombie);             // v3.91
        else if (aZombie && theEntry == OBJ_LEAF_BLOWER)
            LeafBlower_Make(aZombie);         // v4.40
        else if (aZombie && theEntry == OBJ_LUMBERJACK)
            Lumberjack_Make(aZombie);         // v4.42
        else if (aZombie && theEntry == OBJ_HUNTER)
            Hunter_Make(aZombie);             // v4.47
        else if (aZombie && theEntry == OBJ_VAMPIRE)
            Vampire_Make(aZombie);            // v4.50
        else if (aZombie && theEntry == OBJ_SKELETON)
            Skeleton_Make(aZombie);           // v4.58
        else if (aZombie && theEntry == OBJ_SCARECROW)
            Scarecrow_Make(aZombie);          // v4.61
        else if (aZombie && theEntry == OBJ_PHANTOM_KNIGHT)
            PhantomKnight_Make(aZombie);      // v4.63
        else if (aZombie)
            DeepSea_MakeLifeguard(aZombie);
        break;
    case OBJ_BIGFOOT:
        aZombie = theBoard->AddZombieInRow(ZombieType::ZOMBIE_YETI, theRow, 0);
        Bigfoot_Make(aZombie);   // v4.45
        break;
    case OBJ_TRIDENT_CART:
        aZombie = theBoard->AddZombieInRow(ZombieType::ZOMBIE_CATAPULT, theRow, 0);
        if (aZombie)
            DeepSea_MakeTridentCart(aZombie);   // v3.23
        break;
    case OBJ_JACK_BALLOON:
        aZombie = theBoard->AddZombieInRow(ZombieType::ZOMBIE_CATAPULT, theRow, 0);
        if (aZombie)
            JackBalloon_Make(aZombie);   // v3.89
        break;
    case OBJ_POSEIDON:
        aZombie = theBoard->AddZombieInRow(ZombieType::ZOMBIE_GARGANTUAR, theRow, 0);
        if (aZombie)
            DeepSea_MakePoseidon(aZombie);   // v3.23
        break;
    case OBJ_KELP:
        aZombie = DeepSea_SpawnKelp(theBoard, theRow, 800.0f, nullptr);   // v3.14 (moved to thePosX below)
        break;
    case OBJ_SURFER:
        aZombie = theBoard->AddZombieInRow(ZombieType::ZOMBIE_NORMAL, theRow, 0);
        if (aZombie)
            DeepSea_MakeSurfer(aZombie);   // v3.13
        break;
    case OBJ_RALLY:
        aZombie = theBoard->AddZombieInRow(ZombieType::ZOMBIE_FLAG, theRow, 0);
        if (aZombie)
            Cheats_MakeRally(aZombie);
        break;
    case OBJ_GLAD_PLAIN:
        aZombie = theBoard->AddZombieInRow(ZombieType::ZOMBIE_GARGANTUAR, theRow, 0);
        if (aZombie)
            Gladiantuar_MakePlain(aZombie);
        break;
    default:
        if (theEntry < 0 || theEntry >= static_cast<int>(ZombieType::NUM_ZOMBIE_TYPES) || theEntry == static_cast<int>(ZombieType::ZOMBIE_BOSS))
            return nullptr;
        aZombie = theBoard->AddZombieInRow(static_cast<ZombieType>(theEntry), theRow, 0);
        break;
    }
    if (aZombie == nullptr)
        return nullptr;
    if (theEntry != static_cast<int>(ZombieType::ZOMBIE_BUNGEE) && theEntry != static_cast<int>(ZombieType::ZOMBIE_BOBSLED))
    {
        aZombie->mPosX = thePosX;
        aZombie->mX = static_cast<int>(aZombie->mPosX);
    }
    if (IsAirEntry(theEntry) && !aZombie->mIsEating && aZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_NORMAL)
        aZombie->StartWalkAnim(0);   // hover instead of walk
    return aZombie;
}

// ---- v2.94: the Rally Zombie (Bubba): a Flag Zombie that runs faster and calls a huge wave of Basic, Conehead
// and Buckethead Zombies once he's on a lawn that's playing (not while he stands in the Map Editor) --------------
static const int RALLY_WAVE_SIZE = 14;

bool Cheats_SandboxDeluxePlanting()
{
    return gSandbox.mActive && gSandbox.mPlantStatus[PSTATUS_DELUXE];
}

void Cheats_MakeRally(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mRally = 1;
    theZombie->PickRandomSpeed();
}

void Cheats_RallyCall(Zombie* theZombie)
{
    Board* aBoard = theZombie->mBoard;
    if (aBoard == nullptr || theZombie->mRally != 1 || theZombie->IsDeadOrDying() || theZombie->mApp->mGameScene != GameScenes::SCENE_PLAYING ||
        CustomMaps_EditorActive())
        return;
    theZombie->mRally = 2;
    std::vector<int> aRows;
    for (int r = 0; r < LawnRows(); r++)
        if (aBoard->RowCanHaveZombies(r) && aBoard->mPlantRow[r] != PlantRowType::PLANTROW_POOL && aBoard->mPlantRow[r] != PlantRowType::PLANTROW_DIRT)
            aRows.push_back(r);
    if (aRows.empty())
        aRows.push_back(theZombie->mRow);
    if (theZombie->mMadeZombie && ZombieMaker_RallyCall(theZombie, aRows))
    {
        // v3.99: a made zombie's rally flag calls the zombies picked in the Zombie Maker
        theZombie->mApp->PlaySample(SOUND_HUGE_WAVE);
        aBoard->DisplayAdvice("The Rally Zombie calls a huge wave!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        return;
    }
    for (int i = 0; i < RALLY_WAVE_SIZE; i++)
    {
        int aRoll = Sexy::Rand(9);   // 4 Basic, 3 Conehead, 2 Buckethead in 9
        ZombieType aType = aRoll < 4 ? ZombieType::ZOMBIE_NORMAL : aRoll < 7 ? ZombieType::ZOMBIE_TRAFFIC_CONE : ZombieType::ZOMBIE_PAIL;
        Zombie* aZombie = aBoard->AddZombieInRow(aType, aRows[Sexy::Rand(static_cast<int>(aRows.size()))], Zombie::ZOMBIE_WAVE_DEBUG);
        if (aZombie == nullptr)
            continue;
        if (theZombie->mMindControlled)
            aZombie->StartMindControlled();   // a hypnotized Rally Zombie rallies for you
        else
        {
            aZombie->mPosX = static_cast<float>(LawnRight() + Sexy::Rand(140));   // they come in behind him from the right
            aZombie->mX = static_cast<int>(aZombie->mPosX);
        }
    }
    theZombie->mApp->PlaySample(SOUND_HUGE_WAVE);
    aBoard->DisplayAdvice("The Rally Zombie calls a huge wave!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
}

// v2.94 (Bubba): hypnotized, he calls no wave; he plants normal plants (yours) on every free tile of his column instead
void Cheats_RallyHypnotized(Zombie* theZombie)
{
    if (theZombie->mRally == 0 || theZombie->mBoard == nullptr || theZombie->IsDeadOrDying())
        return;
    theZombie->mRally = 2;
    Board* aBoard = theZombie->mBoard;
    if (theZombie->mApp->IsIZombieLevel() || CustomMaps_EditorActive())
        return;   // (in I, Zombie the plants are the other side; in the Map Editor nothing should grow)
    static const SeedType kPlants[] = { SeedType::SEED_PEASHOOTER, SeedType::SEED_SUNFLOWER, SeedType::SEED_WALLNUT,
        SeedType::SEED_SNOWPEA, SeedType::SEED_REPEATER, SeedType::SEED_CABBAGEPULT };
    int aCol = aBoard->PixelToGridXKeepOnBoard(theZombie->mX + 40, theZombie->mY);
    int aPlanted = 0;
    for (int r = 0; r < LawnRows(); r++)
    {
        SeedType aSeed = kPlants[Sexy::Rand(static_cast<int>(std::size(kPlants)))];
        if (aBoard->CanPlantAt(aCol, r, aSeed) != PlantingReason::PLANTING_OK)
            continue;
        if (aBoard->AddPlant(aCol, r, aSeed, SeedType::SEED_NONE))
            aPlanted++;
    }
    if (aPlanted > 0)
        theZombie->mApp->PlayFoley(FoleyType::FOLEY_PLANT);
}
