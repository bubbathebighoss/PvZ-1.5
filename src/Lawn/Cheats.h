#pragma once

// =====================================================================================
//  PvZ 1.5 Cheats (requested by Bubba)
//
//  Options > Cheats (main menu only) opens two choices:
//   - Full Unlock: clones the current save as "<name> (full unlock)" and unlocks
//     everything on the clone. The clone shows a faint "full unlock on" note.
//   - Sandbox: a zombie-free test lawn. Mouse wheel scrolls the plants in the seed bank,
//     the bottom bar holds every zombie, Shift+F5 cycles the map, and two arrows choose
//     how things spawn: facing (forward/backward) and hypnotized (on/off).
// =====================================================================================

#include "../ConstEnums.h"
#include "../SexyAppFramework/misc/KeyCodes.h"
#include <cstdint>
#include <string>

enum PlantWeapon : int32_t;

class Board;
class Plant;
class Zombie;
class Projectile;
class LawnApp;
class PlayerInfo;
class SeedChooserScreen;
namespace Sexy { class Graphics; }

#define CHEATS_FULL_UNLOCK_INDEX        48           // PlayerInfo::mPurchases slot that marks a Full Unlock clone
#define CHEATS_FULL_UNLOCK_MARK         0x46554C4Cu  // "FULL"

// ---- Full Unlock ---------------------------------------------------------------------
bool                    Cheats_IsFullUnlockProfile(PlayerInfo* thePlayer);
bool                    Cheats_CanFullUnlock(LawnApp* theApp);
bool                    Cheats_ConfirmFullUnlock(LawnApp* theApp);
void                    Cheats_DoFullUnlock(LawnApp* theApp);
void                    Cheats_DrawFlexText(Sexy::Graphics* g, LawnApp* theApp, int theRightX, int theBaselineY);

// ---- More menu (main menu arrow, unlocked after Adventure) and Challenges --------------
enum CheatsChallenge
{
    CHALLENGE_NONE = 0,
    CHALLENGE_FRIENDLY_FIRE,   // your shots hit your own plants that are in the way
    CHALLENGE_AMBUSH,          // every wave attacks at once
    CHALLENGE_REBELLION,       // hypnotized plants instead of zombies; both sides have health
    CHALLENGE_SLEEP_DEPRIVED,  // every plant sleeps; only Coffee Beans wake them
    CHALLENGE_GIGA_GATHERING,  // every zombie has double health; v5.00: Football Zombies, Gargantuars and Imps are giga ones
    CHALLENGE_INFLATION,       // plants cost double
    CHALLENGE_GOOD_CHOICE,     // one attacker, one sun producer, one instant/support plant
    CHALLENGE_ENDANGERED,      // Puff-shrooms in column 6: lose if any of them dies
    CHALLENGE_MIRROR,          // every plant you plant sends a zombie worth the same
    CHALLENGE_SKY_CITY,        // defend the airship: only the deck can be planted on
    CHALLENGE_SKY_STORM,       // Extra Levels: a sky world, gChallenge.mExtraLevel picks which
    CHALLENGE_DINO_MARSH,      // PvZ 1.5: Danny's marsh map, dinosaurs help the zombies (DinoMarsh.cpp)
    CHALLENGE_GREAT_WALL,      // PvZ 1.5: the Great Wall Extra Levels (flat stone, pots everywhere), gChallenge.mExtraLevel picks which
    CHALLENGE_CUSTOM_MAP,
    CHALLENGE_HOLIDAY_BLIZZARD,
    CHALLENGE_HOLIDAY_PLANTOWEEN, // PvZ 1.5 (v2.27): holiday special, a fog conveyor-belt night (2-10 plus fog); played in October   // PvZ 1.5 (v2.22): holiday special, Dr. Zomboss (5-10) in a blizzard; unlocked by playing in December      // PvZ 1.5: a map from the Map Editor, played from the MAP PLAYER (CustomMaps.cpp)
    CHALLENGE_HOLIDAY_FOOD_FIGHT, // PvZ 1.5 (v2.31): holiday special, a Thanksgiving conveyor belt of pults and Squash (1-10, Danny's autumn lawn); played in November
    CHALLENGE_HOLIDAY_APRIL_FOOLS, // PvZ 1.5 (v2.63): holiday special, 1-9 where every Conehead wears 10 cones and every Buckethead 20 buckets; played in April
    CHALLENGE_BORDERLINE,      // PvZ 1.5 (v2.83): only column 1 can be planted, the rest of the lawn is road
    CHALLENGE_GLADIANTUAR,     // PvZ 1.5 (v2.84): the Giga-Gladiantuar boss fight (Gladiantuar.cpp); v2.85: on the BOSS FIGHTS page
    CHALLENGE_DOUBLE_TROUBLE,  // PvZ 1.5 (v2.85): Dr. Zomboss (5-10) and the Giga-Gladiantuar at once
    CHALLENGE_GARG_FEAST,      // PvZ 1.5 (v2.92): Gargantuar's Feast: time to prepare, then only Gargantuars, Giga-gargantuars and Gladiantuars
    CHALLENGE_FOOTBALL_MATCH,  // PvZ 1.5 (v2.99): Football Match: a day lawn (1-9) where only football zombies come (Football.cpp)
    CHALLENGE_FOURTH_OF_JULY,  // PvZ 1.5 (v3.02): 4th of July (v3.03: a holiday special, played in July): the pool conveyor level (3-10), regular zombies first, then the football zombies
    CHALLENGE_DEEP_SEA,        // PvZ 1.5 (v3.09): the Deep Sea: every lane is water (DeepSea.cpp); beating it opens DEEP SEA in Extra Levels
    CHALLENGE_CHESS,           // PvZ 1.5 (v3.18): Chess, plants against zombies on its own screen (Chess.cpp)
    CHALLENGE_FOOTBALL_MECH,   // PvZ 1.5 (v3.46): the Football Mech boss fight (BOSS FIGHTS page, FootballMech.cpp)
    CHALLENGE_FUSION_LAB,      // PvZ 1.5 (v3.88): Fusion Lab, basic plants fused into strong ones (Mini-games page 2, FusionLab.cpp)
    CHALLENGE_ZOMBIE_LAB,      // PvZ 1.5 (v3.92): the Zombie Lab, a lab map with Zombotany, Chrono and Jack in the Ball-oon zombies (ZombieLab.cpp)
    CHALLENGE_AUTO_PVZ,        // PvZ 1.5 (v4.13): AUTO, a plant AI against a zombie AI on 1-9 (AutoBattle.cpp)
    CHALLENGE_FOOTBALL_ATTACK, // PvZ 1.5 (v4.13): AUTO, a backward football team against a forward one, no plants (AutoBattle.cpp)
    CHALLENGE_VERSUS,          // PvZ 1.5 (v4.29): Versus, plants against zombies, two players or the computer (Versus.cpp)
    CHALLENGE_DAILY,           // PvZ 1.5 (v4.34): Daily Challenge and Random Run (Daily.cpp)
    CHALLENGE_FOREST,          // PvZ 1.5 (v4.36): the Forest Extra Levels (Forest.cpp), gChallenge.mExtraLevel picks which
    CHALLENGE_LIGHTS_OUT,      // PvZ 1.5 (v4.44): Forest 4 as a mini-game (Mini-games page 2, LightsOut.cpp)
    CHALLENGE_MOON,            // PvZ 1.5 (v4.49): the Moon Extra Levels and their blood moon (Moon.cpp), gChallenge.mExtraLevel picks which
    CHALLENGE_LONG_LAWN,       // PvZ 1.5 (v4.69): 19 Columns, a day lawn 19 columns long that scrolls (Mini-games page 2, LongLawn.cpp)
    CHALLENGE_LONG_ROWS,       // PvZ 1.5 (v4.73): 19 Rows (Mini-games page 3, LongLawn.cpp)
    CHALLENGE_LONG_BOTH,       // PvZ 1.5 (v4.73): 19 19 19!, 19 by 19 (Mini-games page 3, LongLawn.cpp)
    CHALLENGE_ALL_OUT,         // PvZ 1.5 (v4.81): All Out Attack, zombies from all four sides (Mini-games page 3, AllOut.cpp)
    CHALLENGE_THUNDERSTRIKE,   // PvZ 1.5 (v4.92): Thunderstrike, lightning strikes the plants (Mini-games page 3, Thunderstrike.cpp)
    CHALLENGE_ABANDONED_DAVE,  // PvZ 1.5 (v5.10): the Abandoned Dave world, the 7th Extra Levels tab (AbandonedDave.cpp)
    CHALLENGE_NOT_ZEN,         // PvZ 1.5 (v5.47): Not Very Zen Garden, your Zen Garden plants fight and you watch (Mini-games page 3, NotZen.cpp)
    NUM_CHALLENGES
};
bool                    Cheats_IsChallenge();
bool                    Cheats_IsGigaGathering(); // v5.00
bool                    Cheats_IsEndangered();    // v3.78
bool                    Cheats_IsGladiantuar();   // v2.84: the Giga-Gladiantuar boss fight
bool                    Cheats_IsFootballMech();   // v3.46: the Football Mech boss fight
bool                    Cheats_EntryOnlyPlaced(int theEntry);   // v3.89: never bought by the Zombotany Deluxe zombies
bool                    Cheats_IsDaily();          // v4.34: Daily Challenge / Random Run
void                    Cheats_StartDaily(class LawnApp* theApp, int theLevel);
void                    Cheats_QueueDaily(int theLevel);
bool                    Cheats_IsLongLawn();       // v4.69: the 19 Columns mini-game (v4.73: or one of the two below)
bool                    Cheats_LongLawnHasCols();  // v4.73: 19 Columns, 19 19 19!
bool                    Cheats_LongLawnHasRows();  // v4.73: 19 Rows, 19 19 19!
void                    Cheats_PickedLawnSize(int& theCols, int& theRows);   // v4.80: the size picked in Sandbox or for a custom map (rows 0 = the lawn's own)
void                    Cheats_SetLawnSize(Board* theBoard, int theCols, int theRows);   // v4.80: from the LAWN SIZE panel
bool                    Cheats_PanelOpen();        // v4.80: a Sandbox or Map Editor panel covers the lawn
void                    Cheats_StartLongLawn(class LawnApp* theApp, bool theCols, bool theRows);   // v4.69: from Mini-games page 2 (v4.73: and 3)
bool                    Cheats_IsAllOut();         // v4.81: the All Out Attack mini-game
void                    Cheats_StartAllOut(class LawnApp* theApp);      // v4.81: from Mini-games page 3
bool                    Cheats_IsThunderstrike();  // v4.92: the Thunderstrike mini-game
void                    Cheats_StartThunderstrike(class LawnApp* theApp);   // v4.92: from Mini-games page 3
bool                    Cheats_IsNotZen();         // v5.47: the Not Very Zen Garden mini-game
void                    Cheats_StartNotZen(class LawnApp* theApp);   // v5.47: from Mini-games page 3
bool                    Cheats_IsFusionLab();      // v3.88: the Fusion Lab mini-game
void                    Cheats_StartFusionLab(class LawnApp* theApp);   // v3.88: from Mini-games page 2
void                    Cheats_StartLightsOut(class LawnApp* theApp);   // v4.44: from Mini-games page 2
bool                    Cheats_IsDoubleTrouble(); // v2.85: Double Trouble (Dr. Zomboss and the Giga-Gladiantuar)
bool                    Cheats_IsFootballMatch(); // v2.99
bool                    Cheats_IsZombieLab();     // v3.92
bool                    Cheats_IsVersus();        // v4.29
void                    Cheats_QueueVersus();     // v4.29: starts a match from the next app update
bool                    Cheats_IsAutoPvz();       // v4.13: AUTO, Plants vs Zombies
bool                    Cheats_IsFootballAttack(); // v4.13: AUTO, Football Attack
bool                    Cheats_ClickSpeedButton(class Board* theBoard, int x, int y);   // v4.13: the SPEED button, for the AUTO levels
bool                    Cheats_IsLabMap();        // v3.95: the Sandbox / custom map Lab
bool                    Cheats_IsFourthOfJuly();  // v3.02
bool                    Cheats_ElectricCattailUnlocked(LawnApp* theApp);   // v3.24: beat Deep Sea 4
bool                    Cheats_ScyllaUnlocked(LawnApp* theApp);            // v3.67: beat Deep Dark Sea 5
bool                    Cheats_GigaCattailUnlocked(LawnApp* theApp);       // v3.28: beat Deep Sea 5
bool                    Cheats_MoonBathUnlocked(LawnApp* theApp);          // v3.56: beat Deep Dark Sea 1
bool                    Cheats_SeashooterUnlocked(LawnApp* theApp);        // v3.57: beat Deep Dark Sea 2
bool                    Cheats_BeeshooterUnlocked(LawnApp* theApp);        // v4.36: beat Forest 1
bool Cheats_ChardGuardUnlocked(LawnApp* theApp);    // v4.39: beat Forest 2
bool Cheats_BonkChoyUnlocked(LawnApp* theApp);      // v4.43: beat Forest 3
bool Cheats_MegaJalapenoUnlocked(LawnApp* theApp);  // v4.48: beat Forest 5
bool Cheats_BloomORangUnlocked(LawnApp* theApp);    // v4.51: v4.55: won in Zombie Lab Endless
bool Cheats_PultShroomUnlocked(LawnApp* theApp);    // v4.55: beat Moon 1
bool Cheats_MortarShroomUnlocked(LawnApp* theApp);  // v4.56: beat Moon 2
bool Cheats_LightningReedUnlocked(LawnApp* theApp);  // v4.62: beat Moon 4
bool Cheats_VoltShroomUnlocked(LawnApp* theApp);  // v4.63: beat Moon 5
bool Cheats_UnrootedShroomUnlocked(LawnApp* theApp);  // v4.65: beat Moon 6
bool Cheats_ZaptailUnlocked(LawnApp* theApp);  // v4.65: beat Moon 7
bool Cheats_CopperReedUnlocked(LawnApp* theApp);  // v5.11 (v5.19: won in Zombie Lab Endless)
bool Cheats_BlovepeaterUnlocked(LawnApp* theApp);  // v4.94: beat the Fusion Lab
bool Cheats_StarShroomUnlocked(LawnApp* theApp);   // v4.90: beat Moon 9
bool Cheats_BowlingBulbUnlocked(LawnApp* theApp);  // v4.66: beat Moon 8 (v4.68, Bubba; whoever won him on Moon 3 in v4.66 keeps him)
bool Cheats_MegaBowlingUnlocked(LawnApp* theApp);  // v4.68: bought in the shop
void Cheats_MegaBowlingBought(LawnApp* theApp);
bool Cheats_MortarZapperUnlocked(LawnApp* theApp);  // v4.93: bought in the shop
void Cheats_MortarZapperBought(LawnApp* theApp);
bool Cheats_FilaMintUnlocked(LawnApp* theApp);      // v5.56: bought in the shop
void Cheats_FilaMintBought(LawnApp* theApp);
bool Cheats_MoonBoss();                            // v4.68: Moon 10, the harder Dr. Zomboss
bool Cheats_MegaMagnetUnlocked(LawnApp* theApp);  // v4.63: bought in the shop
void Cheats_MegaMagnetBought(LawnApp* theApp);
int  Cheats_MoonLevelsBeaten(LawnApp* theApp);
int  Cheats_DaveLevelsBeaten(LawnApp* theApp);   // v5.88
bool Cheats_BirdFeederUnlocked(LawnApp* theApp);  // v4.62: won in Zombie Lab Endless
bool Cheats_BloodOrangeUnlocked(LawnApp* theApp);  // v4.60: beat Moon 3
bool Cheats_LumeShroomUnlocked(LawnApp* theApp);    // v4.46: beat Forest 4
bool                    Cheats_IsForestMap();      // v4.37: a Forest level, or the Sandbox / custom map Forest lawn
int                     Cheats_DaveLevel();        // v5.10: 1..10 on an Abandoned Dave level, else 0 (AbandonedDave.cpp)
int                     Cheats_MoonLevel();        // v4.49: 1..10 (v4.65) on a Moon level, else 0
bool                    Cheats_IsForest();         // v4.36: a Forest level
int                     Cheats_ForestLevel();      // v4.36: 1..5 on a Forest level, else 0
bool                    Cheats_ForestReplay4(LawnApp* theApp);   // v4.45: Forest 4 again after beating it (Bigfoot comes)
bool                    Cheats_MetalPotUnlocked(LawnApp* theApp);          // v3.62: beat Deep Dark Sea 3
bool                    Cheats_GlueLilyUnlocked(LawnApp* theApp);          // v3.62: beat Deep Dark Sea 4
bool                    Cheats_LeafMaskUnlocked(LawnApp* theApp);   // v3.20: beat Deep Sea 3; Scaredy-shrooms never hide
bool                    Cheats_IsDeepSea();       // v3.09: the Deep Sea challenge or one of its Extra Levels
bool                    Cheats_IsSeaMap();        // v3.14: the Sandbox / Map Editor Sea lawn
int                     Cheats_DeepSeaLevel();    // v3.09: 1..5 on a DEEP SEA Extra Level, else 0
bool                    Cheats_DeepDarkSea();     // v3.54: a Deep Dark Sea level (Cheats_DeepSeaLevel() is its level)
class Board;
bool                    Cheats_SecretKeyChar(Board* theBoard, char theChar);   // v3.54: DARK at the end of Deep Sea 4
class Board;
bool                    Cheats_BorderlineRoad(int theGridX, int theGridY);   // v2.83: a road square in Borderline (nothing can be planted)
void                    Cheats_DrawBorderlineRoad(Board* theBoard, Sexy::Graphics* g);   // v2.83: draws the road over the lawn
// PvZ 1.5 Great Wall (Extra Levels tab, opened from the Achievements screen's Chinese zombies)
int                     Cheats_GreatWallLevel();                       // 1..5 on a Great Wall level, else 0
bool                    Cheats_IsGreatWall();
bool                    Cheats_ApplejackUnlocked(LawnApp* theApp);
bool                    Cheats_EarthPadUnlocked(LawnApp* theApp);   // v3.10: beat Deep Sea 1
bool                    Cheats_WaterPotUnlocked(LawnApp* theApp);   // v3.15: beat Deep Sea 2
bool                    Cheats_BlizzardSurvival();                // v2.70: a Roof survival played from BLIZZARD SURVIVAL / ENDLESS
void                    Cheats_StartBlizzardSurvival(LawnApp* theApp, bool theEndless);   // v2.70: survival page 2
bool                    Cheats_BlizzardEndless();                 // v2.71: Blizzard Endless (not plain Roof endless)
const char*             Cheats_BlizzardSurvivalName();            // v2.71: "Blizzard Survival" / "Blizzard Endless", or nullptr
constexpr int           BLIZZARD_ENDLESS_RECORD = 90;             // v2.71: their own mChallengeRecords slots (game modes only use 0..71)
constexpr int           BLIZZARD_SURVIVAL_RECORD = 91;
constexpr int           LAST_STAND_ENDLESS_RECORD = 92;           // v2.73: best flags in Last Stand Endless
constexpr int           ZOMBOSS_ENDLESS_RECORD = 93;              // v2.73: most damage dealt in Zomboss Endless
void                    Cheats_StartLastStandEndless(LawnApp* theApp);
enum { LAST_STAND_POOL = 0, LAST_STAND_DAY, LAST_STAND_NIGHT, LAST_STAND_FOG, LAST_STAND_ROOF, LAST_STAND_BLIZZARD, NUM_LAST_STAND_BOARDS };   // v2.75
constexpr int           LAST_STAND_BOARD_RECORD = 94;             // v2.75: 94..98, wins of Last Stand Day..Blizzard
void                    Cheats_StartLastStandBoard(LawnApp* theApp, int theBoard);
int                     Cheats_LastStandBoard();                  // 0 unless playing a Last Stand from page 3
const char*             Cheats_LastStandBoardName(int theBoard);
bool                    Cheats_BlizzardWeatherBoard();
void                    Cheats_ClearModeVariants();               // v2.75: Blizzard / Endless / Last Stand board flags off            // Blizzard Survival / Endless or Last Stand: Blizzard
bool                    Cheats_LastStandEndless();
void                    Cheats_LastStandEndlessSaveScore(Board* theBoard);
void                    Cheats_StartZombossEndless(LawnApp* theApp);
bool                    Cheats_ZombossEndless();
uint32_t                Cheats_ZombossEndlessDamage();
void                    Cheats_ZombossEndlessNewGame();
bool                    Cheats_ZombossEndlessHit(Zombie* theBoss, int theHealthBefore);   // true: he rebuilt instead of dying
SeedType                Cheats_WinSeed(LawnApp* theApp);          // v2.67: the new plant this challenge level gives on its first win, or SEED_NONE
SeedType                Cheats_ModAwardSeed();                    // v2.67: the plant the AWARD_MOD_PLANT screen shows
void                    Cheats_ModAwardDone(LawnApp* theApp);     // v2.67: its button: back to the menu with the win message     // v2.64: won by beating April Fools (slot 78 bit 16384)
bool                    Cheats_CornucopiaUnlocked(LawnApp* theApp);    // v2.32: won by beating Food Fight (slot 78 bit 1024)
bool                    Cheats_GhostPepperUnlocked(LawnApp* theApp);   // v2.28: won by beating Plant-o-ween (slot 71 bit 31)
bool                    Cheats_IsPlantoween();
bool                    Cheats_IsAprilFools();                  // v2.76
bool                    Cheats_IsCustomMap();                   // v5.06: playing a custom map
class Reanimation;
void                    Cheats_UpdateAprilPull(Zombie* theZombie);   // v2.68
bool                    Cheats_SandboxDeluxePlanting();             // v3.08: the Sandbox PLANT menu's Deluxe planting
void                    Cheats_MakeRally(Zombie* theZombie);         // v2.94: a Flag Zombie becomes the Rally Zombie
void                    Cheats_RallyHypnotized(Zombie* theZombie);   // v2.94: plants on the free tiles of his column, no wave
void                    Cheats_RallyCall(Zombie* theZombie);         // v2.94: his huge wave of Basic, Conehead and Buckethead Zombies
bool                    Cheats_AprilMagnetTry(Plant* theMagnet, Zombie* theZombie);   // v2.68: true if the magnet only tugs at a bucket pile
void                    Cheats_DrawAprilStack(Zombie* theZombie, Reanimation* theBodyReanim, Graphics* g);   // v2.63
bool                    Cheats_IsFoodFight();    // v2.31: the Food Fight holiday special (Thanksgiving belt)   // v2.27: the Plant-o-ween holiday special (fog on a night lawn)
bool                    Cheats_GreatWallOpen(LawnApp* theApp);
void                    Cheats_TravelToGreatWall(LawnApp* theApp);     // the Achievements screen button
bool                    Cheats_DrawGreatWallBackdrop(Board* theBoard, Sexy::Graphics* g);
bool                    Cheats_IsSnowRoofMap();   // v2.36: the Snow Roof Sandbox map (or a custom map on it)
bool                    Cheats_DrawHolidayBackdrop(Board* theBoard, Sexy::Graphics* g);   // v2.22: the snowy night roof picture
void                    Cheats_GreatWallBossLook(Zombie* theBoss);     // the Ox-Demon King head on Dr. Zomboss
void                    Cheats_GreatWallBossDied(Board* theBoard);
void                    Cheats_SkinFlowerPot(Plant* thePlant);         // the Great Wall pot, on the wall or with the skin on
bool                    Cheats_PotSkinUnlocked(LawnApp* theApp);
bool                    Cheats_PotSkinOn(LawnApp* theApp);
void                    Cheats_TogglePotSkin(LawnApp* theApp);
int                     Cheats_PotSkinHint(LawnApp* theApp, bool theMark, int theHint);   // 1: look at the Flower Pot, 2: the arrow
bool                    Cheats_SnowPeaSkinUnlocked(LawnApp* theApp);   // v2.26: the ice Snow Pea (beat the Blizzard holiday special)
bool                    Cheats_SnowPeaSkinOn(LawnApp* theApp);
void                    Cheats_ToggleSnowPeaSkin(LawnApp* theApp);
int                     Cheats_SnowPeaSkinHint(LawnApp* theApp, bool theMark, int theHint);
bool                    Cheats_PultSkinUnlocked(LawnApp* theApp);      // v4.55: the Pult-shroom's color-changing skin
bool                    Cheats_PultSkinOn(LawnApp* theApp);
void                    Cheats_TogglePultSkin(LawnApp* theApp);
int                     Cheats_PultSkinHint(LawnApp* theApp, bool theMark, int theHint);
int                     Cheats_ChallengeLevel();                       // adventure level being played, or 0
bool                    Cheats_RestartChallenge(LawnApp* theApp, GameMode theGameMode);   // PreNewGame hook
bool                    Cheats_FinishChallenge(LawnApp* theApp);       // CheckForGameEnd hook
void                    Cheats_LeaveChallenge(LawnApp* theApp);
void                    Cheats_DecorateLevelName(std::string& theLevelName);
void                    Cheats_DrawMenuArrow(Sexy::Graphics* g, LawnApp* theApp);   // the old main menu's MORE / VERSUS / DAILY signs
struct MainMenuLook;
void                    Cheats_MenuLook(LawnApp* theApp, MainMenuLook& theLook);   // v5.29: MORE, DAILY and VERSUS on the main menu
bool                    Cheats_MoreMenuMainPage();   // the More menu is open on its first page
bool                    Cheats_MenuMouseDown(LawnApp* theApp, int x, int y);
void                    Cheats_CloseMoreMenu(LawnApp* theApp);
void                    Cheats_PlayMenuMusic(LawnApp* theApp);   // v5.29: the title music, or the More menu's own song while it is open
void                    Cheats_FocusMoreMenu(LawnApp* theApp);   // v2.48: after Crazy Dave's Street closes
bool                    Cheats_BlocksZombieSpawning();                 // sandbox and Rebellion
bool                    Cheats_ForceSleep(Plant* thePlant);            // Sleep Deprived: new plants fall asleep
bool                    Cheats_NoPlantFoodWakeUp();                    // Sleep Deprived: Plant Food doesn't wake plants
void                    Cheats_ProjectileLeftLawn(Projectile* theProjectile);   // Rebellion: shots that get through hurt the other side
void                    Cheats_LobLanded(Projectile* theProjectile, Zombie* theZombie);
void                    Cheats_OnZombieInit(Zombie* theZombie);        // Giga Gathering: double health (v5.00: and giga versions)
int                     Cheats_AdjustPlantCost(int theCost);           // Inflation: double cost
int                     Cheats_SeedBankSizeOverride(Board* theBoard);  // Good Choice: 3 slots (+1 for a pot/lily pad), else 0
bool                    Cheats_GoodChoiceBlocks(SeedChooserScreen* theChooser, SeedType theSeedType);
bool                    Cheats_SkipDavePicks();
bool                    Cheats_DavePicksOff(PlayerInfo* thePlayer);   // v3.50: Options > Cheats switch (slot 78 bit 24)
void                    Cheats_SetDavePicksOff(PlayerInfo* thePlayer, bool theOff);

// ---- Last loadout per Adventure level --------------------------------------------------
void                    Cheats_SaveLoadout(SeedChooserScreen* theChooser);
void                    Cheats_SetupLoadoutButton(SeedChooserScreen* theChooser);
bool                    Cheats_ApplyLoadout(SeedChooserScreen* theChooser);

// ---- Sandbox: app flow ---------------------------------------------------------------
bool                    Cheats_IsSandbox();
std::string             Cheats_SpawnNote();   // "HYPNOTIZED" / "BACKWARD" for the sandbox spawn arrows
void                    Cheats_RequestSandbox(LawnApp* theApp);
void                    Cheats_UpdateApp(LawnApp* theApp);
int                     Cheats_GameSpeed(LawnApp* theApp);   // PvZ 1.5 speed button: game updates per frame
void                    Cheats_LeaveSandbox(LawnApp* theApp);
void                    Cheats_EditorChangeLawn(LawnApp* theApp, int theDir);
bool                    Cheats_HotKey(Board* theBoard, Sexy::KeyCode theKey);   // PvZ 1.5: 1-0 seed slots, S shovel, F Plant Food

// ---- Sandbox: board ------------------------------------------------------------------
void                    Cheats_PickBackground(Board* theBoard);
void                    Cheats_UpdateBoard(Board* theBoard);
void                    Cheats_DrawBoard(Board* theBoard, Sexy::Graphics* g);
bool                    Cheats_BoardMouseDown(Board* theBoard, int x, int y, int theClickCount);
void                    Cheats_BoardMouseWheel(Board* theBoard, int theDelta);
bool                    Cheats_BoardKeyDown(Board* theBoard, Sexy::KeyCode theKey);

// ---- Sandbox: plants vs. plants ------------------------------------------------------
void                    Cheats_OnPlantAdded(Board* theBoard, Plant* thePlant);
bool                    Cheats_PlantColumn();
bool                    Cheats_IsSkyCity();
bool                    Cheats_IsDinoMarsh();
bool                    Cheats_IsMarshMap();      // PvZ 1.5: Dino Marsh, or Sandbox on the Marsh map
int                     Cheats_JurassicLevel();   // PvZ 1.5: 1.. on a Jurassic Marsh level, 0 on the Dino Marsh challenge or anything else
int                     Cheats_SkyNumWaves(int theNumWaves);
int                     Cheats_ExtraLevel();
void                    SkyCity_MakeCarrier(Zombie* theZombie);
void                    SkyCity_MakeDragon(Zombie* theZombie);
void                    SkyCity_MakeMechasaur(Zombie* theZombie);   // PvZ 1.5: the Jurassic Marsh 5 Zombot (Sandbox)
void                    SkyCity_DragonTakeDamage(Zombie* theZombie, int theDamage);
void                    SkyCity_DrawDragon(Zombie* theZombie, Sexy::Graphics* g);
void                    SkyCity_CarrierTakeDamage(Zombie* theZombie, int theDamage);
void                    SkyCity_DrawCarrier(Zombie* theZombie, Sexy::Graphics* g);
void                    SkyCity_DrawBossOverlay(Board* theBoard, Sexy::Graphics* g);
// PvZ 1.5: mPurchases slot remembering which air zombies you've met (they unlock in Sandbox)
constexpr int           PURCHASE_AIR_ZOMBIES_SEEN = 71;
constexpr int           AIR_SEEN_CLOAK = 1, AIR_SEEN_ATTACKER = 2, AIR_SEEN_CARRIER = 4, AIR_SEEN_DRAGON = 8;   // dragon: beat Sky 5
void                    SkyCity_MarkSeen(LawnApp* theApp, int theBit);
void                    SkyCity_MakeCloak(Zombie* theZombie);
void                    SkyCity_MakeAttacker(Zombie* theZombie);
bool                    Cheats_SkyShipActive(Board* theBoard);
void                    Cheats_SkyShotHitShip(Board* theBoard, int theDamage);
constexpr int           SKY_SHIP_HIT_X = 40 + 3 * 80 + 4;   // where zombies park and burn the ship (SkyCity.cpp: SKY_DECK_RIGHT + SKY_PARK_GAP)
constexpr int           SKY_IMP_SHOT_SHIP_DAMAGE = 15;
bool                    Cheats_SkyStorm();                              // Sky 5: rain storm
// PvZ 1.5 (v2.19): Sandbox weather, also saved in custom maps
enum { WEATHER_CLEAR, WEATHER_RAIN, WEATHER_STORM, WEATHER_SNOW, WEATHER_BLIZZARD, WEATHER_STORMY_NIGHT, WEATHER_LIGHTNING, NUM_WEATHERS };   // v2.20: Blizzard.cpp, Stormy Night; v5.02: Thunderstrike.cpp (add new ones at the end, maps save the number)
int                     Cheats_SandboxWeather();   // the Sandbox's (or the custom map being played's) weather
bool                    Cheats_WeatherRain();      // rain falling: rain/storm weather or Sky 5
bool                    Cheats_WeatherStorm();     // dark sky and thunder flashes
bool                    Cheats_SandboxFrozen();    // Shift+F6: everything on the Sandbox lawn stands still
bool                    Cheats_HoldsTile(int theTool);   // v5.81: this TILE_TOOL_* is on the mouse
void                    Cheats_DrawSnow(Board* theBoard, Sexy::Graphics* g);
bool                    Cheats_MushroomsAwake();                        // dark stormy sky: mushrooms don't sleep
void                    SkyCity_ResetStorm();
void                    SkyCity_UpdateStorm(Board* theBoard);
void                    SkyCity_DrawStorm(Board* theBoard, Sexy::Graphics* g);
bool                    Cheats_DragonDefeated();
void                    Cheats_SetDragonDefeated();
void                    Cheats_BossFightAward(Board* theBoard, Zombie* theZombie);   // v3.82
void                    Cheats_ResetChallengeBoard();
int                     Cheats_ExtraLevelsBeaten(LawnApp* theApp);
int                     Cheats_JurassicBeaten(LawnApp* theApp);                 // PvZ 1.5: Jurassic Marsh levels beaten (0-5)
bool                    Cheats_PrimalUnlocked(LawnApp* theApp, SeedType theSeedType);   // PvZ 1.5: won in Jurassic Marsh
void                    SkyCity_DrawAlmanacExtras(Sexy::Graphics* g, Zombie* theZombie, int theKind);   // 1 cloak, 2 imp attacker
void                    SkyCity_DrawAlmanacIcon(Sexy::Graphics* g, int theX, int theY, int theKind);                       // 1..5 while playing an Extra Level, else 0
int                     SkyCity_CloakDamage(Zombie* theZombie, int theDamage);   // returns the damage left over
bool                    SkyCity_MagnetCanSteal(Zombie* theZombie);
int                     Cheats_SkyZombiePoints(int thePoints);
int                     Cheats_SkyPlantingRule(Board* theBoard, int theGridX, int theGridY, SeedType theSeedType, bool theHasPot);  // -1 = no rule
bool                    Cheats_SkyZombieReachedShip(Board* theBoard, Zombie* theZombie);   // true = handled, the ship took the hit
void                    Cheats_SkyPickZombies(Board* theBoard);
bool                    SkyCity_DrawBackdrop(Board* theBoard, Sexy::Graphics* g);
bool                    SkyCity_HasJetpack(Zombie* theZombie);
bool                    SkyCity_IsFlaming(Zombie* theZombie);   // parked at the deck: its flamethrower hits the ship
void                    SkyCity_StopAtShip(Zombie* theZombie);
void                    SkyCity_OnZombieInit(Zombie* theZombie);
bool                    SkyCity_UpdateZombie(Zombie* theZombie);   // true = confused or falling, skip the normal update
bool                    SkyCity_StealJetpack(Zombie* theZombie);   // Magnet-shroom
bool                    Cheats_IsSkyMap();                         // Sky City, or the Sandbox Sky map
void                    SkyCity_DrawJetpack(Zombie* theZombie, Sexy::Graphics* g, float theX, float theY);
void                    SkyCity_DrawFlame(Zombie* theZombie, Sexy::Graphics* g, float theX, float theY);
void                    Cheats_MirrorPlant(Board* theBoard, SeedType theSeedType, SeedType theImitaterType, int theRow);   // Mirror challenge   // sandbox plant modifier: plant the whole column
bool                    Cheats_HasEnemyPlantTarget(Plant* thePlant, int theRow, PlantWeapon thePlantWeapon);
void                    Cheats_OnFire(Plant* thePlant, Projectile* theProjectile);
Plant*                  Cheats_ProjectileEnemyPlant(Projectile* theProjectile);
void                    Cheats_HitPlant(Projectile* theProjectile, Plant* thePlant);
bool                    Cheats_IsEnemyPlant(Plant* thePlant, bool theAttackerHypno);   // v5.63: on the other side, where plants fight plants
void                    Cheats_CobLanded(Projectile* theCob);          // v5.63: a cob blows up the other side's plants too
void                    Cheats_AfterSpecial(Plant* thePlant);
Plant*                  Cheats_ChomperEnemyPlant(Plant* theChomper);
Plant*                  Cheats_ShooterEnemyPlant(Plant* thePlant, int theRow);   // v4.62: an enemy plant in this shooter's reach, in that lane
bool                    Cheats_RebelTakesSun(Plant* thePlant, int theAmount);   // Rebellion: rebel sun plants fill the rebels' bank
bool                    Cheats_ShovelGridItem(Board* theBoard, int x, int y);

// v2.93: the Sandbox Zombies-tab entries (a ZombieType, or one of the mod's own zombies) for I, Zombie Endless Deluxe
#include <string>
#include <vector>
#include "../ConstEnums.h"
class Zombie;
int                     Cheats_FootballEntry(int theKind);                 // v3.01: the Sandbox entry of a Football.h FB_* kind
std::vector<int>        Cheats_DeluxeZombieEntries();                      // every zombie on the Sandbox Zombies tab except the bosses (and the Bungee)
bool                    Cheats_ZombieEntryLocked(LawnApp* theApp, int theEntry);
std::string             Cheats_ZombieEntryName(int theEntry);
void                    Cheats_DrawZombieEntryIcon(Sexy::Graphics* g, LawnApp* theApp, int theEntry, float x, float y, float theSize);
ZombieType              Cheats_ZombieEntryBaseType(int theEntry);
int                     Cheats_ZombieEntryCost(int theEntry);              // in brains
bool                    Cheats_EntryCanGoInRow(Board* theBoard, int theEntry, int theRow);   // v4.64: swimmers in the water, the rest on land
bool                    Cheats_FightsZombies(int theEntry);                // v4.57: can be brought to Versus' Zombies vs Zombies
int                     Cheats_VersusCost(int theEntry);                   // v4.32: in Versus brains, by how strong it is; 0 = not on this lawn
SeedType                Cheats_ZombieEntryVanillaSeed(int theEntry);       // its vanilla I, Zombie packet, or SEED_NONE
Zombie*                 Cheats_SpawnZombieEntry(Board* theBoard, int theEntry, int theRow, float thePosX);
