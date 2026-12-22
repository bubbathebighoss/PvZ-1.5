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
namespace Sexy { class Graphics; }

constexpr int   PURGATORY_RECORD = static_cast<int>(GameMode::GAMEMODE_CHALLENGE_ICE) - static_cast<int>(GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_1);
constexpr float PURGATORY_ENERGY_MAX = 1500.0f;

bool        Purgatory_Active();
void        Purgatory_SetMode(bool theOn);                 // ZombieLab_StartEndless / ClearEndless
bool        Purgatory_HolyPower();                         // v4.18: Holy Power bought, every god can be picked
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
