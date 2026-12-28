// PvZ 1.5 (v4.17, Bubba): Zombie Purgatory, the 6th ZOMBIE LAB page button. Zombie Lab Endless (the lab picture, plant
// zombies, the final-wave portals and the energy bar) where a round is 10 waves with 1 huge wave. The first round is
// normal; after each one an upgrade shop opens on the lawn before the seed chooser (Bubba: "you choose your plants every
// huge wave (after you buy)"). The shop is paid with Lab energy, and unspent energy carries over (the cap is
// PURGATORY_ENERGY_MAX here). No Dr. Zomboss, no events and no Lab plants.
// Upgrades (`kUpgrades`, add a row to add one; each once a shop):
//   BATTERY PACK (150, Bubba): +50 energy at the start of each of the next 4 rounds (packs stack).
//   MALLET (Bubba): the zombie kinds in the next round's waves are shown (the waves are picked early and kept); pick one
//     and none of it come next round. The price depends on the zombie (50 + 30 x its zombie value).
//   SUN STASH (100): +150 sun now.   MOWER REPAIR (120): every lost lawn mower comes back.
//   PLANT FOOD (100): +1 Plant Food.  CHEAP POWER (200): shields and lasers cost 150 energy for the next round.
//   HOLY POWER (500, v4.18, Bubba: "holy power that unlocks gods"): once a run; every god (owned or not) is on the seed
//     chooser's GODS page for the rest of the run (Gods_Owns, HasGodsPage, SeedNotAllowedToPick).
// Own name, save file (_zlpurgatory), best flags in the hidden Ice level's record slot. Prices are guesses.
#pragma once
#include "../ConstEnums.h"
#include <cstdint>

class Board;
class Zombie;
namespace Sexy { class Graphics; }

constexpr int   PURGATORY_RECORD = static_cast<int>(GameMode::GAMEMODE_CHALLENGE_ICE) - static_cast<int>(GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_1);
constexpr float PURGATORY_ENERGY_MAX = 1500.0f;

bool        Purgatory_Active();
void        Purgatory_SetMode(bool theOn);                 // ZombieLab_StartEndless / ClearEndless
void        Purgatory_NewRun();                            // v4.26: Board::InitLevel, nothing carries over from another run
int         Purgatory_HeadStart();
bool        Purgatory_FlyTrapSaves(Board* theBoard, Zombie* theZombie);   // v4.24: Board::ZombiesWon, true = saved
bool        Purgatory_BlocksSpawning();                    // v4.24: 10 s with no new zombies after a fly trap                         // v4.22: extra ticks before a round's first wave
bool        Purgatory_LawnButtons();                       // CRAZY DAVE or CHERRY BOMBER is on the lawn
bool        Purgatory_HolyPower();                         // v4.18: Holy Power bought, every god can be picked
bool        Purgatory_SelectedEnergy();                    // v4.27: the energy powers are picked (column shield / row laser), not 50/50
bool        Purgatory_CheapPower();                        // ZombieLab: shields and lasers cost 150
bool        Purgatory_OpenShop(Board* theBoard);           // Board::UpdateLevelEndSequence, at the end of a round
bool        Purgatory_ShopOpen(Board* theBoard);           // Board::Update stands still (opens it again in a continued game)
void        Purgatory_AfterWaves(Board* theBoard);         // Board::InitZombieWaves: the preview and the Mallet
bool        Purgatory_MouseDown(Board* theBoard, int x, int y, int theClickCount);
void        Purgatory_Draw(Board* theBoard, Sexy::Graphics* g);
const char* Purgatory_Status(Board* theBoard);             // a line over the energy bar
constexpr int PURGATORY_SAVE_INTS = 12;
void        Purgatory_GetSave(int32_t* theInts);           // the mid-level save: energy and upgrades
void        Purgatory_SetSave(const int32_t* theInts);
// v4.19 (Bubba): CAR KEYS (300, once a run) put a CRAZY DAVE button on the lawn (and in the upgrade shop). His shop
// can be opened any time and the game keeps going (Bubba: "make it not pause"). It sells a GOLDEN SUNFLOWER (200; up to
// 5 kept; worth 120 energy, +1 a second while the lawn plays, up to 1000; click one to sell it) and a GIFT BOX (150):
// 2 free plants on the lawn (30%), 3-5 zombies (25%; won in the upgrade shop they come with the next round), a free
// Mallet with a random budget of 30-400 that never costs energy and may afford nothing (25%; used on the rest of this
// round's waves, or the next round's in the upgrade shop), or a Golden Sunflower (20%). Prices are guesses.
// v4.20 (Bubba): MINESWEEPER (150, once a run, needs Car Keys to be any use) adds PLAY MINESWEEPER to Dave's shop: a
// 9x9 game with 10 mines, the first click always safe, right click flags; a win gives +150 sun and +100 energy; the next
// game opens 20 s of lawn time after one ends. The lawn keeps going. Numbers are guesses.
// v4.21 (Bubba): the Sandbox ITEMS tab has the shop for free: DAVE opens Crazy Dave's shop (no prices, sales and
// Minesweeper pay sun, gift Mallets become plants), SUN +150, MOWERS repairs them, PLANT FOOD +1.
enum { PURGATORY_SANDBOX_DAVE, PURGATORY_SANDBOX_SUN, PURGATORY_SANDBOX_MOWERS, PURGATORY_SANDBOX_PLANT_FOOD, PURGATORY_SANDBOX_FLY_TRAP, PURGATORY_SANDBOX_CHERRY, PURGATORY_SANDBOX_COUNT };   // v4.24: FLY_TRAP, v5.07: CHERRY
void        Purgatory_SandboxItem(Board* theBoard, int theItem);
void        Purgatory_DrawSandboxIcon(Sexy::Graphics* g, int theItem, float x, float y, float theScale);
void        Purgatory_Update(Board* theBoard);             // ZombieLab_Update: Golden Sunflowers grow, gift zombies come
// v4.24 (Bubba): PIGGY BANK (200, once a run): when a shop closes, the energy left grows 10% (up to +100). VENUS FLY
// TRAP (250, up to 3 kept): when a zombie would get into the house, he eats every zombie on the lawn and every plant in
// that lane, takes 200 energy (never below 0) and no zombies come for 10 s. Sandbox ITEMS: TRAP does it at once, free.
// v5.07 (Bubba): ULTRA CHERRY BOMBER (400, once a run): a button on the lawn calls him for 425 sun, once a round. He
// shoots 6 cherries (900 damage each, a Cherry Bomb's 3x3) where they hurt the most, and leaves. Sandbox ITEMS: CHERRY.
constexpr int PURGATORY_DAVE_SAVE_INTS = 10;
void        Purgatory_GetDaveSave(int32_t* theInts);
void        Purgatory_SetDaveSave(const int32_t* theInts);
