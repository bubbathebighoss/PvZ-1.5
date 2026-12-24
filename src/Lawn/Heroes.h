#pragma once
#include "HeroesData.h"
class Board; class Plant; class LawnApp;
namespace Sexy { class Graphics; }
bool Heroes_Is(SeedType seed);
const HeroDefinition* Heroes_Get(SeedType seed);
void Heroes_Init(Plant* plant);
void Heroes_Update(Plant* plant);
bool Heroes_DrawPlant(Plant* plant,Sexy::Graphics* graphics);
bool Heroes_DrawSeed(Sexy::Graphics* graphics,SeedType seed,float x,float y);
bool Heroes_DrawPacket(Sexy::Graphics* graphics,SeedType seed,float x,float y);
void Heroes_Died(Plant* plant,bool crushed=false);
void Heroes_Reset(Board* board);
void Heroes_UpdateBoard(Board* board);
void Heroes_DrawBoard(Board* board,Sexy::Graphics* graphics);
void Heroes_Play(LawnApp* app,const std::string& sound);
std::string Heroes_Description(SeedType seed);

void Heroes_ShutdownAudio();

void Heroes_BeginRound(Board* board);
bool Heroes_AbsorbDamage(Plant* plant);

void Heroes_AudioTick(LawnApp* app);
