// PvZ 1.5 (v4.01, Bubba): The Gods. "a verison of lab endless without the zomboss and events, every 3 waves you unlock a
// random god". It is Zombie Lab Endless (ZombieLab_StartEndless with theGods) on the 4th ZOMBIE LAB page button: the lab
// picture, plant zombies, portals and energy, but no Dr. Zomboss and no events. Every 3 huge waves (every round, since a
// round is 3 huge waves) you get a random god you don't have yet, kept forever (Bubba: "Keep them forever"); it goes in
// the seed bank at once, and after that it is on the seed chooser's GODS page, which only shows in The Gods. It gets
// harder faster than Zombie Lab Endless: from the start once you own a god, else after the first 3 huge waves
// (Gods_HarderWaves). Every god: only 1 on the lawn at a time, and the Glove takes longer to recharge after moving one.
// Zombie Lab Endless itself (Bubba): every 3 huge waves a random Lab plant you don't have yet (kLabPlants: Fire Pea),
// kept forever and in the normal seed chooser after that.
//
// To add a god or Lab plant: a SeedType before SEED_SOLAR_PEA's spot rules (gods after the Lab plants, NUM_SEEDS_IN_CHOOSER
// after the last), a row in Plant.cpp's plant list, and a row in kGods / kLabPlants in Gods.cpp with a new unlock bit.
//
// Solar Pea (the first god, 500 sun): flies, and from the moment he is planted shoots a beam down his lane forever. It
// hits every zombie in the lane ahead of him and spreads from each one it hits to zombies near it in the lanes above and
// below, and on from those, with no end. It does more damage the more it spreads, and double past a Plantern in his lane.
// Now and then he lobs a sun ball (800 in a 3x3). Plant Food: he sits for a second pulling in the sun, then 8000 to every
// zombie, 5 random plants are deleted and 3 fire patches (3 tiles long) appear on empty tiles. A plant put on a fire
// patch puts it out: a normal plant is deleted, an ice plant is defrosted, a fire plant is boosted (Plant Food).
//
// v4.06 (Bubba): Pea Vine (Zombie Lab Endless plant), Holy Vine and Lunar-shroom (gods). These three have their own seed
// type (not a Primal-style plant). The vines are "flying" plants (Plant::IsFlying) that go on top of another plant like a
// Coffee Bean, can't be eaten and fall off when that plant is gone. Pea Vine shoots peas and makes peashooters in its 3x3
// shoot 1.5x as fast (not gods). Holy Vine hurts zombies in its 3x3 and boosts gods there (beam 1.5x, Lunar-shroom 1.5x).
// Lunar-shroom: lots of spores down her lane, a big Puff-shroom / Sea-shroom spore every 3 s, Plant Food a mini moon (2500 in
// a plus, craters on the empty tiles). With a Solar Pea on the lawn both work at half speed, and every 15 s they argue for
// 3 s and neither shoots.
#pragma once
#include "../ConstEnums.h"

class Board;
class Plant;
class LawnApp;
namespace Sexy { class Graphics; }

bool  Gods_Active();                                  // The Gods is being played
void  Gods_SetMode(bool theOn);                       // ZombieLab_StartEndless
bool  Gods_Owns(SeedType theSeedType);                // a god / Lab plant you've earned (LawnApp::HasSeedType)
bool  Gods_OwnsAnyGod();
bool  Gods_OwnsAll(bool theGods);                     // v5.88: every god, or every Zombie Lab Endless plant
void  Gods_FullUnlock(class PlayerInfo* thePlayer);
void Gods_KeepBloomORang(PlayerInfo* thePlayer);   // v4.55: she was won on Moon 1 in v4.51-4.54
void Gods_KeepAcidShroom(PlayerInfo* thePlayer);   // v5.20: he was won in Pot Fight in v5.09-5.18
int   Gods_NumGods();                                 // the seed chooser's GODS page
SeedType Gods_GodAt(int theIndex);
void  Gods_FirePeaShot(Plant* thePlant, class Projectile* theProjectile);   // Primal_OnFire
// v4.25 (Bubba): Rooted Pumpkin, a Zombie Lab Endless plant (bit 25). A Pumpkin (Primal-style, SEED_PUMPKINSHELL underneath)
// with a Tall-nut's 8000 health. The tide doesn't drown it or the plant inside (SandboxTiles ClearTileContents), and both
// can be planted on tide squares. A fire plant inside on a tide square gets wet (Plant::mWet) for as long as the tide is
// in, then GODS_WET_TICKS to heat up again: a wet Fire Pea shoots plain peas, a wet Torchwood does nothing, a wet
// Jalapeno waits to go off. Drawn as a tinted Pumpkin (no picture); wet plants are tinted blue.
bool  Gods_RootedPumpkinAt(Board* theBoard, int theCol, int theRow);
bool  Gods_IsWet(const Plant* thePlant);
void  Gods_WetUpdate(Plant* thePlant);              // Plant::Update
bool  Gods_IsGod(SeedType theSeedType);
bool  Gods_IsGodPlant(const Plant* thePlant);
void  Gods_Reset();                                   // Board::InitLevel (through ZombieLab_Reset)
void  Gods_HugeWave(Board* theBoard, int theTotalHugeWaves);   // ZombieLab's EndlessWave, instead of Zomboss and events
int   Gods_HarderWaves(Board* theBoard, int theAllWaves);      // the waves counted for zombie points / harder zombies
void  Gods_UpdateBoard(Board* theBoard);              // Cheats_UpdateBoard: sun balls, Plant Food, fire patches
void  Gods_LumosBeam(Plant* thePlant);               // v4.21: the Lumos Pea's beam down its lane (no jumps)
bool  Gods_UpdatePlant(Plant* thePlant);              // Plant::UpdateShooter: the beam (true = handled, no peas)
bool  Gods_PlantFood(Plant* thePlant);                // PlantFood_Apply (true = handled)
void  Gods_Planted(Plant* thePlant);                  // Board::AddPlant: fire patches
bool  Gods_RefusePlanting(Board* theBoard, SeedType theSeedType);   // Board::MouseDownWithPlant: only 1 of each god
const char* Gods_FirePeaArt(Plant* thePlant);   // v4.10: which Fire Pea picture to draw
bool  Gods_DrawPlant(Plant* thePlant, Sexy::Graphics* g, float theX, float theY);
void  Gods_DrawGround(Board* theBoard, Sexy::Graphics* g);   // fire patches, under the plants
void  Gods_Draw(Board* theBoard, Sexy::Graphics* g);         // beams, sun balls, the charge
int   Gods_GloveRecharge(const Plant* thePlant, int theNormal);   // ShovelTools: longer after moving a god
const char* Gods_Status(Board* theBoard);            // the line over the energy bar
bool  Gods_DrawLunarSpore(class Projectile* theProjectile, Sexy::Graphics* g);   // v4.06: Projectile::Draw, a big Lunar-shroom spore
