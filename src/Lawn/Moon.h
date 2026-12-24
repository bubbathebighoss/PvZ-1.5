// PvZ 1.5 (v4.49, Bubba): the Moon, a world in Extra Levels (`CHALLENGE_MOON`, levels 1-5, Cheats.cpp): the game's Moon
// roof at night (Flower Pots, the slope, Roof Cleaners). Its mechanic is the blood moon: it shows up mostly during huge
// waves, and for a few seconds every zombie has the Giga-Gladiantuar's roar on it: faster, stronger bites, a red glow
// (`Gladiantuar_SpeedScale`, so a Lume-shroom's light takes it away and hypnotized zombies don't get it).
#pragma once

class Board;
class Zombie;
namespace Sexy { class Graphics; }

void Moon_OnInitLevel(Board* theBoard);
void Moon_OnWave(Board* theBoard, int theWave);          // from Board::SpawnZombieWave: is a blood moon coming?
void Moon_UpdateBoard(Board* theBoard);
void Moon_Rise(Board* theBoard);                         // v4.64: one comes up now (Versus on the Moon lawn)
bool Moon_BloodMoonUp(const Board* theBoard);            // zombies on this board are fast and red right now
void Moon_DrawGround(Board* theBoard, Sexy::Graphics* g);   // the red light and the moon, behind plants and zombies
// v5.15: on Abandoned Dave 6 the big moon's light burns through the fog around it and turns the rest red
int  Moon_FogAt(const Board* theBoard, float x, float y, int theFog, float& theRed);
void Moon_ZombieDied(Zombie* theZombie);   // v4.55: counts for the Seeing Red achievement

// v4.68 (Bubba): Moon 10 is Dr. Zomboss, harder: more health, half again as fast, two zombies at a time (Moon ones too), more
// RVs, and the blood moon rises again and again
static constexpr int MOON_BOSS_HEALTH = 50000;   // he has 40000 in Adventure
void Moon_BossHurry(Zombie* theBoss);            // from Zombie::UpdateBoss
void Moon_BossSpawn(Zombie* theBoss);            // from Zombie::BossSpawnContact
