// PvZ 1.5 (v3.88, Bubba): the Fusion Lab mini-game. "You only get basic plants, and fusing them is the only way to get
// strong ones." A day lawn (Adventure 1-9's waves) with a fixed seed bank of 6 basic plants; planting a basic seed on a
// plant whose recipe matches fuses them into a stronger plant (kRecipes in FusionLab.cpp). Played as a mod challenge
// (CHALLENGE_FUSION_LAB) started from Mini-games page 2.
#pragma once

#include "../ConstEnums.h"
#include <vector>

class LawnApp;
class Board;
namespace Sexy { class Graphics; }

constexpr int FUSION_LAB_SEEDS = 6;

bool     FusionLab_Active();
void     FusionLab_SetPackets(Board* theBoard);   // the 6 basic packets, from Board::InitLevel
SeedType FusionLab_Result(SeedType theCursorSeed, Board* theBoard, int theGridX, int theGridY);   // SEED_NONE = no recipe
int      FusionLab_SunSpent(SeedType theSeed);   // v5.86: what the seeds that made this plant cost, for the Take glove
void     FusionLab_SeedsSpent(SeedType theSeed, std::vector<SeedType>& theSeeds);   // v5.87: and which seeds those were
bool     FusionLab_MouseDownWithPlant(Board* theBoard, int theGridX, int theGridY, SeedType theSeed);   // true = fused
bool     FusionLab_MouseDown(Board* theBoard, int x, int y);   // the RECIPES button and panel
void     FusionLab_Draw(Board* theBoard, Sexy::Graphics* g);
void     FusionLab_OnInitLevel(Board* theBoard);
