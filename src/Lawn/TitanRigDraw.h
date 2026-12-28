// PvZ 1.5 (v5.41): draws the moving titans (TitanRig.h) in the game. False if their picture isn't there: draw the old one then.
#pragma once

class Plant;
namespace Sexy { class Graphics; }

bool TitanRig_DrawTurret(Plant* thePlant, Sexy::Graphics* g, float theX, float theY, float theRise, float theSinceShot);
bool TitanRig_DrawMaw(Plant* thePlant, Sexy::Graphics* g, float theX, float theY, float theJaw, float theLean);
bool TitanRig_DrawBrood(Plant* thePlant, Sexy::Graphics* g, float theX, float theY, float theBurst);
bool TitanRig_DrawArmor(Plant* thePlant, Sexy::Graphics* g, float theX, float theY, float theOpen, float theSpark, int theStage, bool theFront);   // v5.58
bool TitanRig_DrawJicama(Plant* theMiddle, Sexy::Graphics* g, float theX, float theY, float theSize, float theHat);
