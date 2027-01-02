/*
 * Copyright (C) 2026 Zhou Qiankang <wszqkzqk@qq.com>
 *
 * SPDX-License-Identifier: LGPL-3.0-or-later
 *
 * This file is part of PvZ-Portable.
 *
 * PvZ-Portable is free software: you can redistribute it and/or modify
 * it under the terms of the GNU Lesser General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * PvZ-Portable is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
 * GNU Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public License
 * along with PvZ-Portable. If not, see <https://www.gnu.org/licenses/>.
 */

#include "JackBalloon.h"   // PvZ 1.5 (v3.89)
#include "ArmorTitans.h"   // PvZ 1.5 (v5.58)
#include "ArmorPumpkin.h"   // PvZ 1.5 (v5.45)
#include "OddHats.h"
#include "CustomMaps.h"   // PvZ 1.5 (v2.69): custom map game modes
#include "Coin.h"
#include "Plant.h"
#include "AbandonedDave.h"   // PvZ 1.5 (v5.10)
#include "DebugPlants.h"
#include "KernelTitans.h"
#include "JuggerNut.h"
#include "MelonCannon.h"
#include "CabbageCannon.h"
#include "CobTitans.h"
#include "NutTitans.h"
#include "ShroomTitans.h"   // PvZ 1.5 (v5.40)
#include "BroodShroom.h"
#include "TankMaw.h"
#include "GatlingTurret.h"
#include "TitanChomper.h"   // PvZ 1.5 (v5.08)
#include "LongLawn.h"
#include "Versus.h"        // PvZ 1.5 (v4.64)
#include "VersusTeams.h"   // PvZ 1.5 (v4.57)
#include "Scarecrow.h"
#include "Forest.h"   // PvZ 1.5 (v4.36)
#include "ChardGuard.h"   // PvZ 1.5 (v4.39)
#include "BonkChoy.h"   // PvZ 1.5 (v4.43)
#include "LumeShroom.h"   // PvZ 1.5 (v4.46)
#include "AcidShroom.h"   // PvZ 1.5 (v5.09)
#include "GooShroom.h"    // PvZ 1.5 (v5.32)
#include "CousinPults.h"  // PvZ 1.5 (v5.35)
#include "Iceberg.h"      // PvZ 1.5 (v5.37)
#include "ElectricPea.h"       // PvZ 1.5 (v5.64)
#include "ElectricCurrant.h"   // PvZ 1.5 (v5.56)
#include "BloomORang.h"   // PvZ 1.5 (v4.51)
#include "BowlingBulb.h"  // PvZ 1.5 (v4.66)
#include "PultShroom.h"   // PvZ 1.5 (v4.55)
#include "MortarShroom.h"   // PvZ 1.5 (v4.56)
#include "BloodOrange.h"   // PvZ 1.5 (v4.60)
#include "LightningReed.h" // PvZ 1.5 (v4.62)
#include "CopperReed.h" // PvZ 1.5 (v5.11)
#include "BirdFeeder.h"
#include "PuffPack.h"   // PvZ 1.5 (v4.88)
#include "CocoonShroom.h"
#include "StarShroom.h"   // PvZ 1.5 (v4.87)
#include "MortarZapper.h" // PvZ 1.5 (v4.93)
#include "Blovepeater.h"  // PvZ 1.5 (v4.94)
#include "MegaMagnet.h"
#include "PhantomKnight.h"
#include "VoltShroom.h"
#include "MegaJalapeno.h"   // PvZ 1.5 (v4.48)
#include "LeafBlower.h"   // PvZ 1.5 (v4.40)
#include "Gods.h"   // PvZ 1.5 (v4.01)
#include "Chrono.h"   // PvZ 1.5 (v4.21)
#include "Hunter.h"   // PvZ 1.5 (v4.47)
#include "Gladiantuar.h"   // PvZ 1.5 (v2.92)
#include "IZombieDeluxe.h"   // PvZ 1.5 (v2.93)
#include "PlantFood.h"
#include "SandboxTiles.h"   // PvZ 1.5
#include "Blizzard.h"
#include "Board.h"
#include "Zombie.h"
#include "Cutscene.h"
#include "GridItem.h"
#include "ZenGarden.h"
#include "Challenge.h"
#include "Projectile.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "CursorObject.h"
#include "../GameConstants.h"
#include "System/PlayerInfo.h"
#include "System/ReanimationLawn.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpDebug.h"
#include "../PvzpLib/PvzpLog.h"
#include "../PvzpLib/Attachment.h"
#include "../PvzpLib/Reanimator.h"
#include "../PvzpLib/PvzpParticle.h"
#include "../PvzpLib/EffectSystem.h"
#include "../PvzpLib/PvzpStringFile.h"
#include "Widget/AchievementsScreen.h"
#include <algorithm>
#include <format>
#include "ModArt.h"
#include "MegaGatling.h"
#include "NotZen.h"   // PvZ 1.5 (v5.47)
#include "Primal.h"   // PvZ 1.5
#include "MegaDoom.h"
#include "SurvivalDeluxe.h"   // PvZ 1.5 (v3.08)
#include "DeepSea.h"   // PvZ 1.5 (v3.09)
#include "Football.h"  // PvZ 1.5 (v3.46)
#include "JackBalloon.h"  // PvZ 1.5 (v3.90)

extern const float MACADAMIA_SCALE = 0.55f;

// PvZ 1.5 Moon Bean: Bubba's crescent moon, sitting on the ground, glowing each time it pulses
bool MoonBean_DrawArt(Graphics* g, float theX, float theY, int theGlow)
{
	Image* aImage = ModArt_Get("moon_bean");
	if (aImage == nullptr)
		return false;
	float aLeft = theX + 40.0f - aImage->GetWidth() / 2.0f;
	float aTop = theY + 76.0f - aImage->GetHeight();
	ModArt_Draw(g, "moon_bean", aLeft, aTop);
	if (theGlow > 0)
	{
		Graphics aGlowG(*g);
		aGlowG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
		aGlowG.SetColorizeImages(true);
		aGlowG.SetColor(Color(255, 255, 200, std::min(255, theGlow * 12)));
		aGlowG.DrawImageF(aImage, aLeft, aTop);
	}
	return true;
}   // PvZ 1.5: Macadamia is a tiny Wall-nut (ReanimationLawn.cpp uses this too)

// PvZ 1.5 (v2.28) Ghost Pepper: Bubba's picture, floating and bobbing, a purple glow each time it haunts,
// shaking for the last 2 seconds before it blows. thePlant is null for the seed packet.
// PvZ 1.5 (v2.61): a plant picture drawn at the plant's own size: on Crazy Dave's Street a plant is shrunk
// to its tile (Plant::mStreetScale), so the picture has to shrink with it
static void PictureDraw(Graphics& g, Image* theImage, float theLeft, float theTop, float theScale)
{
    if (theScale == 1.0f)
        g.DrawImageF(theImage, theLeft, theTop);
    else
        g.DrawImage(theImage, static_cast<int>(theLeft * theScale), static_cast<int>(theTop * theScale),
            std::max(1, static_cast<int>(theImage->GetWidth() * theScale)), std::max(1, static_cast<int>(theImage->GetHeight() * theScale)));
}

// PvZ 1.5 (v3.21): Bubba's Leaf Mask, on its seed packet and while it's being put on a Scaredy-shroom
bool LeafMask_DrawArt(Graphics* g, float theX, float theY)
{
	Image* aImage = ModArt_Get("leaf_mask");
	if (aImage == nullptr)
		return false;
	float aScale = 0.6f;
	float aWidth = aImage->GetWidth() * aScale, aHeight = aImage->GetHeight() * aScale;
	return ModArt_DrawScaled(g, "leaf_mask", theX + 40.0f - aWidth / 2.0f, theY + 40.0f - aHeight / 2.0f, aScale);
}

bool GhostPepper_DrawArt(Plant* thePlant, Graphics* g, float theX, float theY)
{
	Image* aImage = ModArt_Get("ghost_pepper");
	if (aImage == nullptr)
		return false;
	float aBob = 0.0f, aShake = 0.0f;
	int aGlow = 0;
	if (thePlant != nullptr && thePlant->IsOnBoard() && thePlant->mBoard != nullptr)
	{
		int aCounter = thePlant->mBoard->mMainCounter + thePlant->mPlantCol * 23 + thePlant->mRow * 41;
		aBob = -10.0f + sinf(aCounter * 0.06f) * 4.0f;
		if (thePlant->mLaunchCounter < 200)
			aShake = static_cast<float>(Sexy::Rand(5) - 2);
		int aSinceHaunt = GHOST_PEPPER_HAUNT_TICKS - thePlant->mLaunchCounter % GHOST_PEPPER_HAUNT_TICKS;
		if (aSinceHaunt < 20 && thePlant->mLaunchCounter < GHOST_PEPPER_FUSE_TICKS - GHOST_PEPPER_HAUNT_TICKS)
			aGlow = 160 - aSinceHaunt * 8;
	}
	float aLeft = theX + 40.0f - aImage->GetWidth() / 2.0f + aShake;
	float aTop = theY + 80.0f - aImage->GetHeight() + aBob;

	Graphics aG(*g);
	aG.SetColorizeImages(true);
	if (thePlant != nullptr && thePlant->mSandboxHypno)
		aG.SetColor(Color(235, 120, 255, 225));   // hypnotized, like the reanim tint
	else
		aG.SetColor(Color(255, 255, 255, 225));   // a little see-through: it's a ghost
	PictureDraw(aG, aImage, aLeft, aTop, thePlant ? thePlant->mStreetScale : 1.0f);

	int aFlash = (thePlant != nullptr && thePlant->mHighlighted) ? 196 : aGlow;
	if (aFlash > 0)
	{
		Graphics aFlashG(*g);
		aFlashG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
		aFlashG.SetColorizeImages(true);
		aFlashG.SetColor(thePlant != nullptr && thePlant->mHighlighted ? Color(255, 255, 255, aFlash) : Color(170, 90, 255, aFlash));
		PictureDraw(aFlashG, aImage, aLeft, aTop, thePlant ? thePlant->mStreetScale : 1.0f);
	}
	return true;
}

// ---- PvZ 1.5 Skyshooter --------------------------------------------------------------
// He "flies" when he's planted somewhere nothing else could stand: open sky, water with no
// Lily Pad, or a roof with no Flower Pot. Then he bobs, has no shadow and a Blover spins him up.
static bool SkyshooterIsFlying(Plant* thePlant)
{
	if ((thePlant->mSeedType != SeedType::SEED_SKYSHOOTER && thePlant->mSeedType != SeedType::SEED_SPINAPPLE) ||
		thePlant->mBoard == nullptr || !thePlant->IsOnBoard())
		return false;
	Board* aBoard = thePlant->mBoard;
	int aCol = thePlant->mPlantCol, aRow = thePlant->mRow;
	if (aCol < 0 || aCol >= LawnCols() || aRow < 0 || aRow >= LawnRows())
		return false;
	if (Cheats_SkyPlantingRule(aBoard, aCol, aRow, SeedType::SEED_PEASHOOTER, false) != -1)
		return true;   // open sky
	Plant* aUnder = aBoard->GetTopPlantAt(aCol, aRow, PlantPriority::TOPPLANT_ONLY_UNDER_PLANT);
	if (aBoard->mGridSquareType[aCol][aRow] == GridSquareType::GRIDSQUARE_POOL)
		return aUnder == nullptr || aUnder->mSeedType != SeedType::SEED_LILYPAD;
	if (aBoard->StageHasRoof())
		return aUnder == nullptr || aUnder->mSeedType != SeedType::SEED_FLOWERPOT;
	return false;
}

static float SkyshooterBob(Plant* thePlant)
{
	if (!SkyshooterIsFlying(thePlant))
		return 0.0f;
	return -12.0f + sinf((thePlant->mBoard->mMainCounter + thePlant->mPlantCol * 23 + thePlant->mRow * 41) * 0.05f) * 3.0f;
}

// PvZ 1.5 Sky Pot: Bubba's two leaf wings on the sides of a Flower Pot, flapping
static const float SKY_POT_LEFT_X = -2.0f, SKY_POT_LEFT_Y = 53.0f;
static const float SKY_POT_RIGHT_X = 58.0f, SKY_POT_RIGHT_Y = 51.0f;

void SkyPot_DrawWings(Graphics* g, float theX, float theY, int theCounter)
{
	float aFlap = ((theCounter / 8) % 2 == 0) ? -1.5f : 1.0f;
	ModArt_Draw(g, "sky_pot_wing_left", theX + SKY_POT_LEFT_X, theY + SKY_POT_LEFT_Y + aFlap);
	ModArt_Draw(g, "sky_pot_wing_right", theX + SKY_POT_RIGHT_X, theY + SKY_POT_RIGHT_Y + aFlap);
}

void Spinapple_DrawStem(Graphics* g, float theX, float theY)
{
	int x = static_cast<int>(theX), y = static_cast<int>(theY);
	g->SetColor(Color(110, 70, 30));
	g->FillRect(x + 38, y + 2, 4, 12);    // stem
	g->SetColor(Color(70, 170, 50));
	g->FillRect(x + 42, y + 2, 12, 6);    // leaf
	g->FillRect(x + 44, y, 8, 2);
	g->SetColor(Color(40, 120, 30));
	g->FillRect(x + 42, y + 5, 10, 1);
}

// Bubba's art (userdata/pvz15_art). Where each piece sits on the Peashooter, in plant pixels.
static const float SKYSHOOTER_SCARF_X = 25.0f, SKYSHOOTER_SCARF_Y = 46.0f;
static const float SKYSHOOTER_STEM_X = 35.0f, SKYSHOOTER_STEM_Y = -4.0f;     // the propeller's stem, on his head
static const float SKYSHOOTER_PROP_X = 23.0f, SKYSHOOTER_PROP_Y = -19.0f;    // the spinning leaves, on top of the stem

void Skyshooter_DrawPropeller(Graphics* g, float theX, float theY, int theCounter)
{
	static const char* kFrames[3] = { "skyshooter_propeller_1", "skyshooter_propeller_2", "skyshooter_propeller_3" };
	ModArt_Draw(g, "skyshooter_propeller_stem", theX + SKYSHOOTER_STEM_X, theY + SKYSHOOTER_STEM_Y);
	ModArt_Draw(g, kFrames[(theCounter / 4) % 3], theX + SKYSHOOTER_PROP_X, theY + SKYSHOOTER_PROP_Y);
}

void Skyshooter_DrawPropeller(Graphics* g, float theX, float theY, int theCounter);

// Bubba's Spinapple: happy, then worried once it's half eaten. Flying, it wears the Skyshooter's
// propeller. Returns false if the art is missing.
bool Spinapple_DrawArt(Graphics* g, float theX, float theY, int theCounter, bool theHurt, bool theFlying)
{
	Image* aImage = ModArt_Get(theHurt ? "spinapple_hurt" : "spinapple");
	if (aImage == nullptr)
		aImage = ModArt_Get("spinapple");
	if (aImage == nullptr)
		return false;
	float aLeft = theX + 40.0f - aImage->GetWidth() / 2.0f;
	float aTop = theY + 76.0f - aImage->GetHeight();
	ModArt_Draw(g, theHurt ? "spinapple_hurt" : "spinapple", aLeft, aTop);
	if (theFlying)
		Skyshooter_DrawPropeller(g, theX, aTop - 4.0f, theCounter);   // same propeller, on top of the apple
	return true;
}

// Bubba's Hurrikale: a kale head with a ring of leaves spinning behind it like a Blover's,
// fast while it blows. Returns false if the art is missing.
static const int HURRIKALE_LEAVES = 6;
static const float HURRIKALE_LEAF_BASE_X = 3.0f, HURRIKALE_LEAF_BASE_Y = 23.0f;   // the leaf's stem end, in the leaf picture
static const float HURRIKALE_LEAF_ANGLE = 0.695f;   // the leaf picture points up and right, about 40 degrees
static const float HURRIKALE_LEAF_RADIUS = 14.0f;   // how far out from the middle each leaf starts

bool Hurrikale_DrawArt(Graphics* g, float theX, float theY, int theCounter, bool theBlowing)
{
	Image* aHead = ModArt_Get("hurrikale_head");
	Image* aLeaf = ModArt_Get("hurrikale_spin_leaf");
	if (aHead == nullptr || aLeaf == nullptr)
		return false;
	bool aColorize = g->GetColorizeImages();
	g->SetColorizeImages(false);
	float aHubX = theX + 12.0f + aHead->GetWidth() / 2.0f;
	float aHubY = theY + 3.0f + aHead->GetHeight() / 2.0f;
	float aSpin = theCounter * (theBlowing ? 0.35f : 0.04f);
	// where the leaf goes before it's turned: its stem end sits a little way out along its own direction
	float aLeafX = aHubX + HURRIKALE_LEAF_RADIUS * cosf(HURRIKALE_LEAF_ANGLE) - HURRIKALE_LEAF_BASE_X;
	float aLeafY = aHubY - HURRIKALE_LEAF_RADIUS * sinf(HURRIKALE_LEAF_ANGLE) - HURRIKALE_LEAF_BASE_Y;
	for (int i = 0; i < HURRIKALE_LEAVES; i++)
	{
		double aRot = aSpin + i * (2.0 * 3.14159265 / HURRIKALE_LEAVES);
		g->DrawImageRotatedF(aLeaf, aLeafX, aLeafY, aRot, aHubX - aLeafX, aHubY - aLeafY);
	}
	int aHeadX = static_cast<int>(theX) + 12, aHeadY = static_cast<int>(theY) + 3;
	if (theBlowing)
		aHeadX += (theCounter / 2) % 2 == 0 ? -1 : 1;   // shaking while it blows
	else
		aHeadY += static_cast<int>(sinf(theCounter * 0.08f) * 1.5f);   // gentle bob
	g->DrawImage(aHead, aHeadX, aHeadY);
	g->SetColorizeImages(aColorize);
	return true;
}

void Skyshooter_DrawScarf(Graphics* g, float theX, float theY, int theCounter)
{
	if (ModArt_Draw(g, "skyshooter_scarf", theX + SKYSHOOTER_SCARF_X, theY + SKYSHOOTER_SCARF_Y))
		return;
	int x = static_cast<int>(theX), y = static_cast<int>(theY);
	int aFlap = static_cast<int>(sinf(theCounter * 0.15f) * 2.0f);
	g->SetColor(Color(200, 30, 40));
	g->FillRect(x + 26, y + 49, 24, 7);                      // wrapped round the neck
	g->FillRect(x + 12, y + 51 + aFlap, 16, 5);              // the tail streaming out behind
	g->FillRect(x + 6, y + 54 + aFlap * 2, 9, 5);
	g->SetColor(Color(255, 235, 235));
	g->FillRect(x + 32, y + 49, 3, 7);                       // stripes
	g->FillRect(x + 41, y + 49, 3, 7);
	g->FillRect(x + 18, y + 51 + aFlap, 3, 5);
	g->SetColor(Color(120, 10, 20));
	g->FillRect(x + 26, y + 55, 24, 1);
}

constinit const PlantDefinition gPlantDefs[SeedType::NUM_SEED_TYPES] = {
	{ .mSeedType = SeedType::SEED_PEASHOOTER,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 100, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "PEASHOOTER" },
	{ .mSeedType = SeedType::SEED_SUNFLOWER,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_SUNFLOWER,     .mPacketIndex = 1,  .mSeedCost = 50,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 2500, .mPlantName = "SUNFLOWER" },
	{ .mSeedType = SeedType::SEED_CHERRYBOMB,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_CHERRYBOMB,    .mPacketIndex = 3,  .mSeedCost = 150, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "CHERRY_BOMB" },
	{ .mSeedType = SeedType::SEED_WALLNUT,           .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_WALLNUT,       .mPacketIndex = 2,  .mSeedCost = 50,  .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "WALL_NUT" },
	{ .mSeedType = SeedType::SEED_POTATOMINE,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_POTATOMINE,    .mPacketIndex = 37, .mSeedCost = 25,  .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "POTATO_MINE" },
	{ .mSeedType = SeedType::SEED_SNOWPEA,           .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_SNOWPEA,       .mPacketIndex = 4,  .mSeedCost = 175, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "SNOW_PEA" },
	{ .mSeedType = SeedType::SEED_CHOMPER,           .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_CHOMPER,       .mPacketIndex = 31, .mSeedCost = 150, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "CHOMPER" },
	{ .mSeedType = SeedType::SEED_REPEATER,          .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_REPEATER,      .mPacketIndex = 5,  .mSeedCost = 200, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "REPEATER" },
	{ .mSeedType = SeedType::SEED_PUFFSHROOM,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PUFFSHROOM,    .mPacketIndex = 6,  .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "PUFF_SHROOM" },
	{ .mSeedType = SeedType::SEED_SUNSHROOM,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_SUNSHROOM,     .mPacketIndex = 7,  .mSeedCost = 25,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 2500, .mPlantName = "SUN_SHROOM" },
	{ .mSeedType = SeedType::SEED_FUMESHROOM,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_FUMESHROOM,    .mPacketIndex = 9,  .mSeedCost = 75,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "FUME_SHROOM" },
	{ .mSeedType = SeedType::SEED_GRAVEBUSTER,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_GRAVE_BUSTER,  .mPacketIndex = 40, .mSeedCost = 75,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "GRAVE_BUSTER" },
	{ .mSeedType = SeedType::SEED_HYPNOSHROOM,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_HYPNOSHROOM,   .mPacketIndex = 10, .mSeedCost = 75,  .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "HYPNO_SHROOM" },
	{ .mSeedType = SeedType::SEED_SCAREDYSHROOM,     .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_SCRAREYSHROOM, .mPacketIndex = 33, .mSeedCost = 25,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "SCAREDY_SHROOM" },
	{ .mSeedType = SeedType::SEED_ICESHROOM,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_ICESHROOM,     .mPacketIndex = 36, .mSeedCost = 75,  .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "ICE_SHROOM" },
	{ .mSeedType = SeedType::SEED_DOOMSHROOM,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_DOOMSHROOM,    .mPacketIndex = 20, .mSeedCost = 125, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "DOOM_SHROOM" },
	{ .mSeedType = SeedType::SEED_LILYPAD,           .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_LILYPAD,       .mPacketIndex = 19, .mSeedCost = 25,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "LILY_PAD" },
	{ .mSeedType = SeedType::SEED_SQUASH,            .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_SQUASH,        .mPacketIndex = 21, .mSeedCost = 50,  .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "SQUASH" },
	{ .mSeedType = SeedType::SEED_THREEPEATER,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_THREEPEATER,   .mPacketIndex = 12, .mSeedCost = 325, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "THREEPEATER" },
	{ .mSeedType = SeedType::SEED_TANGLEKELP,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_TANGLEKELP,    .mPacketIndex = 17, .mSeedCost = 25,  .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "TANGLE_KELP" },
	{ .mSeedType = SeedType::SEED_JALAPENO,          .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_JALAPENO,      .mPacketIndex = 11, .mSeedCost = 125, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "JALAPENO" },
	{ .mSeedType = SeedType::SEED_SPIKEWEED,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_SPIKEWEED,     .mPacketIndex = 22, .mSeedCost = 100, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "SPIKEWEED" },
	{ .mSeedType = SeedType::SEED_TORCHWOOD,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_TORCHWOOD,     .mPacketIndex = 29, .mSeedCost = 175, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "TORCHWOOD" },
	{ .mSeedType = SeedType::SEED_TALLNUT,           .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_TALLNUT,       .mPacketIndex = 28, .mSeedCost = 125, .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "TALL_NUT" },
	{ .mSeedType = SeedType::SEED_SEASHROOM,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_SEASHROOM,     .mPacketIndex = 39, .mSeedCost = 0,   .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "SEA_SHROOM" },
	{ .mSeedType = SeedType::SEED_PLANTERN,          .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PLANTERN,      .mPacketIndex = 38, .mSeedCost = 25,  .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 2500, .mPlantName = "PLANTERN" },
	{ .mSeedType = SeedType::SEED_CACTUS,            .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_CACTUS,        .mPacketIndex = 15, .mSeedCost = 125, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "CACTUS" },
	{ .mSeedType = SeedType::SEED_BLOVER,            .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_BLOVER,        .mPacketIndex = 18, .mSeedCost = 100, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "BLOVER" },
	{ .mSeedType = SeedType::SEED_SPLITPEA,          .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_SPLITPEA,      .mPacketIndex = 32, .mSeedCost = 125, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "SPLIT_PEA" },
	{ .mSeedType = SeedType::SEED_STARFRUIT,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_STARFRUIT,     .mPacketIndex = 30, .mSeedCost = 125, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "STARFRUIT" },
	{ .mSeedType = SeedType::SEED_PUMPKINSHELL,      .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PUMPKIN,       .mPacketIndex = 25, .mSeedCost = 125, .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "PUMPKIN" },
	{ .mSeedType = SeedType::SEED_MAGNETSHROOM,      .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_MAGNETSHROOM,  .mPacketIndex = 35, .mSeedCost = 100, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "MAGNET_SHROOM" },
	{ .mSeedType = SeedType::SEED_CABBAGEPULT,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_CABBAGEPULT,   .mPacketIndex = 13, .mSeedCost = 100, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 300,  .mPlantName = "CABBAGE_PULT" },
	{ .mSeedType = SeedType::SEED_FLOWERPOT,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_FLOWER_POT,    .mPacketIndex = 33, .mSeedCost = 25,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "FLOWER_POT" },
	{ .mSeedType = SeedType::SEED_KERNELPULT,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_KERNELPULT,    .mPacketIndex = 13, .mSeedCost = 100, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 300,  .mPlantName = "KERNEL_PULT" },
	{ .mSeedType = SeedType::SEED_INSTANT_COFFEE,    .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COFFEEBEAN,    .mPacketIndex = 33, .mSeedCost = 75,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "COFFEE_BEAN" },
	{ .mSeedType = SeedType::SEED_GARLIC,            .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_GARLIC,        .mPacketIndex = 8,  .mSeedCost = 50,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "GARLIC" },
	{ .mSeedType = SeedType::SEED_UMBRELLA,          .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_UMBRELLALEAF,  .mPacketIndex = 23, .mSeedCost = 100, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "UMBRELLA_LEAF" },
	{ .mSeedType = SeedType::SEED_MARIGOLD,          .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_MARIGOLD,      .mPacketIndex = 24, .mSeedCost = 50,  .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 2500, .mPlantName = "MARIGOLD" },
	{ .mSeedType = SeedType::SEED_MELONPULT,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_MELONPULT,     .mPacketIndex = 14, .mSeedCost = 300, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 300,  .mPlantName = "MELON_PULT" },
	{ .mSeedType = SeedType::SEED_GATLINGPEA,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_GATLINGPEA,    .mPacketIndex = 5,  .mSeedCost = 250, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "GATLING_PEA" },
	{ .mSeedType = SeedType::SEED_TWINSUNFLOWER,     .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_TWIN_SUNFLOWER,.mPacketIndex = 1,  .mSeedCost = 150, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 2500, .mPlantName = "TWIN_SUNFLOWER" },
	{ .mSeedType = SeedType::SEED_GLOOMSHROOM,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_GLOOMSHROOM,   .mPacketIndex = 27, .mSeedCost = 150, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 200,  .mPlantName = "GLOOM_SHROOM" },
	{ .mSeedType = SeedType::SEED_CATTAIL,           .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_CATTAIL,       .mPacketIndex = 27, .mSeedCost = 225, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "CATTAIL" },
	{ .mSeedType = SeedType::SEED_WINTERMELON,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_WINTER_MELON,  .mPacketIndex = 27, .mSeedCost = 200, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 300,  .mPlantName = "WINTER_MELON" },
	{ .mSeedType = SeedType::SEED_GOLD_MAGNET,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_GOLD_MAGNET,   .mPacketIndex = 27, .mSeedCost = 50,  .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "GOLD_MAGNET" },
	{ .mSeedType = SeedType::SEED_SPIKEROCK,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_SPIKEROCK,     .mPacketIndex = 27, .mSeedCost = 125, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "SPIKEROCK" },
	{ .mSeedType = SeedType::SEED_COBCANNON,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 16, .mSeedCost = 500, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 600,  .mPlantName = "COB_CANNON" },
	{ .mSeedType = SeedType::SEED_IMITATER,          .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_IMITATER,      .mPacketIndex = 33, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "IMITATER" },
	{ .mSeedType = SeedType::SEED_COLDSLAW_PULT,   .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_CABBAGEPULT,   .mPacketIndex = 13, .mSeedCost = 150, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 300,  .mPlantName = "COLDSLAW_PULT" },
#define PVZ15_MINT_DEF(SEED, NAME) \
	{ .mSeedType = SEED, .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_ZENGARDEN_SPROUT, .mPacketIndex = 33, .mSeedCost = 0, .mRefreshTime = 5000, .mSubClass = PlantSubClass::SUBCLASS_NORMAL, .mLaunchRate = 0, .mPlantName = NAME },
	PVZ15_MINT_DEF(SeedType::SEED_MINT_APPEASE,   "MINT_APPEASE")
	PVZ15_MINT_DEF(SeedType::SEED_MINT_ENLIGHTEN, "MINT_ENLIGHTEN")
	PVZ15_MINT_DEF(SeedType::SEED_MINT_BOMBARD,   "MINT_BOMBARD")
	PVZ15_MINT_DEF(SeedType::SEED_MINT_REINFORCE, "MINT_REINFORCE")
	PVZ15_MINT_DEF(SeedType::SEED_MINT_WINTER,    "MINT_WINTER")
	PVZ15_MINT_DEF(SeedType::SEED_MINT_ENFORCE,   "MINT_ENFORCE")
	PVZ15_MINT_DEF(SeedType::SEED_MINT_AIL,       "MINT_AIL")
	PVZ15_MINT_DEF(SeedType::SEED_MINT_CONTAIN,   "MINT_CONTAIN")
	PVZ15_MINT_DEF(SeedType::SEED_MINT_ENCHANT,   "MINT_ENCHANT")
	PVZ15_MINT_DEF(SeedType::SEED_MINT_SPEAR,     "MINT_SPEAR")
	PVZ15_MINT_DEF(SeedType::SEED_MINT_PEPPER,    "MINT_PEPPER")
	PVZ15_MINT_DEF(SeedType::SEED_MINT_ARMA,      "MINT_ARMA")
#undef PVZ15_MINT_DEF
	{ .mSeedType = SeedType::SEED_MACADAMIA,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_WALLNUT,       .mPacketIndex = 2,  .mSeedCost = 50,  .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "MACADAMIA" },
	{ .mSeedType = SeedType::SEED_HURRIKALE,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_BLOVER,        .mPacketIndex = 18, .mSeedCost = 100, .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "HURRIKALE" },
	{ .mSeedType = SeedType::SEED_SKYSHOOTER,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 150, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 75,   .mPlantName = "SKYSHOOTER" },
	{ .mSeedType = SeedType::SEED_SPINAPPLE,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_WALLNUT,       .mPacketIndex = 2,  .mSeedCost = 150,  .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "SPINAPPLE" },
	{ .mSeedType = SeedType::SEED_MOON_BEAN,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_SUNFLOWER,     .mPacketIndex = 1,  .mSeedCost = 25,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "MOON_BEAN" },
	{ .mSeedType = SeedType::SEED_SKY_POT,           .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_FLOWER_POT,    .mPacketIndex = 33, .mSeedCost = 25,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "SKY_POT" },
	{ .mSeedType = SeedType::SEED_MEGA_GATLING,      .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_GATLINGPEA,    .mPacketIndex = 5,  .mSeedCost = 250, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "MEGA_GATLING" },
	{ .mSeedType = SeedType::SEED_MEGA_DOOM,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_DOOMSHROOM,    .mPacketIndex = 20, .mSeedCost = 250, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "MEGA_DOOM" },   // PvZ 1.5
	{ .mSeedType = SeedType::SEED_MEGA_THREEPEATER,  .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_THREEPEATER,   .mPacketIndex = 12, .mSeedCost = 325, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "MEGA_THREEPEATER" },   // PvZ 1.5
	{ .mSeedType = SeedType::SEED_PRIMAL_SUNFLOWER,  .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_SUNFLOWER,     .mPacketIndex = 1,  .mSeedCost = 100, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 2500, .mPlantName = "PRIMAL_SUNFLOWER" },   // PvZ 1.5
	{ .mSeedType = SeedType::SEED_PRIMAL_PEASHOOTER, .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 175, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "PRIMAL_PEASHOOTER" },   // PvZ 1.5
	{ .mSeedType = SeedType::SEED_PRIMAL_POTATOMINE, .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_POTATOMINE,    .mPacketIndex = 37, .mSeedCost = 75,  .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "PRIMAL_POTATO_MINE" },   // PvZ 1.5
	{ .mSeedType = SeedType::SEED_PERFUME_SHROOM,    .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_HYPNOSHROOM,   .mPacketIndex = 10, .mSeedCost = 150, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "PERFUME_SHROOM" },   // PvZ 1.5
	{ .mSeedType = SeedType::SEED_MEGA_CHOMPER,      .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_CHOMPER,       .mPacketIndex = 31, .mSeedCost = 250, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "MEGA_CHOMPER" },   // PvZ 1.5
	{ .mSeedType = SeedType::SEED_GHOST_PEPPER,      .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_JALAPENO,      .mPacketIndex = 11, .mSeedCost = 75,  .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "GHOST_PEPPER" },   // PvZ 1.5 (v2.28)
	{ .mSeedType = SeedType::SEED_CORNUCOPIA_PULT,   .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_CABBAGEPULT,   .mPacketIndex = 13, .mSeedCost = 300, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 300,  .mPlantName = "CORNUCOPIA_PULT" },   // PvZ 1.5 (v2.32)
	{ .mSeedType = SeedType::SEED_APPLEJACK_SHOOTER, .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 999, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "APPLEJACK_SHOOTER" },   // PvZ 1.5 (v2.64)
	{ .mSeedType = SeedType::SEED_EARTH_PAD,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_LILYPAD,       .mPacketIndex = 19, .mSeedCost = 25,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "EARTH_PAD" },   // PvZ 1.5 (v3.10)
	{ .mSeedType = SeedType::SEED_WATER_POT,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_FLOWER_POT,    .mPacketIndex = 33, .mSeedCost = 25,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "WATER_POT" },   // PvZ 1.5 (v3.15)
	{ .mSeedType = SeedType::SEED_LEAF_MASK,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COFFEEBEAN,    .mPacketIndex = 33, .mSeedCost = 50,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "LEAF_MASK" },   // PvZ 1.5 (v3.21)
	{ .mSeedType = SeedType::SEED_ELECTRIC_CATTAIL,  .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_CATTAIL,       .mPacketIndex = 27, .mSeedCost = 250, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "ELECTRIC_CATTAIL" },   // PvZ 1.5 (v3.24)
	{ .mSeedType = SeedType::SEED_GIGA_CATTAIL,      .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_CATTAIL,       .mPacketIndex = 27, .mSeedCost = 400, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "GIGA_CATTAIL" },   // PvZ 1.5 (v3.28)
	{ .mSeedType = SeedType::SEED_MOON_BATH_SHROOM,  .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_SUNSHROOM,     .mPacketIndex = 7,  .mSeedCost = 75,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 2500, .mPlantName = "MOON_BATH_SHROOM" },   // PvZ 1.5 (v3.56)
	{ .mSeedType = SeedType::SEED_SEASHOOTER,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 125, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "SEASHOOTER" },   // PvZ 1.5 (v3.57)
	{ .mSeedType = SeedType::SEED_METAL_POT,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_FLOWER_POT,    .mPacketIndex = 33, .mSeedCost = 50,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "METAL_POT" },   // PvZ 1.5 (v3.62)
	{ .mSeedType = SeedType::SEED_GLUE_LILY,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_LILYPAD,       .mPacketIndex = 19, .mSeedCost = 50,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "GLUE_LILY" },   // PvZ 1.5 (v3.62)
	{ .mSeedType = SeedType::SEED_SCYLLA,            .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_CATTAIL,       .mPacketIndex = 27, .mSeedCost = 775, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 12,   .mPlantName = "SCYLLA_LEVIATHAN" },   // PvZ 1.5 (v3.67; v3.83: 775, Bubba "5 less")
	{ .mSeedType = SeedType::SEED_FIRE_PEA,          .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 175, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "FIRE_PEA" },   // PvZ 1.5 (v4.01, cost a guess)
	{ .mSeedType = SeedType::SEED_PEA_VINE,          .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 100, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "PEA_VINE" },   // PvZ 1.5 (v4.06, cost a guess)
	{ .mSeedType = SeedType::SEED_SOLAR_PEA,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 500, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "SOLAR_PEA" },   // PvZ 1.5 (v4.01, Bubba: 500 sun)
	{ .mSeedType = SeedType::SEED_HOLY_VINE,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 250, .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "HOLY_VINE" },   // PvZ 1.5 (v4.06, cost a guess)
	{ .mSeedType = SeedType::SEED_LUNAR_SHROOM,      .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PUFFSHROOM,    .mPacketIndex = 0,  .mSeedCost = 300, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "LUNAR_SHROOM" },   // PvZ 1.5 (v4.06, Bubba: 300 sun)
	{ .mSeedType = SeedType::SEED_ROOTED_PUMPKIN,    .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PUMPKIN,       .mPacketIndex = 25, .mSeedCost = 175, .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "ROOTED_PUMPKIN" },   // PvZ 1.5 (v4.25, cost a guess)
	{ .mSeedType = SeedType::SEED_BEESHOOTER,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 100, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "BEESHOOTER" },   // PvZ 1.5 (v4.36; v4.38: 100 sun, Bubba)
	{ .mSeedType = SeedType::SEED_CHARD_GUARD,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_WALLNUT,       .mPacketIndex = 2,  .mSeedCost = 75,  .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "CHARD_GUARD" },   // PvZ 1.5 (v4.39; 75 sun, Bubba)
	{ .mSeedType = SeedType::SEED_BONK_CHOY,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_CHOMPER,       .mPacketIndex = 31, .mSeedCost = 150, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "BONK_CHOY" },   // PvZ 1.5 (v4.43, cost a guess)
	{ .mSeedType = SeedType::SEED_LUME_SHROOM,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_SUNSHROOM,     .mPacketIndex = 7,  .mSeedCost = 50,  .mRefreshTime = 1500,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "LUME_SHROOM" },   // PvZ 1.5 (v4.46; 50 sun, Bubba)
	{ .mSeedType = SeedType::SEED_MEGA_JALAPENO,     .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_JALAPENO,      .mPacketIndex = 11, .mSeedCost = 200, .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "MEGA_JALAPENO" },   // PvZ 1.5 (v4.48, cost a guess)
	{ .mSeedType = SeedType::SEED_BLOOM_O_RANG,      .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 125, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 290,  .mPlantName = "BLOOM_O_RANG" },   // PvZ 1.5 (v4.51; 125 sun, Bubba)
	{ .mSeedType = SeedType::SEED_PULT_SHROOM,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PUFFSHROOM,    .mPacketIndex = 6,  .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "PULT_SHROOM" },   // PvZ 1.5 (v4.55; 0 sun since v5.04, Bubba)
	{ .mSeedType = SeedType::SEED_MORTAR_SHROOM,     .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PUFFSHROOM,    .mPacketIndex = 6,  .mSeedCost = 75,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 300,  .mPlantName = "MORTAR_SHROOM" },   // PvZ 1.5 (v4.56; 75 sun, Bubba)
	{ .mSeedType = SeedType::SEED_BLOOD_ORANGE,      .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_CHERRYBOMB,    .mPacketIndex = 3,  .mSeedCost = 75,  .mRefreshTime = 5000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "BLOOD_ORANGE" },   // PvZ 1.5 (v4.60; half a Cherry Bomb's cost, Bubba)
	{ .mSeedType = SeedType::SEED_LIGHTNING_REED,    .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 125, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "LIGHTNING_REED" },   // PvZ 1.5 (v4.62; 125 sun, Bubba)
	{ .mSeedType = SeedType::SEED_BIRD_FEEDER,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_WALLNUT,       .mPacketIndex = 2,  .mSeedCost = 75,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "BIRD_FEEDER" },   // PvZ 1.5 (v4.62; 75 sun, Bubba)
	{ .mSeedType = SeedType::SEED_VOLT_SHROOM,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_FUMESHROOM,    .mPacketIndex = 9,  .mSeedCost = 225, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 50,   .mPlantName = "VOLT_SHROOM" },   // PvZ 1.5 (v4.63; 225 sun and 7.5 seconds, Bubba)
	{ .mSeedType = SeedType::SEED_MEGA_MAGNET,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_MAGNETSHROOM,  .mPacketIndex = 35, .mSeedCost = MEGA_MAGNET_COST, .mRefreshTime = 750, .mSubClass = PlantSubClass::SUBCLASS_NORMAL, .mLaunchRate = 0, .mPlantName = "MEGA_MAGNET" },   // PvZ 1.5 (v4.63)
	{ .mSeedType = SeedType::SEED_UNROOTED_SHROOM,   .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PUFFSHROOM,    .mPacketIndex = 6,  .mSeedCost = 15,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "UNROOTED_SHROOM" },   // PvZ 1.5 (v4.65; 15 sun, Bubba)
	{ .mSeedType = SeedType::SEED_ZAPTAIL,           .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 75,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "ZAPTAIL" },   // PvZ 1.5 (v4.65; 75 sun, Bubba)
	{ .mSeedType = SeedType::SEED_BOWLING_BULB,      .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 200, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = BOWLING_LAUNCH_RATE, .mPlantName = "BOWLING_BULB" },   // PvZ 1.5 (v4.66; 200 sun, Bubba)
	{ .mSeedType = SeedType::SEED_MEGA_BOWLING_BULB, .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 450, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = MEGA_BOWLING_LAUNCH_RATE, .mPlantName = "MEGA_BOWLING_BULB" },   // PvZ 1.5 (v4.68; 450 sun, Bubba)
	{ .mSeedType = SeedType::SEED_SPORE_SHOOTER,     .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PUFFSHROOM,    .mPacketIndex = 6,  .mSeedCost = 25,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "SPORE_SHOOTER" },   // PvZ 1.5 (v4.77; 25 sun, Bubba)
	{ .mSeedType = SeedType::SEED_COCOON_SHROOM,     .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PUFFSHROOM,    .mPacketIndex = 6,  .mSeedCost = 50,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "COCOON_SHROOM" },   // PvZ 1.5 (v4.77; 50 sun, Bubba)
	{ .mSeedType = SeedType::SEED_STAR_SHROOM,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_STARFRUIT,     .mPacketIndex = 30, .mSeedCost = 75,  .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "STAR_SHROOM" },   // PvZ 1.5 (v4.87; 75 sun is Claude's pick)
	{ .mSeedType = SeedType::SEED_MORTAR_ZAPPER,     .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_MELONPULT,     .mPacketIndex = 14, .mSeedCost = 600, .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 300,  .mPlantName = "MORTAR_ZAPPER" },   // PvZ 1.5 (v4.93; 600 sun is Claude's pick)
	{ .mSeedType = SeedType::SEED_BLOVEPEATER,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_REPEATER,      .mPacketIndex = 5,  .mSeedCost = 275, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "BLOVEPEATER" },   // PvZ 1.5 (v4.94; 275 sun is Claude's pick)
	{ .mSeedType = SeedType::SEED_ACID_SHROOM,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_SUNSHROOM,     .mPacketIndex = 7,  .mSeedCost = 75,  .mRefreshTime = 1500,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "ACID_SHROOM" },   // PvZ 1.5 (v5.09; cost and recharge are Claude's picks)
	{ .mSeedType = SeedType::SEED_COPPER_REED,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 25,  .mRefreshTime = 2000,   .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "COPPER_REED" },   // PvZ 1.5 (v5.11; 25 sun, Bubba; 20 seconds is Claude's pick)
	{ .mSeedType = SeedType::SEED_JICAMAGICKER, .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_WALLNUT, .mPacketIndex = 2, .mSeedCost = 50, .mRefreshTime = 2000, .mSubClass = PlantSubClass::SUBCLASS_NORMAL, .mLaunchRate = 0, .mPlantName = "JICAMAGICKER" },
	{ .mSeedType = SeedType::SEED_MARIGOLD_SPROUT,   .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_ZENGARDEN_SPROUT, .mPacketIndex = 24, .mSeedCost = 25, .mRefreshTime = 3000, .mSubClass = PlantSubClass::SUBCLASS_NORMAL, .mLaunchRate = MARIGOLD_SPROUT_RATE, .mPlantName = "MARIGOLD_SPROUT" },   // PvZ 1.5 (v5.31; 25 sun and the rate are Claude's picks)
	{ .mSeedType = SeedType::SEED_GOO_SHROOM,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_SCRAREYSHROOM, .mPacketIndex = 33, .mSeedCost = 125, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "GOO_SHROOM" },   // PvZ 1.5 (v5.32; 125 sun, Bubba; the rest is the Scaredy-shroom's)
	{ .mSeedType = SeedType::SEED_GOO_PEASHOOTER,    .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 175, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "GOO_PEASHOOTER" },   // PvZ 1.5 (v5.33; 175 sun, Bubba; the rest is the Peashooter's)
	{ .mSeedType = SeedType::SEED_POPCORN_PULT, .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_KERNELPULT, .mPacketIndex = 13, .mSeedCost = 150, .mRefreshTime = 750, .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 300, .mPlantName = "POPCORN_PULT" },   // PvZ 1.5 (v5.35; 150 sun, Bubba)
	{ .mSeedType = SeedType::SEED_PUMPKIN_PULT, .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_CABBAGEPULT, .mPacketIndex = 13, .mSeedCost = 250, .mRefreshTime = 750, .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 300, .mPlantName = "PUMPKIN_PULT" },   // PvZ 1.5 (v5.35; 250 sun is Claude's pick)
	{ .mSeedType = SeedType::SEED_CANTALOUPE_PULT, .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_MELONPULT, .mPacketIndex = 14, .mSeedCost = 500, .mRefreshTime = 500, .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = CANTALOUPE_LAUNCH_RATE, .mPlantName = "CANTALOUPE_PULT" },   // PvZ 1.5 (v5.35; 500 sun, 5 s, Bubba)
	{ .mSeedType = SeedType::SEED_ICEBERG, .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_ZENGARDEN_SPROUT, .mPacketIndex = 33, .mSeedCost = 0, .mRefreshTime = 2000, .mSubClass = PlantSubClass::SUBCLASS_NORMAL, .mLaunchRate = 0, .mPlantName = "ICEBERG" },   // PvZ 1.5 (v5.37; free and 20 s, like PvZ 2)
	{ .mSeedType = SeedType::SEED_ELECTRIC_CURRANT, .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_ZENGARDEN_SPROUT, .mPacketIndex = 33, .mSeedCost = 150, .mRefreshTime = 1000, .mSubClass = PlantSubClass::SUBCLASS_NORMAL, .mLaunchRate = 0, .mPlantName = "ELECTRIC_CURRANT" },   // PvZ 1.5 (v5.56; 150 sun and 10 s, like PvZ 2)
	{ .mSeedType = SeedType::SEED_MINT_FILA, .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_ZENGARDEN_SPROUT, .mPacketIndex = 33, .mSeedCost = 0, .mRefreshTime = 5000, .mSubClass = PlantSubClass::SUBCLASS_NORMAL, .mLaunchRate = 0, .mPlantName = "MINT_FILA" },   // PvZ 1.5 (v5.56; like the other mints)
	{ .mSeedType = SeedType::SEED_ELECTRIC_PEA, .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER, .mPacketIndex = 0, .mSeedCost = 200, .mRefreshTime = 500, .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = ELECTRIC_PEA_LAUNCH_RATE, .mPlantName = "ELECTRIC_PEA" },   // PvZ 1.5 (v5.64; 200 sun and 5 s, like PvZ 2)
	{ .mSeedType = SeedType::SEED_CHRONO_ORB,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COFFEEBEAN,    .mPacketIndex = 33, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "CHRONO_ORB" },   // PvZ 1.5 (v4.21)
	{ .mSeedType = SeedType::SEED_CHRONO_PEA,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PEASHOOTER,    .mPacketIndex = 0,  .mSeedCost = 100, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "CHRONO_PEA" },   // PvZ 1.5 (v4.21)
	{ .mSeedType = SeedType::SEED_LUMOS_PEA,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_SPLITPEA,      .mPacketIndex = 32, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "LUMOS_PEA" },   // PvZ 1.5 (v4.21)
	{ .mSeedType = SeedType::SEED_JACK_BOX,          .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COFFEEBEAN,    .mPacketIndex = 33, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "JACK_BOX" },   // PvZ 1.5 (v4.30)
	{ .mSeedType = SeedType::SEED_GATLING_TURRET, .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON, .mPacketIndex = 16, .mSeedCost = 0, .mRefreshTime = 750, .mSubClass = PlantSubClass::SUBCLASS_NORMAL, .mLaunchRate = 0, .mPlantName = "GATLING_TURRET" },
	{ .mSeedType = SeedType::SEED_JACK_UMBRELLA,     .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_UMBRELLALEAF,  .mPacketIndex = 23, .mSeedCost = 100, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "JACK_UMBRELLA" },   // PvZ 1.5 (v4.30)
	{ .mSeedType = SeedType::SEED_EXPLODE_O_NUT,     .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_WALLNUT,       .mPacketIndex = 2,  .mSeedCost = 0,   .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "EXPLODE_O_NUT" },
	{ .mSeedType = SeedType::SEED_GIANT_WALLNUT,     .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_WALLNUT,       .mPacketIndex = 2,  .mSeedCost = 0,   .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "GIANT_WALLNUT" },
	{ .mSeedType = SeedType::SEED_SPROUT,            .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_ZENGARDEN_SPROUT, .mPacketIndex = 33, .mSeedCost = 0,   .mRefreshTime = 3000,   .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "SPROUT" },
	{ .mSeedType = SeedType::SEED_LEFTPEATER,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_REPEATER,      .mPacketIndex = 5,  .mSeedCost = 200, .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_SHOOTER, .mLaunchRate = 150,  .mPlantName = "REPEATER" },
	{ .mSeedType = SeedType::SEED_TITAN_CHOMPER,     .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "TITAN_CHOMPER" },   // PvZ 1.5 (v5.24)
	{ .mSeedType = SeedType::SEED_TANK_MAW,          .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "TANK_MAW" },   // PvZ 1.5 (v5.25)
	{ .mSeedType = SeedType::SEED_JUGGER_NUT,        .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "JUGGER_NUT" },   // PvZ 1.5 (v5.28)
	{ .mSeedType = SeedType::SEED_BROOD_SHROOM,      .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "BROOD_SHROOM" },   // PvZ 1.5 (v5.34)
	{ .mSeedType = SeedType::SEED_PEANUT_TITAN,      .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "PEANUT_TITAN" },   // PvZ 1.5 (v5.38)
	{ .mSeedType = SeedType::SEED_CHOMPIZILLA,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "CHOMPIZILLA" },   // PvZ 1.5 (v5.38)
	{ .mSeedType = SeedType::SEED_JUGGERBOARD,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "JUGGERBOARD" },   // PvZ 1.5 (v5.39)
	{ .mSeedType = SeedType::SEED_FORCE_SHROOM,      .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "FORCE_SHROOM" },   // PvZ 1.5 (v5.40)
	{ .mSeedType = SeedType::SEED_ANGLER_SHROOM,     .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "ANGLER_SHROOM" },   // PvZ 1.5 (v5.40)
	{ .mSeedType = SeedType::SEED_MELON_CANNON,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "MELON_CANNON" },   // PvZ 1.5 (v5.42)
	{ .mSeedType = SeedType::SEED_MELON_TANK,           .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "MELON_TANK" },   // PvZ 1.5 (v5.42)
	{ .mSeedType = SeedType::SEED_GATLING_CANNON,       .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "GATLING_CANNON" },   // PvZ 1.5 (v5.42)
	{ .mSeedType = SeedType::SEED_CHOMPOMELON,          .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "CHOMPOMELON" },   // PvZ 1.5 (v5.42)
	{ .mSeedType = SeedType::SEED_BROAD_CANNON,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "BROAD_CANNON" },   // PvZ 1.5 (v5.42)
	{ .mSeedType = SeedType::SEED_ARMOR_PUMPKIN,     .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PUMPKIN,       .mPacketIndex = 25, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "ARMOR_PUMPKIN" },   // PvZ 1.5 (v5.45)
	{ .mSeedType = SeedType::SEED_GATLING_PUMPKIN,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "GATLING_PUMPKIN" },   // PvZ 1.5 (v5.58)
	{ .mSeedType = SeedType::SEED_CHOMP_O_LANTERN,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "CHOMP_O_LANTERN" },   // PvZ 1.5 (v5.58)
	{ .mSeedType = SeedType::SEED_JUGGER_PUMPKIN,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "JUGGER_PUMPKIN" },   // PvZ 1.5 (v5.58)
	{ .mSeedType = SeedType::SEED_BROODKIN,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "BROODKIN" },   // PvZ 1.5 (v5.58)
	{ .mSeedType = SeedType::SEED_PUMPKIN_CANNON,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "PUMPKIN_CANNON" },   // PvZ 1.5 (v5.58)
	{ .mSeedType = SeedType::SEED_CABBAGE_PUMPKIN,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "CABBAGE_PUMPKIN" },   // PvZ 1.5 (v5.83)
	{ .mSeedType = SeedType::SEED_CABBAGE_CANNON,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "CABBAGE_CANNON" },   // PvZ 1.5 (v5.83)
	{ .mSeedType = SeedType::SEED_CABBAGE_BARRAGE,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "CABBAGE_BARRAGE" },   // PvZ 1.5 (v5.83)
	{ .mSeedType = SeedType::SEED_CABBAGE_TANK,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "CABBAGE_TANK" },   // PvZ 1.5 (v5.83)
	{ .mSeedType = SeedType::SEED_BROOD_CANNON,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "BROOD_CANNON" },   // PvZ 1.5 (v5.83)
	{ .mSeedType = SeedType::SEED_SALAD_CANNON,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "SALAD_CANNON" },   // PvZ 1.5 (v5.83)
	{ .mSeedType = SeedType::SEED_CABBAGE_MAW,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "CABBAGE_MAW" },   // PvZ 1.5 (v5.83)
	{ .mSeedType = SeedType::SEED_CRYO_CANNON,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "CRYO_CANNON" },   // PvZ 1.5 (v5.83)
	{ .mSeedType = SeedType::SEED_PYRO_CANNON,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "PYRO_CANNON" },   // PvZ 1.5 (v5.83)
	{ .mSeedType = SeedType::SEED_BUTTER_PUMPKIN,         .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "BUTTER_PUMPKIN" },   // PvZ 1.5 (v5.84)
	{ .mSeedType = SeedType::SEED_KERNEL_PEA,             .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "KERNEL_PEA" },   // PvZ 1.5 (v5.85)
	{ .mSeedType = SeedType::SEED_KERNEL_NUT,             .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "KERNEL_NUT" },   // PvZ 1.5 (v5.94)
	{ .mSeedType = SeedType::SEED_KERNEL_MAW,             .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "KERNEL_MAW" },   // PvZ 1.5 (v5.94)
	{ .mSeedType = SeedType::SEED_CROWN_PUMPKIN,     .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_PUMPKIN,       .mPacketIndex = 25, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "CROWN_PUMPKIN" },   // PvZ 1.5 (v5.96)
	{ .mSeedType = SeedType::SEED_BRUTTER_SHROOM,             .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "BRUTTER_SHROOM" },   // PvZ 1.5 (v5.97)
	{ .mSeedType = SeedType::SEED_CABBAGE_KERNEL,             .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "CABBAGE_KERNEL" },   // PvZ 1.5 (v5.97)
	{ .mSeedType = SeedType::SEED_KERNEL_CANNON,             .mPlantImage = nullptr, .mReanimationType = ReanimationType::REANIM_COBCANNON,     .mPacketIndex = 31, .mSeedCost = 0,   .mRefreshTime = 750,    .mSubClass = PlantSubClass::SUBCLASS_NORMAL,  .mLaunchRate = 0,    .mPlantName = "KERNEL_CANNON" },   // PvZ 1.5 (v5.97)
};

Plant::Plant()
{
}

void Plant::PlantInitialize(int theGridX, int theGridY, SeedType theSeedType, SeedType theImitaterType)
{
	mPlantCol = theGridX;
	mRow = theGridY;
	if (mBoard)
	{
		mX = mBoard->GridToPixelX(theGridX, theGridY);
		mPitDrop = static_cast<int>(SandboxTiles_PitDrop(mBoard, theGridX, theGridY));   // PvZ 1.5 (v5.05): on the bottom of a Concrete Pit
		mY = mBoard->GridToPixelY(theGridX, theGridY) + mPitDrop;
	}
	mAnimCounter = 0;
	mAnimPing = true;
	mFrame = 0;
	mShootingCounter = 0;
	mShakeOffsetX = 0.0f;
	mShakeOffsetY = 0.0f;
	mFrameLength = RandRangeInt(12, 18);
	mTargetX = -1;
	mTargetY = -1;
	mStartRow = mRow;
	mNumFrames = 5;
	mState = PlantState::STATE_NOTREADY;
	mDead = false;
	mSquished = false;
    mPlantFoodCountdown = 0;
    mPlantFoodTimer = 0;
    mPlantFoodPowered = false;
    mPlantFoodPending = false;
    mSandboxBackward = false;
    mStreetScale = 1.0f;   // PvZ 1.5 (v2.50)
    PuffPack_ResetSpot(this);   // PvZ 1.5 (v4.88)
    mPackSlot = 0;
    mPackSqueeze = 0.0f;
    mSkyPot = (theSeedType == SeedType::SEED_SKY_POT);
    mCoffeeAwake = theSeedType == SeedType::SEED_SPORE_SHOOTER;   // PvZ 1.5 (v4.77): he never sleeps
    mCocoon = false;     // PvZ 1.5 (v4.77)
    mCocoonTicks = 0;
    mLeafMask = false;   // PvZ 1.5 (v3.21)
    mGigaLily = 0;   // PvZ 1.5 (v3.30)
    mGigaShroom = 0;
    mGigaCattail = 0;
    mScyllaFuse = 0;   // PvZ 1.5 (v3.69)
    mKraken = 0;   // PvZ 1.5 (v3.79)
    mMoonBathSuns = 0;   // PvZ 1.5 (v3.56)
    mLumeTicks = 0;      // PvZ 1.5 (v4.46)
    mPultColor = 0;      // PvZ 1.5 (v4.55)
    mZaptails = 1;       // PvZ 1.5 (v4.65)
    mPowered = false;    // PvZ 1.5 (v4.92)
    mPowerTicks = 0;     // PvZ 1.5 (v5.11)
    mTitanBoost = false;   // PvZ 1.5 (v5.84)
    mCrownBoost = 0;   // PvZ 1.5 (v5.96)
    mElecNear = false;   // PvZ 1.5 (v5.60)
    mRustTicks = 0;
    mCopperHealth = 0;   // PvZ 1.5 (v5.18)
    mGrabWait = 0;
    mHeldBolts = 0;      // PvZ 1.5 (v5.02)
    mEndless = false;    // PvZ 1.5 (v4.95)
    mTurretShots = 0;    // PvZ 1.5 (v5.21)
    mJicamaTicks = 0;
    std::fill(std::begin(mTankHeads), std::end(mTankHeads), 0);   // PvZ 1.5 (v5.25)
    mCrushWait = 0;      // PvZ 1.5 (v5.74)
    mNutHealth = 0;      // PvZ 1.5 (v5.28)
    mMelonLoad = mMelonLeft = mMelonX = mMelonRow = 0;   // PvZ 1.5 (v5.42)
    mArmorState = mArmorWait = mArmorSpark = 0;          // PvZ 1.5 (v5.58)
    mOgSkin = false;                                     // PvZ 1.5 (v5.77)
    mCabbageWait = 0;                                    // PvZ 1.5 (v5.83)
    mCabbageHurt = 0;
    mCabbageQueue = 0;
    mCabbageKick = 0;
    mBowlNext = 0;       // PvZ 1.5 (v4.66)
    mMagnetTaken = 0;    // PvZ 1.5 (v4.63)
    mKelpSecondID = ZombieID::ZOMBIEID_NULL;
    mKelpGrabs = 0;
    mJellyFreeze = 0;   // PvZ 1.5 (v3.15)
    mChardLeaves = CHARD_LEAVES;   // PvZ 1.5 (v4.39)
    mBlovers = BLOVE_BLOVERS;      // PvZ 1.5 (v4.94)
    mBlowTicks = mBlowRest = 0;
    mLeafSlide = 0;                // PvZ 1.5 (v4.40)
    mWet = 0;           // PvZ 1.5 (v4.25)
    mButtered = 0;      // PvZ 1.5 (v3.65)
    mMegaGatling = false;
    mMegaFusion = SeedType::SEED_NONE;
    if (Primal_BaseSeed(theSeedType) != SeedType::SEED_NONE)
    {
        mMegaFusion = theSeedType;                    // PvZ 1.5: a Jurassic plant is its plain plant, marked (Primal.cpp)
        theSeedType = Primal_BaseSeed(theSeedType);
    }
    mSandboxBowling = false;
    mSandboxCardboard = false;
    mSandboxHypno = false;
    mEndangered = false;
	mSeedType = theSeedType;
	mImitaterType = theImitaterType;
	mPlantHealth = 300;
	mDoSpecialCountdown = 0;
	mDisappearCountdown = 200;
	mStateCountdown = 0;
	mParticleID = ParticleSystemID::PARTICLESYSTEMID_NULL;
	mBodyReanimID = ReanimationID::REANIMATIONID_NULL;
	mHeadReanimID = ReanimationID::REANIMATIONID_NULL;
	mHeadReanimID2 = ReanimationID::REANIMATIONID_NULL;
	mHeadReanimID3 = ReanimationID::REANIMATIONID_NULL;
	mBlinkReanimID = ReanimationID::REANIMATIONID_NULL;
	mLightReanimID = ReanimationID::REANIMATIONID_NULL;
	mSleepingReanimID = ReanimationID::REANIMATIONID_NULL;
	mBlinkCountdown = 0;
	mRecentlyEatenCountdown = 0;
	mEatenFlashCountdown = 0;
	mHighlighted = false;   // PvZ 1.5 (v5.24): never set for a plant off the board, so some Almanac pictures came out too bright
	mBeghouledFlashCountdown = 0;
	mWidth = 80;
	mHeight = 80;
	memset(mMagnetItems, 0, sizeof(mMagnetItems));
	const PlantDefinition& aPlantDef = GetPlantDefinition(theSeedType);
	mIsAsleep = false;
	mWakeUpCounter = 0;
	mOnBungeeState = PlantOnBungeeState::NOT_ON_BUNGEE;
	mPottedPlantIndex = -1;
	mLaunchRate = aPlantDef.mLaunchRate;
	mSubclass = aPlantDef.mSubClass;
	mRenderOrder = CalcRenderOrder();

	Reanimation* aBodyReanim = nullptr;
	if (aPlantDef.mReanimationType != ReanimationType::REANIM_NONE)
	{
		float aOffsetY = PlantDrawHeightOffset(mBoard, this, mSeedType, mPlantCol, mRow);
		aBodyReanim = mApp->AddReanimation(0.0f, aOffsetY, mRenderOrder + 1, aPlantDef.mReanimationType);
		aBodyReanim->mLoopType = ReanimLoopType::REANIM_LOOP;
		aBodyReanim->mAnimRate = RandRangeFloat(10.0f, 15.0f);

		if (aBodyReanim->TrackExists("anim_idle"))
			aBodyReanim->SetFramesForLayer("anim_idle");

		if (mApp->IsWallnutBowlingLevel() && aBodyReanim->TrackExists("_ground"))
		{
			aBodyReanim->SetFramesForLayer("_ground");
			if (mSeedType == SeedType::SEED_WALLNUT || mSeedType == SeedType::SEED_EXPLODE_O_NUT)
				aBodyReanim->mAnimRate = RandRangeFloat(12.0f, 18.0f);
			else if (mSeedType == SeedType::SEED_GIANT_WALLNUT)
				aBodyReanim->mAnimRate = RandRangeFloat(6.0f, 10.0f);
		}

		aBodyReanim->mIsAttachment = true;
		mBodyReanimID = mApp->ReanimationGetID(aBodyReanim);
		mBlinkCountdown = 400 + Sexy::Rand(400);
	}

	if (StartsAsleep())   // v3.09: Deep Sea Sea-shrooms stay awake
		SetSleeping(true);   // Sleep Deprived challenge: everything sleeps

	if (mLaunchRate > 0)
	{
		if (MakesSun())
			mLaunchCounter = RandRangeInt(300, mLaunchRate / 2);
		else
			mLaunchCounter = RandRangeInt(0, mLaunchRate);
	}
	else
		mLaunchCounter = 0;

	switch (theSeedType)
	{
	case SeedType::SEED_BLOVER:
	{
		mDoSpecialCountdown = 50;

		if (IsInPlay())
		{
			aBodyReanim->SetFramesForLayer("anim_blow");
			aBodyReanim->mLoopType = ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD;
			aBodyReanim->mAnimRate = 20.0f;
		}
		else
		{
			aBodyReanim->SetFramesForLayer("anim_idle");
			aBodyReanim->mAnimRate = 10.0f;
		}

		break;
	}
	case SeedType::SEED_PEASHOOTER:
	case SeedType::SEED_SKYSHOOTER:
	case SeedType::SEED_SNOWPEA:
	case SeedType::SEED_REPEATER:
	case SeedType::SEED_LEFTPEATER:
	case SeedType::SEED_GATLINGPEA:
	case SeedType::SEED_MEGA_GATLING:   // only in the Almanac: on the board it's a Gatling Pea
		if (aBodyReanim)
		{
			aBodyReanim->mAnimRate = RandRangeFloat(15.0f, 20.0f);
			Reanimation* aHeadReanim = mApp->AddReanimation(0.0f, 0.0f, mRenderOrder + 2, aPlantDef.mReanimationType);
			aHeadReanim->mLoopType = ReanimLoopType::REANIM_LOOP;
			aHeadReanim->mAnimRate = aBodyReanim->mAnimRate;
			aHeadReanim->SetFramesForLayer("anim_head_idle");
			mHeadReanimID = mApp->ReanimationGetID(aHeadReanim);

			if (aBodyReanim->TrackExists("anim_stem"))
				aHeadReanim->AttachToAnotherReanimation(aBodyReanim, "anim_stem");
			else if (aBodyReanim->TrackExists("anim_idle"))
				aHeadReanim->AttachToAnotherReanimation(aBodyReanim, "anim_idle");
		}
		break;
	case SeedType::SEED_SPLITPEA:
	{
		PVZP_ASSERT(aBodyReanim);

		aBodyReanim->mAnimRate = RandRangeFloat(15.0f, 20.0f);
		Reanimation* aHeadReanim1 = mApp->AddReanimation(0.0f, 0.0f, mRenderOrder + 2, aPlantDef.mReanimationType);
		aHeadReanim1->mLoopType = ReanimLoopType::REANIM_LOOP;
		aHeadReanim1->mAnimRate = aBodyReanim->mAnimRate;
		aHeadReanim1->SetFramesForLayer("anim_head_idle");
		aHeadReanim1->AttachToAnotherReanimation(aBodyReanim, "anim_idle");
		mHeadReanimID = mApp->ReanimationGetID(aHeadReanim1);

		Reanimation* aHeadReanim2 = mApp->AddReanimation(0.0f, 0.0f, mRenderOrder + 2, aPlantDef.mReanimationType);
		aHeadReanim2->mLoopType = ReanimLoopType::REANIM_LOOP;
		aHeadReanim2->mAnimRate = aBodyReanim->mAnimRate;
		aHeadReanim2->SetFramesForLayer("anim_splitpea_idle");
		aHeadReanim2->AttachToAnotherReanimation(aBodyReanim, "anim_idle");
		mHeadReanimID2 = mApp->ReanimationGetID(aHeadReanim2);

		break;
	}
	case SeedType::SEED_MEGA_THREEPEATER:   // PvZ 1.5: only in the Almanac; on the board it's a Threepeater
	case SeedType::SEED_THREEPEATER:
	{
		PVZP_ASSERT(aBodyReanim);

		aBodyReanim->mAnimRate = RandRangeFloat(15.0f, 20.0f);
		Reanimation* aHeadReanim1 = mApp->AddReanimation(0.0f, 0.0f, mRenderOrder + 2, aPlantDef.mReanimationType);
		aHeadReanim1->mLoopType = ReanimLoopType::REANIM_LOOP;
		aHeadReanim1->mAnimRate = aBodyReanim->mAnimRate;
		aHeadReanim1->SetFramesForLayer("anim_head_idle1");
		aHeadReanim1->AttachToAnotherReanimation(aBodyReanim, "anim_head1");
		mHeadReanimID = mApp->ReanimationGetID(aHeadReanim1);

		Reanimation* aHeadReanim2 = mApp->AddReanimation(0.0f, 0.0f, mRenderOrder + 2, aPlantDef.mReanimationType);
		aHeadReanim2->mLoopType = ReanimLoopType::REANIM_LOOP;
		aHeadReanim2->mAnimRate = aBodyReanim->mAnimRate;
		aHeadReanim2->SetFramesForLayer("anim_head_idle2");
		aHeadReanim2->AttachToAnotherReanimation(aBodyReanim, "anim_head2");
		mHeadReanimID2 = mApp->ReanimationGetID(aHeadReanim2);

		Reanimation* aHeadReanim3 = mApp->AddReanimation(0.0f, 0.0f, mRenderOrder + 2, aPlantDef.mReanimationType);
		aHeadReanim3->mLoopType = ReanimLoopType::REANIM_LOOP;
		aHeadReanim3->mAnimRate = aBodyReanim->mAnimRate;
		aHeadReanim3->SetFramesForLayer("anim_head_idle3");
		aHeadReanim3->AttachToAnotherReanimation(aBodyReanim, "anim_head3");
		mHeadReanimID3 = mApp->ReanimationGetID(aHeadReanim3);

		break;
	}
	case SeedType::SEED_WALLNUT:
		mPlantHealth = 4000;
		mBlinkCountdown = 1000 + Sexy::Rand(1000);
		break;
	case SeedType::SEED_MOON_BEAN:
		mLaunchCounter = MOON_BEAN_PULSE_TICKS;   // PvZ 1.5: counts down to its next moonlight pulse (Families.cpp)
		break;
	case SeedType::SEED_GHOST_PEPPER:
		mLaunchCounter = GHOST_PEPPER_FUSE_TICKS;   // PvZ 1.5 (v2.28): counts down to the blast, haunting on the way (Families.cpp)
		break;
	case SeedType::SEED_MEGA_DOOM:
		MegaDoom_Init(this);   // PvZ 1.5: starts out small (MegaDoom.cpp)
		break;
	case SeedType::SEED_SPINAPPLE:
		mPlantHealth = 4000;   // PvZ 1.5: a flying wall, as tough as a Wall-nut
		mBlinkCountdown = 1000 + Sexy::Rand(1000);
		break;
	case SeedType::SEED_MACADAMIA:
		mPlantHealth = 1000;   // PvZ 1.5: a quarter of a Wall-nut, but Plant Food gives it a huge shield
		mBlinkCountdown = 1000 + Sexy::Rand(1000);
		break;
	case SeedType::SEED_HURRIKALE:
		mLaunchCounter = 260;   // PvZ 1.5: blows for a couple of seconds, then it's gone (Families.cpp)
		break;
	case SeedType::SEED_EXPLODE_O_NUT:
		mPlantHealth = 4000;
		mBlinkCountdown = 1000 + Sexy::Rand(1000);
		aBodyReanim->mColorOverride = Color(255, 64, 64);
		break;
	case SeedType::SEED_GIANT_WALLNUT:
		mPlantHealth = 4000;
		mBlinkCountdown = 1000 + Sexy::Rand(1000);
		if (!mApp->IsWallnutBowlingLevel())
		{
			// PvZ 1.5 sandbox: standing still it's a tougher Tall-nut
			mPlantHealth = 10000;
			mHeight = 80;
		}
		break;
	case SeedType::SEED_TALLNUT:
		mPlantHealth = 8000;
		mHeight = 80;
		mBlinkCountdown = 1000 + Sexy::Rand(1000);
		break;
	case SeedType::SEED_GARLIC:
		PVZP_ASSERT(aBodyReanim);
		mPlantHealth = 400;
		aBodyReanim->SetTruncateDisappearingFrames();
		break;
	case SeedType::SEED_GOLD_MAGNET:
		PVZP_ASSERT(aBodyReanim);
		aBodyReanim->SetTruncateDisappearingFrames();
		break;
	case SeedType::SEED_IMITATER:
		PVZP_ASSERT(aBodyReanim);
		aBodyReanim->mAnimRate = RandRangeFloat(25.0f, 30.0f);
		mStateCountdown = 200;
		break;
	case SeedType::SEED_CHERRYBOMB:
	case SeedType::SEED_JALAPENO:
	{
		PVZP_ASSERT(aBodyReanim);

		if (IsInPlay())
		{
			mDoSpecialCountdown = 100;

			aBodyReanim->SetFramesForLayer("anim_explode");
			aBodyReanim->mLoopType = ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD;

			mApp->PlayFoley(FoleyType::FOLEY_REVERSE_EXPLOSION);
		}

		break;
	}
	case SeedType::SEED_POTATOMINE:
	{
		PVZP_ASSERT(aBodyReanim);

		aBodyReanim->mAnimRate = 12.0f;

		if (IsInPlay())
		{
			aBodyReanim->AssignRenderGroupToTrack("anim_glow", RENDER_GROUP_HIDDEN);
			mStateCountdown = LongLawn_MineTime(1500);
		}
		else
		{
			aBodyReanim->SetFramesForLayer("anim_armed");
			mState = PlantState::STATE_POTATO_ARMED;
		}

		break;
	}
	case SeedType::SEED_GRAVEBUSTER:
	{
		PVZP_ASSERT(aBodyReanim);

		if (IsInPlay())
		{
			aBodyReanim->SetFramesForLayer("anim_land");
			aBodyReanim->mLoopType = ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD;

			mState = PlantState::STATE_GRAVEBUSTER_LANDING;
			mApp->PlayFoley(FoleyType::FOLEY_GRAVEBUSTERCHOMP);
		}

		break;
	}
	case SeedType::SEED_SUNSHROOM:
	{
		PVZP_ASSERT(aBodyReanim);

		aBodyReanim->mFrameBasePose = 6;

		if (IsInPlay())
		{
			mX += Sexy::Rand(10) - 5;
			mY += Sexy::Rand(10) - 5;
		}
		else if (mIsAsleep)
			aBodyReanim->SetFramesForLayer("anim_bigsleep");
		else
			aBodyReanim->SetFramesForLayer("anim_bigidle");

		mState = PlantState::STATE_SUNSHROOM_SMALL;
		mStateCountdown = 12000;

		break;
	}
	case SeedType::SEED_PUFFSHROOM:
	case SeedType::SEED_SEASHROOM:
		if (IsInPlay() && !PultShroom_Lobs(this))   // (PvZ 1.5 v4.55)
		{
			mX += Sexy::Rand(10) - 5;
			mY += Sexy::Rand(6) - 3;
		}
		break;
	case SeedType::SEED_PUMPKINSHELL:
	{
		mPlantHealth = 4000;
		mWidth = 120;

		PVZP_ASSERT(aBodyReanim);
		aBodyReanim->AssignRenderGroupToTrack("Pumpkin_back", 1);
		break;
	}
	case SeedType::SEED_CHOMPER:
		mState = PlantState::STATE_READY;
		break;
	case SeedType::SEED_PLANTERN:
	{
		mStateCountdown = 50;

		if (!IsOnBoard() || mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
		{
			AddAttachedParticle(mX + 40, mY + 40, static_cast<int>(RenderLayer::RENDER_LAYER_FOG) + 1, ParticleEffect::PARTICLE_LANTERN_SHINE);
		}
		if (IsInPlay())
		{
			mApp->PlaySample(Sexy::SOUND_PLANTERN);
		}

		break;
	}
	case SeedType::SEED_TORCHWOOD:
		break;
	case SeedType::SEED_MARIGOLD:
		PVZP_ASSERT(aBodyReanim);
		aBodyReanim->mAnimRate = RandRangeFloat(15.0f, 20.0f);
		break;
	case SeedType::SEED_CACTUS:
		mState = PlantState::STATE_CACTUS_LOW;
		break;
	case SeedType::SEED_INSTANT_COFFEE:
		mDoSpecialCountdown = 100;
		break;
	case SeedType::SEED_SCAREDYSHROOM:
		mState = PlantState::STATE_READY;
		break;
	case SeedType::SEED_COBCANNON:
		if (IsInPlay() && !GatlingTurret_HasGun(this) && !TitanChomper_Bites(this) && !JuggerNut_IsTough(this) && !BroodShroom_Shoots(this) && !ShroomTitans_Is(this) && !MelonCannon_Any(this) && (!ArmorTitans_Is(this) || ButterPumpkin_Is(this)) && !CabbageCannon_Any(this))   // PvZ 1.5 (v5.21, v5.24): the titans don't load cobs
		{
			mState = PlantState::STATE_COBCANNON_ARMING;
			mStateCountdown = 500;

			PVZP_ASSERT(aBodyReanim);
			aBodyReanim->SetFramesForLayer("anim_unarmed_idle");
		}
		break;
	case SeedType::SEED_KERNELPULT:
		PVZP_ASSERT(aBodyReanim);
		aBodyReanim->AssignRenderGroupToPrefix("Cornpult_butter", RENDER_GROUP_HIDDEN);
		break;
	case SeedType::SEED_MAGNETSHROOM:
		PVZP_ASSERT(aBodyReanim);
		aBodyReanim->SetTruncateDisappearingFrames();
		break;
	case SeedType::SEED_SPIKEROCK:
		mPlantHealth = 450;
		PVZP_ASSERT(aBodyReanim);
		break;
	case SeedType::SEED_SPROUT:
		break;
	case SeedType::SEED_FLOWERPOT:
		if (IsInPlay())
		{
			mState = PlantState::STATE_FLOWERPOT_INVULNERABLE;
			mStateCountdown = 100;
		}
		Cheats_SkinFlowerPot(this);   // PvZ 1.5: the Great Wall pot
		break;
	case SeedType::SEED_LILYPAD:
		if (IsInPlay())
		{
			mState = PlantState::STATE_LILYPAD_INVULNERABLE;
			mStateCountdown = 100;
		}
		break;
	case SeedType::SEED_TANGLEKELP:
		PVZP_ASSERT(aBodyReanim);
		aBodyReanim->SetTruncateDisappearingFrames();
	default:
		break;
	}

	if ((mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BIG_TIME || CustomMaps_Rule(GameMode::GAMEMODE_CHALLENGE_BIG_TIME)) &&
		(theSeedType == SeedType::SEED_WALLNUT || theSeedType == SeedType::SEED_SUNFLOWER || theSeedType == SeedType::SEED_MARIGOLD))
	{
		mPlantHealth *= 2;
	}
	Primal_Setup(this);   // PvZ 1.5: Primal Potato Mine arming time
	mPlantMaxHealth = mPlantHealth;

	if (mSeedType != SeedType::SEED_FLOWERPOT && IsOnBoard())
	{
		PVZP_ASSERT(mBoard);
		Plant* aFlowerPot = mBoard->GetFlowerPotAt(mPlantCol, mRow);
		if (aFlowerPot)
			mApp->ReanimationGet(aFlowerPot->mBodyReanimID)->mAnimRate = 0.0f;
	}
	if (theSeedType == SeedType::SEED_MEGA_GATLING)
		MegaGatling_Setup(this);   // PvZ 1.5 (Almanac): black helmet
}

int Plant::CalcRenderOrder()
{
	PLANT_ORDER anOrder = PLANT_ORDER::PLANT_ORDER_NORMAL;
	RenderLayer aLayer = RenderLayer::RENDER_LAYER_PLANT;

	SeedType aSeedType = mSeedType;
	if (mSeedType == SeedType::SEED_IMITATER && mImitaterType != SeedType::SEED_NONE)
		aSeedType = mImitaterType;

	if (mApp->IsWallnutBowlingLevel() || mSandboxBowling)
	{
		aLayer = RenderLayer::RENDER_LAYER_PROJECTILE;
	}
	else if (aSeedType == SeedType::SEED_PUMPKINSHELL || ArmorTitans_Holds(this))   // PvZ 1.5 (v5.67)
	{
		anOrder = PLANT_ORDER::PLANT_ORDER_PUMPKIN;
	}
	else if (IsFlying(aSeedType))
	{
		anOrder = PLANT_ORDER::PLANT_ORDER_FLYER;
	}
	else if (aSeedType == SeedType::SEED_FLOWERPOT || (aSeedType == SeedType::SEED_LILYPAD && mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN))
	{
		anOrder = PLANT_ORDER::PLANT_ORDER_LILYPAD;
	}

	// PvZ 1.5 (v3.08): a Lily Pad / Flower Pot stack: on water the pot sits on the Lily Pad, on land the Lily Pad on the pot
	int aStack = 0;
	if (mBoard && anOrder == PLANT_ORDER::PLANT_ORDER_LILYPAD)
		aStack = (aSeedType == SeedType::SEED_LILYPAD) != mBoard->IsPoolSquare(mPlantCol, mRow) ? 1 : 0;
	return Board::MakeRenderOrder(aLayer, mRow, anOrder * 5 + aStack + mPackSlot - (mX - mPackX) + 800);   // (v4.88: a Puff-shroom Pack in order, inside its Pumpkin)
}

// PvZ 1.5 (v5.39): split off from PlantInitialize for Juggerboard, who is made out of a plant that's already there
bool Plant::StartsAsleep()
{
	return (SleepsByDay() && mBoard && !mBoard->StageIsNight() && !Cheats_MushroomsAwake() && !DeepSea_SeaShroomAwake(this) && !SporeShooter_Is(this)) || Cheats_ForceSleep(this);
}

void Plant::SetSleeping(bool theIsAsleep)
{
	if (mIsAsleep == theIsAsleep || NotOnGround())
		return;

	mIsAsleep = theIsAsleep;
	if (theIsAsleep)
	{
		float aPosX = mX + 50.0f;
		float aPosY = mY + 40.0f;
		if (mSeedType == SeedType::SEED_FUMESHROOM)
			aPosX += 12.0f;
		else if (mSeedType == SeedType::SEED_SCAREDYSHROOM)
			aPosY -= 20.0f;
		else if (mSeedType == SeedType::SEED_GLOOMSHROOM)
			aPosY -= 12.0f;
		else if (BroodShroom_Is(this) || ShroomTitans_Is(this) || BroadCannon_Is(this) || Broodkin_Is(this) || BroodCannon_Is(this) || BrutterShroom_Is(this))   // PvZ 1.5 (v5.34)
		{
			aPosX += ArmorTitans_Holds(this) ? 95.0f : 55.0f;   // v5.76: over the Broodkin's head
			aPosY -= ArmorTitans_Holds(this) ? 15.0f : 45.0f + ArmorTitans_Lift(this);
		}
		else if (Juggerboard_Is(this))   // PvZ 1.5 (v5.39)
		{
			aPosX += 55.0f;
			aPosY -= 78.0f;
		}

		Reanimation* aSleepReanim = mApp->AddReanimation(aPosX, aPosY, mRenderOrder + 2, ReanimationType::REANIM_SLEEPING);
		aSleepReanim->mLoopType = ReanimLoopType::REANIM_LOOP;
		aSleepReanim->mAnimRate = RandRangeFloat(6.0f, 8.0f);
		aSleepReanim->mAnimTime = RandRangeFloat(0.0f, 0.9f);
		mSleepingReanimID = mApp->ReanimationGetID(aSleepReanim);
	}
	else
	{
		mApp->RemoveReanimation(mSleepingReanimID);
		mSleepingReanimID = ReanimationID::REANIMATIONID_NULL;
	}

	Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);
	if (aBodyReanim == nullptr)
		return;

	if (theIsAsleep)
	{
		if (!IsInPlay() && mSeedType == SeedType::SEED_SUNSHROOM)
		{
			aBodyReanim->SetFramesForLayer("anim_bigsleep");
		}
		else if (aBodyReanim->TrackExists("anim_sleep"))
		{
			float aAnimTime = aBodyReanim->mAnimTime;
			aBodyReanim->StartBlend(20);
			aBodyReanim->SetFramesForLayer("anim_sleep");
			aBodyReanim->mAnimTime = aAnimTime;
		}
		else
		{
			aBodyReanim->mAnimRate = 1.0f;
		}

		EndBlink();
	}
	else
	{
		if (!IsInPlay() && mSeedType == SeedType::SEED_SUNSHROOM)
		{
			aBodyReanim->SetFramesForLayer("anim_bigidle");
		}
		else if (aBodyReanim->TrackExists("anim_idle"))
		{
			float aAnimTime = aBodyReanim->mAnimTime;
			aBodyReanim->StartBlend(20);
			aBodyReanim->SetFramesForLayer("anim_idle");
			aBodyReanim->mAnimTime = aAnimTime;
		}

		if (aBodyReanim->mAnimRate < 2.0f && IsInPlay())
			aBodyReanim->mAnimRate = RandRangeFloat(10.0f, 15.0f);
	}
}

int Plant::GetDamageRangeFlags(PlantWeapon thePlantWeapon)
{
	int aFlags = GetDamageRangeFlagsBase(thePlantWeapon);
	if (mSandboxHypno)
		aFlags |= (1 << static_cast<int>(DamageRangeFlags::DAMAGES_ONLY_MINDCONTROLLED));  // Cheats sandbox: hypnotized plants hit hypnotized zombies
	return aFlags;
}

int Plant::GetDamageRangeFlagsBase(PlantWeapon thePlantWeapon)
{
	switch (mSeedType)
	{
	case SeedType::SEED_CACTUS:
		return thePlantWeapon == PlantWeapon::WEAPON_SECONDARY ? 1 : 2;
	case SeedType::SEED_COBCANNON:
		if (CabbageCannon_Lobs(this))   // PvZ 1.5 (v5.83): cabbages, but the Cabbage Maw's second weapon is his mouth
			return CabbageMaw_Is(this) && thePlantWeapon == PlantWeapon::WEAPON_SECONDARY ? 9 : 13;
		if (KernelMaw_Is(this))   // PvZ 1.5 (v5.94): kernels, and his second weapon is his mouth
			return thePlantWeapon == PlantWeapon::WEAPON_SECONDARY ? 9 : 13;
		return TankMaw_KeepsHeads(this) ? (thePlantWeapon == PlantWeapon::WEAPON_SECONDARY ? 9 : 1) : GatlingCannon_Is(this) || KernelPea_Is(this) ? 13 : GatlingTurret_HasGun(this) ? 1 : TitanChomper_Bites(this) || BroodShroom_Shoots(this) ? 9 : 127;   // PvZ 1.5 (v5.21): the turret's peas hit what a Peashooter's do
	case SeedType::SEED_CHERRYBOMB:
	case SeedType::SEED_JALAPENO:
	case SeedType::SEED_DOOMSHROOM:
		return 127;
	case SeedType::SEED_MELONPULT:
	case SeedType::SEED_CABBAGEPULT:
	case SeedType::SEED_COLDSLAW_PULT:
	case SeedType::SEED_KERNELPULT:
	case SeedType::SEED_WINTERMELON:
		return 13;
	case SeedType::SEED_POTATOMINE:
		return 77;
	case SeedType::SEED_SQUASH:
		return 13;
	case SeedType::SEED_PUFFSHROOM:
	case SeedType::SEED_SEASHROOM:
	case SeedType::SEED_FUMESHROOM:
	case SeedType::SEED_GLOOMSHROOM:
	case SeedType::SEED_CHOMPER:
		return 9;
	case SeedType::SEED_CATTAIL:
		return 11;
	case SeedType::SEED_TANGLEKELP:
		return 5;
	case SeedType::SEED_GIANT_WALLNUT:
		return 17;
	default:
		return 1;
	}
}

bool Plant::IsOnHighGround()
{
	return mBoard && mBoard->mGridSquareType[mPlantCol][mRow] == GridSquareType::GRIDSQUARE_HIGH_GROUND;
}

void Plant::SpikeRockTakeDamage()
{
	Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);

	SpikeweedAttack();

	mPlantHealth -= 50;
	if (mPlantHealth <= 300)
	{
		aBodyReanim->AssignRenderGroupToTrack("bigspike3", RENDER_GROUP_HIDDEN);
	}
	if (mPlantHealth <= 150)
	{
		aBodyReanim->AssignRenderGroupToTrack("bigspike2", RENDER_GROUP_HIDDEN);
	}
	if (mPlantHealth <= 0)
	{
		mApp->PlayFoley(FoleyType::FOLEY_SQUISH);
		Die();
	}
}

bool Plant::IsSpiky()
{
	return mSeedType == SeedType::SEED_SPIKEWEED || mSeedType == SeedType::SEED_SPIKEROCK;
}

void Plant::DoRowAreaDamage(int theDamage, unsigned int theDamageFlags)
{
	int aDamageRangeFlags = GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);
	Rect aAttackRect = GetPlantAttackRect(PlantWeapon::WEAPON_PRIMARY);

	for (Zombie* aZombie : mBoard->mZombies)
	{
		if (aZombie->mDead)
			continue;
		if (Scarecrow_IsCrow(aZombie) && IsSpiky())
			continue;   // PvZ 1.5 (v4.61): it flies
		int aDiffY = aZombie->CoversRow(mRow) ? 0 : (aZombie->mRow - mRow);
		if (mSeedType == SeedType::SEED_GLOOMSHROOM)
		{
			if (aDiffY < -1 || aDiffY > 1)
				continue;
		}
		else if (aDiffY)
			continue;

		if ((mSeedType == SeedType::SEED_FUMESHROOM || mSeedType == SeedType::SEED_GLOOMSHROOM) && SandboxTiles_IsPit(mBoard, mPlantCol, mRow) &&
			!SandboxTiles_ZombieInPit(aZombie) && !aZombie->IsFlying())
			continue;   // PvZ 1.5 (v5.05): fumes don't get over the wall of a Concrete Pit

		if (aZombie->mOnHighGround == IsOnHighGround() && aZombie->EffectedByDamage(aDamageRangeFlags))
		{
			Rect aZombieRect = aZombie->GetZombieRect();
			if (GetRectOverlap(aAttackRect, aZombieRect) > 0)
			{
				int aDamage = IsSpiky() ? LongLawn_SpikeDamage(theDamage) : theDamage;   // PvZ 1.5 (v4.69)
				if ((aZombie->mZombieType == ZombieType::ZOMBIE_ZAMBONI || aZombie->mZombieType == ZombieType::ZOMBIE_CATAPULT) &&
					(TestBit(theDamageFlags, DamageFlags::DAMAGE_SPIKE)))
				{
					aDamage = 1800;

					// PvZ 1.5 (v3.90, Bubba): a popped Jack in the Ball-oon Zombie blows up like a Jack-in-the-Box
					if (aZombie->mJackBalloon && !aZombie->IsDeadOrDying())
					{
						if (mSeedType == SeedType::SEED_SPIKEROCK)
							SpikeRockTakeDamage();
						else
							Die();
						JackBalloon_SpikeExplode(aZombie);
						continue;
					}

					if (mSeedType == SeedType::SEED_SPIKEROCK)
					{
						SpikeRockTakeDamage();
					}
					else
					{
						Die();
					}
				}

				aZombie->TakeDamage(aDamage, theDamageFlags);
				mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
			}
		}
	}
}

PvzpParticleSystem* Plant::AddAttachedParticle(int thePosX, int thePosY, int theRenderPosition, ParticleEffect theEffect)
{
	PvzpParticleSystem* aParticle = mApp->ParticleTryToGet(mParticleID);
	if (aParticle)
		aParticle->ParticleSystemDie();

	PvzpParticleSystem* aNewParticle = mApp->AddPvzpParticle(thePosX, thePosY, theRenderPosition, theEffect);
	if (aNewParticle)
		mParticleID = mApp->ParticleGetID(aNewParticle);

	return aNewParticle;
}

bool Plant::FindTargetAndFire(int theRow, PlantWeapon thePlantWeapon)
{
	Zombie* aZombie = FindTargetZombie(theRow, thePlantWeapon);
	if (aZombie == nullptr && !Cheats_HasEnemyPlantTarget(this, theRow, thePlantWeapon))
		return false;

	EndBlink();
	Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);
	Reanimation* aHeadReanim = mApp->ReanimationTryToGet(mHeadReanimID);

	if (mSeedType == SeedType::SEED_SPLITPEA && thePlantWeapon == PlantWeapon::WEAPON_SECONDARY)
	{
		Reanimation* aHeadReanim2 = mApp->ReanimationGet(mHeadReanimID2);
		aHeadReanim2->StartBlend(20);
		aHeadReanim2->mLoopType = ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD;
		aHeadReanim2->mAnimRate = 35.0f;
		aHeadReanim2->SetFramesForLayer("anim_splitpea_shooting");
		mShootingCounter = 26;
	}
	else if (aHeadReanim && aHeadReanim->TrackExists("anim_shooting"))
	{
		aHeadReanim->StartBlend(20);
		aHeadReanim->mLoopType = ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD;
		aHeadReanim->mAnimRate = 35.0f;
		aHeadReanim->SetFramesForLayer("anim_shooting");

		mShootingCounter = 35;
		if (mSeedType == SeedType::SEED_REPEATER || mSeedType == SeedType::SEED_SPLITPEA || mSeedType == SeedType::SEED_LEFTPEATER)
		{
			aHeadReanim->mAnimRate = 45.0f;
			mShootingCounter = 26;
		}
		else if (mSeedType == SeedType::SEED_GATLINGPEA)
		{
			aHeadReanim->mAnimRate = 38.0f;
			mShootingCounter = 100;
		}
	}
	else if (mState == PlantState::STATE_CACTUS_HIGH)
	{
		PlayBodyReanim("anim_shootinghigh", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 35.0f);
		mShootingCounter = 23;
	}
	else if (mSeedType == SeedType::SEED_GLOOMSHROOM)
	{
		PlayBodyReanim("anim_shooting", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 14.0f);
		mShootingCounter = 200;
	}
	else if (mSeedType == SeedType::SEED_CATTAIL)
	{
		PlayBodyReanim("anim_shooting", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 30.0f);
		mShootingCounter = 50;
	}
	else if (aBodyReanim && aBodyReanim->TrackExists("anim_shooting"))
	{
		PlayBodyReanim("anim_shooting", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 35.0f);

		switch (mSeedType)
		{
		case SeedType::SEED_FUMESHROOM:     mShootingCounter = 50;  break;
		case SeedType::SEED_PUFFSHROOM:     mShootingCounter = 29;  break;
		case SeedType::SEED_SCAREDYSHROOM:  mShootingCounter = 25;  break;
		case SeedType::SEED_CABBAGEPULT:
		case SeedType::SEED_COLDSLAW_PULT: mShootingCounter = 32; break;
		case SeedType::SEED_MELONPULT:
		case SeedType::SEED_WINTERMELON:    mShootingCounter = 36;  break;
		case SeedType::SEED_KERNELPULT:
		{
			if (Sexy::Rand(4) == 0 && CousinPults_Kind(this) == COUSIN_NONE)   // (PvZ 1.5 v5.35: a Popcorn-pult has no butter)
			{
				aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
				aBodyReanim->AssignRenderGroupToPrefix("Cornpult_butter", RENDER_GROUP_NORMAL);
				aBodyReanim->AssignRenderGroupToPrefix("Cornpult_kernal", RENDER_GROUP_HIDDEN);
				mState = PlantState::STATE_KERNELPULT_BUTTER;
			}

			mShootingCounter = 30;
			break;
		}
		case SeedType::SEED_CACTUS:         mShootingCounter = 35;  break;
		default:                            mShootingCounter = 29;  break;
		}
	}
	else
		Fire(aZombie, theRow, thePlantWeapon);

	return true;
}

void Plant::LaunchThreepeater()
{
	int rowAbove = mRow - 1;
	int rowBelow = mRow + 1;

	if ((FindTargetZombie(mRow, PlantWeapon::WEAPON_PRIMARY)) ||
		(mBoard->RowCanHaveZombies(rowAbove) && FindTargetZombie(rowAbove, PlantWeapon::WEAPON_PRIMARY)) ||
		(mBoard->RowCanHaveZombies(rowBelow) && FindTargetZombie(rowBelow, PlantWeapon::WEAPON_PRIMARY)))
	{
		Reanimation* aHeadReanim1 = mApp->ReanimationGet(mHeadReanimID);
		Reanimation* aHeadReanim2 = mApp->ReanimationGet(mHeadReanimID2);
		Reanimation* aHeadReanim3 = mApp->ReanimationGet(mHeadReanimID3);

		if (mBoard->RowCanHaveZombies(rowBelow))
		{
			aHeadReanim1->StartBlend(10);
			aHeadReanim1->mLoopType = ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD;
			aHeadReanim1->mAnimRate = 20.0f;
			aHeadReanim1->SetFramesForLayer("anim_shooting1");
		}

		aHeadReanim2->StartBlend(10);
		aHeadReanim2->mLoopType = ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD;
		aHeadReanim2->mAnimRate = 20.0f;
		aHeadReanim2->SetFramesForLayer("anim_shooting2");

		if (mBoard->RowCanHaveZombies(rowAbove))
		{
			aHeadReanim3->StartBlend(10);
			aHeadReanim3->mLoopType = ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD;
			aHeadReanim3->mAnimRate = 20.0f;
			aHeadReanim3->SetFramesForLayer("anim_shooting3");
		}

		mShootingCounter = 35;
	}
}

bool Plant::FindStarFruitTarget()
{
	if (mRecentlyEatenCountdown > 0)
		return true;

	int aDamageRangeFlags = GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);
	int aCenterStarX = mX + 40;
	int aCenterStarY = mY + 40;
	bool aShort = StarShroom_Is(this);   // PvZ 1.5 (v4.87): only zombies his stars can reach

	for (Zombie* aZombie : mBoard->mZombies)
	{
		if (aZombie->mDead)
			continue;
		if (Forest_ZombieHidden(this, aZombie))
			continue;   // PvZ 1.5 (v4.36)
		Rect aZombieRect = aZombie->GetZombieRect();
		if (aZombie->EffectedByDamage(aDamageRangeFlags))
		{
			if (aZombie->mZombieType == ZombieType::ZOMBIE_BOSS && aZombie->CoversRow(mRow) && mPlantCol >= LawnCols() - 4 && (!aShort || aZombieRect.mX - aCenterStarX < STAR_SHROOM_RANGE * 0.85f))
				return true;

			if (aZombie->mRow == mRow)
			{
				if (aZombieRect.mX + aZombieRect.mWidth < aCenterStarX && (!aShort || aCenterStarX - (aZombieRect.mX + aZombieRect.mWidth) < STAR_SHROOM_RANGE))
					return true;
			}
			else
			{
				if (aZombie->mZombieType == ZombieType::ZOMBIE_DIGGER)
					aZombieRect.mWidth += 10;

				float aProjectileTime = Distance2D(aCenterStarX, aCenterStarY, aZombieRect.mX + aZombieRect.mWidth / 2, aZombieRect.mY + aZombieRect.mHeight / 2) / 3.33f;
				if (aShort && aProjectileTime > STAR_SHROOM_TICKS)
					continue;
				int aZombieHitX = aZombie->ZombieTargetLeadX(aProjectileTime) - aZombieRect.mWidth / 2;
				if ((aZombieHitX + aZombieRect.mWidth > aCenterStarX) && (aZombieHitX < aCenterStarX))
					return true;

				int aCenterZombieX = aZombieHitX + aZombieRect.mWidth / 2;
				int aCenterZombieY = aZombieRect.mY + aZombieRect.mHeight / 2;
				float angle = RAD_TO_DEG(atan2(aCenterZombieY - aCenterStarY, aCenterZombieX - aCenterStarX));
				if (abs(aZombie->mRow - mRow) < 2)
				{
					if ((angle > 20.0f && angle < 40.0f) || (angle < -25.0f && angle > -45.0f))
						return true;
				}
				else
				{
					if ((angle > 25.0f && angle < 35.0f) || (angle < -28.0f && angle > -38.0f))
						return true;
				}
			}
		}
	}

	return false;
}

void Plant::LaunchStarFruit()
{
	if (FindStarFruitTarget())
	{
		PlayBodyReanim("anim_shoot", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 28.0f);
		mShootingCounter = 40;
	}
}

void Plant::StarFruitFire()
{
	mApp->PlayFoley(FoleyType::FOLEY_THROW);

	float aShootAngleX = cos(DEG_TO_RAD(30.0f)) * 3.33f;
	float aShootAngleY = sin(DEG_TO_RAD(30.0f)) * 3.33f;
	for (int i = 0; i < 5; i++)
	{
		Projectile* aProjectile = mBoard->AddProjectile(mX + 25, mY + 25, mRenderOrder - 1, mRow, ProjectileType::PROJECTILE_STAR);
		aProjectile->mDamageRangeFlags = GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);
		aProjectile->mMotionType = ProjectileMotion::MOTION_STAR;
		aProjectile->mShortStar = StarShroom_Is(this);   // PvZ 1.5 (v4.87)

		switch (i)
		{
		case 0:     aProjectile->mVelX = -3.33f;         aProjectile->mVelY = 0.0f;             break;
		case 1:     aProjectile->mVelX = 0.0f;          aProjectile->mVelY = 3.33f;             break;
		case 2:     aProjectile->mVelX = 0.0f;          aProjectile->mVelY = -3.33f;            break;
		case 3:     aProjectile->mVelX = aShootAngleX;  aProjectile->mVelY = aShootAngleY;      break;
		case 4:     aProjectile->mVelX = aShootAngleX;  aProjectile->mVelY = -aShootAngleY;     break;
		default:    PVZP_ASSERT(false);                                                               break;
		}
	}
}

void Plant::UpdateShooter()
{
	if (Primal_Is(this, SeedType::SEED_LUMOS_PEA))
		Gods_LumosBeam(this);   // PvZ 1.5 (v4.21): the Lumos Pea's beam, and its split chrono peas below
	if (VoltShroom_Is(this))
	{
		VoltShroom_Update(this);   // PvZ 1.5 (v4.63): shocks, no fumes
		return;
	}
	if (CopperReed_Is(this))
		return;   // PvZ 1.5 (v5.11): he doesn't shoot (CopperReed_Update)
	if (LightningReed_Is(this) || Zaptail_Is(this))   // (v4.65)
	{
		LightningReed_Update(this);   // PvZ 1.5 (v4.62): zaps, no peas
		return;
	}
	if (MortarZapper_Is(this))
		LightningReed_Update(this);   // PvZ 1.5 (v4.93): his 5 Zaptails; the melons are below
	if (Gods_UpdatePlant(this))
		return;   // PvZ 1.5 (v4.01): Solar Pea's beam, no peas (a Fire Pea next to him also speeds up here)
	if (Primal_Is(this, SeedType::SEED_SCYLLA))
	{
		// PvZ 1.5 (v3.67): Scylla Leviathan sends a homing spore every few ticks on her own clock (faster the more she's fed)
		if (--mLaunchCounter <= 0)
		{
			mLaunchCounter = Primal_GigaLaunch(this, mLaunchRate + Sexy::Rand(4));
			if (Zombie* aZombie = FindTargetZombie(mRow, PlantWeapon::WEAPON_PRIMARY))
			{
				EndBlink();
				mShootingCounter = 6;
				Fire(aZombie, mRow, PlantWeapon::WEAPON_PRIMARY);
			}
		}
		return;
	}
	if (Primal_Is(this, SeedType::SEED_GIGA_CATTAIL) || Primal_Is(this, SeedType::SEED_ELECTRIC_CATTAIL))   // v5.60: the Electric Cattail too, a boosted one lost shots
	{
		// PvZ 1.5 (v3.30): the Giga Cattail shoots on her own clock. The Cattail's usual way (a second shot when the
		// counter is at 50, each shot 31 ticks after its animation starts) lost shots once she was fed, so feeding did nothing.
		mLaunchCounter--;
		bool aFire = false;
		if (mLaunchCounter <= 0)
		{
			mLaunchCounter = Primal_GigaLaunch(this, DeepSea_LaunchTime(this, mLaunchRate - Sexy::Rand(15)));
			aFire = true;
		}
		else
		{
			aFire = Primal_IsSpikeMark(this, mLaunchCounter);
		}
		if (aFire)
		{
			if (Zombie* aZombie = FindTargetZombie(mRow, PlantWeapon::WEAPON_PRIMARY))
			{
				EndBlink();
				mShootingCounter = 12;
				Fire(aZombie, mRow, PlantWeapon::WEAPON_PRIMARY);
			}
		}
		return;
	}

	mLaunchCounter--;
	if (mLaunchCounter <= 0)
	{
		mLaunchCounter = LongLawn_LaunchTime(this, Primal_GigaLaunch(this, DeepSea_LaunchTime(this, mLaunchRate - Sexy::Rand(15))));   // v4.71: 19 Columns' Scaredy-shrooms   // v3.28: a fed Giga Cattail   // PvZ 1.5 (v3.09): faster / slower in the Deep Sea

		if (mSeedType == SeedType::SEED_THREEPEATER)
		{
			LaunchThreepeater();
		}
		else if (mSeedType == SeedType::SEED_STARFRUIT)
		{
			LaunchStarFruit();
		}
		else if (mSeedType == SeedType::SEED_SPLITPEA)
		{
			FindTargetAndFire(mRow, PlantWeapon::WEAPON_PRIMARY);
			FindTargetAndFire(mRow, PlantWeapon::WEAPON_SECONDARY);
		}
		else if (mSeedType == SeedType::SEED_CACTUS)
		{
			if (mState == PlantState::STATE_CACTUS_HIGH)
			{
				FindTargetAndFire(mRow, PlantWeapon::WEAPON_PRIMARY);
			}
			else if (mState == PlantState::STATE_CACTUS_LOW)
			{
				FindTargetAndFire(mRow, PlantWeapon::WEAPON_SECONDARY);
			}
		}
		else if (Primal_Is(this, SeedType::SEED_BEESHOOTER))
		{
			// PvZ 1.5 (v4.36): bees go both ways; UpdateShooting picks which when the shot leaves
			if (!FindTargetAndFire(mRow, PlantWeapon::WEAPON_PRIMARY))
				FindTargetAndFire(mRow, PlantWeapon::WEAPON_SECONDARY);
		}
		else
		{
			FindTargetAndFire(mRow, PlantWeapon::WEAPON_PRIMARY);
		}
	}

	if (mLaunchCounter == 50 && mSeedType == SeedType::SEED_CATTAIL)
	{
		FindTargetAndFire(mRow, PlantWeapon::WEAPON_PRIMARY);
	}
	if (mLaunchCounter == 25)
	{
		if (mSeedType == SeedType::SEED_REPEATER || mSeedType == SeedType::SEED_LEFTPEATER)
		{
			FindTargetAndFire(mRow, PlantWeapon::WEAPON_PRIMARY);
		}
		else if (mSeedType == SeedType::SEED_SPLITPEA)
		{
			FindTargetAndFire(mRow, PlantWeapon::WEAPON_SECONDARY);
		}
	}
}

bool Plant::MakesSun()
{
	if (AcidShroom_Is(this))
		return false;   // PvZ 1.5 (v5.09): only a Sun-shroom underneath
	return mSeedType == SeedType::SEED_SUNFLOWER || mSeedType == SeedType::SEED_TWINSUNFLOWER || mSeedType == SeedType::SEED_SUNSHROOM;
}

void Plant::UpdateProductionPlant()
{
	if (!IsInPlay() || mApp->IsIZombieLevel() || mApp->mGameMode == GameMode::GAMEMODE_UPSELL || mApp->mGameMode == GameMode::GAMEMODE_INTRO)
		return;

	if (mBoard->HasLevelAwardDropped())
		return;

	if ((mSeedType == SeedType::SEED_MARIGOLD || MarigoldSprout_Is(this)) && mBoard->mCurrentWave == mBoard->mNumWaves)   // PvZ 1.5 (v5.31)
	{
		if (mState != PlantState::STATE_MARIGOLD_ENDING)
		{
			mState = PlantState::STATE_MARIGOLD_ENDING;
			mStateCountdown = 6000;
		}
		else if (mStateCountdown <= 0)
			return;
	}

	if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_LAST_STAND && mBoard->mChallenge->mChallengeState != ChallengeState::STATECHALLENGE_LAST_STAND_ONSLAUGHT)
		return;

	mLaunchCounter--;
	if (mLaunchCounter <= 100)
	{
		int aFlashCountdown = PvzpAnimateCurve(100, 0, mLaunchCounter, 0, 100, PvzpCurves::CURVE_LINEAR);
		mEatenFlashCountdown = std::max(mEatenFlashCountdown, aFlashCountdown);
	}
	if (mLaunchCounter <= 0)
	{
		mLaunchCounter = DeepSea_LaunchTime(this, RandRangeInt(mLaunchRate - 150, mLaunchRate));   // PvZ 1.5 (v3.09)
		mApp->PlayFoley(FoleyType::FOLEY_SPAWN_SUN);

		// PvZ 1.5 Rebellion: the rebels' sun plants make sun for the rebels, not for you
		int aRebelSun = mSeedType == SeedType::SEED_TWINSUNFLOWER ? 50 : mSeedType == SeedType::SEED_SUNFLOWER ? 25 :
			mSeedType == SeedType::SEED_SUNSHROOM ? (mState == PlantState::STATE_SUNSHROOM_SMALL ? 15 : 25) : 0;
		if (aRebelSun > 0 && (Cheats_RebelTakesSun(this, aRebelSun) || VersusTeams_TakesSun(this, aRebelSun)))   // (v4.57: Plants vs Plants)
			return;

		if (Primal_MoonBathSun(this))
		{
			// PvZ 1.5 (v3.56): the Moon-bath-shroom's sun, bigger every time
		}
		else if (mSeedType == SeedType::SEED_SUNSHROOM)
		{
			if (mState == PlantState::STATE_SUNSHROOM_SMALL)
			{
				mBoard->AddCoin(mX, mY, CoinType::COIN_SMALLSUN, CoinMotion::COIN_MOTION_FROM_PLANT);
			}
			else
			{
				mBoard->AddCoin(mX, mY, CoinType::COIN_SUN, CoinMotion::COIN_MOTION_FROM_PLANT);
			}
		}
		else if (mSeedType == SeedType::SEED_SUNFLOWER)
		{
			mBoard->AddCoin(mX, mY, Primal_BigSun(this) ? CoinType::COIN_LARGESUN : CoinType::COIN_SUN, CoinMotion::COIN_MOTION_FROM_PLANT);   // PvZ 1.5: Primal Sunflower
		}
		else if (mSeedType == SeedType::SEED_TWINSUNFLOWER)
		{
			mBoard->AddCoin(mX, mY, CoinType::COIN_SUN, CoinMotion::COIN_MOTION_FROM_PLANT);
			mBoard->AddCoin(mX, mY, CoinType::COIN_SUN, CoinMotion::COIN_MOTION_FROM_PLANT);
		}
		else if (mSeedType == SeedType::SEED_MARIGOLD)
		{
			mBoard->AddCoin(mX, mY, (Sexy::Rand(100) < 10) ? CoinType::COIN_GOLD : CoinType::COIN_SILVER, CoinMotion::COIN_MOTION_COIN);
		}
		else if (MarigoldSprout_Is(this))
		{
			mBoard->AddCoin(mX, mY, CoinType::COIN_SILVER, CoinMotion::COIN_MOTION_COIN);   // PvZ 1.5 (v5.31, Bubba): never gold
		}

		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BIG_TIME || CustomMaps_Rule(GameMode::GAMEMODE_CHALLENGE_BIG_TIME))
		{
			if (mSeedType == SeedType::SEED_SUNFLOWER)
			{
				mBoard->AddCoin(mX, mY, CoinType::COIN_SUN, CoinMotion::COIN_MOTION_FROM_PLANT);
			}
			else if (mSeedType == SeedType::SEED_MARIGOLD)
			{
				mBoard->AddCoin(mX, mY, CoinType::COIN_SILVER, CoinMotion::COIN_MOTION_COIN);
			}
		}
	}
}

void Plant::UpdateSunShroom()
{
	Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
	if (mState == PlantState::STATE_SUNSHROOM_SMALL)
	{
		if (mStateCountdown == 0)
		{
			PlayBodyReanim("anim_grow", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 10, 12.0f);
			mState = PlantState::STATE_SUNSHROOM_GROWING;
			mApp->PlayFoley(FoleyType::FOLEY_PLANTGROW);
		}

		UpdateProductionPlant();
	}
	else if (mState == PlantState::STATE_SUNSHROOM_GROWING)
	{
		if (aBodyReanim->mLoopCount > 0)
		{
			PlayBodyReanim("anim_bigidle", ReanimLoopType::REANIM_LOOP, 10, RandRangeFloat(12.0f, 15.0f));
			mState = PlantState::STATE_SUNSHROOM_BIG;
		}
	}
	else
	{
		UpdateProductionPlant();
	}
}

void Plant::UpdateGraveBuster()
{
	if (mState == PlantState::STATE_GRAVEBUSTER_LANDING)
	{
		if (mApp->ReanimationGet(mBodyReanimID)->mLoopCount > 0)
		{
			PlayBodyReanim("anim_idle", ReanimLoopType::REANIM_LOOP, 10, 12.0f);
			mStateCountdown = 400;
			mState = PlantState::STATE_GRAVEBUSTER_EATING;
			AddAttachedParticle(mX + 40, mY + 40, mRenderOrder + 4, ParticleEffect::PARTICLE_GRAVE_BUSTER);
		}
	}
	else if (mState == PlantState::STATE_GRAVEBUSTER_EATING && mStateCountdown == 0)
	{
		GridItem* aGraveStone = mBoard->GetGraveStoneAt(mPlantCol, mRow);
		if (aGraveStone)
		{
			aGraveStone->GridItemDie();
			mBoard->mGravesCleared++;
		}
		else if (GridItem* aScarecrow = Scarecrow_TileAt(mBoard, mPlantCol, mRow))
			aScarecrow->GridItemDie();   // PvZ 1.5 (v4.61, Bubba)

		mApp->AddPvzpParticle(mX + 40, mY + 80, mRenderOrder + 4, ParticleEffect::PARTICLE_GRAVE_BUSTER_DIE);
		Die();
		mBoard->DropLootPiece(mX + 40, mY, 12);
        PlantFood_OnGraveBusterFinish(this);
	}
}

void Plant::PlayBodyReanim(const char* theTrackName, ReanimLoopType theLoopType, int theBlendTime, float theAnimRate)
{
	if (ArmorPumpkin_Is(this) || ArmorTitans_InMagnet())
		return;   // PvZ 1.5 (v5.45): a Magnet-shroom's code, but a Pumpkin's reanim without those tracks (he's a picture anyway)
	Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);

	if (theBlendTime > 0)
		aBodyReanim->StartBlend(theBlendTime);
	if (theAnimRate > 0.0f)
		aBodyReanim->mAnimRate = theAnimRate;

	aBodyReanim->mLoopType = theLoopType;
	aBodyReanim->mLoopCount = 0;
	aBodyReanim->SetFramesForLayer(theTrackName);
}

void Plant::UpdatePotato()
{
	Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);

	if (mState == PlantState::STATE_NOTREADY)
	{
		if (mStateCountdown == 0)
		{
			mApp->AddPvzpParticle(mX + mWidth / 2, mY + mHeight / 2, mRenderOrder, ParticleEffect::PARTICLE_POTATO_MINE_RISE);
			PlayBodyReanim("anim_rise", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 18.0f);
			mState = PlantState::STATE_POTATO_RISING;
			mApp->PlayFoley(FoleyType::FOLEY_DIRT_RISE);
		}
	}
	else if (mState == PlantState::STATE_POTATO_RISING)
	{
		if (aBodyReanim->mLoopCount > 0)
		{
			float aRate = RandRangeFloat(12.0f, 15.0f);
			PlayBodyReanim("anim_armed", ReanimLoopType::REANIM_LOOP, 0, aRate);

			Reanimation* aLightReanim = mApp->AddReanimation(0.0f, 0.0f, mRenderOrder + 2, GetPlantDefinition(mSeedType).mReanimationType);
			aLightReanim->mLoopType = ReanimLoopType::REANIM_LOOP;
			aLightReanim->mAnimRate = aRate - 2.0f;
			aLightReanim->SetFramesForLayer("anim_glow");
			aLightReanim->mFrameCount = 10;
			aLightReanim->ShowOnlyTrack("anim_glow");
			aLightReanim->SetTruncateDisappearingFrames("anim_glow", false);
			mLightReanimID = mApp->ReanimationGetID(aLightReanim);
			aLightReanim->AttachToAnotherReanimation(aBodyReanim, "anim_light");

			mState = PlantState::STATE_POTATO_ARMED;
			mBlinkCountdown = 400 + Sexy::Rand(4000);
		}
	}
	else if (mState == PlantState::STATE_POTATO_ARMED)
	{
		if (FindTargetZombie(mRow, PlantWeapon::WEAPON_PRIMARY))
		{
			DoSpecial();
		}
		else
		{
			Reanimation* aLightReanim = mApp->ReanimationTryToGet(mLightReanimID);
			if (aLightReanim)
			{
				aLightReanim->mFrameCount = PvzpAnimateCurve(200, 50, DistanceToClosestZombie(), 10, 3, PvzpCurves::CURVE_LINEAR);
			}
		}
	}
}

void Plant::UpdateTanglekelp()
{
	if (mState != PlantState::STATE_TANGLEKELP_GRABBING)
	{
		Zombie* aZombie = FindTargetZombie(mRow, PlantWeapon::WEAPON_PRIMARY);
		if (aZombie && (aZombie->mPoseidon == 1 || aZombie->mPoseidon == 3 || aZombie->mPoseidon == 4))
			aZombie = nullptr;   // PvZ 1.5 (v3.22): Poseidon (and v3.26 Giga Poseidon) is too big to pull under
		if (aZombie)
		{
			mApp->PlayFoley(FoleyType::FOLEY_FLOOP);
			mState = PlantState::STATE_TANGLEKELP_GRABBING;
			mStateCountdown = 100;
			auto aGrab = [](Zombie* theZombie) {
				theZombie->PoolSplash(false);
				float aVinesPosX = -13.0f;
				float aVinesPosY = 15.0f;
				if (theZombie->mZombieType == ZombieType::ZOMBIE_SNORKEL)
				{
					aVinesPosX = -43.0f;
					aVinesPosY = 55.0f;
				}
				if (theZombie->mZombiePhase == ZombiePhase::PHASE_DOLPHIN_RIDING)
				{
					aVinesPosX = -20.0f;
					aVinesPosY = 37.0f;
				}
				Reanimation* aGrabReanim = theZombie->AddAttachedReanim(aVinesPosX, aVinesPosY, ReanimationType::REANIM_TANGLEKELP);
				if (aGrabReanim)
				{
					aGrabReanim->SetFramesForLayer("anim_grab");
					aGrabReanim->mAnimRate = 24.0f;
					aGrabReanim->mLoopType = ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD;
				}
			};
			aGrab(aZombie);
			mTargetZombieID = mBoard->ZombieGetID(aZombie);
			mKelpGrabs++;
			mKelpSecondID = ZombieID::ZOMBIEID_NULL;
			if (Zombie* aSecond = DeepSea_KelpPartner(this, aZombie))   // PvZ 1.5 (v3.09): Deep Sea: two at once
			{
				aGrab(aSecond);
				mKelpSecondID = mBoard->ZombieGetID(aSecond);
				mKelpGrabs++;
			}
		}
	}
	else
	{
		if (mStateCountdown == 50)
		{
			Zombie* aZombie = mBoard->ZombieTryToGet(mTargetZombieID);
			if (aZombie)
			{
				aZombie->DragUnder();
				aZombie->PoolSplash(false);
			}
			if (Zombie* aSecond = mBoard->ZombieTryToGet(mKelpSecondID))
			{
				aSecond->DragUnder();
				aSecond->PoolSplash(false);
			}
		}

		if (mStateCountdown == 20)
		{
			int aRenderPosition = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, mRow, 0);
			Reanimation* aSplashReanim = mApp->AddReanimation(mX - 23, mY + 7, aRenderPosition, ReanimationType::REANIM_SPLASH);
			aSplashReanim->OverrideScale(1.3f, 1.3f);

			mApp->AddPvzpParticle(mX + 31, mY + 64, aRenderPosition, ParticleEffect::PARTICLE_PLANTING_POOL);
			mApp->PlayFoley(FoleyType::FOLEY_ZOMBIE_ENTERING_WATER);
		}

		if (mStateCountdown == 0)
		{
			if (Zombie* aSecond = mBoard->ZombieTryToGet(mKelpSecondID))
				aSecond->DieWithLoot();
			mKelpSecondID = ZombieID::ZOMBIEID_NULL;
			if (DeepSea_KelpSecondGrab(this))
			{
				// PvZ 1.5 (v3.09): Deep Sea: it stays for one more zombie
				if (Zombie* aZombie = mBoard->ZombieTryToGet(mTargetZombieID))
					aZombie->DieWithLoot();
				mTargetZombieID = ZombieID::ZOMBIEID_NULL;
				mState = PlantState::STATE_READY;
				return;
			}
			Die();

			Zombie* aZombie = mBoard->ZombieTryToGet(mTargetZombieID);
			if (aZombie)
			{
				aZombie->DieWithLoot();
			}
            PlantFood_OnTanglekelpFinish(this);
		}
	}
}

void Plant::SpikeweedAttack()
{
	PVZP_ASSERT(IsSpiky());

	if (mState != PlantState::STATE_SPIKEWEED_ATTACKING)
	{
		PlayBodyReanim("anim_attack", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 18.0f);
		mApp->PlaySample(SOUND_THROW);

		mState = PlantState::STATE_SPIKEWEED_ATTACKING;
		mStateCountdown = 100;
	}
}

void Plant::UpdateSpikeweed()
{
	Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
	if (mState == PlantState::STATE_SPIKEWEED_ATTACKING)
	{
		if (mStateCountdown == 0)
		{
			mState = PlantState::STATE_NOTREADY;
		}
		else if (mSeedType == SeedType::SEED_SPIKEROCK)
		{
			if (mStateCountdown == 70 || mStateCountdown == 32)
			{
				DoRowAreaDamage(20, 33U);
			}
		}
		else if (mStateCountdown == 75)
		{
			DoRowAreaDamage(20, 33U);
		}

		if (aBodyReanim->mLoopCount > 0)
		{
			PlayIdleAnim(RandRangeFloat(12.0f, 15.0f));
		}
	}
	else if (FindTargetZombie(mRow, PlantWeapon::WEAPON_PRIMARY))
	{
		SpikeweedAttack();
	}
}

void Plant::UpdateScaredyShroom()
{
	if (mShootingCounter > 0)
		return;

	bool aHasZombieNearby = false;

	for (Zombie* aZombie : mBoard->mZombies)
	{
		if (aZombie->mDead)
			continue;
		Rect aZombieRect = aZombie->GetZombieRect();
		int aDiffY = aZombie->CoversRow(mRow) ? 0 : (aZombie->mRow - mRow);
		if (!aZombie->mMindControlled && !aZombie->IsDeadOrDying() && aDiffY <= 1 && aDiffY >= -1 && GetCircleRectOverlap(mX, mY + 20.0f, 120, aZombieRect))
		{
			aHasZombieNearby = true;
			break;
		}
	}

	if (DeepSea_ScaredyScared(this))
		aHasZombieNearby = true;   // PvZ 1.5 (v3.09): the Deep Sea is scary
	if (mLeafMask)
		aHasZombieNearby = false;  // PvZ 1.5 (v3.21): wearing a Leaf Mask: never scared, in the sea or anywhere

	Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
	if (mState == PlantState::STATE_READY)
	{
		if (aHasZombieNearby)
		{
			mState = PlantState::STATE_SCAREDYSHROOM_LOWERING;
			PlayBodyReanim("anim_scared", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 10, 10.0f);
		}
	}
	else if (mState == PlantState::STATE_SCAREDYSHROOM_LOWERING)
	{
		if (aBodyReanim->mLoopCount > 0)
		{
			mState = PlantState::STATE_SCAREDYSHROOM_SCARED;
			PlayBodyReanim("anim_scaredidle", ReanimLoopType::REANIM_LOOP, 10, 0.0f);
		}
	}
	else if (mState == PlantState::STATE_SCAREDYSHROOM_SCARED)
	{
		if (!aHasZombieNearby)
		{
			mState = PlantState::STATE_SCAREDYSHROOM_RAISING;

			float aAnimRate = RandRangeFloat(7.0f, 12.0f);
			PlayBodyReanim("anim_grow", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 10, aAnimRate);
		}
	}
	else if (mState == PlantState::STATE_SCAREDYSHROOM_RAISING)
	{
		if (aBodyReanim->mLoopCount > 0)
		{
			mState = PlantState::STATE_READY;

			float aAnimRate = RandRangeFloat(10.0f, 15.0f);
			PlayIdleAnim(aAnimRate);
		}
	}

	if (mState != PlantState::STATE_READY)
	{
		mLaunchCounter = mLaunchRate;
	}
}

void Plant::UpdateTorchwood()
{
	if (Gods_IsWet(this))
		return;   // PvZ 1.5 (v4.25, Bubba): a wet Torchwood does nothing
	Rect aAttackRect = GetPlantAttackRect(PlantWeapon::WEAPON_PRIMARY);

	for (Projectile* aProjectile : mBoard->mProjectiles)
	{
		if (aProjectile->mDead)
			continue;
		if (aProjectile->mBee > 0 || aProjectile->mHeadDamage > 0)
			continue;   // PvZ 1.5 (v4.36): a bee doesn't catch fire (v5.25: a Tank Maw's zombie heads neither)
		if ((aProjectile->mRow == mRow) &&
			(aProjectile->mProjectileType == ProjectileType::PROJECTILE_PEA || aProjectile->mProjectileType == ProjectileType::PROJECTILE_SNOWPEA))
		{
			Rect aProjectileRect = aProjectile->GetProjectileRect();
			if (GetRectOverlap(aAttackRect, aProjectileRect) >= 10)
			{
				if (aProjectile->mProjectileType == ProjectileType::PROJECTILE_PEA)
				{
					if (mPlantFoodPowered)
						aProjectile->mDamageMult = 3;  // Plant Food: blue fire triples the damage
					aProjectile->ConvertToFireball(mPlantCol);
				}
				else if (aProjectile->mProjectileType == ProjectileType::PROJECTILE_SNOWPEA)
				{
					aProjectile->ConvertToPea(mPlantCol);
				}
			}
		}
	}
}

void Plant::DoSquashDamage()
{
	int aDamageRangeFlags = GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);
	Rect aAttackRect = GetPlantAttackRect(PlantWeapon::WEAPON_PRIMARY);

	for (Zombie* aZombie : mBoard->mZombies)
	{
		if (aZombie->mDead)
			continue;
		if ((aZombie->mRow == mRow || aZombie->CoversRow(mRow)) && aZombie->EffectedByDamage(aDamageRangeFlags))
		{
			Rect aZombieRect = aZombie->GetZombieRect();
			if (GetRectOverlap(aAttackRect, aZombieRect) > (aZombie->mZombieType == ZombieType::ZOMBIE_FOOTBALL ? -20 : 0))
			{
				aZombie->TakeDamage(1800, 18U);
			}
		}
	}
    PlantFood_OnSquashDamage(this);
}

Zombie* Plant::FindSquashTarget()
{
	int aDamageRangeFlags = GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);
	Rect aAttackRect = GetPlantAttackRect(PlantWeapon::WEAPON_PRIMARY);

	int aClosestRange = 0;
	Zombie* aClosestZombie = nullptr;

	for (Zombie* aZombie : mBoard->mZombies)
	{
		if (aZombie->mDead)
			continue;
		if ((aZombie->mRow == mRow || aZombie->CoversRow(mRow)) &&
			aZombie->mHasHead && !Scarecrow_IsCrow(aZombie) && !aZombie->IsTangleKelpTarget() && aZombie->EffectedByDamage(aDamageRangeFlags))
		{
			Rect aZombieRect = aZombie->GetZombieRect();

			if ((
					aZombie->mZombiePhase == ZombiePhase::PHASE_POLEVAULTER_PRE_VAULT && aZombieRect.mX < mX + 20
				) || (
					aZombie->mZombiePhase != ZombiePhase::PHASE_POLEVAULTER_PRE_VAULT &&
					aZombie->mZombiePhase != ZombiePhase::PHASE_POLEVAULTER_IN_VAULT &&
					aZombie->mZombiePhase != ZombiePhase::PHASE_SNORKEL_INTO_POOL &&
					aZombie->mZombiePhase != ZombiePhase::PHASE_DOLPHIN_INTO_POOL &&
					aZombie->mZombiePhase != ZombiePhase::PHASE_DOLPHIN_RIDING &&
					aZombie->mZombiePhase != ZombiePhase::PHASE_DOLPHIN_IN_JUMP &&
					!aZombie->IsBobsledTeamWithSled()
				))
			{
				int aRange = -GetRectOverlap(aAttackRect, aZombieRect);
				if (aRange <= (aZombie->mIsEating ? 110 : 70))
				{
					int aPlantX = aAttackRect.mX;
					if (aZombie->mZombiePhase == ZombiePhase::PHASE_POLEVAULTER_POST_VAULT || aZombie->mZombiePhase == ZombiePhase::PHASE_POLEVAULTER_PRE_VAULT ||
						aZombie->mZombiePhase == ZombiePhase::PHASE_DOLPHIN_WALKING_IN_POOL || aZombie->mZombieType == ZombieType::ZOMBIE_IMP ||
						aZombie->mZombieType == ZombieType::ZOMBIE_FOOTBALL || mApp->IsScaryPotterLevel())
					{
						aPlantX = aAttackRect.mX - 60;
					}

					if (aZombie->IsWalkingBackwards() || aZombieRect.mX + aZombieRect.mWidth >= aPlantX)
					{
						if (mBoard->ZombieGetID(aZombie) == mTargetZombieID)
							return aZombie;

						if (aClosestZombie == nullptr || aRange < aClosestRange)
						{
							aClosestZombie = aZombie;
							aClosestRange = aRange;
						}
					}
				}
			}
		}
	}

	return aClosestZombie;
}

void Plant::UpdateSquash()
{
	[[maybe_unused]] Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);  // unused in Release mode
	PVZP_ASSERT(aBodyReanim);

	if (mState == PlantState::STATE_NOTREADY)
	{
		Zombie* aZombie = FindSquashTarget();
		if (aZombie)
		{
			mTargetZombieID = mBoard->ZombieGetID(aZombie);
			mTargetX = aZombie->ZombieTargetLeadX(0.0f) - mWidth / 2;
			mState = PlantState::STATE_SQUASH_LOOK;
			mStateCountdown = 80;
			PlayBodyReanim(mTargetX < mX ? "anim_lookleft" : "anim_lookright", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 10, 24.0f);
			mApp->PlayFoley(FoleyType::FOLEY_SQUASH_HMM);
		}
	}
	else if (mState == PlantState::STATE_SQUASH_LOOK)
	{
		if (mStateCountdown <= 0)
		{
			PlayBodyReanim("anim_jumpup", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 24.0f);
			mState = PlantState::STATE_SQUASH_PRE_LAUNCH;
			mStateCountdown = 45;
		}
	}
	else if (mState == PlantState::STATE_SQUASH_PRE_LAUNCH)
	{
		if (mStateCountdown <= 0)
		{
			Zombie* aZombie = FindSquashTarget();
			if (aZombie)
			{
				mTargetX = aZombie->ZombieTargetLeadX(30.0f) - mWidth / 2;
			}

			mState = PlantState::STATE_SQUASH_RISING;
			mStateCountdown = 50;
			mRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, mRow, 0);
		}
	}
	else
	{
		int aTargetCol = mBoard->PixelToGridXKeepOnBoard(mTargetX, mY);
		int aDestY = mBoard->GridToPixelY(aTargetCol, mRow) + 8;

		if (mState == PlantState::STATE_SQUASH_RISING)
		{
			mX = PvzpAnimateCurve(50, 20, mStateCountdown, mBoard->GridToPixelX(mPlantCol, mStartRow), mTargetX, PvzpCurves::CURVE_EASE_IN_OUT);
			mY = PvzpAnimateCurve(50, 20, mStateCountdown, mBoard->GridToPixelY(mPlantCol, mStartRow), aDestY - 120, PvzpCurves::CURVE_EASE_IN_OUT);

			if (mStateCountdown == 0)
			{
				PlayBodyReanim("anim_jumpdown", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 0, 60.0f);
				mState = PlantState::STATE_SQUASH_FALLING;
				mStateCountdown = 10;
			}
		}
		else if (mState == PlantState::STATE_SQUASH_FALLING)
		{
			mY = PvzpAnimateCurve(10, 0, mStateCountdown, aDestY - 120, aDestY, PvzpCurves::CURVE_LINEAR);

			if (mStateCountdown == 5)
			{
				DoSquashDamage();
			}

			if (mStateCountdown == 0)
			{
				if (mBoard->IsPoolSquare(aTargetCol, mRow))
				{
					mApp->AddReanimation(mX - 11, mY + 20, mRenderOrder + 1, ReanimationType::REANIM_SPLASH);
					mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
					mApp->PlaySample(SOUND_ZOMBIESPLASH);

					Die();
				}
				else
				{
					mState = PlantState::STATE_SQUASH_DONE_FALLING;
					mStateCountdown = 100;

					mBoard->ShakeBoard(1, 4);
					mApp->PlayFoley(FoleyType::FOLEY_THUMP);
					float aOffsetY = mBoard->StageHasRoof() ? 69.0f : 80.0f;
					mApp->AddPvzpParticle(mX + 40, mY + aOffsetY, mRenderOrder + 4, ParticleEffect::PARTICLE_DUST_SQUASH);
				}
			}
		}
		else if (mState == PlantState::STATE_SQUASH_DONE_FALLING)
		{
			if (mStateCountdown == 0)
			{
				Die();
			}
		}
	}
}

void Plant::UpdateDoomShroom()
{
	if (mIsAsleep || mState == PlantState::STATE_DOINGSPECIAL || NotZen_Holds(this))   // (PvZ 1.5 v5.80)
		return;

	mState = PlantState::STATE_DOINGSPECIAL;
	mDoSpecialCountdown = 100;

	Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);
	PVZP_ASSERT(aBodyReanim);

	aBodyReanim->SetFramesForLayer("anim_explode");
	aBodyReanim->mAnimRate = 23.0f;
	aBodyReanim->mLoopType = ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD;
	aBodyReanim->SetShakeOverride("DoomShroom_head1", 1.0f);
	aBodyReanim->SetShakeOverride("DoomShroom_head2", 2.0f);
	aBodyReanim->SetShakeOverride("DoomShroom_head3", 2.0f);
	mApp->PlayFoley(FoleyType::FOLEY_REVERSE_EXPLOSION);
}

void Plant::UpdateIceShroom()
{
	if (!mIsAsleep && mState != PlantState::STATE_DOINGSPECIAL && !NotZen_Holds(this))   // (PvZ 1.5 v5.80)
	{
		mState = PlantState::STATE_DOINGSPECIAL;
		mDoSpecialCountdown = 100;
	}
}

void Plant::UpdateBlover()
{
	Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
	if (aBodyReanim->mLoopCount > 0 && aBodyReanim->mLoopType != ReanimLoopType::REANIM_LOOP)
	{
		aBodyReanim->SetFramesForLayer("anim_loop");
		aBodyReanim->mLoopType = ReanimLoopType::REANIM_LOOP;
	}
}

void Plant::UpdateFlowerPot()
{
	if (mState == PlantState::STATE_FLOWERPOT_INVULNERABLE && mStateCountdown == 0)
		mState = PlantState::STATE_NOTREADY;
}

void Plant::UpdateLilypad()
{
	if (mState == PlantState::STATE_LILYPAD_INVULNERABLE && mStateCountdown == 0)
		mState = PlantState::STATE_NOTREADY;
}

void Plant::UpdateCoffeeBean()
{
	if (mState == PlantState::STATE_DOINGSPECIAL)
	{
		Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
		if (aBodyReanim->mLoopCount > 0)
		{
			Die();
		}
	}
}

void Plant::UpdateUmbrella()
{
	if (mState == PlantState::STATE_UMBRELLA_TRIGGERED)
	{
		if (mStateCountdown == 0)
		{
			mRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PROJECTILE, mRow + 1, 0);
			mState = PlantState::STATE_UMBRELLA_REFLECTING;
		}
	}
	else if (mState == PlantState::STATE_UMBRELLA_REFLECTING)
	{
		Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
		if (aBodyReanim->mLoopCount > 0)
		{
			PlayIdleAnim(0.0f);
			mState = PlantState::STATE_NOTREADY;
			mRenderOrder = CalcRenderOrder();
		}
	}
}

void Plant::UpdateCobCannon()
{
	if (mState == PlantState::STATE_COBCANNON_ARMING)
	{
		if (mStateCountdown == 0)
		{
			mState = PlantState::STATE_COBCANNON_LOADING;
			PlayBodyReanim("anim_charge", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 12.0f);
		}
	}
	else if (mState == PlantState::STATE_COBCANNON_LOADING)
	{
		Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
		if (aBodyReanim->ShouldTriggerTimedEvent(0.5f))
		{
			mApp->PlayFoley(FoleyType::FOLEY_SHOOP);
		}
		if (aBodyReanim->mLoopCount > 0)
		{
			mState = PlantState::STATE_COBCANNON_READY;
			PlayIdleAnim(12.0f);
		}
	}
	else if (mState == PlantState::STATE_COBCANNON_READY)
	{
		Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
		ReanimatorTrackInstance* aCobTrack = aBodyReanim->GetTrackInstanceByName("CobCannon_cob");
		aCobTrack->mTrackColor = GetFlashingColor(mBoard->mMainCounter, 75);
	}
	else if (mState == PlantState::STATE_COBCANNON_FIRING)
	{
		Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
		if (aBodyReanim->ShouldTriggerTimedEvent(0.48f))
		{
			mApp->PlayFoley(FoleyType::FOLEY_COB_LAUNCH);
		}
	}
}

void Plant::UpdateCactus()
{
	if (mShootingCounter > 0)
		return;

	Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
	if (mState == PlantState::STATE_CACTUS_RISING)
	{
		if (aBodyReanim->mLoopCount > 0)
		{
			mState = PlantState::STATE_CACTUS_HIGH;
			PlayBodyReanim("anim_idlehigh", ReanimLoopType::REANIM_LOOP, 20, 0.0f);
			if (mApp->IsIZombieLevel())
			{
				aBodyReanim->mAnimRate = 0;
			}

			mLaunchCounter = 1;
		}
	}
	else if (mState == PlantState::STATE_CACTUS_HIGH)
	{
		if (FindTargetZombie(mRow, PlantWeapon::WEAPON_PRIMARY) == nullptr)
		{
			mState = PlantState::STATE_CACTUS_LOWERING;
			PlayBodyReanim("anim_lower", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, aBodyReanim->mDefinition->mFPS);
		}
	}
	else if (mState == PlantState::STATE_CACTUS_LOWERING)
	{
		if (aBodyReanim->mLoopCount > 0)
		{
			mState = PlantState::STATE_CACTUS_LOW;
			PlayIdleAnim(0.0f);
		}
	}
	else if (FindTargetZombie(mRow, PlantWeapon::WEAPON_PRIMARY))
	{
		mState = PlantState::STATE_CACTUS_RISING;
		PlayBodyReanim("anim_rise", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, aBodyReanim->mDefinition->mFPS);
		mApp->PlayFoley(FoleyType::FOLEY_PLANTGROW);
	}
}

void Plant::UpdateChomper()
{
	Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);
	if (mState == PlantState::STATE_READY)
	{
		if (FindTargetZombie(mRow, PlantWeapon::WEAPON_PRIMARY) || Cheats_ChomperEnemyPlant(this))
		{
			PlayBodyReanim("anim_bite", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 24.0f);
			mState = PlantState::STATE_CHOMPER_BITING;
			mStateCountdown = 70;
		}
	}
	else if (mState == PlantState::STATE_CHOMPER_BITING)
	{
		if (mStateCountdown == 0)
		{
			mApp->PlayFoley(FoleyType::FOLEY_BIGCHOMP);

			Zombie* aZombie = FindTargetZombie(mRow, PlantWeapon::WEAPON_PRIMARY);
			bool doBite = false;
			if (aZombie)
			{
				if (aZombie->mZombieType == ZombieType::ZOMBIE_GARGANTUAR || aZombie->mZombieType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR ||
					aZombie->mZombieType == ZombieType::ZOMBIE_BOSS || aZombie->mSkyDragon || FootballMech_IsMech(aZombie) || aZombie->mTestZombie)   // PvZ 1.5 (v3.46): too big to swallow
				{
					doBite = true;
				}
			}
			bool doMiss = false;
			Plant* aEnemyPlant = aZombie ? nullptr : Cheats_ChomperEnemyPlant(this);
			if (aEnemyPlant)
			{
				if (aEnemyPlant->mSeedType == SeedType::SEED_HYPNOSHROOM)
				{
					// PvZ 1.5: eating the other side's Hypno-shroom hypnotizes the Chomper onto their side
					mSandboxHypno = !mSandboxHypno;
					mSandboxBackward = !mSandboxBackward;
					mApp->PlaySample(SOUND_MINDCONTROLLED);
				}
				aEnemyPlant->Die();  // Cheats sandbox: chompers eat the other side's plants
				mState = PlantState::STATE_CHOMPER_BITING_GOT_ONE;
				return;
			}
			if (aZombie == nullptr)
			{
				doMiss = true;
			}
			else if (!aZombie->IsImmobilizied())
			{
				if (aZombie->IsBouncingPogo() ||
					aZombie->mZombiePhase == ZombiePhase::PHASE_POLEVAULTER_IN_VAULT || aZombie->mZombiePhase == ZombiePhase::PHASE_POLEVAULTER_PRE_VAULT)
				{
					doMiss = true;
				}
			}

			if (doBite)
			{
				mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
				aZombie->TakeDamage(Primal_ChomperBiteDamage(this, 40), 0U);   // PvZ 1.5: Mega Chomper bites hard
				mState = PlantState::STATE_CHOMPER_BITING_MISSED;
			}
			else if (doMiss)
			{
				mState = PlantState::STATE_CHOMPER_BITING_MISSED;
			}
			else
			{
				aZombie->DieWithLoot();
				mState = PlantState::STATE_CHOMPER_BITING_GOT_ONE;
			}
		}
	}
	else if (mState == PlantState::STATE_CHOMPER_BITING_GOT_ONE)
	{
		if (aBodyReanim->mLoopCount > 0)
		{
			PlayBodyReanim("anim_chew", ReanimLoopType::REANIM_LOOP, 0, 15.0f);
			if (mApp->IsIZombieLevel())
			{
				aBodyReanim->mAnimRate = 0;
			}

			mState = PlantState::STATE_CHOMPER_DIGESTING;
			mStateCountdown = Primal_ChomperDigestTime(this, 4000);   // PvZ 1.5: Mega Chomper chews faster
		}
	}
	else if (mState == PlantState::STATE_CHOMPER_DIGESTING)
	{
		if (mStateCountdown == 0)
		{
			PlayBodyReanim("anim_swallow", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 12.0f);
			mState = PlantState::STATE_CHOMPER_SWALLOWING;
		}
	}
	else if ((mState == PlantState::STATE_CHOMPER_SWALLOWING || mState == PlantState::STATE_CHOMPER_BITING_MISSED) && aBodyReanim->mLoopCount > 0)
	{
		PlayIdleAnim(aBodyReanim->mDefinition->mFPS);
		mState = PlantState::STATE_READY;
	}
}

MagnetItem* Plant::GetFreeMagnetItem()
{
	if (mSeedType == SeedType::SEED_GOLD_MAGNET)
	{
		for (int i = 0; i < MAX_MAGNET_ITEMS; i++)
		{
			if (mMagnetItems[i].mItemType == MagnetItemType::MAGNET_ITEM_NONE)
			{
				return &mMagnetItems[i];
			}
		}

		return nullptr;
	}
	if (MegaMagnet_Is(this))
	{
		// PvZ 1.5 (v4.63): he holds on to all of them until he has rested; the oldest goes if there's no room (Plant Food)
		for (MagnetItem& aItem : mMagnetItems)
			if (aItem.mItemType == MagnetItemType::MAGNET_ITEM_NONE)
				return &aItem;
		for (int i = 1; i < MAX_MAGNET_ITEMS; i++)
			mMagnetItems[i - 1] = mMagnetItems[i];
		mMagnetItems[MAX_MAGNET_ITEMS - 1].mItemType = MagnetItemType::MAGNET_ITEM_NONE;
		return &mMagnetItems[MAX_MAGNET_ITEMS - 1];
	}

	return &mMagnetItems[0];
}

void Plant::MagnetShroomAttactItem(Zombie* theZombie)
{
	mState = PlantState::STATE_MAGNETSHROOM_SUCKING;
	mStateCountdown = 1500;
	PlayBodyReanim("anim_shooting", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 12.0f);
	mApp->PlayFoley(FoleyType::FOLEY_MAGNETSHROOM);
	if (ArmorPumpkin_Armored(this) && theZombie->mZombiePhase == ZombiePhase::PHASE_JACK_IN_THE_BOX_RUNNING)
		ArmorPumpkin_Heal(this, ARMOR_BOX_HEAL);   // PvZ 1.5 (v5.45, Bubba): "gains hp from jack in the boxeses"
	if (MegaMagnet_Is(this))
		mMagnetTaken++;   // PvZ 1.5 (v4.63)

	if (SkyCity_StealJetpack(theZombie))
		return;   // PvZ 1.5: the jetpack goes first, and the zombie drops out of the sky
	if (MegaMagnet_Is(this) && MegaMagnet_CanTake(theZombie))
	{
		MegaMagnet_Take(theZombie, GetFreeMagnetItem());   // PvZ 1.5 (v4.63): cones, newspapers, ghosts, whole piles and Imps
		return;
	}
	if (Cheats_AprilMagnetTry(this, theZombie))
		return;   // PvZ 1.5 (v2.68): 20 buckets are too heavy: it tugs, then the pile flies at it

	MagnetItem* aMagnetItem = GetFreeMagnetItem();
	if (int aPiece = PhantomKnight_MagnetSteal(theZombie); aPiece != MagnetItemType::MAGNET_ITEM_NONE)
	{
		// PvZ 1.5 (v4.63): the next piece of the Phantom Knight's armor
		aMagnetItem->mPosX = theZombie->mPosX + 25.0f;
		aMagnetItem->mPosY = theZombie->mPosY + (aPiece == MagnetItemType::MAGNET_ITEM_PHANTOM_HELMET ? -10.0f : aPiece == MagnetItemType::MAGNET_ITEM_PHANTOM_CULET ? 70.0f : 35.0f);
		aMagnetItem->mDestOffsetX = RandRangeFloat(-10.0f, 10.0f) + 20.0f;
		aMagnetItem->mDestOffsetY = RandRangeFloat(-10.0f, 10.0f) + 15.0f;
		aMagnetItem->mItemType = static_cast<MagnetItemType>(aPiece);
	}
	else if (Hunter_MagnetSteal(theZombie))
	{
		// PvZ 1.5 (v4.47): the Hunter Zombie's rifle
		aMagnetItem->mPosX = theZombie->mPosX - 26.0f;
		aMagnetItem->mPosY = theZombie->mPosY + 50.0f;
		aMagnetItem->mDestOffsetX = RandRangeFloat(-10.0f, 10.0f);
		aMagnetItem->mDestOffsetY = RandRangeFloat(-10.0f, 10.0f) + 10.0f;
		aMagnetItem->mItemType = MagnetItemType::MAGNET_ITEM_RIFLE;
	}
	else if (Gladiantuar_MagnetSteal(theZombie))
	{
		// PvZ 1.5 (v2.92): the plain Gladiantuar's helmet (drawn as a bucket flying off his head; the spot is a guess)
		aMagnetItem->mPosX = theZombie->mPosX + 45.0f - IMAGE_REANIM_ZOMBIE_BUCKET1->GetWidth() / 2;
		aMagnetItem->mPosY = theZombie->mPosY - 40.0f - IMAGE_REANIM_ZOMBIE_BUCKET1->GetHeight() / 2;
		aMagnetItem->mDestOffsetX = RandRangeFloat(-10.0f, 10.0f) + 25.0f;
		aMagnetItem->mDestOffsetY = RandRangeFloat(-10.0f, 10.0f) + 20.0f;
		aMagnetItem->mItemType = MagnetItemType::MAGNET_ITEM_PAIL_1;
	}
	else if (OddHats_IsMetalCone(theZombie))
	{
		OddHats_MagnetTake(theZombie, aMagnetItem);   // PvZ 1.5 (v5.06): the Metal Conehead's cone
	}
	else if (theZombie->mHelmType == HelmType::HELMTYPE_PAIL)
	{
		int aDamageIndex = theZombie->GetHelmDamageIndex();

		theZombie->mHelmHealth = 0;
		theZombie->mHelmType = HelmType::HELMTYPE_NONE;
		theZombie->GetTrackPosition("anim_bucket", aMagnetItem->mPosX, aMagnetItem->mPosY);
		theZombie->ReanimShowPrefix("anim_bucket", RENDER_GROUP_HIDDEN);
		theZombie->ReanimShowPrefix("anim_hair", RENDER_GROUP_NORMAL);

		aMagnetItem->mPosX -= IMAGE_REANIM_ZOMBIE_BUCKET1->GetWidth() / 2;
		aMagnetItem->mPosY -= IMAGE_REANIM_ZOMBIE_BUCKET1->GetHeight() / 2;
		aMagnetItem->mDestOffsetX = RandRangeFloat(-10.0f, 10.0f) + 25.0f;
		aMagnetItem->mDestOffsetY = RandRangeFloat(-10.0f, 10.0f) + 20.0f;
		aMagnetItem->mItemType = static_cast<MagnetItemType>(static_cast<int>(MagnetItemType::MAGNET_ITEM_PAIL_1) + aDamageIndex);
	}
	else if (theZombie->mHelmType == HelmType::HELMTYPE_FOOTBALL)
	{
		int aDamageIndex = theZombie->GetHelmDamageIndex();

		theZombie->mHelmHealth = 0;
		theZombie->mHelmType = HelmType::HELMTYPE_NONE;
		theZombie->GetTrackPosition("zombie_football_helmet", aMagnetItem->mPosX, aMagnetItem->mPosY);
		theZombie->ReanimShowPrefix("zombie_football_helmet", RENDER_GROUP_HIDDEN);
		theZombie->ReanimShowPrefix("anim_hair", RENDER_GROUP_NORMAL);

		aMagnetItem->mPosX += 37.0f;
		aMagnetItem->mPosY -= 60.0f;
		aMagnetItem->mDestOffsetX = RandRangeFloat(-10.0f, 10.0f) + 20.0f;
		aMagnetItem->mDestOffsetY = RandRangeFloat(-10.0f, 10.0f) + 20.0f;
		aMagnetItem->mItemType = static_cast<MagnetItemType>(static_cast<int>(MagnetItemType::MAGNET_ITEM_FOOTBALL_HELMET_1) + aDamageIndex);
	}
	else if (theZombie->mShieldType == ShieldType::SHIELDTYPE_DOOR)
	{
		int aDamageIndex = theZombie->GetShieldDamageIndex();

		theZombie->DetachShield();
		theZombie->mZombiePhase = ZombiePhase::PHASE_ZOMBIE_NORMAL;
		if (!theZombie->mIsEating)
		{
			PVZP_ASSERT(theZombie->mZombieHeight == ZombieHeight::HEIGHT_ZOMBIE_NORMAL);
			theZombie->StartWalkAnim(0);
		}
		theZombie->GetTrackPosition("anim_screendoor", aMagnetItem->mPosX, aMagnetItem->mPosY);

		aMagnetItem->mPosX -= IMAGE_REANIM_ZOMBIE_SCREENDOOR1->GetWidth() / 2;
		aMagnetItem->mPosY -= IMAGE_REANIM_ZOMBIE_SCREENDOOR1->GetHeight() / 2;
		aMagnetItem->mDestOffsetX = RandRangeFloat(-10.0f, 10.0f) + 30.0f;
		aMagnetItem->mDestOffsetY = RandRangeFloat(-10.0f, 10.0f);
		aMagnetItem->mItemType = static_cast<MagnetItemType>(static_cast<int>(MagnetItemType::MAGNET_ITEM_DOOR_1) + aDamageIndex);
	}
	else if (theZombie->mShieldType == ShieldType::SHIELDTYPE_LADDER)
	{
		int aDamageIndex = theZombie->GetShieldDamageIndex();

		theZombie->DetachShield();

		aMagnetItem->mPosX = theZombie->mPosX + 31.0f;
		aMagnetItem->mPosY = theZombie->mPosY + 20.0f;
		aMagnetItem->mPosX -= IMAGE_REANIM_ZOMBIE_LADDER_5->GetWidth() / 2;
		aMagnetItem->mPosY -= IMAGE_REANIM_ZOMBIE_LADDER_5->GetHeight() / 2;
		aMagnetItem->mDestOffsetX = RandRangeFloat(-10.0f, 10.0f) + 30.0f;
		aMagnetItem->mDestOffsetY = RandRangeFloat(-10.0f, 10.0f);
		aMagnetItem->mItemType = static_cast<MagnetItemType>(static_cast<int>(MagnetItemType::MAGNET_ITEM_LADDER_1) + aDamageIndex);
	}
	else if (theZombie->mZombieType == ZombieType::ZOMBIE_POGO)
	{
		theZombie->PogoBreak(16U);
		// ZombieDrawPosition aDrawPos;
		// theZombie->GetDrawPos(aDrawPos);
		theZombie->GetTrackPosition("Zombie_pogo_stick", aMagnetItem->mPosX, aMagnetItem->mPosY);

		aMagnetItem->mPosX += 40.0f - IMAGE_REANIM_ZOMBIE_LADDER_5->GetWidth() / 2;
		aMagnetItem->mPosY += 84.0f - IMAGE_REANIM_ZOMBIE_LADDER_5->GetHeight() / 2;
		aMagnetItem->mDestOffsetX = RandRangeFloat(-10.0f, 10.0f) + 30.0f;
		aMagnetItem->mDestOffsetY = RandRangeFloat(-10.0f, 10.0f);
		aMagnetItem->mItemType = theZombie->mHasArm ? MagnetItemType::MAGNET_ITEM_POGO_1 : MagnetItemType::MAGNET_ITEM_POGO_3;
	}
	else if (theZombie->mZombiePhase == ZombiePhase::PHASE_JACK_IN_THE_BOX_RUNNING)
	{
		theZombie->StopZombieSound();
		theZombie->PickRandomSpeed();
		theZombie->mZombiePhase = ZombiePhase::PHASE_ZOMBIE_NORMAL;
		theZombie->ReanimShowPrefix("Zombie_jackbox_box", RENDER_GROUP_HIDDEN);
		theZombie->ReanimShowPrefix("Zombie_jackbox_handle", RENDER_GROUP_HIDDEN);
		theZombie->GetTrackPosition("Zombie_jackbox_box", aMagnetItem->mPosX, aMagnetItem->mPosY);

		aMagnetItem->mPosX -= IMAGE_REANIM_ZOMBIE_JACKBOX_BOX->GetWidth() / 2;
		aMagnetItem->mPosY -= IMAGE_REANIM_ZOMBIE_JACKBOX_BOX->GetHeight() / 2;
		aMagnetItem->mDestOffsetX = RandRangeFloat(-10.0f, 10.0f) + 20.0f;
		aMagnetItem->mDestOffsetY = RandRangeFloat(-10.0f, 10.0f) + 15.0f;
		aMagnetItem->mItemType = MagnetItemType::MAGNET_ITEM_JACK_IN_THE_BOX;
	}
	else if (theZombie->mZombieType == ZombieType::ZOMBIE_DIGGER)
	{
		theZombie->DiggerLoseAxe();
		theZombie->GetTrackPosition("Zombie_digger_pickaxe", aMagnetItem->mPosX, aMagnetItem->mPosY);

		aMagnetItem->mPosX -= IMAGE_REANIM_ZOMBIE_DIGGER_PICKAXE->GetWidth() / 2;
		aMagnetItem->mPosY -= IMAGE_REANIM_ZOMBIE_DIGGER_PICKAXE->GetHeight() / 2;
		aMagnetItem->mDestOffsetX = RandRangeFloat(-10.0f, 10.0f) + 45.0f;
		aMagnetItem->mDestOffsetY = RandRangeFloat(-10.0f, 10.0f) + 15.0f;
		aMagnetItem->mItemType = MagnetItemType::MAGNET_ITEM_PICK_AXE;
	}
}

// PvZ 1.5 (v5.45): the Armor Pumpkin's middle is half a tile further right than a Magnet-shroom's
static int ArmorShift(const Plant* thePlant)
{
	return ArmorPumpkin_Armored(thePlant) ? 40 : 0;
}

bool Plant::DrawMagnetItemsOnTop()
{
	if (mSeedType == SeedType::SEED_GOLD_MAGNET)
	{
		for (int i = 0; i < MAX_MAGNET_ITEMS; i++)
		{
			if (mMagnetItems[i].mItemType != MagnetItemType::MAGNET_ITEM_NONE)
			{
				return true;
			}
		}

		return false;
	}

	if (mSeedType == SeedType::SEED_MAGNETSHROOM || ArmorPumpkin_Armored(this))   // PvZ 1.5 (v5.45)
	{
		for (int i = 0; i < MAX_MAGNET_ITEMS; i++)
		{
			MagnetItem* aMagnetItem = &mMagnetItems[i];
			if (aMagnetItem->mItemType != MagnetItemType::MAGNET_ITEM_NONE)
			{
				SexyVector2 aVectorToPlant(mX + ArmorShift(this) + aMagnetItem->mDestOffsetX - aMagnetItem->mPosX, mY + aMagnetItem->mDestOffsetY - aMagnetItem->mPosY);
				if (aVectorToPlant.Magnitude() > 20.0f)
				{
					return true;
				}
			}
		}

		return false;
	}

	return false;
}

void Plant::UpdateMagnetShroom()
{
	// PvZ 1.5 (v4.63): what a Mega Magnet-shroom holds is gone 15 seconds after the last thing he took
	bool aMega = MegaMagnet_Is(this);
	auto DropAll = [this]()
	{
		for (MagnetItem& aItem : mMagnetItems)
			aItem.mItemType = MagnetItemType::MAGNET_ITEM_NONE;
		mMagnetTaken = 0;
	};
	if (aMega && mMagnetTaken > 0 && mState == PlantState::STATE_READY && mStateCountdown == 0)
		DropAll();

	for (int i = 0; i < MAX_MAGNET_ITEMS; i++)
	{
		MagnetItem* aMagnetItem = &mMagnetItems[i];
		if (aMagnetItem->mItemType != MagnetItemType::MAGNET_ITEM_NONE)
		{
			SexyVector2 aVectorToPlant(mX + ArmorShift(this) + aMagnetItem->mDestOffsetX - aMagnetItem->mPosX, mY + aMagnetItem->mDestOffsetY - aMagnetItem->mPosY);
			if (aVectorToPlant.Magnitude() > 20.0f)
			{
				aMagnetItem->mPosX += aVectorToPlant.x * 0.05f;
				aMagnetItem->mPosY += aVectorToPlant.y * 0.05f;
			}
		}
	}

	if (mState == PlantState::STATE_MAGNETSHROOM_CHARGING)
	{
		if (mStateCountdown == 0)
		{
			mState = PlantState::STATE_READY;

			float aAnimRate = RandRangeFloat(10.0f, 15.0f);
			PlayBodyReanim("anim_idle", ReanimLoopType::REANIM_LOOP, 30, aAnimRate);
			if (mApp->IsIZombieLevel())
			{
				Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);
				aBodyReanim->mAnimRate = 0.0f;
			}

			mMagnetItems[0].mItemType = MagnetItemType::MAGNET_ITEM_NONE;
			if (aMega)
				DropAll();
		}
	}
	else if (mState == PlantState::STATE_MAGNETSHROOM_SUCKING)
	{
		Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);
		bool aDone = ArmorPumpkin_Armored(this) ? mStateCountdown < 1400 : aBodyReanim->mLoopCount > 0;   // PvZ 1.5 (v5.45)
		if (aDone && aMega && mMagnetTaken < MEGA_MAGNET_ITEMS)
		{
			// PvZ 1.5 (v4.63): a Mega Magnet-shroom is ready for the next one at once
			mState = PlantState::STATE_READY;
			PlayBodyReanim("anim_idle", ReanimLoopType::REANIM_LOOP, 10, mApp->IsIZombieLevel() ? 0.0f : RandRangeFloat(10.0f, 15.0f));
		}
		else if (aDone)
		{
			PlayBodyReanim("anim_nonactive_idle2", ReanimLoopType::REANIM_LOOP, 20, 2.0f);
			if (mApp->IsIZombieLevel())
			{
				aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);
				aBodyReanim->mAnimRate = 0.0f;
			}

			mState = PlantState::STATE_MAGNETSHROOM_CHARGING;
		}
	}
	else
	{
		float aClosestDistance = 0.0f;
		Zombie* aClosestZombie = nullptr;

		for (Zombie* aZombie : mBoard->mZombies)
		{
			if (aZombie->mDead)
				continue;
			int aDiffY = aZombie->mRow - mRow;
			Rect aZombieRect = aZombie->GetZombieRect();

			if (aZombie->mMindControlled)
				continue;

			if (!aZombie->mHasHead)
				continue;

			if (aZombie->mZombieHeight != ZombieHeight::HEIGHT_ZOMBIE_NORMAL || aZombie->mZombiePhase == ZombiePhase::PHASE_RISING_FROM_GRAVE)
				continue;

			if (aZombie->IsDeadOrDying())
				continue;

			if (aZombieRect.mX > LawnRight() || aDiffY > 2 || aDiffY < -2)
				continue;

			if (aZombie->mZombiePhase == ZombiePhase::PHASE_DIGGER_TUNNELING ||
				aZombie->mZombiePhase == ZombiePhase::PHASE_DIGGER_STUNNED ||
				aZombie->mZombiePhase == ZombiePhase::PHASE_DIGGER_WALKING ||
				aZombie->mZombieType == ZombieType::ZOMBIE_POGO)
			{
				if (!aZombie->mHasObject)
					continue;
			}
			else if (!(SkyCity_MagnetCanSteal(aZombie) || Gladiantuar_MagnetCanSteal(aZombie) || Hunter_MagnetCanSteal(aZombie) || PhantomKnight_MagnetCanSteal(aZombie) || (aMega && MegaMagnet_CanTake(aZombie)) ||   // PvZ 1.5 (v2.92): the Gladiantuar's helmet
				OddHats_IsMetalCone(aZombie) ||   // PvZ 1.5 (v5.06)
				(aZombie->mHelmType == HelmType::HELMTYPE_PAIL && !OddHats_IsRubberBucket(aZombie)) ||
				aZombie->mHelmType == HelmType::HELMTYPE_FOOTBALL ||
				aZombie->mShieldType == ShieldType::SHIELDTYPE_DOOR ||
				aZombie->mShieldType == ShieldType::SHIELDTYPE_LADDER ||
				aZombie->mZombiePhase == ZombiePhase::PHASE_JACK_IN_THE_BOX_RUNNING))
				continue;

			if (aZombie->mAprilPull > 0 || aZombie->mAprilFly > 0)
				continue;
			if (FootballMech_IsMech(aZombie))
				continue;   // PvZ 1.5 (v3.46): the Football Mech's helmet is bolted on   // PvZ 1.5 (v2.68): another magnet is already tugging it

			int aRadius = aZombie->mIsEating ? 320 : 270;
			if (aMega)
				aRadius += 80;   // PvZ 1.5 (v4.63): a tile more
			if (GetCircleRectOverlap(mX + ArmorShift(this), mY + 20, aRadius, aZombieRect))
			{
				float aDistance = Distance2D(mX + ArmorShift(this), mY, aZombieRect.mX, aZombieRect.mY);
				aDistance += abs(aDiffY) * 80.0f;

				if (aClosestZombie == nullptr || aDistance < aClosestDistance)
				{
					aClosestZombie = aZombie;
					aClosestDistance = aDistance;
				}
			}
		}

		if (aClosestZombie)
		{
			MagnetShroomAttactItem(aClosestZombie);
			return;
		}

		float aClosestLadderDist = 0.0f;
		GridItem* aClosestLadder = nullptr;

		for (GridItem* aGridItem : mBoard->mGridItems)
		{
			if (aGridItem->mDead)
				continue;
			if (aGridItem->mGridItemType == GridItemType::GRIDITEM_LADDER)
			{
				int aDiffX = abs(aGridItem->mGridX - mPlantCol);
				int aDiffY = abs(aGridItem->mGridY - mRow);
				int aSquareDistance = std::max(aDiffX, aDiffY);
				if (aSquareDistance <= 2)
				{
					float aDistance = aSquareDistance + aDiffY * 0.05f;
					if (aClosestLadder == nullptr || aDistance < aClosestLadderDist)
					{
						aClosestLadder = aGridItem;
						aClosestLadderDist = aDistance;
					}
				}
			}
		}

		if (aClosestLadder)
		{
			mState = PlantState::STATE_MAGNETSHROOM_SUCKING;
			mStateCountdown = 1500;
			PlayBodyReanim("anim_shooting", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 12.0f);
			mApp->PlayFoley(FoleyType::FOLEY_MAGNETSHROOM);

			if (aMega)
				mMagnetTaken++;   // PvZ 1.5 (v4.63)

			aClosestLadder->GridItemDie();

			MagnetItem* aMagnetItem = GetFreeMagnetItem();
			aMagnetItem->mPosX = mBoard->GridToPixelX(aClosestLadder->mGridX, aClosestLadder->mGridY) + 40;
			aMagnetItem->mPosY = mBoard->GridToPixelY(aClosestLadder->mGridX, aClosestLadder->mGridY);
			aMagnetItem->mDestOffsetX = RandRangeFloat(-10.0f, 10.0f) + 10.0f;
			aMagnetItem->mDestOffsetY = RandRangeFloat(-10.0f, 10.0f);
			aMagnetItem->mItemType = MagnetItemType::MAGNET_ITEM_LADDER_PLACED;
		}
	}
}

Coin* Plant::FindGoldMagnetTarget()
{
	Coin* aClosestCoin = nullptr;
	float aClosestDistance = 0.0f;

	for (Coin* aCoin : mBoard->mCoins)
	{
		if (aCoin->mDead)
			continue;
		if (aCoin->IsMoney() && aCoin->mCoinMotion != CoinMotion::COIN_MOTION_FROM_PRESENT && !aCoin->mIsBeingCollected && aCoin->mCoinAge >= 50)
		{
			float aDistance = Distance2D(mX + mWidth / 2, mY + mHeight / 2, aCoin->mPosX + aCoin->mWidth / 2, aCoin->mPosY + aCoin->mHeight / 2);
			if (aClosestCoin == nullptr || aDistance < aClosestDistance)
			{
				aClosestCoin = aCoin;
				aClosestDistance = aDistance;
			}
		}
	}

	return aClosestCoin;
}

void Plant::GoldMagnetFindTargets()
{
	if (GetFreeMagnetItem() == nullptr)
	{
		PVZP_ASSERT(false);
		return;
	}

	for (;;)
	{
		MagnetItem* aMagnetItem = GetFreeMagnetItem();
		if (aMagnetItem == nullptr)
			break;

		Coin* aCoin = FindGoldMagnetTarget();
		if (aCoin == nullptr)
			break;

		aMagnetItem->mPosX = aCoin->mPosX + 15.0f;
		aMagnetItem->mPosY = aCoin->mPosY + 15.0f;
		aMagnetItem->mDestOffsetX = RandRangeFloat(20.0f, 40.0f);
		aMagnetItem->mDestOffsetY = RandRangeFloat(-20.0f, 0.0f) + 20.0f;

		switch (aCoin->mType)
		{
		case CoinType::COIN_SILVER:     aMagnetItem->mItemType = MagnetItemType::MAGNET_ITEM_SILVER_COIN;   break;
		case CoinType::COIN_GOLD:       aMagnetItem->mItemType = MagnetItemType::MAGNET_ITEM_GOLD_COIN;     break;
		case CoinType::COIN_DIAMOND:    aMagnetItem->mItemType = MagnetItemType::MAGNET_ITEM_DIAMOND;       break;
		default:                        PVZP_ASSERT(false);                                                       return;
		}

		aCoin->Die();
	}
}

bool Plant::IsAGoldMagnetAboutToSuck()
{
	for (Plant* aPlant : mBoard->mPlants)
	{
		if (aPlant->mDead)
			continue;
		if (!aPlant->NotOnGround() && aPlant->mSeedType == SeedType::SEED_GOLD_MAGNET && aPlant->mState == PlantState::STATE_MAGNETSHROOM_SUCKING)
		{
			Reanimation* aBodyReanim = mApp->ReanimationGet(aPlant->mBodyReanimID);
			if (aBodyReanim->mAnimTime < 0.5f)
			{
				return true;
			}
		}
	}

	return false;
}

void Plant::UpdateGoldMagnetShroom()
{
	Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);

	bool aIsSuckingCoin = false;
	for (int i = 0; i < MAX_MAGNET_ITEMS; i++)
	{
		MagnetItem* aMagnetItem = &mMagnetItems[i];
		if (aMagnetItem->mItemType != MagnetItemType::MAGNET_ITEM_NONE)
		{
			SexyVector2 aVectorToPlant(mX + ArmorShift(this) + aMagnetItem->mDestOffsetX - aMagnetItem->mPosX, mY + aMagnetItem->mDestOffsetY - aMagnetItem->mPosY);
			float aDistance = aVectorToPlant.Magnitude();
			if (aDistance < 20.0f)
			{
				CoinType aCoinType;
				switch (aMagnetItem->mItemType)
				{
				case MagnetItemType::MAGNET_ITEM_SILVER_COIN:   aCoinType = CoinType::COIN_SILVER;      break;
				case MagnetItemType::MAGNET_ITEM_GOLD_COIN:     aCoinType = CoinType::COIN_GOLD;        break;
				case MagnetItemType::MAGNET_ITEM_DIAMOND:       aCoinType = CoinType::COIN_DIAMOND;     break;
				default:                                        PVZP_ASSERT(false);                           return;
				}

				int aValue = Coin::GetCoinValue(aCoinType);
				mApp->mPlayerInfo->AddCoins(aValue);
				mBoard->mCoinsCollected += aValue;
				mApp->PlayFoley(FoleyType::FOLEY_COIN);

				aMagnetItem->mItemType = MagnetItemType::MAGNET_ITEM_NONE;
			}
			else
			{
				float aSpeed = PvzpAnimateCurveFloatTime(30.0f, 0.0f, aDistance, 0.02f, 0.05f, PvzpCurves::CURVE_LINEAR);
				aMagnetItem->mPosX += aVectorToPlant.x * aSpeed;
				aMagnetItem->mPosY += aVectorToPlant.y * aSpeed;

				aIsSuckingCoin = true;
			}
		}
	}

	if (mState == PlantState::STATE_MAGNETSHROOM_CHARGING)
	{
		if (mStateCountdown == 0)
		{
			mState = PlantState::STATE_READY;
		}
	}
	else if (mState == PlantState::STATE_MAGNETSHROOM_SUCKING)
	{
		if (aBodyReanim->ShouldTriggerTimedEvent(0.4f))
		{
			mApp->PlayFoley(FoleyType::FOLEY_MAGNETSHROOM);
			GoldMagnetFindTargets();
		}

		if (aBodyReanim->mLoopCount > 0 && !aIsSuckingCoin)
		{
			PlayIdleAnim(14.0f);
			mState = PlantState::STATE_MAGNETSHROOM_CHARGING;
			mStateCountdown = RandRangeInt(200, 300);
		}
	}
	else if (!IsAGoldMagnetAboutToSuck() && Sexy::Rand(50) == 0 && FindGoldMagnetTarget())
	{
		mBoard->ShowCoinBank();
		mState = PlantState::STATE_MAGNETSHROOM_SUCKING;
		PlayBodyReanim("anim_attract", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 12.0f);
	}
}

void Plant::RemoveEffects()
{
	mApp->RemoveParticle(mParticleID);
	mApp->RemoveReanimation(mBodyReanimID);
	mApp->RemoveReanimation(mHeadReanimID);
	mApp->RemoveReanimation(mHeadReanimID2);
	mApp->RemoveReanimation(mHeadReanimID3);
	mApp->RemoveReanimation(mLightReanimID);
	mApp->RemoveReanimation(mBlinkReanimID);
	mApp->RemoveReanimation(mSleepingReanimID);
}

void Plant::Squish()
{
	if (NotOnGround())
		return;
	if (JuggerNut_Shields(this))
	{
		JuggerNut_Clank(this);   // PvZ 1.5 (v5.28, Bubba): can't be crushed
		return;
	}
	IZDeluxe_PlantEaten(this);   // PvZ 1.5 (v2.93): a squashed Marigold pays out too

	if (!mIsAsleep)
	{
		if (mSeedType == SeedType::SEED_CHERRYBOMB || mSeedType == SeedType::SEED_JALAPENO ||
			mSeedType == SeedType::SEED_DOOMSHROOM || mSeedType == SeedType::SEED_ICESHROOM)
		{
			DoSpecial();
			return;
		}
		else if (mSeedType == SeedType::SEED_POTATOMINE && mState != PlantState::STATE_NOTREADY)
		{
			DoSpecial();
			return;
		}
	}

	if (mSeedType == SeedType::SEED_SQUASH && mState != PlantState::STATE_NOTREADY)
		return;

	mRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_GRAVE_STONE, mRow, 8);
	mSquished = true;
	mDisappearCountdown = 500;
	mApp->PlayFoley(FoleyType::FOLEY_SQUISH);
	RemoveEffects();

	GridItem* aLadder = mBoard->GetLadderAt(mPlantCol, mRow);
	if (aLadder)
	{
		aLadder->GridItemDie();
	}

	if (mApp->IsIZombieLevel())
	{
		mBoard->mChallenge->IZombiePlantDropRemainingSun(this);
	}
}

void Plant::UpdateBowling()
{
	Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);
	if (aBodyReanim && aBodyReanim->TrackExists("_ground"))
	{
		float aSpeed = aBodyReanim->GetTrackVelocity("_ground");
		if (mSeedType == SeedType::SEED_GIANT_WALLNUT)
		{
			aSpeed *= 2;
		}

		mX -= aSpeed;
		if (mX > LawnRight())
			Die();
	}
	else if (mSandboxBowling)
	{
		// Sandbox: plants without a rolling animation slide along the lane instead
		mX += (mBoard->mMainCounter % 3 != 0) ? 2 : 1;
		if (mX > LawnRight())
		{
			Die();
			return;
		}
	}

	if (mState == PlantState::STATE_BOWLING_UP)
	{
		mY -= 2;
	}
	else if (mState == PlantState::STATE_BOWLING_DOWN)
	{
		mY += 2;
	}
	int aDistToGrid = mBoard->GridToPixelY(0, mRow) - mY;
	if (aDistToGrid < -2 || aDistToGrid > 2)
		return;

	PlantState aNewState = mState;
	if (mState == PlantState::STATE_BOWLING_UP && mRow <= 0)
	{
		aNewState = PlantState::STATE_BOWLING_DOWN;
	}
	else if (mState == PlantState::STATE_BOWLING_DOWN && mRow >= 4)
	{
		aNewState = PlantState::STATE_BOWLING_UP;
	}

	Zombie* aZombie = FindTargetZombie(mRow, PlantWeapon::WEAPON_PRIMARY);
	if (aZombie)
	{
		int aPosX = mX + mWidth / 2;
		int aPosY = mY + mHeight / 2;

		if (mSeedType == SeedType::SEED_EXPLODE_O_NUT)
		{
			mApp->PlayFoley(FoleyType::FOLEY_CHERRYBOMB);
			mApp->PlaySample(SOUND_BOWLINGIMPACT2);

			int aDamageRangeFlags = GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY) | 32U;
			mBoard->KillAllZombiesInRadius(mRow, aPosX, aPosY, 90, 1, true, aDamageRangeFlags);
			mApp->AddPvzpParticle(aPosX, aPosY, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_POWIE);
			mBoard->ShakeBoard(3, -4);

			Die();

			return;
		}

		mApp->PlayFoley(FoleyType::FOLEY_BOWLINGIMPACT);
		mBoard->ShakeBoard(1, -2);

		if (mSeedType == SeedType::SEED_GIANT_WALLNUT)
		{
			aZombie->TakeDamage(1800, 0U);
		}
		else if (aZombie->mShieldType == ShieldType::SHIELDTYPE_DOOR && mState != PlantState::STATE_NOTREADY)
		{
			aZombie->TakeDamage(1800, 0U);
		}
		else if (aZombie->mShieldType != ShieldType::SHIELDTYPE_NONE)
		{
			aZombie->TakeShieldDamage(400, 0U);
		}
		else if (aZombie->mHelmType != HelmType::HELMTYPE_NONE)
		{
			if (aZombie->mHelmType == HelmType::HELMTYPE_PAIL)
			{
				mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);
			}
			else if (aZombie->mHelmType == HelmType::HELMTYPE_TRAFFIC_CONE)
			{
				mApp->PlayFoley(FoleyType::FOLEY_PLASTIC_HIT);
			}

			aZombie->TakeHelmDamage(900, 0U);
		}
		else
		{
			aZombie->TakeDamage(1800, 0U);
		}

		if ((!mApp->IsFirstTimeAdventureMode() || mApp->mPlayerInfo->GetLevel() > 10) && mSeedType == SeedType::SEED_WALLNUT)
		{
			mLaunchCounter++;
			if (mLaunchCounter == 2)
			{
				mApp->PlayFoley(FoleyType::FOLEY_SPAWN_SUN);
				mBoard->AddCoin(aPosX, aPosY, CoinType::COIN_SILVER, CoinMotion::COIN_MOTION_COIN);
			}
			else if (mLaunchCounter == 3)
			{
				mApp->PlayFoley(FoleyType::FOLEY_SPAWN_SUN);
				mBoard->AddCoin(aPosX - 5.0f, aPosY, CoinType::COIN_SILVER, CoinMotion::COIN_MOTION_COIN);
				mBoard->AddCoin(aPosX + 5.0f, aPosY, CoinType::COIN_SILVER, CoinMotion::COIN_MOTION_COIN);
			}
			else if (mLaunchCounter == 4)
			{
				mApp->PlayFoley(FoleyType::FOLEY_SPAWN_SUN);
				mBoard->AddCoin(aPosX - 10.0f, aPosY, CoinType::COIN_SILVER, CoinMotion::COIN_MOTION_COIN);
				mBoard->AddCoin(aPosX, aPosY, CoinType::COIN_SILVER, CoinMotion::COIN_MOTION_COIN);
				mBoard->AddCoin(aPosX + 10.0f, aPosY, CoinType::COIN_SILVER, CoinMotion::COIN_MOTION_COIN);
			}
			else if (mLaunchCounter >= 5)
			{
				mApp->PlayFoley(FoleyType::FOLEY_SPAWN_SUN);
				mBoard->AddCoin(aPosX, aPosY, CoinType::COIN_GOLD, CoinMotion::COIN_MOTION_COIN);
				ReportAchievement::GiveAchievement(mApp, RollSomeHeads, true);
			}
		}

		if (mSeedType != SeedType::SEED_GIANT_WALLNUT)
		{
			if (mRow == 4 || mState == PlantState::STATE_BOWLING_DOWN)
			{
				aNewState = PlantState::STATE_BOWLING_UP;
			}
			else if (mRow == 0 || mState == PlantState::STATE_BOWLING_UP)
			{
				aNewState = PlantState::STATE_BOWLING_DOWN;
			}
			else
			{
				aNewState = Sexy::Rand(2) ? PlantState::STATE_BOWLING_UP : PlantState::STATE_BOWLING_DOWN;
			}
		}
	}

	if (aNewState == PlantState::STATE_BOWLING_UP)
	{
		mRow--;
		mState = PlantState::STATE_BOWLING_UP;
		mRenderOrder = CalcRenderOrder();
	}
	else if (aNewState == PlantState::STATE_BOWLING_DOWN)
	{
		mState = PlantState::STATE_BOWLING_DOWN;
		mRenderOrder = CalcRenderOrder();
		mRow++;
	}
}

void Plant::UpdateAbilities()
{
	if (!IsInPlay())
		return;

	if (mState == PlantState::STATE_DOINGSPECIAL || mSquished)
	{
		mDisappearCountdown--;
		if (mDisappearCountdown < 0)
		{
			Die();
			return;
		}
	}

	if (mWakeUpCounter > 0)
	{
		mWakeUpCounter--;
		if (mWakeUpCounter == 60)
		{
			mApp->PlayFoley(FoleyType::FOLEY_WAKEUP);
		}
		if (mWakeUpCounter == 0)
		{
			SetSleeping(false);
			mCoffeeAwake = true;   // PvZ 1.5 (v3.06)
		}
	}

	Family_UpdatePlant(this);   // PvZ 1.5: Power Mints
	if (mDead)
		return;
	ArmorTitans_UpdateBoost(this);   // PvZ 1.5 (v5.84)

	if (ArmorTitans_Is(this) && !mSquished && mOnBungeeState == PlantOnBungeeState::NOT_ON_BUNGEE)
		ArmorTitans_Update(this);   // PvZ 1.5 (v5.58): his armor doesn't sleep

	if (mIsAsleep || mSquished || mOnBungeeState != PlantOnBungeeState::NOT_ON_BUNGEE)
		return;

	UpdateShooting();

	if (mStateCountdown > 0)
		mStateCountdown--;

	ChardGuard_Update(this);   // PvZ 1.5 (v4.39)
	Blovepeater_Update(this);  // PvZ 1.5 (v4.94)
	CopperReed_Update(this);   // PvZ 1.5 (v5.11)
	Electric_UpdatePower(this);
	MelonCannon_Update(this);  // PvZ 1.5 (v5.42)
	CabbageCannon_Update(this);   // PvZ 1.5 (v5.83)
	KernelMaw_Update(this);       // PvZ 1.5 (v5.94)
	CobTitans_Update(this);

	if (mApp->IsWallnutBowlingLevel() || mSandboxBowling)
	{
		UpdateBowling();
		return;
	}

	if (mSeedType == SeedType::SEED_SQUASH)                                                     UpdateSquash();
	else if (mSeedType == SeedType::SEED_DOOMSHROOM)                                            UpdateDoomShroom();
	else if (mSeedType == SeedType::SEED_MEGA_DOOM)                                             MegaDoom_Update(this);   // PvZ 1.5
	else if (mSeedType == SeedType::SEED_ICESHROOM)                                             UpdateIceShroom();
	else if (BonkChoy_Is(this))                                                                 BonkChoy_Update(this);   // PvZ 1.5 (v4.43)
	else if (LumeShroom_Is(this))                                                               LumeShroom_Update(this);   // PvZ 1.5 (v4.46)
	else if (AcidShroom_Is(this))                                                               AcidShroom_Update(this);   // PvZ 1.5 (v5.09)
	else if (Iceberg_Is(this))                                                                  Iceberg_Update(this);   // PvZ 1.5 (v5.37)
	else if (ElectricCurrant_Is(this))                                                          ElectricCurrant_Update(this);   // PvZ 1.5 (v5.56)
	else if (mSeedType == SeedType::SEED_CHOMPER)                                               UpdateChomper();
	else if (mSeedType == SeedType::SEED_BLOVER)                                                UpdateBlover();
	else if (mSeedType == SeedType::SEED_FLOWERPOT)                                             UpdateFlowerPot();
	else if (mSeedType == SeedType::SEED_LILYPAD)                                               UpdateLilypad();
	else if (mSeedType == SeedType::SEED_IMITATER)                                              UpdateImitater();
	else if (mSeedType == SeedType::SEED_INSTANT_COFFEE)                                        UpdateCoffeeBean();
	else if (mSeedType == SeedType::SEED_UMBRELLA)                                              UpdateUmbrella();
	else if (GatlingTurret_Is(this) || PeanutTitan_Is(this) || ForceShroom_Is(this) || GatlingCannon_Is(this) || GatlingPumpkin_Is(this) || KernelPea_Is(this))        GatlingTurret_Update(this);   // PvZ 1.5 (v5.21)
	else if (TitanChomper_Is(this) || Chompizilla_Is(this) || Chompomelon_Is(this) || ChompOLantern_Is(this) || CabbageMaw_Is(this) || KernelMaw_Is(this))         TitanChomper_Update(this);   // PvZ 1.5 (v5.24)
	else if (TankMaw_Is(this))                                                                  TankMaw_Update(this);   // PvZ 1.5 (v5.25)
	else if (BroodShroom_Shoots(this))                                                          BroodShroom_Update(this);   // PvZ 1.5 (v5.34)
	else if (AnglerShroom_Is(this))                                                             AnglerShroom_Update(this);   // PvZ 1.5 (v5.40)
	else if (mSeedType == SeedType::SEED_COBCANNON && !JuggerNut_Is(this) && !JuggerPumpkin_Is(this) && !MelonCannon_Any(this) && !CabbageCannon_Lobs(this) && !KernelNut_Is(this))   UpdateCobCannon();   // PvZ 1.5 (v5.28): he only stands there
	else if (mSeedType == SeedType::SEED_CACTUS)                                                UpdateCactus();
	else if (mSeedType == SeedType::SEED_MAGNETSHROOM)                                          UpdateMagnetShroom();
	else if (ArmorPumpkin_Is(this))                                                             ArmorPumpkin_Update(this);   // PvZ 1.5 (v5.45)
	else if (mSeedType == SeedType::SEED_GOLD_MAGNET)                                           UpdateGoldMagnetShroom();
	else if (mSeedType == SeedType::SEED_SUNSHROOM)                                             UpdateSunShroom();
	else if (MakesSun() || mSeedType == SeedType::SEED_MARIGOLD || MarigoldSprout_Is(this))                                UpdateProductionPlant();
	else if (mSeedType == SeedType::SEED_GRAVEBUSTER)                                           UpdateGraveBuster();
	else if (mSeedType == SeedType::SEED_TORCHWOOD)                                             UpdateTorchwood();
	else if (mSeedType == SeedType::SEED_POTATOMINE)                                            UpdatePotato();
	else if (mSeedType == SeedType::SEED_SPIKEWEED || mSeedType == SeedType::SEED_SPIKEROCK)    UpdateSpikeweed();
	else if (mSeedType == SeedType::SEED_TANGLEKELP)                                            UpdateTanglekelp();
	else if (mSeedType == SeedType::SEED_SCAREDYSHROOM)                                         UpdateScaredyShroom();

    PlantFood_UpdatePlant(this);
    if (mDead)
        return;

	if (mSubclass == PlantSubClass::SUBCLASS_SHOOTER)
	{
		UpdateShooter();
	}
	if (mDoSpecialCountdown > 0)
	{
		mDoSpecialCountdown--;
		if (mDoSpecialCountdown == 0)
		{
			DoSpecial();
		}
	}
}

bool Plant::IsPartOfUpgradableTo(SeedType theUpgradedType)
{
	if (CousinPults_Kind(this) != COUSIN_NONE)
		return false;   // PvZ 1.5 (v5.35)
	if (theUpgradedType == SeedType::SEED_COBCANNON && mSeedType == SeedType::SEED_KERNELPULT)
	{
		return mBoard->IsValidCobCannonSpot(mPlantCol, mRow) || mBoard->IsValidCobCannonSpot(mPlantCol - 1, mRow);
	}

	return IsUpgradableTo(theUpgradedType);
}

bool Plant::IsUpgradableTo(SeedType theUpgradedType)
{
	if (CousinPults_Kind(this) != COUSIN_NONE)
		return false;   // PvZ 1.5 (v5.35): Popcorn-, Pumpkin- and Cantaloupe-pult stay what they are
	if (theUpgradedType == SeedType::SEED_GATLINGPEA && mSeedType == SeedType::SEED_REPEATER && !Blovepeater_Is(this))   // (PvZ 1.5 v4.94)
	{
		return true;
	}
	if (theUpgradedType == SeedType::SEED_WINTERMELON && mSeedType == SeedType::SEED_MELONPULT && !MortarZapper_Is(this))   // (PvZ 1.5 v4.93)
	{
		return true;
	}
	if (theUpgradedType == SeedType::SEED_TWINSUNFLOWER && mSeedType == SeedType::SEED_SUNFLOWER)
	{
		return true;
	}
	if (theUpgradedType == SeedType::SEED_SPIKEROCK && mSeedType == SeedType::SEED_SPIKEWEED)
	{
		return true;
	}
	if (theUpgradedType == SeedType::SEED_COBCANNON && mSeedType == SeedType::SEED_KERNELPULT)
	{
		return mBoard->IsValidCobCannonSpot(mPlantCol, mRow);
	}
	if (theUpgradedType == SeedType::SEED_GOLD_MAGNET && mSeedType == SeedType::SEED_MAGNETSHROOM && !MegaMagnet_Is(this))   // PvZ 1.5 (v4.63)
	{
		return true;
	}
	if (theUpgradedType == SeedType::SEED_COLDSLAW_PULT && mSeedType == SeedType::SEED_CABBAGEPULT && mMegaFusion != SeedType::SEED_CORNUCOPIA_PULT)   // PvZ 1.5: not on a Cornucopia-pult
	{
		return true;
	}
	if (theUpgradedType == SeedType::SEED_MACADAMIA && mSeedType == SeedType::SEED_PUFFSHROOM && !PultShroom_Lobs(this) && !SporeShooter_Is(this))   // PvZ 1.5 (v4.55): not on a Pult-shroom
	{
		return true;
	}
	if (theUpgradedType == SeedType::SEED_GLOOMSHROOM && mSeedType == SeedType::SEED_FUMESHROOM && !VoltShroom_Is(this))   // PvZ 1.5 (v4.63)
	{
		return true;
	}
	if (theUpgradedType == SeedType::SEED_CATTAIL && mSeedType == SeedType::SEED_LILYPAD)
	{
		Plant* aPlant = mBoard->GetTopPlantAt(mPlantCol, mRow, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
		return aPlant == nullptr || aPlant->mSeedType != SeedType::SEED_CATTAIL;
	}
	return false;
}

void Plant::UpdateReanimColor()
{
	if (!IsOnBoard())
		return;

	Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);
	if (aBodyReanim == nullptr)
		return;

	SeedType aSeedType = mBoard->GetSeedTypeInCursor();
	Color aColorOverride;

	bool isOnGlove = false;
	if (mBoard->mCursorObject->mCursorType == CursorType::CURSOR_TYPE_PLANT_FROM_GLOVE)
	{
		Plant* aPlant = mBoard->mPlants.DataArrayTryToGet(static_cast<unsigned int>(mBoard->mCursorObject->mGlovePlantID));
		if (aPlant && aPlant->mPlantCol == mPlantCol && aPlant->mRow == mRow)
		{
			isOnGlove = true;
		}
	}

	if (isOnGlove)
	{
		aColorOverride = Color(128, 128, 128);
	}
	else if (IsPartOfUpgradableTo(aSeedType) && mBoard->CanPlantAt(mPlantCol, mRow, aSeedType) == PLANTING_OK)
	{
		aColorOverride = GetFlashingColor(mBoard->mMainCounter, 90);
	}
	else if (aSeedType == SeedType::SEED_COBCANNON && mSeedType == SeedType::SEED_KERNELPULT && CousinPults_Kind(this) == COUSIN_NONE && mBoard->CanPlantAt(mPlantCol - 1, mRow, aSeedType) == PLANTING_OK)
	{
		aColorOverride = GetFlashingColor(mBoard->mMainCounter, 90);
	}
	else if (mSeedType == SeedType::SEED_EXPLODE_O_NUT)
	{
		aColorOverride = Color(255, 64, 64);
	}
	else
	{
		aColorOverride = Color(255, 255, 255);
	}

	aBodyReanim->mColorOverride = aColorOverride;

	if (mHighlighted)
	{
		aBodyReanim->mExtraAdditiveColor = Color(255, 255, 255, 196);
		aBodyReanim->mEnableExtraAdditiveDraw = true;
		if (mImitaterType == SeedType::SEED_IMITATER)
		{
			aBodyReanim->mExtraAdditiveColor = Color(255, 255, 255, 92);
		}
	}
	else if (mBeghouledFlashCountdown > 0)
	{
		int anAlpha = PvzpAnimateCurve(50, 0, mBeghouledFlashCountdown % 50, 1, 128, PvzpCurves::CURVE_BOUNCE);
		aBodyReanim->mExtraAdditiveColor = Color(255, 255, 255, anAlpha);
		aBodyReanim->mEnableExtraAdditiveDraw = true;
	}
	else if (mEatenFlashCountdown > 0)
	{
		int aGrayness = std::clamp(mEatenFlashCountdown * 3, 0, mImitaterType == SeedType::SEED_IMITATER ? 128 : 255);
		aBodyReanim->mExtraAdditiveColor = Color(aGrayness, aGrayness, aGrayness);
		aBodyReanim->mEnableExtraAdditiveDraw = true;
	}
	else
	{
		aBodyReanim->mEnableExtraAdditiveDraw = false;
	}

    if (mPlantFoodPowered && mSeedType == SeedType::SEED_TORCHWOOD)
    {
        aBodyReanim->mColorOverride = Color(120, 170, 255, aBodyReanim->mColorOverride.mAlpha);  // blue fire
    }
    else if (mPlantFoodPowered && mSeedType == SeedType::SEED_CACTUS)
    {
        aBodyReanim->mColorOverride = Color(255, 255, 140, aBodyReanim->mColorOverride.mAlpha);  // electrified
    }

    Color aNewPlantTint;
    if (Family_GetPlantTint(mSeedType, aNewPlantTint))
    {
        aBodyReanim->mColorOverride = Color(aNewPlantTint.mRed, aNewPlantTint.mGreen, aNewPlantTint.mBlue, aBodyReanim->mColorOverride.mAlpha);
    }
    if (mSeedType == SeedType::SEED_COLDSLAW_PULT && !mHighlighted)
    {
        // Coldslaw-pult: icy blue glow on top of the tint
        Color aIce(10, 60, 170, 255);
        aBodyReanim->mExtraAdditiveColor = aBodyReanim->mEnableExtraAdditiveDraw ? ColorAdd(aBodyReanim->mExtraAdditiveColor, aIce) : aIce;
        aBodyReanim->mEnableExtraAdditiveDraw = true;
    }

    Color aMegaColor, aMegaAdd;
    if (MegaGatling_Tint(this, aMegaColor, aMegaAdd))
    {
        // PvZ 1.5: a Mega Gatling fused with a Snow Pea looks like a Snow Pea
        aBodyReanim->mColorOverride = Color(aMegaColor.mRed, aMegaColor.mGreen, aMegaColor.mBlue, aBodyReanim->mColorOverride.mAlpha);
        if (!mHighlighted)
        {
            aBodyReanim->mExtraAdditiveColor = aBodyReanim->mEnableExtraAdditiveDraw ? ColorAdd(aBodyReanim->mExtraAdditiveColor, aMegaAdd) : aMegaAdd;
            aBodyReanim->mEnableExtraAdditiveDraw = true;
        }
    }

    Color aPrimalColor;
    if (Primal_Tint(this, aPrimalColor))
    {
        // PvZ 1.5: Primal plants are amber, the Mega Chomper dark purple
        aBodyReanim->mColorOverride = Color(aPrimalColor.mRed, aPrimalColor.mGreen, aPrimalColor.mBlue, aBodyReanim->mColorOverride.mAlpha);
    }

    if (mJellyFreeze > 0)
        aBodyReanim->mColorOverride = Color(150, 205, 255, aBodyReanim->mColorOverride.mAlpha);   // PvZ 1.5 (v3.15): frozen by a zap
    else if (mButtered > 0)
        aBodyReanim->mColorOverride = Color(255, 240, 160, aBodyReanim->mColorOverride.mAlpha);   // PvZ 1.5 (v3.65): buttered
    else if (mWet > 0 && !Primal_Is(this, SeedType::SEED_FIRE_PEA))   // v4.26: a wet Fire Pea uses her watered picture instead
        aBodyReanim->mColorOverride = Color(140, 180, 255, aBodyReanim->mColorOverride.mAlpha);   // PvZ 1.5 (v4.25): a wet fire plant

    if (PlantFood_HasArmor(this))
    {
        // Plant Food armor: steel tint while the extra health lasts
        aBodyReanim->mColorOverride = Color(175, 190, 215, aBodyReanim->mColorOverride.mAlpha);
    }

    if (mSandboxHypno)
    {
        // Cheats sandbox: hypnotized plants are tinted purple like hypnotized zombies
        aBodyReanim->mColorOverride = Color(235, 120, 255, aBodyReanim->mColorOverride.mAlpha);
    }
    if (Blizzard_PlantChilled(this))
    {
        // PvZ 1.5: slowed by an enemy frozen pea: icy blue like a chilled zombie
        aBodyReanim->mColorOverride = Color(130, 180, 255, aBodyReanim->mColorOverride.mAlpha);
    }

    Color aPlantFoodGlow;
    if (!mHighlighted && PlantFood_GetPlantGlow(this, aPlantFoodGlow))
    {
        aBodyReanim->mExtraAdditiveColor = aBodyReanim->mEnableExtraAdditiveDraw ? ColorAdd(aBodyReanim->mExtraAdditiveColor, aPlantFoodGlow) : aPlantFoodGlow;
        aBodyReanim->mEnableExtraAdditiveDraw = true;
    }
    Color aMintGlow;
    if (!mHighlighted && Family_GetBoostGlow(this, aMintGlow))
    {
        aBodyReanim->mExtraAdditiveColor = aBodyReanim->mEnableExtraAdditiveDraw ? ColorAdd(aBodyReanim->mExtraAdditiveColor, aMintGlow) : aMintGlow;
        aBodyReanim->mEnableExtraAdditiveDraw = true;
    }

	if (mBeghouledFlashCountdown > 0)
	{
		int anAlpha = PvzpAnimateCurve(50, 0, mBeghouledFlashCountdown % 50, 1, 128, PvzpCurves::CURVE_BOUNCE);
		aBodyReanim->mExtraOverlayColor = Color(255, 255, 255, anAlpha);
		aBodyReanim->mEnableExtraOverlayDraw = true;
	}
	else
	{
		aBodyReanim->mEnableExtraOverlayDraw = false;
	}

	aBodyReanim->PropogateColorToAttachments();
}

bool Plant::IsOnBoard()
{
	if (!mIsOnBoard)
		return false;

	PVZP_ASSERT(mBoard);
	return true;
}

bool Plant::IsInPlay()
{
	return IsOnBoard() && !NotZen_Waiting() && mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN && mApp->mGameMode != GameMode::GAMEMODE_TREE_OF_WISDOM;
}

void Plant::UpdateReanim()
{
	Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);
	if (aBodyReanim == nullptr)
		return;

	UpdateReanimColor();

	float aOffsetX = mShakeOffsetX;
	float aOffsetY = PlantDrawHeightOffset(mBoard, this, mSeedType, mPlantCol, mRow);
	float aScaleX = 1.0f, aScaleY = 1.0f;
	if ((mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BIG_TIME || CustomMaps_Rule(GameMode::GAMEMODE_CHALLENGE_BIG_TIME)) &&
		(mSeedType == SeedType::SEED_WALLNUT || mSeedType == SeedType::SEED_SUNFLOWER || mSeedType == SeedType::SEED_MARIGOLD))
	{
		aScaleX = 1.5f;
		aScaleY = 1.5f;
		aOffsetX -= 20.0f;
		aOffsetY -= 40.0f;
	}
	if (mSeedType == SeedType::SEED_GIANT_WALLNUT)
	{
		aScaleX = 2.0f;
		aScaleY = 2.0f;
		aOffsetX -= 76.0f;
		aOffsetY -= 64.0f;
	}
	if (mSeedType == SeedType::SEED_INSTANT_COFFEE)
	{
		aScaleX = 0.8f;
		aScaleY = 0.8f;
		aOffsetX += 12.0f;
		aOffsetY += 10.0f;
	}
	if (mSeedType == SeedType::SEED_POTATOMINE)
	{
		aScaleX = 0.8f;
		aScaleY = 0.8f;
		aOffsetX += 12.0f;
		aOffsetY += 12.0f;
	}
	if (mState == PlantState::STATE_GRAVEBUSTER_EATING)
	{
		aOffsetY += PvzpAnimateCurveFloat(400, 0, mStateCountdown, 0.0f, 30.0f, PvzpCurves::CURVE_LINEAR);
	}
	if (mWakeUpCounter > 0)
	{
		float aScaleFactor = PvzpAnimateCurveFloat(70, 0, mWakeUpCounter, 1.0f, 0.8f, PvzpCurves::CURVE_EASE_SIN_WAVE);
		aScaleY *= aScaleFactor;
		aOffsetY += 80.0f - 80.0f * aScaleFactor;
	}

	aBodyReanim->Update();

	if (mSeedType == SeedType::SEED_LEFTPEATER)
	{
		aOffsetX += 80.0f * aScaleX;
		aScaleX *= -1.0f;
	}
	if (mSandboxBackward)
	{
		aOffsetX += 80.0f * aScaleX;
		aScaleX *= -1.0f;
	}

	if (mPottedPlantIndex != -1)
	{
		PottedPlant* aPottedPlant = &mApp->mPlayerInfo->mPottedPlant[mPottedPlantIndex];

		if (aPottedPlant->mFacing == PottedPlant::FacingDirection::FACING_LEFT)
		{
			aOffsetX += 80.0f * aScaleX;
			aScaleX *= -1.0f;
		}

		float aOffsetXStart, aOffsetXEnd;
		float aOffsetYStart, aOffsetYEnd;
		float aScaleStart, aScaleEnd;
		if (aPottedPlant->mPlantAge == PottedPlantAge::PLANTAGE_SMALL)
		{
			aOffsetXStart = 20.0f;
			aOffsetXEnd = 20.0f;
			aOffsetYStart = 40.0f;
			aOffsetYEnd = 40.0f;
			aScaleStart = 0.5f;
			aScaleEnd = 0.5f;
		}
		else if (aPottedPlant->mPlantAge == PottedPlantAge::PLANTAGE_MEDIUM)
		{
			aOffsetXStart = 20.0f;
			aOffsetXEnd = 10.0f;
			aOffsetYStart = 40.0f;
			aOffsetYEnd = 20.0f;
			aScaleStart = 0.5f;
			aScaleEnd = 0.75f;
		}
		else
		{
			aOffsetXStart = 10.0f;
			aOffsetXEnd = 0.0f;
			aOffsetYStart = 20.0f;
			aOffsetYEnd = 0.0f;
			aScaleStart = 0.75f;
			aScaleEnd = 1.0f;
		}

		float aAnimatedOffsetX = PvzpAnimateCurveFloat(100, 0, mStateCountdown, aOffsetXStart, aOffsetXEnd, PvzpCurves::CURVE_LINEAR);
		float aAnimatedOffsetY = PvzpAnimateCurveFloat(100, 0, mStateCountdown, aOffsetYStart, aOffsetYEnd, PvzpCurves::CURVE_LINEAR);
		float aAnimatedScale = PvzpAnimateCurveFloat(100, 0, mStateCountdown, aScaleStart, aScaleEnd, PvzpCurves::CURVE_LINEAR);

		aOffsetX += aAnimatedOffsetX * aScaleX;
		aOffsetY += aAnimatedOffsetY * aScaleY;
		aScaleX *= aAnimatedScale;
		aScaleY *= aAnimatedScale;
		aOffsetX += mApp->mZenGarden->ZenPlantOffsetX(aPottedPlant);
		aOffsetY += mApp->mZenGarden->PlantPottedDrawHeightOffset(mSeedType, aScaleY);
	}

	if (NotZen_Active() && mSeedType != SeedType::SEED_FLOWERPOT && IsOnBoard())   // PvZ 1.5 (v5.47): in a pot like in the Zen Garden, small ones smaller
	{
		float aGrown = NotZen_PlantScale(this);
		aOffsetX += 40.0f * (1.0f - aGrown) * aScaleX;
		aOffsetY += 80.0f * (1.0f - aGrown) * aScaleY;
		aScaleX *= aGrown;
		aScaleY *= aGrown;
		aOffsetY += mApp->mZenGarden->PlantPottedDrawHeightOffset(mSeedType, aScaleY);
	}

	aOffsetY += SkyshooterBob(this);   // PvZ 1.5: a flying Skyshooter or Spinapple bobs
	if (mSeedType == SeedType::SEED_MACADAMIA)
	{
		// PvZ 1.5 Macadamia: just a tiny Wall-nut, sitting where its feet would be
		aOffsetX += 40.0f * aScaleX * (1.0f - MACADAMIA_SCALE);
		aOffsetY += 75.0f * aScaleY * (1.0f - MACADAMIA_SCALE);
		aScaleX *= MACADAMIA_SCALE;
		aScaleY *= MACADAMIA_SCALE;
	}
	if (MegaMagnet_Is(this))
	{
		// PvZ 1.5 (v4.63): a bigger Magnet-shroom
		aOffsetX += 40.0f * aScaleX * (1.0f - MEGA_MAGNET_SCALE);
		aOffsetY += 75.0f * aScaleY * (1.0f - MEGA_MAGNET_SCALE);
		aScaleX *= MEGA_MAGNET_SCALE;
		aScaleY *= MEGA_MAGNET_SCALE;
	}
	if (MegaJalapeno_Is(this))
	{
		// PvZ 1.5 (v4.48): bigger, with his feet where they were
		aOffsetX += 40.0f * aScaleX * (1.0f - MEGA_JALAPENO_SCALE);
		aOffsetY += 75.0f * aScaleY * (1.0f - MEGA_JALAPENO_SCALE);
		aScaleX *= MEGA_JALAPENO_SCALE;
		aScaleY *= MEGA_JALAPENO_SCALE;
	}
	if (mSeedType == SeedType::SEED_SPINAPPLE && IsOnBoard() && ModArt_Get("spinapple") == nullptr)
	{
		// PvZ 1.5 Spinapple: always spinning, like a coin on its edge
		float aSpin = 0.45f + 0.55f * fabsf(cosf((mBoard->mMainCounter + mPlantCol * 17 + mRow * 29) * 0.09f));
		aOffsetX += 40.0f * aScaleX * (1.0f - aSpin);
		aScaleX *= aSpin;
	}
	if (mStreetScale != 1.0f)
	{
		// PvZ 1.5 (v2.50): smaller on Crazy Dave's Street
		aOffsetX *= mStreetScale;
		aOffsetY *= mStreetScale;
		aScaleX *= mStreetScale;
		aScaleY *= mStreetScale;
	}
	aBodyReanim->SetPosition(aOffsetX, aOffsetY);
	aBodyReanim->OverrideScale(aScaleX, aScaleY);
}

void Plant::Update()
{
	bool doUpdate = false;
	if (IsOnBoard() && mApp->mGameScene == GameScenes::SCENE_LEVEL_INTRO && mApp->IsWallnutBowlingLevel())
		doUpdate = true;
	else if (IsOnBoard() && mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
		doUpdate = true;
	else if (IsOnBoard() && mBoard->mCutScene->ShouldRunUpsellBoard())
		doUpdate = true;
	else if (!IsOnBoard() || mApp->mGameScene == GameScenes::SCENE_PLAYING)
		doUpdate = true;

	if (doUpdate && IsOnBoard() && mApp->mGameScene == GameScenes::SCENE_PLAYING)
		Gods_WetUpdate(this);   // PvZ 1.5 (v4.25): fire plants in a Rooted Pumpkin get wet in the tide
	JuggerNut_Settle(this);   // PvZ 1.5 (v5.28)
	if (mCrushWait > 0)
		mCrushWait--;   // PvZ 1.5 (v5.74)
	if (doUpdate && mLeafSlide > 0 && IsOnBoard())
		LeafBlower_SlidePlant(this);   // PvZ 1.5 (v4.40): blown to its new tile
	if (doUpdate && mJellyFreeze > 0 && IsOnBoard() && mApp->mGameScene == GameScenes::SCENE_PLAYING)
	{
		mJellyFreeze--;   // PvZ 1.5 (v3.15): frozen by a Jellyfish Zombie's zap: does nothing until it thaws
		if (mPlantHealth <= 0)
			Die();
		return;
	}
	if (doUpdate && mCocoonTicks > 0 && IsOnBoard() && mApp->mGameScene == GameScenes::SCENE_PLAYING)
	{
		mCocoonTicks--;   // PvZ 1.5 (v4.77): a Cocoon-shroom opening: he's nobody yet
		if (mEatenFlashCountdown > 0)
			mEatenFlashCountdown--;
		if (mPlantHealth <= 0)
			Die();
		return;
	}
	if (doUpdate && mJicamaTicks > 0 && IsOnBoard() && mApp->mGameScene == GameScenes::SCENE_PLAYING)
	{
		JicamaTrick_Update(this);   // PvZ 1.5 (v5.21)
		if (mDead)
			return;
	}
	if (doUpdate && Jicamagicker_Is(this) && IsOnBoard() && mApp->mGameScene == GameScenes::SCENE_PLAYING)
	{
		Jicamagicker_Update(this);   // PvZ 1.5 (v5.08): spins and goes away
		return;
	}
	if (doUpdate && mButtered > 0 && IsOnBoard() && mApp->mGameScene == GameScenes::SCENE_PLAYING)
	{
		mButtered--;   // PvZ 1.5 (v3.65): buttered (kicked butter, a Kernel-pult Zombie): does nothing until it wears off
		if (mPlantHealth <= 0)
			Die();
		return;
	}
	if (doUpdate)
	{
		MegaGatling_Update(this);   // PvZ 1.5: now and then it uses Plant Food by itself
		DeepSea_PlantUpdate(this);  // PvZ 1.5 (v3.26): so does a Sea-shroom in the Deep Sea at night
		UpdateAbilities();
		Animate();

		if (mPlantHealth < 0 || (mPlantHealth == 0 && JuggerNut_IsTough(this)))   // PvZ 1.5 (v5.74): his health stops at 0, so shots could never finish him
			Die();

		UpdateReanim();
	}
}

bool Plant::NotOnGround()
{
	if (mSeedType == SeedType::SEED_SQUASH)
	{
		if (mState == PlantState::STATE_SQUASH_RISING || mState == PlantState::STATE_SQUASH_FALLING || mState == PlantState::STATE_SQUASH_DONE_FALLING)
			return true;
	}

	return mSquished || mOnBungeeState == PlantOnBungeeState::RISING_WITH_BUNGEE || mDead;
}

Reanimation* Plant::AttachBlinkAnim(Reanimation* theReanimBody)
{
	const PlantDefinition& aPlantDef = GetPlantDefinition(mSeedType);
	LawnApp* aApp = (LawnApp*)gSexyAppBase;
	Reanimation* aAnimToAttach = theReanimBody;
	const char* aTrackToPlay = "anim_blink";
	const char* aTrackToAttach = nullptr;

	if (mSeedType == SeedType::SEED_WALLNUT || mSeedType == SeedType::SEED_TALLNUT || mSeedType == SeedType::SEED_SPINAPPLE ||
		mSeedType == SeedType::SEED_EXPLODE_O_NUT || mSeedType == SeedType::SEED_GIANT_WALLNUT)
	{
		int aHit = Rand(10);
		if (aHit < 1 && theReanimBody->TrackExists("anim_blink_twitch"))
		{
			aTrackToPlay = "anim_blink_twitch";
		}
		else
		{
			aTrackToPlay = aHit < 7 ? "anim_blink_twice" : "anim_blink_thrice";
		}
	}
	else if (mSeedType == SeedType::SEED_THREEPEATER || mSeedType == SeedType::SEED_MEGA_THREEPEATER)
	{
		int aHit = Rand(3);
		if (aHit == 0)
		{
			aTrackToPlay = "anim_blink1";
			aTrackToAttach = "anim_face1";
			ReanimatorTrackInstance* aTrackInstance = theReanimBody->GetTrackInstanceByName("anim_head1");
			aAnimToAttach = FindReanimAttachment(aTrackInstance->mAttachmentID);
		}
		else if (aHit == 1)
		{
			aTrackToPlay = "anim_blink2";
			aTrackToAttach = "anim_face2";
			ReanimatorTrackInstance* aTrackInstance = theReanimBody->GetTrackInstanceByName("anim_head2");
			aAnimToAttach = FindReanimAttachment(aTrackInstance->mAttachmentID);
		}
		else
		{
			aTrackToPlay = "anim_blink3";
			aTrackToAttach = "anim_face3";
			ReanimatorTrackInstance* aTrackInstance = theReanimBody->GetTrackInstanceByName("anim_head3");
			aAnimToAttach = FindReanimAttachment(aTrackInstance->mAttachmentID);
		}
	}
	else if (mSeedType == SeedType::SEED_SPLITPEA)
	{
		if (Rand(2) == 0)
		{
			aTrackToPlay = "anim_blink";
			aTrackToAttach = "anim_face";
			aAnimToAttach = mApp->ReanimationTryToGet(mHeadReanimID);
		}
		else
		{
			aTrackToPlay = "anim_blink2";
			aTrackToAttach = "anim_face2";
			aAnimToAttach = mApp->ReanimationTryToGet(mHeadReanimID2);
		}
	}
	else if (mSeedType == SeedType::SEED_TWINSUNFLOWER)
	{
		if (Rand(2) == 0)
		{
			aTrackToPlay = "anim_blink";
			aTrackToAttach = "anim_face";
		}
		else
		{
			aTrackToPlay = "anim_blink2";
			aTrackToAttach = "anim_face2";
		}
	}
	else if (mSeedType == SeedType::SEED_PEASHOOTER || mSeedType == SeedType::SEED_SKYSHOOTER || mSeedType == SeedType::SEED_SNOWPEA || mSeedType == SeedType::SEED_REPEATER || mSeedType == SeedType::SEED_LEFTPEATER || mSeedType == SeedType::SEED_GATLINGPEA ||
		mSeedType == SeedType::SEED_MEGA_GATLING)
	{
		if (theReanimBody->TrackExists("anim_stem"))
		{
			ReanimatorTrackInstance* aTrackInstance = theReanimBody->GetTrackInstanceByName("anim_stem");
			aAnimToAttach = FindReanimAttachment(aTrackInstance->mAttachmentID);
		}
		else if (theReanimBody->TrackExists("anim_idle"))
		{
			ReanimatorTrackInstance* aTrackInstance = theReanimBody->GetTrackInstanceByName("anim_idle");
			aAnimToAttach = FindReanimAttachment(aTrackInstance->mAttachmentID);
		}
	}

	if (aAnimToAttach == nullptr)
	{
		PvzpLogLn("Missing head anim");
		return nullptr;
	}

	if (!theReanimBody->TrackExists(aTrackToPlay))
		return nullptr;

	Reanimation* aBlinkReanim = aApp->mEffectSystem->mReanimationHolder->AllocReanimation(0.0f, 0.0f, 0, aPlantDef.mReanimationType);
	aBlinkReanim->SetFramesForLayer(aTrackToPlay);
	aBlinkReanim->mLoopType = ReanimLoopType::REANIM_PLAY_ONCE_FULL_LAST_FRAME_AND_HOLD;
	aBlinkReanim->mAnimRate = 15.0f;
	aBlinkReanim->mColorOverride = theReanimBody->mColorOverride;

	if (aTrackToAttach && aAnimToAttach->TrackExists(aTrackToAttach))
	{
		aBlinkReanim->AttachToAnotherReanimation(aAnimToAttach, aTrackToAttach);
	}
	else if (aAnimToAttach->TrackExists("anim_face"))
	{
		aBlinkReanim->AttachToAnotherReanimation(aAnimToAttach, "anim_face");
	}
	else if (aAnimToAttach->TrackExists("anim_idle"))
	{
		aBlinkReanim->AttachToAnotherReanimation(aAnimToAttach, "anim_idle");
	}
	else
	{
		PvzpLogLn("Missing anim_idle for blink");
	}

	aBlinkReanim->mFilterEffect = theReanimBody->mFilterEffect;
	return aBlinkReanim;
}

void Plant::DoBlink()
{
	mBlinkCountdown = 400 + Rand(400);

	if (NotOnGround() || mShootingCounter != 0)
		return;

	if (mSeedType == SeedType::SEED_POTATOMINE && mState != PlantState::STATE_POTATO_ARMED)
		return;

	if (mState == PlantState::STATE_CACTUS_RISING || mState == PlantState::STATE_CACTUS_HIGH || mState == PlantState::STATE_CACTUS_LOWERING ||
		mState == PlantState::STATE_MAGNETSHROOM_SUCKING || mState == PlantState::STATE_MAGNETSHROOM_CHARGING)
		return;

	EndBlink();
	Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);
	if (aBodyReanim == nullptr)
		return;

	if ((mSeedType == SeedType::SEED_TALLNUT && aBodyReanim->GetImageOverride("anim_idle") == IMAGE_REANIM_TALLNUT_CRACKED2) ||
		(mSeedType == SeedType::SEED_GARLIC && aBodyReanim->GetImageOverride("anim_face") == IMAGE_REANIM_GARLIC_BODY3))
		return;

	if (mSeedType == SeedType::SEED_WALLNUT || mSeedType == SeedType::SEED_TALLNUT || mSeedType == SeedType::SEED_SPINAPPLE ||
		mSeedType == SeedType::SEED_EXPLODE_O_NUT || mSeedType == SeedType::SEED_GIANT_WALLNUT)
	{
		mBlinkCountdown = 1000 + Rand(1000);
	}

	Reanimation* aBlinkReanim = AttachBlinkAnim(aBodyReanim);
	if (aBlinkReanim)
	{
		mBlinkReanimID = mApp->ReanimationGetID(aBlinkReanim);
	}
	aBodyReanim->AssignRenderGroupToPrefix("anim_eye", RENDER_GROUP_HIDDEN);
}

void Plant::EndBlink()
{
	if (mBlinkReanimID != ReanimationID::REANIMATIONID_NULL)
	{
		mApp->RemoveReanimation(mBlinkReanimID);
		mBlinkReanimID = ReanimationID::REANIMATIONID_NULL;

		Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);
		if (aBodyReanim)
		{
			aBodyReanim->AssignRenderGroupToPrefix("anim_eye", RENDER_GROUP_NORMAL);
		}
	}
}

void Plant::UpdateBlink()
{
	if (mBlinkReanimID != ReanimationID::REANIMATIONID_NULL)
	{
		Reanimation* aBlinkReanim = mApp->ReanimationTryToGet(mBlinkReanimID);
		if (aBlinkReanim == nullptr || aBlinkReanim->mLoopCount > 0)
		{
			EndBlink();
		}
	}

	if (mIsAsleep)
		return;

	if (mBlinkCountdown > 0)
	{
		mBlinkCountdown--;
		if (mBlinkCountdown == 0)
		{
			DoBlink();
		}
	}
}

void Plant::AnimateNuts()
{
	Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);
	if (aBodyReanim == nullptr)
		return;

	Image* aCracked1;
	Image* aCracked2;
	const char* aTrackToOverride;
	if (mSeedType == SeedType::SEED_WALLNUT || mSeedType == SeedType::SEED_SPINAPPLE)
	{
		aCracked1 = IMAGE_REANIM_WALLNUT_CRACKED1;
		aCracked2 = IMAGE_REANIM_WALLNUT_CRACKED2;
		aTrackToOverride = "anim_face";
	}
	else if (mSeedType == SeedType::SEED_TALLNUT)
	{
		aCracked1 = IMAGE_REANIM_TALLNUT_CRACKED1;
		aCracked2 = IMAGE_REANIM_TALLNUT_CRACKED2;
		aTrackToOverride = "anim_idle";
	}
	else return;
	if (ChardGuard_Is(this))
		return;   // PvZ 1.5 (v4.39): no Wall-nut cracks and crumbs

	int aPosX = mX + 40;
	int aPosY = mY + 10;
	if (mSeedType == SeedType::SEED_TALLNUT)
	{
		aPosY -= 32;
	}

	Image* aImageOverride = aBodyReanim->GetImageOverride(aTrackToOverride);
	if (mPlantHealth < mPlantMaxHealth / 3)
	{
		if (aImageOverride != aCracked2)
		{
			aBodyReanim->SetImageOverride(aTrackToOverride, aCracked2);
			mApp->AddPvzpParticle(aPosX, aPosY, mRenderOrder + 4, ParticleEffect::PARTICLE_WALLNUT_EAT_LARGE);
		}
	}
	else if (mPlantHealth < mPlantMaxHealth * 2 / 3)
	{
		if (aImageOverride != aCracked1)
		{
			aBodyReanim->SetImageOverride(aTrackToOverride, aCracked1);
			mApp->AddPvzpParticle(aPosX, aPosY, mRenderOrder + 4, ParticleEffect::PARTICLE_WALLNUT_EAT_LARGE);
		}
	}
	else
	{
		aBodyReanim->SetImageOverride(aTrackToOverride, nullptr);
	}

	if (IsInPlay() && !mApp->IsIZombieLevel())
	{
		if (mRecentlyEatenCountdown > 0)
		{
			aBodyReanim->mAnimRate = 0.1f;
			return;
		}

		if (aBodyReanim->mAnimRate < 1.0f && mOnBungeeState != PlantOnBungeeState::RISING_WITH_BUNGEE)
		{
			aBodyReanim->mAnimRate = RandRangeFloat(10.0f, 15.0f);
		}
	}
}

void Plant::AnimateGarlic()
{
	Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
	Image* aImageOverride = aBodyReanim->GetImageOverride("anim_face");

	if (mPlantHealth < mPlantMaxHealth / 3)
	{
		if (aImageOverride != IMAGE_REANIM_GARLIC_BODY3)
		{
			aBodyReanim->SetImageOverride("anim_face", IMAGE_REANIM_GARLIC_BODY3);
			aBodyReanim->AssignRenderGroupToPrefix("Garlic_stem", RENDER_GROUP_HIDDEN);
		}
	}
	else if (mPlantHealth < mPlantMaxHealth * 2 / 3)
	{
		if (aImageOverride != IMAGE_REANIM_GARLIC_BODY2)
		{
			aBodyReanim->SetImageOverride("anim_face", IMAGE_REANIM_GARLIC_BODY2);
		}
	}
	else
	{
		aBodyReanim->SetImageOverride("anim_face", nullptr);
	}
}

void Plant::AnimatePumpkin()
{
	Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
	Image* aImageOverride = aBodyReanim->GetImageOverride("Pumpkin_front");

	if (mPlantHealth < mPlantMaxHealth / 3)
	{
		if (aImageOverride != IMAGE_REANIM_PUMPKIN_DAMAGE3)
			aBodyReanim->SetImageOverride("Pumpkin_front", IMAGE_REANIM_PUMPKIN_DAMAGE3);
	}
	else if (mPlantHealth < mPlantMaxHealth * 2 / 3)
	{
		if (aImageOverride != IMAGE_REANIM_PUMPKIN_DAMAGE1)
			aBodyReanim->SetImageOverride("Pumpkin_front", IMAGE_REANIM_PUMPKIN_DAMAGE1);
	}
	else
	{
		aBodyReanim->SetImageOverride("Pumpkin_front", nullptr);
	}
}

void Plant::UpdateShooting()
{
	if (NotOnGround() || mShootingCounter == 0)
		return;

	mShootingCounter--;

	if (mSeedType == SeedType::SEED_FUMESHROOM && mShootingCounter == 15)
	{
		int aRenderPosition = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, mRow, 0);
		AddAttachedParticle(mX + 85, mY + 31, aRenderPosition, ParticleEffect::PARTICLE_FUMECLOUD);
		if (LongLawn_FumeRange(1) > 1)
			mApp->AddPvzpParticle(mX + 85 + 340, mY + 31, aRenderPosition, ParticleEffect::PARTICLE_FUMECLOUD);   // PvZ 1.5 (v4.69): twice as far
	}

	if (mSeedType == SeedType::SEED_GLOOMSHROOM)
	{
		if (mShootingCounter == 136 || mShootingCounter == 108 || mShootingCounter == 80 || mShootingCounter == 52)
		{
			int aRenderPosition = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, mRow, 0);
			AddAttachedParticle(mX + 40, mY + 40, aRenderPosition, ParticleEffect::PARTICLE_GLOOMCLOUD);
		}
		if (mShootingCounter == 126 || mShootingCounter == 98 || mShootingCounter == 70 || mShootingCounter == 42)
		{
			Fire(nullptr, mRow, PlantWeapon::WEAPON_PRIMARY);
		}
	}
	else if (mSeedType == SeedType::SEED_GATLINGPEA)
	{
		if (mShootingCounter == 18 || mShootingCounter == 35 || mShootingCounter == 51 || mShootingCounter == 68)
		{
			Fire(nullptr, mRow, PlantWeapon::WEAPON_PRIMARY);
		}
		MegaGatling_VolleyTick(this);   // PvZ 1.5: extra shots from a Mega Gatling's fusion
	}
	else if (mSeedType == SeedType::SEED_CATTAIL)
	{
		if (mShootingCounter == 19 && !Primal_Is(this, SeedType::SEED_GIGA_CATTAIL) && !Primal_Is(this, SeedType::SEED_ELECTRIC_CATTAIL) && !Primal_Is(this, SeedType::SEED_SCYLLA))   // PvZ 1.5 (v3.30): she fires in UpdateShooter
		{
			Zombie* aZombie = FindTargetZombie(mRow, PlantWeapon::WEAPON_PRIMARY);
			if (aZombie)
			{
				Fire(aZombie, mRow, PlantWeapon::WEAPON_PRIMARY);
			}
		}
	}
	else if (mShootingCounter == 1)
	{
		if (mSeedType == SeedType::SEED_THREEPEATER)
		{
			int rowAbove = mRow - 1;
			int rowBelow = mRow + 1;
			Reanimation* aHeadReanim2 = mApp->ReanimationGet(mHeadReanimID2);
			Reanimation* aHeadReanim3 = mApp->ReanimationGet(mHeadReanimID3);
			Reanimation* aHeadReanim1 = mApp->ReanimationGet(mHeadReanimID);

			if (aHeadReanim1->mLoopType == ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD)
			{
				Fire(nullptr, rowBelow, PlantWeapon::WEAPON_PRIMARY);
			}
			if (aHeadReanim2->mLoopType == ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD)
			{
				Fire(nullptr, mRow, PlantWeapon::WEAPON_PRIMARY);
			}
			if (aHeadReanim3->mLoopType == ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD)
			{
				Fire(nullptr, rowAbove, PlantWeapon::WEAPON_PRIMARY);
			}
		}
		else if (mSeedType == SeedType::SEED_SPLITPEA)
		{
			Reanimation* aHeadBackReanim = mApp->ReanimationTryToGet(mHeadReanimID2);
			Reanimation* aHeadFrontReanim = mApp->ReanimationTryToGet(mHeadReanimID);
			if (aHeadFrontReanim->mLoopType == ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD && mLaunchCounter > 25)
			{
				Fire(nullptr, mRow, PlantWeapon::WEAPON_PRIMARY);
			}
			if (aHeadBackReanim->mLoopType == ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD)
			{
				Fire(nullptr, mRow, PlantWeapon::WEAPON_SECONDARY);
			}
		}
		else if (mState == PlantState::STATE_CACTUS_LOW)
		{
			Fire(nullptr, mRow, PlantWeapon::WEAPON_SECONDARY);
		}
		else if (mSeedType == SeedType::SEED_CABBAGEPULT || mSeedType == SeedType::SEED_COLDSLAW_PULT || mSeedType == SeedType::SEED_KERNELPULT || mSeedType == SeedType::SEED_MELONPULT || mSeedType == SeedType::SEED_WINTERMELON || PultShroom_Lobs(this))   // (PvZ 1.5 v4.55)
		{
			PlantWeapon aPlantWeapon = PlantWeapon::WEAPON_PRIMARY;
			if (mState == PlantState::STATE_KERNELPULT_BUTTER)
			{
				Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
				aBodyReanim->AssignRenderGroupToPrefix("Cornpult_butter", RENDER_GROUP_HIDDEN);
				aBodyReanim->AssignRenderGroupToPrefix("Cornpult_kernal", RENDER_GROUP_NORMAL);
				mState = PlantState::STATE_NOTREADY;
				aPlantWeapon = PlantWeapon::WEAPON_SECONDARY;
			}

			Zombie* aZombie = FindTargetZombie(mRow, aPlantWeapon);
			Fire(aZombie, mRow, aPlantWeapon);
		}
		else if (Primal_Is(this, SeedType::SEED_BEESHOOTER) && Forest_ZombieBehind(this))
		{
			// PvZ 1.5 (v4.36): a bee backward, and one forward too if there's a zombie that way
			Fire(nullptr, mRow, PlantWeapon::WEAPON_SECONDARY);
			if (FindTargetZombie(mRow, PlantWeapon::WEAPON_PRIMARY))
				Fire(nullptr, mRow, PlantWeapon::WEAPON_PRIMARY);
		}
		else
		{
			Fire(nullptr, mRow, PlantWeapon::WEAPON_PRIMARY);
		}

		return;
	}

	if (mShootingCounter != 0)
		return;

	Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);
	Reanimation* aHeadReanim = mApp->ReanimationTryToGet(mHeadReanimID);
	if (mSeedType == SeedType::SEED_THREEPEATER)
	{
		Reanimation* aHeadReanim2 = mApp->ReanimationGet(mHeadReanimID2);
		Reanimation* aHeadReanim3 = mApp->ReanimationGet(mHeadReanimID3);

		if (aHeadReanim2->mLoopCount > 0)
		{
			if (aHeadReanim->mLoopType == ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD)
			{
				aHeadReanim->StartBlend(20);
				aHeadReanim->mLoopType = ReanimLoopType::REANIM_LOOP;
				aHeadReanim->SetFramesForLayer("anim_head_idle1");
				aHeadReanim->mAnimRate = aBodyReanim->mAnimRate;
				aHeadReanim->mAnimTime = aBodyReanim->mAnimTime;
			}

			aHeadReanim2->StartBlend(20);
			aHeadReanim2->mLoopType = ReanimLoopType::REANIM_LOOP;
			aHeadReanim2->SetFramesForLayer("anim_head_idle2");
			aHeadReanim2->mAnimRate = aBodyReanim->mAnimRate;
			aHeadReanim2->mAnimTime = aBodyReanim->mAnimTime;

			if (aHeadReanim3->mLoopType == ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD)
			{
				aHeadReanim3->StartBlend(20);
				aHeadReanim3->mLoopType = ReanimLoopType::REANIM_LOOP;
				aHeadReanim3->SetFramesForLayer("anim_head_idle3");
				aHeadReanim3->mAnimRate = aBodyReanim->mAnimRate;
				aHeadReanim3->mAnimTime = aBodyReanim->mAnimTime;
			}

			return;
		}
	}
	else if (mSeedType == SeedType::SEED_SPLITPEA)
	{
		Reanimation* aHeadReanim2 = mApp->ReanimationGet(mHeadReanimID2);

		if (aHeadReanim->mLoopCount > 0)
		{
			aHeadReanim->StartBlend(20);
			aHeadReanim->mLoopType = ReanimLoopType::REANIM_LOOP;
			aHeadReanim->SetFramesForLayer("anim_head_idle");
			aHeadReanim->mAnimRate = aBodyReanim->mAnimRate;
			aHeadReanim->mAnimTime = aBodyReanim->mAnimTime;
		}

		if (aHeadReanim2->mLoopCount > 0)
		{
			aHeadReanim2->StartBlend(20);
			aHeadReanim2->mLoopType = ReanimLoopType::REANIM_LOOP;
			aHeadReanim2->SetFramesForLayer("anim_splitpea_idle");
			aHeadReanim2->mAnimRate = aBodyReanim->mAnimRate;
			aHeadReanim2->mAnimTime = aBodyReanim->mAnimTime;
		}

		return;
	}
	else if (mState == PlantState::STATE_CACTUS_HIGH)
	{
		if (aBodyReanim->mLoopCount > 0)
		{
			PlayBodyReanim("anim_idlehigh", ReanimLoopType::REANIM_LOOP, 20, 0.0f);

			aBodyReanim->mAnimRate = aBodyReanim->mDefinition->mFPS;
			if (mApp->IsIZombieLevel())
			{
				aBodyReanim->mAnimRate = 0.0f;
			}

			return;
		}
	}
	else if (aHeadReanim)
	{
		if (aHeadReanim->mLoopCount > 0)
		{
			aHeadReanim->StartBlend(20);
			aHeadReanim->mLoopType = ReanimLoopType::REANIM_LOOP;
			aHeadReanim->SetFramesForLayer("anim_head_idle");
			aHeadReanim->mAnimRate = aBodyReanim->mAnimRate;
			aHeadReanim->mAnimTime = aBodyReanim->mAnimTime;
			return;
		}
	}
	else if (mSeedType == SeedType::SEED_COBCANNON)
	{
		if (aBodyReanim->mLoopCount > 0)
		{
			mState = PlantState::STATE_COBCANNON_ARMING;
			mStateCountdown = CobTitans_ReloadTicks(this, LongLawn_CobTime(3000));   // PvZ 1.5 (v5.83)
			PlayBodyReanim("anim_unarmed_idle", ReanimLoopType::REANIM_LOOP, 20, aBodyReanim->mDefinition->mFPS);
			return;
		}
	}
	else if (aBodyReanim && aBodyReanim->mLoopCount > 0)
	{
		PlayIdleAnim(aBodyReanim->mDefinition->mFPS);
		return;
	}

	mShootingCounter = 1;
}

void Plant::Animate()
{
	if ((mSeedType == SeedType::SEED_CHERRYBOMB || mSeedType == SeedType::SEED_JALAPENO) && mApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
	{
		mShakeOffsetX = RandRangeFloat(-1.0f, 1.0f);
		mShakeOffsetY = RandRangeFloat(-1.0f, 1.0f);
	}

	if (mRecentlyEatenCountdown > 0)
	{
		mRecentlyEatenCountdown--;
	}
	if (mEatenFlashCountdown > 0)
	{
		mEatenFlashCountdown--;
	}
	if (mBeghouledFlashCountdown > 0)
	{
		mBeghouledFlashCountdown--;
	}

	if (mSquished)
	{
		mFrame = 0;
		return;
	}

	if (mSeedType == SeedType::SEED_WALLNUT || mSeedType == SeedType::SEED_TALLNUT || mSeedType == SeedType::SEED_SPINAPPLE)
	{
		AnimateNuts();
	}
	else if (mSeedType == SeedType::SEED_GARLIC)
	{
		AnimateGarlic();
	}
	else if (mSeedType == SeedType::SEED_PUMPKINSHELL && !ArmorPumpkin_Is(this))
	{
		AnimatePumpkin();
	}

	UpdateBlink();

	if (mAnimPing)
	{
		if (mAnimCounter < mFrameLength * mNumFrames - 1)
		{
			mAnimCounter++;
		}
		else
		{
			mAnimPing = false;
			mAnimCounter -= mFrameLength;
		}
	}
	else if (mAnimCounter > 0)
	{
		mAnimCounter--;
	}
	else
	{
		mAnimPing = true;
		mAnimCounter += mFrameLength;
	}
	mFrame = mAnimCounter / mFrameLength;
}

float PlantFlowerPotHeightOffset(SeedType theSeedType, float theFlowerPotScale)
{
	float aHeightOffset = -5.0f * theFlowerPotScale;
	float aScaleOffsetFix = 0.0f;

	switch (theSeedType)
	{
	case SeedType::SEED_CHOMPER:
	case SeedType::SEED_PLANTERN:
		aHeightOffset -= 5.0f;
		break;
	case SeedType::SEED_SCAREDYSHROOM:
		aHeightOffset += 5.0f;
		aScaleOffsetFix -= 8.0f;
		break;
	case SeedType::SEED_SUNSHROOM:
	case SeedType::SEED_PUFFSHROOM:
		aScaleOffsetFix -= 4.0f;
		break;
	case SeedType::SEED_HYPNOSHROOM:
	case SeedType::SEED_MAGNETSHROOM:
	case SeedType::SEED_PEASHOOTER:
	case SeedType::SEED_SKYSHOOTER:
	case SeedType::SEED_REPEATER:
	case SeedType::SEED_LEFTPEATER:
	case SeedType::SEED_SNOWPEA:
	case SeedType::SEED_THREEPEATER:
	case SeedType::SEED_MEGA_THREEPEATER:
	case SeedType::SEED_SUNFLOWER:
	case SeedType::SEED_MARIGOLD:
	case SeedType::SEED_CABBAGEPULT:
	case SeedType::SEED_MELONPULT:
	case SeedType::SEED_TANGLEKELP:
	case SeedType::SEED_BLOVER:
	case SeedType::SEED_SPIKEWEED:
		aScaleOffsetFix -= 8.0f;
		break;
	case SeedType::SEED_SEASHROOM:
	case SeedType::SEED_POTATOMINE:
		aScaleOffsetFix -= 4.0f;
		break;
	case SeedType::SEED_LILYPAD:
		aScaleOffsetFix -= 16.0f;
		break;
	case SeedType::SEED_INSTANT_COFFEE:
		aScaleOffsetFix -= 20.0f;
		break;
	default:
		break;
	}

	return aHeightOffset + (theFlowerPotScale * aScaleOffsetFix - aScaleOffsetFix);
}

float PlantDrawHeightOffset(Board* theBoard, Plant* thePlant, SeedType theSeedType, int theCol, int theRow)
{
	float aHeightOffset = 0.0f;
	Plant* aFlowerPot = theBoard ? theBoard->GetFlowerPotAt(theCol, theRow) : nullptr;

	bool doFloating = false;
	if (Plant::IsFlying(theSeedType))
	{
		doFloating = false;
	}
	else if (theBoard == nullptr)
	{
		if (Plant::IsAquatic(theSeedType))
		{
			doFloating = true;
		}
	}
	else if (theBoard->IsPoolSquare(theCol, theRow))
	{
		doFloating = true;
	}
	else if (thePlant != nullptr && theBoard->mBackground == BackgroundType::BACKGROUND_ZOMBIQUARIUM)
	{
		doFloating = true;
	}

	if (doFloating)
	{
		uint32_t aCounter = theBoard ? theBoard->mMainCounter : gLawnApp->mAppCounter;

		float aPos = theRow * PI + theCol * 0.25f * PI;
		float aTime = static_cast<float>(aCounter % 200) * (2.0f * PI / 200.0f);
		float aFloatingHeight = sin(aPos + aTime) * 2.0f;
		aHeightOffset += aFloatingHeight;
	}

	if (theBoard && (thePlant == nullptr || !thePlant->mSquished))
	{
		Plant* aPot = aFlowerPot;
		if (aPot && !aPot->mSquished && theSeedType != SeedType::SEED_FLOWERPOT &&
			!(theSeedType == SeedType::SEED_LILYPAD && theBoard->IsPoolSquare(theCol, theRow)))   // PvZ 1.5 (v3.08): the pot is on the Lily Pad
		{
			aHeightOffset += PlantFlowerPotHeightOffset(theSeedType, 1.0f);
			if (theSeedType == SeedType::SEED_LILYPAD)
				aHeightOffset += 12.0f;   // PvZ 1.5 (v3.10, Bubba): a Lily Pad in a pot sits down in it instead of floating above
		}
	}

	if (theSeedType == SeedType::SEED_FLOWERPOT)
	{
		aHeightOffset += 26.0f;
	}
	else if (theSeedType == SeedType::SEED_LILYPAD)
	{
		aHeightOffset += 25.0f;
	}
	else if (theSeedType == SeedType::SEED_STARFRUIT && !StarShroom_Is(thePlant))   // (PvZ 1.5 v4.87)
	{
		aHeightOffset += 10.0f;
	}
	else if (theSeedType == SeedType::SEED_TANGLEKELP)
	{
		aHeightOffset += 24.0f;
	}
	else if (theSeedType == SeedType::SEED_SEASHROOM)
	{
		aHeightOffset += 28.0f;
	}
	else if (theSeedType == SeedType::SEED_INSTANT_COFFEE)
	{
		if (thePlant == nullptr || !thePlant->mEndless)   // PvZ 1.5 (v4.95): the DEBUG tab's one sits on the ground
			aHeightOffset -= 20.0f;
	}
	//else if (Plant::IsFlying(theSeedType))
	//{
	//    aHeightOffset -= 30.0f;
	//}
	else if (theSeedType == SeedType::SEED_CACTUS)
	{
		return aHeightOffset;
	}
	else if (theSeedType == SeedType::SEED_PUMPKINSHELL)
	{
		aHeightOffset += 15.0f;
	}
	else if (theSeedType == SeedType::SEED_PUFFSHROOM && !(thePlant && PultShroom_Lobs(thePlant)))   // (PvZ 1.5 v4.55)
	{
		aHeightOffset += 5.0f;
	}
	else if (theSeedType == SeedType::SEED_SCAREDYSHROOM)
	{
		aHeightOffset -= 14.0f;
	}
	else if (theSeedType == SeedType::SEED_GRAVEBUSTER)
	{
		aHeightOffset -= 40.0f;
	}
	else if (theSeedType == SeedType::SEED_SPIKEWEED || theSeedType == SeedType::SEED_SPIKEROCK)
	{
		int aBottomRow = 4;
		if (theBoard && theBoard->StageHas6Rows())
		{
			aBottomRow = 5;
		}

		if (theSeedType == SeedType::SEED_SPIKEROCK)
		{
			aHeightOffset += 6.0f;
		}

		if (aFlowerPot && gLawnApp->mGameMode != GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN)
		{
			aHeightOffset += 5.0f;
		}
		else if (theBoard && theBoard->StageHasRoof())
		{
			aHeightOffset += 15.0f;
		}
		else if (theBoard && theBoard->IsPoolSquare(theCol, theRow))
		{
			aHeightOffset += 0.0f;
		}
		else if (theRow == aBottomRow && theCol >= 7 && theBoard->StageHas6Rows())
		{
			aHeightOffset += 1.0f;
		}
		else if (theRow == aBottomRow && theCol < 7)
		{
			aHeightOffset += 12.0f;
		}
		else
		{
			aHeightOffset += 15.0f;
		}
	}

	return aHeightOffset;
}

void Plant::GetPeaHeadOffset(int& theOffsetX, int& theOffsetY)
{
	Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);

	int aTrackIndex = 0;
	if (aBodyReanim->TrackExists("anim_stem"))
	{
		aTrackIndex = aBodyReanim->FindTrackIndex("anim_stem");
	}
	else if(aBodyReanim->TrackExists("anim_idle"))
	{
		aTrackIndex = aBodyReanim->FindTrackIndex("anim_idle");
	}

	ReanimatorTransform aTransform;
	aBodyReanim->GetCurrentTransform(aTrackIndex, &aTransform);
	theOffsetX = aTransform.mTransX;
	theOffsetY = aTransform.mTransY;
}

void Plant::DrawMagnetItems(Graphics* g)
{
	float aOffsetX = 0.0f;
	float aOffsetY = PlantDrawHeightOffset(mBoard, this, mSeedType, mPlantCol, mRow);

	for (int i = 0; i < MAX_MAGNET_ITEMS; i++)
	{
		MagnetItem* aMagnetItem = &mMagnetItems[i];
		if (aMagnetItem->mItemType != MagnetItemType::MAGNET_ITEM_NONE)
		{
			int aCelRow = 0, aCelCol = 0;
			if (MegaMagnet_DrawItem(g, aMagnetItem, aMagnetItem->mPosX - mX + aOffsetX, aMagnetItem->mPosY - mY + aOffsetY))
				continue;   // PvZ 1.5 (v4.63)
			Image* aImage = nullptr;
			float aScale = 0.8f;

			if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_PAIL_1)
			{
				aImage = IMAGE_REANIM_ZOMBIE_BUCKET1;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_PAIL_2)
			{
				aImage = IMAGE_REANIM_ZOMBIE_BUCKET2;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_PAIL_3)
			{
				aImage = IMAGE_REANIM_ZOMBIE_BUCKET3;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_FOOTBALL_HELMET_1)
			{
				aImage = IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_FOOTBALL_HELMET_2)
			{
				aImage = IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET2;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_FOOTBALL_HELMET_3)
			{
				aImage = IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET3;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_DOOR_1)
			{
				aImage = IMAGE_REANIM_ZOMBIE_SCREENDOOR1;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_DOOR_2)
			{
				aImage = IMAGE_REANIM_ZOMBIE_SCREENDOOR2;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_DOOR_3)
			{
				aImage = IMAGE_REANIM_ZOMBIE_SCREENDOOR3;
			}
			else if (aMagnetItem->mItemType >= MagnetItemType::MAGNET_ITEM_POGO_1 && aMagnetItem->mItemType <= MagnetItemType::MAGNET_ITEM_POGO_3)
			{
				aCelCol = static_cast<int>(aMagnetItem->mItemType) - static_cast<int>(MagnetItemType::MAGNET_ITEM_POGO_1);
				aImage = IMAGE_ZOMBIEPOGO;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_LADDER_1)
			{
				aImage = IMAGE_REANIM_ZOMBIE_LADDER_1;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_LADDER_2)
			{
				aImage = IMAGE_REANIM_ZOMBIE_LADDER_1_DAMAGE1;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_LADDER_3)
			{
				aImage = IMAGE_REANIM_ZOMBIE_LADDER_1_DAMAGE2;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_LADDER_PLACED)
			{
				aImage = IMAGE_REANIM_ZOMBIE_LADDER_5;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_JACK_IN_THE_BOX)
			{
				aImage = IMAGE_REANIM_ZOMBIE_JACKBOX_BOX;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_PICK_AXE)
			{
				aImage = IMAGE_REANIM_ZOMBIE_DIGGER_PICKAXE;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_RIFLE)
			{
				aImage = ModArt_Get("hunter_rifle");   // PvZ 1.5 (v4.47)
				if (aImage == nullptr)
					continue;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_SILVER_COIN)
			{
				aScale = 1.0f;
				aImage = IMAGE_REANIM_COIN_SILVER_DOLLAR;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_GOLD_COIN)
			{
				aScale = 1.0f;
				aImage = IMAGE_REANIM_COIN_GOLD_DOLLAR;
			}
			else if (aMagnetItem->mItemType == MagnetItemType::MAGNET_ITEM_DIAMOND)
			{
				aScale = 1.0f;
				aImage = IMAGE_REANIM_DIAMOND;
			}
			else
			{
				PVZP_ASSERT(false);
			}

			if (aScale == 1.0f)
			{
				g->DrawImageCel(aImage, aMagnetItem->mPosX - mX + aOffsetX, aMagnetItem->mPosY - mY + aOffsetY, aCelCol, aCelRow);
			}
			else
			{
				PvzpDrawImageCelScaledF(g, aImage, aMagnetItem->mPosX - mX + aOffsetX, aMagnetItem->mPosY - mY + aOffsetY, aCelCol, aCelRow, aScale, aScale);
			}
		}
	}
}

Image* Plant::GetImage(SeedType theSeedType)
{
	Image** aImages = GetPlantDefinition(theSeedType).mPlantImage;
	return aImages ? aImages[0] : nullptr;
}

void Plant::DrawShadow(Sexy::Graphics* g, float theOffsetX, float theOffsetY)
{
	if (mStreetScale != 1.0f)
		return;   // PvZ 1.5 (v2.50): no shadow on Crazy Dave's Street
	if (mSeedType == SeedType::SEED_LILYPAD || (mSeedType == SeedType::SEED_STARFRUIT && !StarShroom_Is(this)) || mSeedType == SeedType::SEED_TANGLEKELP ||   // (PvZ 1.5 v4.87)
		mSeedType == SeedType::SEED_SEASHROOM || mSeedType == SeedType::SEED_COBCANNON || mSeedType == SeedType::SEED_SPIKEWEED ||
		mSeedType == SeedType::SEED_SPIKEROCK || mSeedType == SeedType::SEED_GRAVEBUSTER || mSeedType == SeedType::SEED_CATTAIL ||
		ArmorPumpkin_Is(this) ||   // PvZ 1.5 (v5.45)
		SkyshooterIsFlying(this) || mSkyPot || mSeedType == SeedType::SEED_GHOST_PEPPER ||   // PvZ 1.5: flying things have no shadow
		Primal_Is(this, SeedType::SEED_SOLAR_PEA) ||   // PvZ 1.5 (v4.01): he flies
		(BloodOrange_Is(this) && IsOnBoard() && mBoard->IsPoolSquare(mPlantCol, mRow)) ||   // PvZ 1.5 (v4.60): his shadow is on the ground, not on water
		mOnBungeeState == PlantOnBungeeState::RISING_WITH_BUNGEE)
		return;

	if (IsOnBoard() && mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN && mApp->mZenGarden->mGardenType == GardenType::GARDEN_MAIN)
		return;
	if (IsOnBoard() && NotZen_Active() && NotZen_Garden() != GardenType::GARDEN_MUSHROOM)
		return;   // PvZ 1.5 (v5.47); (v5.80) the night garden's plants stand on the ground, without pots

	int aShadowType = 0;
	float aShadowOffsetX = -3.0f;
	float aShadowOffsetY = 51.0f;
	float aScale = 1.0f;
	if (mBoard && mBoard->StageIsNight())
	{
		aShadowType = 1;
	}

	if (mSeedType == SeedType::SEED_SQUASH)
	{
		if (mBoard)
		{
			aShadowOffsetY += mBoard->GridToPixelY(mPlantCol, mRow) - mY;
		}
		aShadowOffsetY += 5.0f;
	}
	else if (mSeedType == SeedType::SEED_PUFFSHROOM)
	{
		aScale = 0.5f;
		aShadowOffsetY = 42.0f;
	}
	else if (mSeedType == SeedType::SEED_SUNSHROOM)
	{
		aShadowOffsetY = 42.0f;
		if (mState == PlantState::STATE_SUNSHROOM_SMALL)
		{
			aScale = 0.5f;
		}
		else if (mState == PlantState::STATE_SUNSHROOM_GROWING)
		{
			Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
			aScale = 0.5f + 0.5f * aBodyReanim->mAnimTime;
		}
	}
	else if (mSeedType == SeedType::SEED_UMBRELLA)
	{
		aScale = 0.5f;
		aShadowOffsetX = -7.0f;
		aShadowOffsetY = 52.0f;
	}
	else if (mSeedType == SeedType::SEED_FUMESHROOM || mSeedType == SeedType::SEED_GLOOMSHROOM)
	{
		aScale = 1.3f;
		aShadowOffsetY = 47.0f;
	}
	else if (mSeedType == SeedType::SEED_CABBAGEPULT || mSeedType == SeedType::SEED_COLDSLAW_PULT || mSeedType == SeedType::SEED_MELONPULT || mSeedType == SeedType::SEED_WINTERMELON)
	{
		aShadowOffsetY = 47.0f;
	}
	else if (mSeedType == SeedType::SEED_KERNELPULT)
	{
		aShadowOffsetX = 0.0f;
		aShadowOffsetY = 47.0f;
	}
	else if (mSeedType == SeedType::SEED_SCAREDYSHROOM)
	{
		aShadowOffsetX = -9.0f;
		aShadowOffsetY = 55.0f;
	}
	else if (mSeedType == SeedType::SEED_CHOMPER && !BonkChoy_Is(this))   // PvZ 1.5 (v4.43): Bonk Choy stands in the middle of his tile
	{
		aShadowOffsetX = -21.0f;
		aShadowOffsetY = 57.0f;
	}
	else if (mSeedType == SeedType::SEED_FLOWERPOT)
	{
		aShadowOffsetX = -4.0f;
		aShadowOffsetY = 46.0f;
	}
	else if (mSeedType == SeedType::SEED_TALLNUT)
	{
		aShadowOffsetY = 54.0f;
		aScale = 1.3f;
	}
	else if (mSeedType == SeedType::SEED_PUMPKINSHELL)
	{
		aShadowOffsetY = 46.0f;
		aScale = 1.4f;
	}
	else if (mSeedType == SeedType::SEED_CACTUS)
	{
		aShadowOffsetX = -8.0f;
		aShadowOffsetY = 50.0f;
	}
	else if (mSeedType == SeedType::SEED_PLANTERN)
	{
		aShadowOffsetY = 57.0f;
	}
	else if (mSeedType == SeedType::SEED_INSTANT_COFFEE)
	{
		aShadowOffsetY = 71.0f;
	}
	else if (mSeedType == SeedType::SEED_GIANT_WALLNUT)
	{
		aShadowOffsetX = -33.0f;
		aShadowOffsetY = 56.0f;
		aScale = 1.7f;
	}

	if (Plant::IsFlying(mSeedType))
	{
		aShadowOffsetY += 10.0f;
		if (mBoard && (mBoard->GetTopPlantAt(mPlantCol, mRow, TOPPLANT_ONLY_NORMAL_POSITION) || mBoard->GetTopPlantAt(mPlantCol, mRow, TOPPLANT_ONLY_PUMPKIN)))
			return;
	}

	if (aShadowType == 0)
	{
		PvzpDrawImageCelCenterScaledF(g, IMAGE_PLANTSHADOW, theOffsetX + aShadowOffsetX, theOffsetY + aShadowOffsetY, 0, aScale, aScale);
	}
	else
	{
		PvzpDrawImageCelCenterScaledF(g, IMAGE_PLANTSHADOW2, theOffsetX + aShadowOffsetX, theOffsetY + aShadowOffsetY, 0, aScale, aScale);
	}
}

void Plant::Draw(Graphics* g)
{
	float aOffsetX = 0.0f;
	float aOffsetY = PlantDrawHeightOffset(mBoard, this, mSeedType, mPlantCol, mRow);
	if (Plant::IsFlying(mSeedType) && mSquished)
	{
		aOffsetY += 30.0f;
	}

	int aImageIndex = mFrame;
	Image* aPlantImage = Plant::GetImage(mSeedType);

	if (mSquished)
	{
		if (mSeedType == SeedType::SEED_FLOWERPOT)
		{
			aOffsetY -= 15.0f;
		}
		if (mSeedType == SeedType::SEED_INSTANT_COFFEE)
		{
			aOffsetY -= 20.0f;
		}

		g->SetScale(1.0f, 0.25f, 0.0f, 0.0f);
		DrawSeedType(g, mSeedType, mImitaterType, DrawVariation::VARIATION_NORMAL, aOffsetX, 60.0f + aOffsetY);
		g->SetScale(1.0f, 1.0f, 0.0f, 0.0f);
	}
	else
	{
		bool aDrawPumpkinBack = false;
		Plant* aPumpkin = nullptr;

		if (IsOnBoard())
		{
			aPumpkin = mBoard->GetPumpkinAt(mPlantCol, mRow);
			if (aPumpkin)
			{
				Plant* aPlantInPumpkin = mBoard->GetTopPlantAt(mPlantCol, mRow, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
				if (aPlantInPumpkin)
				{
					if (aPlantInPumpkin->mRenderOrder > aPumpkin->mRenderOrder || aPlantInPumpkin->mOnBungeeState == GETTING_GRABBED_BY_BUNGEE)
					{
						aPlantInPumpkin = nullptr;
					}
				}

				if (aPlantInPumpkin == this)
				{
					aDrawPumpkinBack = true;
				}
				if (aPlantInPumpkin == nullptr && mSeedType == SeedType::SEED_PUMPKINSHELL)
				{
					aDrawPumpkinBack = true;
				}
			}
			else if (mSeedType == SeedType::SEED_PUMPKINSHELL)
			{
				aDrawPumpkinBack = true;
				aPumpkin = this;
			}
		}
		else if (mSeedType == SeedType::SEED_PUMPKINSHELL)
		{
			aDrawPumpkinBack = true;
			aPumpkin = this;
		}

		if (ArmorPumpkin_Armored(aPumpkin))
			aDrawPumpkinBack = false;   // PvZ 1.5 (v5.45): his back is a render item of its own

		DrawShadow(g, aOffsetX, aOffsetY);

		aOffsetY += SkyshooterBob(this);   // PvZ 1.5: keeps the scarf and Blover with a bobbing Skyshooter

		if (Plant::IsFlying(mSeedType))
		{
			uint32_t aCounter = IsOnBoard() ? mBoard->mMainCounter : mApp->mAppCounter;

			float aTime = static_cast<float>(fmod((mRow * 97.0 + mPlantCol * 61.0 + static_cast<double>(aCounter)) * 0.03, 2.0 * PI));
			float aWave = sin(aTime) * 2.0f;
			aOffsetY += aWave;
		}

		if (aDrawPumpkinBack)
		{
			Reanimation* aPumpkinReanim = mApp->ReanimationGet(aPumpkin->mBodyReanimID);
			Graphics aPumpkinGraphics(*g);
			aPumpkinGraphics.mTransX += aPumpkin->mX - mX;
			aPumpkinGraphics.mTransY += aPumpkin->mY - mY;
			aPumpkinReanim->DrawRenderGroup(&aPumpkinGraphics, 1);
		}

		aOffsetX += mShakeOffsetX;
		aOffsetY += mShakeOffsetY;
		if (IsInPlay() && (mApp->IsIZombieLevel() || mSandboxCardboard))
		{
			mBoard->mChallenge->IZombieDrawPlant(g, this);
		}
		else if (mBodyReanimID != ReanimationID::REANIMATIONID_NULL)
		{
			Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);
			if (aBodyReanim)
			{
				if (MegaJalapeno_Is(this))   // PvZ 1.5 (v4.48): a plus of flames behind him
					MegaJalapeno_DrawFire(g, aOffsetX, aOffsetY, mStreetScale, mBoard ? mBoard->mMainCounter : mApp->mAppCounter);
				if (!mApp->Is3DAccelerated() && mSeedType == SeedType::SEED_FLOWERPOT && IsOnBoard() && !Cheats_IsGreatWall() && !Cheats_PotSkinOn(mApp) &&
					aBodyReanim->mAnimRate == 0.0f && aBodyReanim->IsAnimPlaying("anim_idle"))
				{
					mApp->mReanimatorCache->DrawCachedPlant(g, aOffsetX, aOffsetY, mSeedType, DrawVariation::VARIATION_NORMAL);
				}
				else if (mCocoonTicks > 0 && IsOnBoard() && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, Cocoon_OpeningArt(this)))
				{
					// PvZ 1.5 (v4.77): Bubba's cocoon cracking open, before he turns into something
				}
				else if (mSeedType == SeedType::SEED_MOON_BEAN &&
					MoonBean_DrawArt(g, aOffsetX, aOffsetY, IsOnBoard() ? std::max(0, mLaunchCounter - (MOON_BEAN_PULSE_TICKS - 20)) : 0))
				{
					// PvZ 1.5: Bubba's Moon Bean art
				}
				else if (mSeedType == SeedType::SEED_SPINAPPLE &&
					Spinapple_DrawArt(g, aOffsetX, aOffsetY, mBoard ? mBoard->mMainCounter : mApp->mAppCounter,
						mPlantHealth < mPlantMaxHealth / 2, SkyshooterIsFlying(this)))
				{
					// PvZ 1.5: Bubba's Spinapple art instead of the Wall-nut
				}
				else if (Primal_Is(this, SeedType::SEED_LEAF_MASK) && LeafMask_DrawArt(g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v3.21): the Leaf Mask while it's being put on (a Coffee Bean underneath)
				}
				else if (mSeedType == SeedType::SEED_GHOST_PEPPER && GhostPepper_DrawArt(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v2.28): Bubba's Ghost Pepper
				}
				else if (Primal_Is(this, SeedType::SEED_APPLEJACK_SHOOTER) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "applejack_shooter"))
				{
					// PvZ 1.5 (v2.65): the cereal bag picture (a Peashooter underneath)
				}
				else if (Primal_Is(this, SeedType::SEED_ELECTRIC_CATTAIL) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "electric_cattail"))
				{
					// PvZ 1.5 (v3.24): Bubba's Electric Cattail (a Cattail underneath)
				}
				else if (Primal_Is(this, SeedType::SEED_MOON_BATH_SHROOM) && Primal_DrawMoonBath(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v3.56): Bubba's Moon-bath-shroom (a Sun-shroom underneath)
				}
				else if (Primal_Is(this, SeedType::SEED_SCYLLA) && Primal_DrawGiga(this, g, aOffsetX, aOffsetY))
				{
					Primal_DrawGigaStacks(this, g, aOffsetX, aOffsetY);   // PvZ 1.5 (v3.67): Scylla Leviathan and how much she's been fed
				}
				else if (Primal_Is(this, SeedType::SEED_GIGA_CATTAIL) && Primal_DrawGiga(this, g, aOffsetX, aOffsetY))
				{
					Primal_DrawGigaStacks(this, g, aOffsetX, aOffsetY);   // PvZ 1.5 (v3.28): the Giga Cattail and how much she's been fed (v3.30: grows and glows)
				}
				else if (Primal_Is(this, SeedType::SEED_METAL_POT) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "metal_pot"))
				{
					// PvZ 1.5 (v3.64): Bubba's steel bowl (a Flower Pot underneath)
				}
				else if (Primal_Is(this, SeedType::SEED_CHRONO_PEA) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "chrono_pea"))
				{
					// PvZ 1.5 (v4.21): the Chrono Pea picture (a Peashooter underneath; tinted pale blue without it)
				}
				else if (Primal_Is(this, SeedType::SEED_LUMOS_PEA) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "lumos_pea"))
				{
					// PvZ 1.5 (v4.21): the Lumos Pea picture (a Split Pea underneath; tinted gold without it)
				}
				else if (Primal_Is(this, SeedType::SEED_FIRE_PEA) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, Gods_FirePeaArt(this)))
				{
					// PvZ 1.5 (v4.03, v4.10 Bubba's own art): the Fire Pea picture (a Peashooter underneath)
				}
				else if (Gods_DrawPlant(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v4.01): Bubba's Solar Pea, flying (a Peashooter underneath)
				}
				else if (Primal_Is(this, SeedType::SEED_BEESHOOTER) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, Forest_BeeshooterArt(this)))
				{
					// PvZ 1.5 (v4.36): Bubba's Beeshooter (a Peashooter underneath)
				}
				else if (BloomORang_Is(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "bloom_o_rang"))
				{
					// PvZ 1.5 (v4.51): Bubba's Bloom-o-rang (a Peashooter underneath)
				}
				else if (BowlingBulb_Any(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, BowlingBulb_Is(this) ? "bowling_bulb" : "mega_bowling_bulb"))
				{
					// PvZ 1.5 (v4.66): Bubba's Bowling Bulb, or (v4.68) his Mega Bowling Bulb (a Peashooter underneath)
				}
				else if (PultShroom_Is(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, PultShroom_Art(this)))
				{
					// PvZ 1.5 (v4.55): Bubba's Pult-shroom (a Puff-shroom underneath)
				}
				else if (Primal_Is(this, SeedType::SEED_COCOON_SHROOM) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "cocoon_shroom"))
				{
					// PvZ 1.5 (v4.77): Bubba's Cocoon-shroom in the Almanac
				}
				else if (MortarZapper_Is(this) && MortarZapper_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v4.93): Bubba's Mortar Zapper-pult (a Melon-pult underneath)
				}
				else if (StarShroom_Is(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "star_shroom"))
				{
					// PvZ 1.5 (v4.87): Bubba's Star-shroom (a Starfruit underneath)
				}
				else if (SporeShooter_Is(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "spore_shooter"))
				{
					// PvZ 1.5 (v4.77): Bubba's Spore Shooter (a Puff-shroom underneath)
				}
				else if (UnrootedShroom_Is(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "unrooted_shroom_draft"))
				{
					// PvZ 1.5 (v4.65): the Unrooted-shroom, a stand-in picture (a Puff-shroom underneath)
				}
				else if (Zaptail_Is(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, Zaptail_Art(this)))
				{
					// PvZ 1.5 (v4.65): 1 to 5 of Bubba's Zaptails (a Peashooter underneath)
				}
				else if (LightningReed_Is(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, LightningReed_Art(this)))
				{
					// PvZ 1.5 (v4.62): Bubba's Lightning Reed (a Peashooter underneath)
				}
				else if (CopperReed_Is(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, CopperReed_Art(this)))
				{
					// PvZ 1.5 (v5.11): the Copper Reed, a stand-in picture (a Peashooter underneath)
				}
				else if (VoltShroom_Is(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, VoltShroom_Art(this)))
				{
					// PvZ 1.5 (v4.63): Bubba's Volt-shroom (a Fume-shroom underneath)
				}
				else if (BirdFeeder_Is(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "bird_feeder_draft"))
				{
					// PvZ 1.5 (v4.62): the Bird Feeder, a stand-in picture (a Wall-nut underneath)
				}
				else if (BloodOrange_Is(this) && BloodOrange_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v4.60): Bubba's Blood Orange, floating (a Cherry Bomb underneath)
				}
				else if (MortarShroom_Is(this) && MortarShroom_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v4.56): Bubba's Mortar-shroom (a Puff-shroom underneath)
				}
				else if (ChardGuard_Is(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX + ChardGuard_Lean(this), aOffsetY, ChardGuard_Art(this)))
				{
					// PvZ 1.5 (v4.39): Bubba's Chard Guard, with the leaves he has left (a Wall-nut underneath)
				}
				else if (LumeShroom_Is(this) && LumeShroom_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v4.46): Bubba's Lume-shroom and his light (a Sun-shroom underneath)
				}
				else if (AcidShroom_Is(this) && AcidShroom_Art() && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, AcidShroom_Art()))
				{
					// PvZ 1.5 (v5.09): Bubba's Acid-shroom (a green Sun-shroom without the picture)
				}
				else if (GooShroom_Is(this) && GooShroom_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v5.32): Bubba's Goo-shroom (a Scaredy-shroom underneath)
				}
				else if (CousinPults_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v5.35): Popcorn-pult, Pumpkin-pult, Cantaloupe-pult (the Kernel-, Cabbage- or Melon-pult underneath)
				}
				else if (ElectricCurrant_Is(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "electric_currant"))
				{
					// PvZ 1.5 (v5.56): Bubba's Electric Currant (a Sprout underneath)
				}
				else if (ElectricPea_Is(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "electric_pea"))
				{
					// PvZ 1.5 (v5.64): Bubba's Electric Pea (a Peashooter underneath)
				}
				else if (Iceberg_Is(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "iceberg_lettuce"))
				{
					// PvZ 1.5 (v5.37): Bubba's Iceberg Lettuce (a Sprout underneath)
				}
				else if (GooPeashooter_Is(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "goo_peashooter"))
				{
					// PvZ 1.5 (v5.33): Bubba's Goo Peashooter (a Peashooter underneath)
				}
				else if (BonkChoy_Is(this) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, BonkChoy_Art(this)))
				{
					// PvZ 1.5 (v4.43): Bubba's Bonk Choy (a Chomper underneath)
				}
				else if (Blovepeater_Is(this) && Blovepeater_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v4.94): Bubba's Blovepeater (a Repeater underneath)
				}
				else if ((GatlingTurret_Is(this) || KernelPea_Is(this)) && GatlingTurret_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v5.21): Bubba's Gatling Pea Turret (a Cob Cannon underneath)
				}
				else if (ArmorPumpkin_Is(this) && ArmorPumpkin_Draw(this, g, aOffsetX, aOffsetY - PlantDrawHeightOffset(mBoard, this, mSeedType, mPlantCol, mRow)))
				{
					// PvZ 1.5 (v5.45): Bubba's Armor Pumpkin (a Pumpkin underneath)
				}
				else if (ArmorTitans_Is(this) && ArmorTitans_Draw(this, g, aOffsetX, mOgSkin ? aOffsetY : aOffsetY - PlantDrawHeightOffset(mBoard, this, mSeedType, mPlantCol, mRow)))
				{
					// PvZ 1.5 (v5.58): the Armor Pumpkin's five fusions (a Cob Cannon underneath)
				}
				else if ((JuggerNut_Is(this) || KernelNut_Is(this)) && JuggerNut_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v5.28): Bubba's Jugger-nut (a Cob Cannon underneath)
				}
				else if (PeanutTitan_Is(this) && PeanutTitan_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v5.38): the Peanut Titan (a Cob Cannon underneath)
				}
				else if (CabbageCannon_Any(this) && CabbageCannon_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v5.83): Bubba's Cabbage Cannon and his fusions (a Cob Cannon underneath)
				}
				else if (CobTitans_Is(this) && CobTitans_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v5.83): Bubba's Cryo Cannon and Pyro Cannon
				}
				else if (MelonCannon_Any(this) && MelonCannon_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v5.42): Bubba's Melon Cannon and his fusions (a Cob Cannon underneath)
				}
				else if (BroodShroom_Shoots(this) && BroodShroom_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v5.34): Bubba's Brood-shroom (a Cob Cannon underneath); v5.39: Juggerboard too
				}
				else if (ForceShroom_Is(this) && ForceShroom_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v5.40): the Force-shroom (a Cob Cannon underneath)
				}
				else if (TitanChomper_Bites(this) && TitanChomper_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v5.24): Bubba's Titan Chomper Maw (a Cob Cannon underneath)
				}
				else if (Jicamagicker_Is(this) && Jicamagicker_Draw(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5 (v5.08): Bubba's Jicamagicker from the DEBUG tab (a Wall-nut underneath)
				}
				else if (Primal_Is(this, SeedType::SEED_SEASHOOTER) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "seashooter"))
				{
					// PvZ 1.5 (v3.57): Bubba's Seashooter (a Peashooter underneath)
				}
				else if (Primal_Is(this, SeedType::SEED_CORNUCOPIA_PULT) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "cornucopia_pult"))
				{
					// PvZ 1.5 (v2.32): Bubba's Cornucopia-pult (a Cabbage-pult underneath)
				}
				else if (mSeedType == SeedType::SEED_SNOWPEA && Cheats_SnowPeaSkinOn(mApp) && MegaGatling_DrawPlantPicture(this, g, aOffsetX, aOffsetY, "snow_pea_skin"))
				{
					// PvZ 1.5 (v2.26): the ice Snow Pea skin
				}
				else if (MegaThreepeater_Is(this) && MegaThreepeater_DrawArt(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5: Danny's Mega Threepeater picture
				}
				else if (mSeedType == SeedType::SEED_MEGA_DOOM && MegaDoom_DrawArt(this, g, aOffsetX, aOffsetY))
				{
					// PvZ 1.5: Bubba's Mega Doom-shroom, at whatever stage he's grown to
				}
				else if (mSeedType == SeedType::SEED_HURRIKALE &&
					Hurrikale_DrawArt(g, aOffsetX, aOffsetY, mBoard ? mBoard->mMainCounter : mApp->mAppCounter, IsOnBoard()))
				{
					// PvZ 1.5: Bubba's Hurrikale art instead of the Blover
				}
				else
				{
					aBodyReanim->Draw(g);
				}
				if (mJicamaTicks > 0)
					JicamaTrick_Draw(this, g, aOffsetX, aOffsetY);   // PvZ 1.5 (v5.21): Jicamagicker in front of the Threepeater
				if (Blovepeater_Is(this))
					Blovepeater_DrawExtras(this, g, aOffsetX, aOffsetY);   // PvZ 1.5 (v4.94): his wind
				PlantFood_DrawArmor(this, g, aOffsetX, aOffsetY);
				if (mSeedType == SeedType::SEED_SCAREDYSHROOM && mLeafMask)
				{
					// PvZ 1.5 (v3.20): Bubba's Leaf Mask over the Scaredy-shroom's face (size and spot are guesses)
					float aMaskScale = 0.5f * mStreetScale;
					ModArt_DrawScaled(g, "leaf_mask", aOffsetX + 10.0f * mStreetScale, aOffsetY + (GooShroom_Is(this) ? 26.0f : 14.0f) * mStreetScale, aMaskScale);
				}
				JackBalloon_DrawLeaf(this, g, aOffsetX, aOffsetY);   // PvZ 1.5 (v4.30): the Jack Umbrella Leaf's balloon
				if (Primal_Is(this, SeedType::SEED_GLUE_LILY))
				{
					// PvZ 1.5 (v3.64, Bubba): his butter picture over the Lily Pad (size and spot are guesses)
					float aButterScale = 0.6f * mStreetScale;
					ModArt_DrawScaled(g, "butter", aOffsetX + (40.0f - 36.0f * 0.6f) * mStreetScale, aOffsetY + 34.0f * mStreetScale, aButterScale);
				}
				if (mButtered > 0)
				{
					// PvZ 1.5 (v3.65): a buttered plant wears the butter on its head, like a buttered zombie (spot is a guess)
					float aButterScale = 0.5f * mStreetScale;
					ModArt_DrawScaled(g, "butter", aOffsetX + (40.0f - 36.0f * 0.5f) * mStreetScale, aOffsetY - 6.0f * mStreetScale, aButterScale);
				}
			}
		}
		else
		{
			SeedType aSeedType = SeedType::SEED_NONE;
			if (mBoard)
			{
				aSeedType = mBoard->GetSeedTypeInCursor();
			}

			if (IsPartOfUpgradableTo(aSeedType) && mBoard->CanPlantAt(mPlantCol, mRow, aSeedType) == PlantingReason::PLANTING_OK)
			{
				g->SetColorizeImages(true);
				g->SetColor(GetFlashingColor(mBoard->mMainCounter, 90));
			}
			else if (aSeedType == SeedType::SEED_COBCANNON && mBoard->CanPlantAt(mPlantCol - 1, mRow, aSeedType) == PlantingReason::PLANTING_OK)
			{
				g->SetColorizeImages(true);
				g->SetColor(GetFlashingColor(mBoard->mMainCounter, 90));
			}
			else if (mBoard && mBoard->mTutorialState == TutorialState::TUTORIAL_SHOVEL_DIG)
			{
				g->SetColorizeImages(true);
				g->SetColor(GetFlashingColor(mBoard->mMainCounter, 90));
			}

			PvzpDrawImageCelF(g, aPlantImage, aOffsetX, aOffsetY, aImageIndex, 0);
			g->SetColorizeImages(false);
			if (mHighlighted)
			{
				g->SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
				g->SetColorizeImages(true);
				g->SetColor(Color(255, 255, 255, 196));
				PvzpDrawImageCelF(g, aPlantImage, aOffsetX, aOffsetY, aImageIndex, 0);
				g->SetDrawMode(Graphics::DRAWMODE_NORMAL);
				g->SetColorizeImages(false);
			}
			else if (mEatenFlashCountdown > 0)
			{
				g->SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
				g->SetColorizeImages(true);
				g->SetColor(Color(255, 255, 255, std::clamp(mEatenFlashCountdown * 3, 0, 255)));
				PvzpDrawImageCelF(g, aPlantImage, aOffsetX, aOffsetY, aImageIndex, 0);
				g->SetDrawMode(Graphics::DRAWMODE_NORMAL);
				g->SetColorizeImages(false);
			}
		}

		if (mSkyPot && !(IsInPlay() && (mApp->IsIZombieLevel() || mSandboxCardboard)))
			SkyPot_DrawWings(g, aOffsetX, aOffsetY, mBoard ? mBoard->mMainCounter + mPlantCol * 5 : mApp->mAppCounter);

		if (mSeedType == SeedType::SEED_SPINAPPLE && !(IsInPlay() && (mApp->IsIZombieLevel() || mSandboxCardboard)) &&
			ModArt_Get("spinapple") == nullptr)
			Spinapple_DrawStem(g, aOffsetX, aOffsetY);   // PvZ 1.5: a stem and leaf on top (only without Bubba's art)

		if (mSeedType == SeedType::SEED_SKYSHOOTER && !(IsInPlay() && (mApp->IsIZombieLevel() || mSandboxCardboard)))
		{
			// PvZ 1.5 Skyshooter: his scarf, and a Blover on his head while he's flying
			int aCounter = mBoard ? mBoard->mMainCounter : mApp->mAppCounter;
			Skyshooter_DrawScarf(g, aOffsetX, aOffsetY, aCounter + mPlantCol * 7);
			if (SkyshooterIsFlying(this))
				Skyshooter_DrawPropeller(g, aOffsetX, aOffsetY, aCounter);   // spinning leaf propeller
		}

		if (mMegaGatling && !(IsInPlay() && (mApp->IsIZombieLevel() || mSandboxCardboard)))
			MegaGatling_DrawBadge(this, g, aOffsetX, aOffsetY);   // PvZ 1.5: what it's fused with

		if ((mSeedType == SeedType::SEED_MAGNETSHROOM || ArmorPumpkin_Armored(this)) && !DrawMagnetItemsOnTop())
		{
			DrawMagnetItems(g);
		}
	}
}

void Plant::DrawSeedType(Graphics* g, SeedType theSeedType, SeedType theImitaterType, DrawVariation theDrawVariation, float thePosX, float thePosY)
{
	if (IZDeluxe_DrawSeed(g, theSeedType, thePosX, thePosY))
		return;   // PvZ 1.5 (v2.93): I, Zombie Endless Deluxe's zombies
	Graphics aSeedG(*g);
	int aCelRow = 0;
	int aCelCol = 2;
	float aOffsetX = 0.0f;
	float aOffsetY = 0.0f;
	SeedType aSeedType = theSeedType;
	DrawVariation aDrawVariation = theDrawVariation;

	if (theSeedType == SeedType::SEED_IMITATER && theImitaterType != SeedType::SEED_NONE)
	{
		aSeedType = theImitaterType;
		aDrawVariation = DrawVariation::VARIATION_IMITATER;
		if (theImitaterType == SeedType::SEED_HYPNOSHROOM || theImitaterType == SeedType::SEED_SQUASH || theImitaterType == SeedType::SEED_POTATOMINE ||
			theImitaterType == SeedType::SEED_GARLIC || theImitaterType == SeedType::SEED_LILYPAD)
			aDrawVariation = DrawVariation::VARIATION_IMITATER_LESS;
	}
	else if (theDrawVariation == DrawVariation::VARIATION_NORMAL && theSeedType == SeedType::SEED_TANGLEKELP)
	{
		aDrawVariation = DrawVariation::VARIATION_AQUARIUM;
	}
	else if (theDrawVariation == DrawVariation::VARIATION_NORMAL && aSeedType == SeedType::SEED_WATER_POT)
	{
		aDrawVariation = DrawVariation::VARIATION_ZEN_GARDEN_WATER;   // PvZ 1.5 (v3.17): the Zen Garden's sea plant pot
	}

	if ((((LawnApp*)gSexyAppBase)->mGameMode == GameMode::GAMEMODE_CHALLENGE_BIG_TIME || CustomMaps_Rule(GameMode::GAMEMODE_CHALLENGE_BIG_TIME)) &&
		(aSeedType == SeedType::SEED_WALLNUT || aSeedType == SeedType::SEED_SUNFLOWER || aSeedType == SeedType::SEED_MARIGOLD))
	{
		aSeedG.mScaleX *= 1.5f;
		aSeedG.mScaleY *= 1.5f;
		aOffsetX = -20.0f;
		aOffsetY = -40.0f;
	}
	if (aSeedType == SeedType::SEED_LEFTPEATER)
	{
		aOffsetX += aSeedG.mScaleX * 80.0f;
		aSeedG.mScaleX *= -1.0f;
	}

	if (Challenge::IsZombieSeedType(aSeedType))
	{
		ZombieType aZombieType = Challenge::IZombieSeedTypeToZombieType(aSeedType);
		if (aZombieType == ZombieType::ZOMBIE_DANCER)
		{
			aSeedG.mScaleX *= 0.8f;
			aSeedG.mScaleY *= 0.8f;
			aOffsetX = 20.0f;
			aOffsetY = 42.0f;
		}
		gLawnApp->mReanimatorCache->DrawCachedZombie(&aSeedG, thePosX + aOffsetX, thePosY + aOffsetY, aZombieType);
	}
	else
	{
		const PlantDefinition& aPlantDef = GetPlantDefinition(aSeedType);

		if (aSeedType == SeedType::SEED_GIANT_WALLNUT)
		{
			aSeedG.mScaleX *= 1.4f;
			aSeedG.mScaleY *= 1.4f;
			PvzpDrawImageScaledF(&aSeedG, IMAGE_REANIM_WALLNUT_BODY, thePosX - 53.0f, thePosY - 56.0f, aSeedG.mScaleX, aSeedG.mScaleY);
		}
		else if (aPlantDef.mReanimationType != ReanimationType::REANIM_NONE)
		{
			Color aTint;
			if (Family_GetPlantTint(aSeedType, aTint))
			{
				// PvZ 1.5 new plants: icy Coldslaw-pult, family-colored mints
				Color aBase = aSeedG.GetColorizeImages() ? aSeedG.GetColor() : Color::White;
				aSeedG.SetColor(Color(aBase.mRed * aTint.mRed / 255, aBase.mGreen * aTint.mGreen / 255, aBase.mBlue * aTint.mBlue / 255, aBase.mAlpha));
				aSeedG.SetColorizeImages(true);
			}
			if (Family_IsMint(aSeedType))
			{
				aSeedG.mScaleX *= 1.25f;
				aSeedG.mScaleY *= 1.25f;
				aOffsetX -= 8.0f;
				aOffsetY -= 14.0f;
			}
			gLawnApp->mReanimatorCache->DrawCachedPlant(&aSeedG, thePosX + aOffsetX, thePosY + aOffsetY, aSeedType, aDrawVariation);
			if (aSeedType == SeedType::SEED_COLDSLAW_PULT)
			{
				// second pass: add an icy blue glow
				Graphics aGlowG(aSeedG);
				aGlowG.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
				aGlowG.SetColorizeImages(true);
				aGlowG.SetColor(Color(10, 60, 170, aSeedG.GetColor().mAlpha));
				gLawnApp->mReanimatorCache->DrawCachedPlant(&aGlowG, thePosX + aOffsetX, thePosY + aOffsetY, aSeedType, aDrawVariation);
			}
		}
		else
		{
			if (aSeedType == SeedType::SEED_KERNELPULT)
			{
				aCelRow = 2;
			}
			else if (aSeedType == SeedType::SEED_TWINSUNFLOWER)
			{
				aCelRow = 1;
			}

			Image* aPlantImage = Plant::GetImage(aSeedType);
			if (aPlantImage->mNumCols <= 2)
			{
				aCelCol = aPlantImage->mNumCols - 1;
			}

			PvzpDrawImageCelScaledF(&aSeedG, aPlantImage, thePosX + aOffsetX, thePosY + aOffsetY, aCelCol, aCelRow, aSeedG.mScaleX, aSeedG.mScaleY);
		}
	}
}

void Plant::MouseDown(int x, int y, int theClickCount)
{
	if (theClickCount < 0)
		return;

	if (mState == PlantState::STATE_COBCANNON_READY || MelonCannon_Ready(this))   // PvZ 1.5 (v5.42)
	{
		mBoard->ClearCursor();
		mBoard->mCursorObject->mType = SeedType::SEED_NONE;
		mBoard->mCursorObject->mCursorType = CursorType::CURSOR_TYPE_COBCANNON_TARGET;
		mBoard->mCursorObject->mSeedBankIndex = -1;
		mBoard->mCursorObject->mCoinID = CoinID::COINID_NULL;
		mBoard->mCursorObject->mCobCannonPlantID = (PlantID)mBoard->mPlants.DataArrayGetID(this);
		mBoard->mCobCannonCursorDelayCounter = 30;
		mBoard->mCobCannonMouseX = x;
		mBoard->mCobCannonMouseY = y;
	}
	else if (Plant* aCannon = mBoard->GetPumpkinAt(mPlantCol, mRow); aCannon != nullptr && aCannon != this && MelonCannon_Ready(aCannon))
		aCannon->MouseDown(x, y, theClickCount);   // PvZ 1.5 (v5.67): a plant in a Pumpkin Cannon doesn't get in the way of aiming him
}

void Plant::IceZombies()
{
	for (Zombie* aZombie : mBoard->mZombies)
	{
		if (aZombie->mDead)
			continue;
		aZombie->HitIceTrap();
	}

	mBoard->mIceTrapCounter = 300;
	PvzpParticleSystem* aPoolSparklyParticle = mApp->ParticleTryToGet(mBoard->mPoolSparklyParticleID);
	if (aPoolSparklyParticle)
	{
		aPoolSparklyParticle->mDontUpdate = false;
	}

	Zombie* aBossZombie = mBoard->GetBossZombie();
	if (aBossZombie)
	{
		aBossZombie->BossDestroyFireball();
	}
}

void Plant::BurnRow(int theRow)
{
	int aDamageRangeFlags = GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);

	for (Zombie* aZombie : mBoard->mZombies)
	{
		if (aZombie->mDead)
			continue;
		if ((aZombie->CoversRow(theRow) || aZombie->mRow == theRow) && aZombie->EffectedByDamage(aDamageRangeFlags))
		{
			aZombie->RemoveColdEffects();
			aZombie->ApplyBurn();
		}
	}

	for (GridItem* aGridItem : mBoard->mGridItems)
	{
		if (aGridItem->mDead)
			continue;
		if (aGridItem->mGridY == theRow && aGridItem->mGridItemType == GridItemType::GRIDITEM_LADDER)
		{
			aGridItem->GridItemDie();
		}
	}

	Zombie* aBossZombie = mBoard->GetBossZombie();
	if (aBossZombie && aBossZombie->mFireballRow == theRow)
	{
		aBossZombie->BossDestroyIceballInRow();
	}
}

void Plant::BlowAwayFliers()
{
	Scarecrow_BlowAway(mBoard);     // PvZ 1.5 (v4.61): crows too
	PhantomKnight_BlowAway(mBoard); // PvZ 1.5 (v4.63): and ghosts
	JackBalloon_BlowAway(mBoard);   // PvZ 1.5 (v3.89): the Jack in the Ball-oon Zombie's balloons too
	for (Zombie* aZombie : mBoard->mZombies)
	{
		if (aZombie->mDead)
			continue;
		if (!aZombie->IsDeadOrDying())
		{
			// Blow away only flying balloons here; balloons mid-pop are excluded
			if (aZombie->mZombiePhase == ZombiePhase::PHASE_BALLOON_FLYING)
			{
				aZombie->mBlowingAway = true;
			}
		}
	}

	mApp->PlaySample(SOUND_BLOVER);
	mBoard->mFogBlownCountDown = AbandonedDave_BlownFogTime(4000);   // PvZ 1.5 (v5.10)
	SandboxTiles_BlowFog(mBoard);   // PvZ 1.5: placed fog tiles go for good
}

void Plant::KillAllPlantsNearDoom()
{
	for (Plant* aPlant : mBoard->mPlants)
	{
		if (aPlant->mDead)
			continue;
		if (aPlant->mRow == mRow && aPlant->mPlantCol == mPlantCol)
		{
			aPlant->Die();
		}
	}
}

void Plant::DoSpecial()
{
	int aPosX = mX + mWidth / 2;
	int aPosY = mY + mHeight / 2;
	int aDamageRangeFlags = GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);

	switch (mSeedType)
	{
	case SeedType::SEED_BLOVER:
	{
		if (mState != PlantState::STATE_DOINGSPECIAL)
		{
			mState = PlantState::STATE_DOINGSPECIAL;
			BlowAwayFliers();
		}
		break;
	}
	case SeedType::SEED_CHERRYBOMB:
	{
		mApp->PlayFoley(FoleyType::FOLEY_CHERRYBOMB);
		mApp->PlayFoley(FoleyType::FOLEY_JUICY);

		bool aFedOrange = BloodOrange_Is(this) && mPlantFoodPowered;   // PvZ 1.5 (v4.60): 5x5, and a whole Cherry Bomb's damage
		if (mBoard->KillAllZombiesInRadius(mRow, aPosX, aPosY, aFedOrange ? 200 : 115, aFedOrange ? 2 : 1, true, aDamageRangeFlags, BloodOrange_Is(this) ? this : nullptr) >= 10)
			ReportAchievement::GiveAchievement(mApp, Explodonator, true);

		mApp->AddPvzpParticle(aPosX, aPosY, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_POWIE);
		mBoard->ShakeBoard(3, -4);

		Die();
		break;
	}
	case SeedType::SEED_DOOMSHROOM:
	{
		mApp->PlaySample(SOUND_DOOMSHROOM);

		mBoard->KillAllZombiesInRadius(mRow, aPosX, aPosY, 250, 3, true, aDamageRangeFlags);
		KillAllPlantsNearDoom();

		mApp->AddPvzpParticle(aPosX, aPosY, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_DOOM);
		mBoard->AddACrater(mPlantCol, mRow)->mGridItemCounter = 18000;
		mBoard->ShakeBoard(3, -4);

		Die();
		break;
	}
	case SeedType::SEED_JALAPENO:
	{
		if (MegaJalapeno_Is(this))
		{
			MegaJalapeno_Explode(this);   // PvZ 1.5 (v4.48): his row and his column
			Die();
			break;
		}
		mApp->PlayFoley(FoleyType::FOLEY_JALAPENO_IGNITE);
		mApp->PlayFoley(FoleyType::FOLEY_JUICY);

		mBoard->DoFwoosh(mRow);
		mBoard->ShakeBoard(3, -4);

		BurnRow(mRow);
		mBoard->mIceTimer[mRow] = 20;

		Die();
		break;
	}
	case SeedType::SEED_UMBRELLA:
	{
		if (mState != PlantState::STATE_UMBRELLA_TRIGGERED && mState != PlantState::STATE_UMBRELLA_REFLECTING)
		{
			mState = PlantState::STATE_UMBRELLA_TRIGGERED;
			mStateCountdown = 5;

			PlayBodyReanim("anim_block", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 0, 22.0f);
		}

		break;
	}
	case SeedType::SEED_ICESHROOM:
	{
		mApp->PlayFoley(FoleyType::FOLEY_FROZEN);
		IceZombies();
		mApp->AddPvzpParticle(aPosX, aPosY, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_ICE_TRAP);

		Die();
		break;
	}
	case SeedType::SEED_POTATOMINE:
	{
		aPosX = mX + mWidth / 2 - 20;
		aPosY = mY + mHeight / 2;

		mApp->PlaySample(SOUND_POTATO_MINE);
		if (mBoard->KillAllZombiesInRadius(mRow, aPosX, aPosY, Primal_PotatoRadius(this, 60), Primal_Is(this, SeedType::SEED_PRIMAL_POTATOMINE) ? 1 : 0, false, aDamageRangeFlags) >= 1)
			ReportAchievement::GiveAchievement(mApp, Spudow, true);

		int aRenderPosition = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, mRow, 0);
		mApp->AddPvzpParticle(aPosX + 20.0f, aPosY, aRenderPosition, ParticleEffect::PARTICLE_POTATO_MINE);
		mBoard->ShakeBoard(3, -4);

		Die();
		Primal_PotatoBlown(this);   // PvZ 1.5: a new Potato Mine pops up
		break;
	}
	case SeedType::SEED_INSTANT_COFFEE:
	{
		Plant* aPlant = mBoard->GetTopPlantAt(mPlantCol, mRow, PlantPriority::TOPPLANT_ONLY_NORMAL_POSITION);
		if (Primal_Is(this, SeedType::SEED_CHRONO_ORB))
		{
			// PvZ 1.5 (v4.21): a Chrono Orb heals a Wall-nut, sets off a Magnet-shroom's Plant Food or makes a Chrono Pea
			if (aPlant)
				Chrono_OrbApply(aPlant);
			mState = PlantState::STATE_DOINGSPECIAL;
			PlayBodyReanim("anim_crumble", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 22.0f);
			mApp->PlayFoley(FoleyType::FOLEY_PLANT);
			break;
		}
		if (Primal_Is(this, SeedType::SEED_JACK_BOX))
		{
			// PvZ 1.5 (v4.30, Bubba): a Jack in the Box makes an Umbrella Leaf a Jack Umbrella Leaf
			if (aPlant)
				JackBalloon_BoxApply(aPlant);
			mState = PlantState::STATE_DOINGSPECIAL;
			PlayBodyReanim("anim_crumble", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 22.0f);
			mApp->PlayFoley(FoleyType::FOLEY_PLANT);
			break;
		}
		if (Primal_Is(this, SeedType::SEED_LEAF_MASK))
		{
			// PvZ 1.5 (v3.21): the Leaf Mask goes on the Scaredy-shroom; it doesn't wake anything up
			if (aPlant && aPlant->mSeedType == SeedType::SEED_SCAREDYSHROOM)
				aPlant->mLeafMask = true;
			mState = PlantState::STATE_DOINGSPECIAL;
			PlayBodyReanim("anim_crumble", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 22.0f);
			mApp->PlayFoley(FoleyType::FOLEY_PLANT);
			break;
		}
		aPlant = ArmorTitans_CoffeeFor(aPlant, mBoard->GetPumpkinAt(mPlantCol, mRow));   // PvZ 1.5 (v5.67)
		if (aPlant && (aPlant->mIsAsleep || (SurvivalDeluxe_Rules() && aPlant->SleepsByDay() && !aPlant->mCoffeeAwake)))   // PvZ 1.5 (v3.08): at night too
		{
			aPlant->mWakeUpCounter = 100;
		}
		if (PuffPack_IsMember(aPlant))   // PvZ 1.5 (v4.88): one Coffee Bean wakes a whole Puff-shroom Pack
			for (Plant* aPuff : PuffPack_Members(mBoard, mPlantCol, mRow))
				if (aPuff->mWakeUpCounter == 0 && (aPuff->mIsAsleep || (SurvivalDeluxe_Rules() && aPuff->SleepsByDay() && !aPuff->mCoffeeAwake)))
					aPuff->mWakeUpCounter = 100;

		mState = PlantState::STATE_DOINGSPECIAL;
		PlayBodyReanim("anim_crumble", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 22.0f);
		mApp->PlayFoley(FoleyType::FOLEY_COFFEE);

		break;
	}
	default:
		break;
	}

    PlantFood_AfterSpecial(this);
    Cheats_AfterSpecial(this);
}

void Plant::ImitaterMorph()
{
	Die();
	Plant* aPlant = mBoard->AddPlant(mPlantCol, mRow, mImitaterType, SeedType::SEED_IMITATER);
    PlantFood_OnImitaterMorph(this, aPlant);
    if (aPlant)
    {
        aPlant->mSandboxBackward = mSandboxBackward;
        aPlant->mSandboxHypno = mSandboxHypno;
    }

	FilterEffect aFilter = FilterEffect::FILTER_EFFECT_WASHED_OUT;
	if (mImitaterType == SeedType::SEED_HYPNOSHROOM || mImitaterType == SeedType::SEED_SQUASH || mImitaterType == SeedType::SEED_POTATOMINE ||
		mImitaterType == SeedType::SEED_GARLIC || mImitaterType == SeedType::SEED_LILYPAD)
		aFilter = FilterEffect::FILTER_EFFECT_LESS_WASHED_OUT;

	Reanimation* aBodyReanim = mApp->ReanimationTryToGet(aPlant->mBodyReanimID);
	if (aBodyReanim)
	{
		aBodyReanim->mFilterEffect = aFilter;
	}
	Reanimation* aHeadReanim = mApp->ReanimationTryToGet(aPlant->mHeadReanimID);
	if (aHeadReanim)
	{
		aHeadReanim->mFilterEffect = aFilter;
	}Reanimation* aHeadReanim2 = mApp->ReanimationTryToGet(aPlant->mHeadReanimID2);
	if (aHeadReanim2)
	{
		aHeadReanim2->mFilterEffect = aFilter;
	}Reanimation* aHeadReanim3 = mApp->ReanimationTryToGet(aPlant->mHeadReanimID3);
	if (aHeadReanim3)
	{
		aHeadReanim3->mFilterEffect = aFilter;
	}
}

void Plant::UpdateImitater()
{
	if (mState != PlantState::STATE_IMITATER_MORPHING)
	{
		if (mStateCountdown == 0)
		{
			mState = PlantState::STATE_IMITATER_MORPHING;
			PlayBodyReanim("anim_explode", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 0, 26.0f);
		}
	}
	else
	{
		Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
		if (aBodyReanim->ShouldTriggerTimedEvent(0.8f))
		{
			mApp->AddPvzpParticle(mX + 40, mY + 40, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_IMITATER_MORPH);
		}
		if (aBodyReanim->mLoopCount > 0)
		{
			ImitaterMorph();
		}
	}
}

void Plant::CobCannonFire(int theTargetX, int theTargetY)
{
	if (MelonCannon_Aims(this))
	{
		MelonCannon_Fire(this, theTargetX, theTargetY);   // PvZ 1.5 (v5.42)
		return;
	}
	PVZP_ASSERT(mState == PlantState::STATE_COBCANNON_READY);

	mState = PlantState::STATE_COBCANNON_FIRING;
	mShootingCounter = 206;
	PlayBodyReanim("anim_shooting", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 12.0f);

	mTargetX = theTargetX - 47.0f;
	mTargetY = theTargetY;

	Reanimation* aBodyReanim = mApp->ReanimationGet(mBodyReanimID);
	ReanimatorTrackInstance* aTrackInstance = aBodyReanim->GetTrackInstanceByName("CobCannon_Cob");
	aTrackInstance->mTrackColor = Color::White;
}

void Plant::Fire(Zombie* theTargetZombie, int theRow, PlantWeapon thePlantWeapon)
{
	// PvZ 1.5 (v2.32): the Cornucopia-pult lobs 2 at a time, sometimes 3, each a random food
	static int sCornShot = -1;
	if (sCornShot < 0 && Primal_Is(this, SeedType::SEED_CORNUCOPIA_PULT))
	{
		int aShots = Sexy::Rand(4) == 0 ? 3 : 2;
		for (sCornShot = 0; sCornShot < aShots; sCornShot++)
			Fire(theTargetZombie, theRow, thePlantWeapon);
		sCornShot = -1;
		return;
	}
	if (mSeedType == SeedType::SEED_FUMESHROOM)
	{
		DoRowAreaDamage(20, 2U);
		mApp->PlayFoley(FoleyType::FOLEY_FUME);
		return;
	}
	if (mSeedType == SeedType::SEED_GLOOMSHROOM)
	{
		DoRowAreaDamage(20, 2U);
		return;
	}
	if (mSeedType == SeedType::SEED_STARFRUIT)
	{
		StarFruitFire();
		return;
	}

	ProjectileType aProjectileType = ProjectileType::PROJECTILE_PEA;
	switch (mSeedType)
	{
	case SeedType::SEED_PEASHOOTER:
	case SeedType::SEED_SKYSHOOTER:
	case SeedType::SEED_REPEATER:
	case SeedType::SEED_THREEPEATER:
	case SeedType::SEED_SPLITPEA:
	case SeedType::SEED_GATLINGPEA:
	case SeedType::SEED_LEFTPEATER:
		aProjectileType = ProjectileType::PROJECTILE_PEA;
		break;
	case SeedType::SEED_SNOWPEA:
		aProjectileType = ProjectileType::PROJECTILE_SNOWPEA;
		break;
	case SeedType::SEED_PUFFSHROOM:
	case SeedType::SEED_SCAREDYSHROOM:
	case SeedType::SEED_SEASHROOM:
		aProjectileType = ProjectileType::PROJECTILE_PUFF;
		break;
	case SeedType::SEED_CACTUS:
	case SeedType::SEED_CATTAIL:
		aProjectileType = ProjectileType::PROJECTILE_SPIKE;
		break;
	case SeedType::SEED_CABBAGEPULT:
	case SeedType::SEED_COLDSLAW_PULT:
		aProjectileType = ProjectileType::PROJECTILE_CABBAGE;
		break;
	case SeedType::SEED_KERNELPULT:
		aProjectileType = ProjectileType::PROJECTILE_KERNEL;
		break;
	case SeedType::SEED_MELONPULT:
		aProjectileType = ProjectileType::PROJECTILE_MELON;
		break;
	case SeedType::SEED_WINTERMELON:
		aProjectileType = ProjectileType::PROJECTILE_WINTERMELON;
		break;
	case SeedType::SEED_COBCANNON:
		if (ShroomTitans_Is(this))   // PvZ 1.5 (v5.40)
			aProjectileType = ProjectileType::PROJECTILE_PUFF;
		if (GatlingCannon_Is(this))   // PvZ 1.5 (v5.42)
			aProjectileType = ProjectileType::PROJECTILE_MELON;
		else if (KernelPea_Is(this))   // PvZ 1.5 (v5.85)
			aProjectileType = GatlingTurret_Butter() ? ProjectileType::PROJECTILE_BUTTER : ProjectileType::PROJECTILE_KERNEL;
		else if (!GatlingTurret_HasGun(this))   // PvZ 1.5 (v5.21): plain peas
			aProjectileType = ProjectileType::PROJECTILE_COBBIG;
		if (CabbageCannon_Lobs(this))   // PvZ 1.5 (v5.83)
			aProjectileType = CabbageCannon_Shot(this);
		if (KernelMaw_Is(this))   // PvZ 1.5 (v5.94)
			aProjectileType = KernelMaw_Shot();
		break;
	default:
		PVZP_ASSERT(false);
		return;
	}
	if (mSeedType == SeedType::SEED_KERNELPULT && thePlantWeapon == PlantWeapon::WEAPON_SECONDARY)
	{
		aProjectileType = ProjectileType::PROJECTILE_BUTTER;
	}
	bool aCornLettuce = false;
	bool aCornucopia = sCornShot >= 0 && Primal_Is(this, SeedType::SEED_CORNUCOPIA_PULT);
	if (aCornucopia)
		aProjectileType = Cornucopia_PickShot(aCornLettuce);   // PvZ 1.5 (v2.32)

	mApp->PlayFoley(FoleyType::FOLEY_THROW);
	if (mSeedType == SeedType::SEED_SNOWPEA || mSeedType == SeedType::SEED_WINTERMELON)
	{
		mApp->PlayFoley(FoleyType::FOLEY_SNOW_PEA_SPARKLES);
	}
	else if (mSeedType == SeedType::SEED_PUFFSHROOM || mSeedType == SeedType::SEED_SCAREDYSHROOM || mSeedType == SeedType::SEED_SEASHROOM)
	{
		mApp->PlayFoley(FoleyType::FOLEY_PUFF);
	}

	int aOriginX, aOriginY;
	if (CousinPults_Kind(this) != COUSIN_NONE)
	{
		aOriginX = mX + 5;   // PvZ 1.5 (v5.35): the basket in the pictures is where a Cabbage-pult's is
		aOriginY = mY - 14;
	}
	else if (PultShroom_Is(this))
	{
		aOriginX = mX + 30;   // PvZ 1.5 (v4.55): off his little cap, up over his head
		aOriginY = mY + 8;
	}
	else if (UnrootedShroom_Is(this))
	{
		aOriginX = mX + 34;   // PvZ 1.5 (v4.65): off the top of his cap
		aOriginY = mY + 12;
	}
	else if (MortarShroom_Is(this))
	{
		aOriginX = mX + 38;   // PvZ 1.5 (v4.56): out of the hole in his cap
		aOriginY = mY + 14;
	}
	else if (mSeedType == SeedType::SEED_PUFFSHROOM)
	{
		aOriginX = mX + 40;
		aOriginY = mY + 40;
	}
	else if (mSeedType == SeedType::SEED_SEASHROOM)
	{
		aOriginX = mX + 45;
		aOriginY = mY + 63;
	}
	else if (mSeedType == SeedType::SEED_CABBAGEPULT || mSeedType == SeedType::SEED_COLDSLAW_PULT)
	{
		aOriginX = mX + 5;
		aOriginY = mY - 12;
	}
	else if (MortarZapper_Is(this))
	{
		aOriginX = mX + static_cast<int>(MORTAR_ZAPPER_HOLE_X) - 40;   // PvZ 1.5 (v4.93): out of the hole in his cap
		aOriginY = mY + static_cast<int>(MORTAR_ZAPPER_HOLE_Y) - 40;
	}
	else if (mSeedType == SeedType::SEED_MELONPULT || mSeedType == SeedType::SEED_WINTERMELON)
	{
		aOriginX = mX + 25;
		aOriginY = mY - 46;
	}
	else if (mSeedType == SeedType::SEED_CATTAIL)
	{
		aOriginX = mX + 20;
		aOriginY = mY - 3;
	}
	else if (mSeedType == SeedType::SEED_KERNELPULT && thePlantWeapon == PlantWeapon::WEAPON_PRIMARY)
	{
		aOriginX = mX + 19;
		aOriginY = mY - 37;
	}
	else if (mSeedType == SeedType::SEED_KERNELPULT && thePlantWeapon == PlantWeapon::WEAPON_SECONDARY)
	{
		aOriginX = mX + 12;
		aOriginY = mY - 56;
	}
	else if (mSeedType == SeedType::SEED_PEASHOOTER || mSeedType == SeedType::SEED_SKYSHOOTER || mSeedType == SeedType::SEED_SNOWPEA || mSeedType == SeedType::SEED_REPEATER)
	{
		int aOffsetX, aOffsetY;
		GetPeaHeadOffset(aOffsetX, aOffsetY);
		aOriginX = mX + aOffsetX + 24;
		aOriginY = mY + aOffsetY - 33;
		if (GooPeashooter_Is(this))
		{
			aOriginX = mX + 50;   // PvZ 1.5 (v5.33): out of the mouth in Bubba's picture
			aOriginY = mY + 20;
		}
		if (ElectricPea_Is(this))
		{
			aOriginX = mX + 47;   // PvZ 1.5 (v5.64): out of the mouth in Bubba's picture
			aOriginY = mY + 7;
		}
	}
	else if (mSeedType == SeedType::SEED_LEFTPEATER)
	{
		int aOffsetX, aOffsetY;
		GetPeaHeadOffset(aOffsetX, aOffsetY);
		aOriginX = mX - aOffsetX + 27;
		aOriginY = mY + aOffsetY - 33;
	}
	else if (mSeedType == SeedType::SEED_GATLINGPEA)
	{
		int aOffsetX, aOffsetY;
		GetPeaHeadOffset(aOffsetX, aOffsetY);
		aOriginX = mX + aOffsetX + 34;
		aOriginY = mY + aOffsetY - 33;
	}
	else if (mSeedType == SeedType::SEED_SPLITPEA)
	{
		int aOffsetX, aOffsetY;
		GetPeaHeadOffset(aOffsetX, aOffsetY);
		aOriginY = mY + aOffsetY - 33;

		if (thePlantWeapon == PlantWeapon::WEAPON_SECONDARY)
		{
			aOriginX = mX + aOffsetX - 64;
		}
		else
		{
			aOriginX = mX + aOffsetX + 24;
		}
	}
	else if (mSeedType == SeedType::SEED_THREEPEATER)
	{
		aOriginX = mX + 45;
		aOriginY = mY + 10;
	}
	else if (mSeedType == SeedType::SEED_SCAREDYSHROOM)
	{
		aOriginX = mX + 29;
		aOriginY = mY + 21;
		if (GooShroom_Is(this))
		{
			aOriginX = mX + 54;   // PvZ 1.5 (v5.32): out of the mouth in Bubba's picture
			aOriginY = mY + 48;
		}
	}
	else if (mSeedType == SeedType::SEED_CACTUS)
	{
		if (thePlantWeapon == PlantWeapon::WEAPON_PRIMARY)
		{
			aOriginX = mX + 93;
			aOriginY = mY - 50;
		}
		else
		{
			aOriginX = mX + 70;
			aOriginY = mY + 23;
		}
	}
	else if (CabbageCannon_Lobs(this))
	{
		CabbageCannon_Muzzle(this, aOriginX, aOriginY);   // PvZ 1.5 (v5.83)
	}
	else if (KernelMaw_Is(this))
	{
		KernelMaw_Muzzle(this, aOriginX, aOriginY);   // PvZ 1.5 (v5.94)
	}
	else if (GatlingTurret_HasGun(this))
	{
		GatlingTurret_Muzzle(this, aOriginX, aOriginY);
		aOriginX -= GatlingTurret_VolleyBack(this);   // PvZ 1.5 (v5.21): 3 peas, one above the other
	}
	else if (mSeedType == SeedType::SEED_COBCANNON)
	{
		aOriginX = mX - 44;
		aOriginY = mY - 184;
	}
	else
	{
		aOriginX = mX + 10;
		aOriginY = mY + 5;
	}
	if (mBoard->GetFlowerPotAt(mPlantCol, mRow))
	{
		aOriginY -= 5;
	}
	if (thePlantWeapon == PlantWeapon::WEAPON_SECONDARY && Primal_Is(this, SeedType::SEED_BEESHOOTER))
		aOriginX -= 48;   // PvZ 1.5 (v4.36): the backward bee leaves from the back of his head

	if (mSeedType == SeedType::SEED_SNOWPEA)
	{
		int aRenderPosition = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_LAWN_MOWER, mRow, 1);
		mApp->AddPvzpParticle(aOriginX + 8, aOriginY + 13, aRenderPosition, ParticleEffect::PARTICLE_SNOWPEA_PUFF);
	}
	else if (mSeedType == SeedType::SEED_PUFFSHROOM && !PultShroom_Lobs(this))
	{
		int aRenderPosition = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_LAWN_MOWER, mRow, 1);
		mApp->AddPvzpParticle(aOriginX + 18, aOriginY + 13, aRenderPosition, ParticleEffect::PARTICLE_PUFFSHROOM_MUZZLE);
	}
	else if (mSeedType == SeedType::SEED_SCAREDYSHROOM)
	{
		int aRenderPosition = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_LAWN_MOWER, mRow, 1);
		mApp->AddPvzpParticle(aOriginX + 27, aOriginY + 13, aRenderPosition, ParticleEffect::PARTICLE_PUFFSHROOM_MUZZLE);
	}

	aProjectileType = MegaGatling_ProjectileType(this, aProjectileType);   // PvZ 1.5: fused with a Snow Pea
	aProjectileType = MegaThreepeater_ProjectileType(this, aProjectileType, theRow);   // PvZ 1.5: snow peas from the middle head
	if (GooPeashooter_Is(this))
		aProjectileType = ProjectileType::PROJECTILE_PUFF;   // PvZ 1.5 (v5.33): goo is a spore, like the Goo-shroom's
	Projectile* aProjectile = mBoard->AddProjectile(aOriginX, aOriginY, mRenderOrder - 1, theRow, aProjectileType);
	aProjectile->mDamageRangeFlags = GetDamageRangeFlags(thePlantWeapon);
	SandboxTiles_SetPitShot(aProjectile, SandboxTiles_IsPit(mBoard, mPlantCol, mRow));   // PvZ 1.5 (v5.05): his tile counts, not where the shot starts

	if (mSeedType == SeedType::SEED_COLDSLAW_PULT || aCornLettuce)
		aProjectile->mLettuce = true;
	if (mSeedType == SeedType::SEED_SKYSHOOTER && Sexy::Rand(100) < 12)
		aProjectile->mKnockback = true;   // rarely: knocks the zombie back

	if (mSeedType == SeedType::SEED_CABBAGEPULT || mSeedType == SeedType::SEED_COLDSLAW_PULT || mSeedType == SeedType::SEED_KERNELPULT ||
		mSeedType == SeedType::SEED_MELONPULT || mSeedType == SeedType::SEED_WINTERMELON || GatlingCannon_Is(this) || KernelPea_Is(this) || CabbageCannon_Lobs(this) || KernelMaw_Is(this))   // (PvZ 1.5 v5.42, v5.83, v5.94)
	{
		float aRangeX, aRangeY;
		if (theTargetZombie)
		{
			Rect aZombieRect = theTargetZombie->GetZombieRect();
			aRangeX = theTargetZombie->ZombieTargetLeadX(50.0f) - aOriginX - 30.0f;
			aRangeY = aZombieRect.mY - aOriginY;

			if (theTargetZombie->mZombiePhase == ZombiePhase::PHASE_DOLPHIN_RIDING)
			{
				aRangeX -= 60.0f;
			}
			if (theTargetZombie->mZombieType == ZombieType::ZOMBIE_POGO && theTargetZombie->mHasObject)
			{
				aRangeX -= 60.0f;
			}
			if (theTargetZombie->mZombiePhase == ZombiePhase::PHASE_SNORKEL_WALKING_IN_POOL)
			{
				aRangeX -= 40.0f;
			}
			if (theTargetZombie->mZombieType == ZombieType::ZOMBIE_BOSS || theTargetZombie->mSkyDragon)
			{
				aRangeY = mBoard->GridToPixelY(8, mRow) - aOriginY;
			}
		}
		else
		{
			aRangeX = 700.0f - aOriginX;
			aRangeY = 0.0f;
		}
		if (aCornucopia)
			aRangeX += sCornShot * 14.0f - 10.0f;   // PvZ 1.5: spread the volley out a little
		if (GatlingCannon_Is(this))
			aRangeX += (GatlingTurret_Shot() - 2) * 16.0f + GatlingTurret_VolleyBack(this) / 3.0f;   // PvZ 1.5 (v5.42): his 5 melons too
		if (KernelPea_Is(this))
			aRangeX += (GatlingTurret_Shot() * 7 % KERNEL_SHOTS - 5.5f) * 6.0f + GatlingTurret_VolleyBack(this) / 3.0f;   // PvZ 1.5 (v5.85): his 12 kernels spread out over about a tile
		if (CabbageCannon_Lobs(this))
			aRangeX += CabbageCannon_Spread();   // PvZ 1.5 (v5.83)
		if (KernelMaw_Is(this))
			aRangeX += KernelMaw_Spread();   // PvZ 1.5 (v5.94)
		if (aRangeX < 40.0f)
		{
			aRangeX = 40.0f;
		}

		aProjectile->mMotionType = ProjectileMotion::MOTION_LOBBED;
		aProjectile->mVelX = aRangeX / 120.0f;
		aProjectile->mVelY = 0.0f;
		if (CabbageCannon_Lobs(this) && theRow != mRow)   // PvZ 1.5 (v5.83): over to the lane beside him while it flies
		{
			float aLanes = static_cast<float>(mBoard->GridToPixelY(mPlantCol, theRow) - mBoard->GridToPixelY(mPlantCol, mRow));
			aProjectile->mVelY = aLanes / 120.0f;
			aRangeY -= aLanes;
		}
		aProjectile->mVelZ = aRangeY / 120.0f - 7.0f;
		aProjectile->mAccZ = 0.115f;
	}
	else if (mSeedType == SeedType::SEED_THREEPEATER)
	{
		if (theRow < mRow)
		{
			aProjectile->mMotionType = ProjectileMotion::MOTION_THREEPEATER;
			aProjectile->mVelY = -3.0f;
			aProjectile->mShadowY += 80.0f;
		}
		else if (theRow > mRow)
		{
			aProjectile->mMotionType = ProjectileMotion::MOTION_THREEPEATER;
			aProjectile->mVelY = 3.0f;
			aProjectile->mShadowY -= 80.0f;
		}
	}
	else if (PultShroom_Is(this))
	{
		PultShroom_Lob(this, aProjectile, theTargetZombie);   // PvZ 1.5 (v4.55)
	}
	else if (UnrootedShroom_Is(this))
	{
		PultShroom_Lob(this, aProjectile, theTargetZombie, 500.0f);   // PvZ 1.5 (v4.65, Bubba: "like pults")
	}
	else if (MortarShroom_Is(this))
	{
		MortarShroom_Fire(this, aProjectile, theTargetZombie);   // PvZ 1.5 (v4.56)
	}
	else if (mSeedType == SeedType::SEED_PUFFSHROOM || mSeedType == SeedType::SEED_SEASHROOM)
	{
		aProjectile->mMotionType = ProjectileMotion::MOTION_PUFF;
	}
	else if ((mSeedType == SeedType::SEED_SPLITPEA || Primal_Is(this, SeedType::SEED_BEESHOOTER)) && thePlantWeapon == PlantWeapon::WEAPON_SECONDARY)   // (PvZ 1.5 v4.36)
	{
		aProjectile->mMotionType = ProjectileMotion::MOTION_BACKWARDS;
	}
	else if (mSeedType == SeedType::SEED_LEFTPEATER)
	{
		aProjectile->mMotionType = ProjectileMotion::MOTION_BACKWARDS;
	}
	else if (mSeedType == SeedType::SEED_CATTAIL)
	{
		aProjectile->mVelX = 2.0f;
		aProjectile->mMotionType = ProjectileMotion::MOTION_HOMING;
		aProjectile->mTargetZombieID = mBoard->ZombieGetID(theTargetZombie);
	}
	else if (GatlingTurret_HasGun(this))
	{
		GatlingTurret_Fired(aProjectile);   // PvZ 1.5 (v5.21)
	}
	else if (mSeedType == SeedType::SEED_COBCANNON)
	{
		aProjectile->mVelX = 0.001f;
		aProjectile->mDamageRangeFlags = GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);
		aProjectile->mMotionType = ProjectileMotion::MOTION_LOBBED;
		aProjectile->mVelY = 0.0f;
		aProjectile->mAccZ = 0.0f;
		aProjectile->mVelZ = -8.0f;
		aProjectile->mCobTargetX = mTargetX - 40;
		aProjectile->mCobTargetRow = mBoard->PixelToGridYKeepOnBoard(mTargetX, mTargetY);
		CobTitans_Launched(this, aProjectile);   // PvZ 1.5 (v5.83)
	}
	if (MortarZapper_Is(this))
		MortarZapper_Fired(this, aProjectile);   // PvZ 1.5 (v4.93)
    PlantFood_OnFire(this, aProjectile);
    Cheats_OnFire(this, aProjectile);
    Family_OnFire(this, aProjectile);
    MegaGatling_OnFire(this, aProjectile, theRow, thePlantWeapon);
    MegaThreepeater_OnFire(this, aProjectile, theRow);   // PvZ 1.5: knockback on top, fire on the bottom
    Primal_OnFire(this, aProjectile);                    // PvZ 1.5: Primal Peashooter's heavy peas
}

Zombie* Plant::FindTargetZombie(int theRow, PlantWeapon thePlantWeapon)
{
	int aDamageRangeFlags = GetDamageRangeFlags(thePlantWeapon);
	Rect aAttackRect = GetPlantAttackRect(thePlantWeapon);
	int aHighestWeight = 0;
	Zombie* aBestZombie = nullptr;

	for (Zombie* aZombie : mBoard->mZombies)
	{
		if (aZombie->mDead)
			continue;
		if (SandboxTiles_ZombieHidden(aZombie))
			continue;   // PvZ 1.5 (v2.40): hidden in tall grass
		if (Forest_ZombieHidden(this, aZombie))
			continue;   // PvZ 1.5 (v4.36): a Forest bush is in the way
		if (Scarecrow_IsCrow(aZombie) && (mSeedType == SeedType::SEED_CHOMPER || mSeedType == SeedType::SEED_POTATOMINE ||
			mSeedType == SeedType::SEED_TANGLEKELP || mSeedType == SeedType::SEED_EXPLODE_O_NUT || mSeedType == SeedType::SEED_SPIKEWEED || mSeedType == SeedType::SEED_SPIKEROCK))
			continue;   // PvZ 1.5 (v4.61): not wasted on a crow
		int aRowDeviation = aZombie->mRow - theRow;
		if (aZombie->CoversRow(theRow))   // PvZ 1.5 (v5.49)
		{
			aRowDeviation = 0;
		}

		if (!aZombie->mHasHead || aZombie->IsTangleKelpTarget())
		{
			if (mSeedType == SeedType::SEED_POTATOMINE || mSeedType == SeedType::SEED_CHOMPER || mSeedType == SeedType::SEED_TANGLEKELP)
			{
				continue;
			}
		}

		bool needPortalCheck = false;
		if (mApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_PORTAL_COMBAT)
		{
			if (mSeedType == SeedType::SEED_PEASHOOTER || mSeedType == SeedType::SEED_CACTUS || mSeedType == SeedType::SEED_REPEATER)
			{
				needPortalCheck = true;
			}
		}

		if (mSeedType != SeedType::SEED_CATTAIL)
		{
			if (mSeedType == SeedType::SEED_GLOOMSHROOM)
			{
				if (aRowDeviation < -1 || aRowDeviation > 1)
				{
					continue;
				}
			}
			else if (needPortalCheck)
			{
				if (!mBoard->mChallenge->CanTargetZombieWithPortals(this, aZombie))
				{
					continue;
				}
			}
			else if (aRowDeviation)
			{
				continue;
			}
		}

		if (aZombie->EffectedByDamage(aDamageRangeFlags))
		{
			int aExtraRange = 0;

			if (mSeedType == SeedType::SEED_CHOMPER)
			{
				if (aZombie->mZombiePhase == ZombiePhase::PHASE_DIGGER_WALKING)
				{
					aAttackRect.mX += 20;
					aAttackRect.mWidth -= 20;
				}

				if (aZombie->mZombiePhase == ZombiePhase::PHASE_POGO_BOUNCING || (aZombie->mZombieType == ZombieType::ZOMBIE_BUNGEE && aZombie->mTargetCol == mPlantCol))
				{
					continue;
				}

				if (aZombie->mIsEating || mState == PlantState::STATE_CHOMPER_BITING)
				{
					aExtraRange = 60;
				}
			}

			if (mSeedType == SeedType::SEED_POTATOMINE)
			{
				if ((aZombie->mZombieType == ZombieType::ZOMBIE_POGO && aZombie->mHasObject) ||
					aZombie->mZombiePhase == ZombiePhase::PHASE_POLEVAULTER_IN_VAULT || aZombie->mZombiePhase == ZombiePhase::PHASE_POLEVAULTER_PRE_VAULT)
				{
					continue;
				}

				if (aZombie->mZombieType == ZombieType::ZOMBIE_POLEVAULTER)
				{
					aAttackRect.mX += 40;
					aAttackRect.mWidth -= 40;  // classic potato mine quirk; lets pole-vaulters set off the mine ("four pole-vaulters" trick)
				}

				if (aZombie->mZombieType == ZombieType::ZOMBIE_BUNGEE && aZombie->mTargetCol != mPlantCol)
				{
					continue;
				}

				if (aZombie->mIsEating)
				{
					aExtraRange = 30;
				}
			}

			if ((mSeedType == SeedType::SEED_EXPLODE_O_NUT && aZombie->mZombiePhase == ZombiePhase::PHASE_POLEVAULTER_IN_VAULT) ||
				(mSeedType == SeedType::SEED_TANGLEKELP && !aZombie->mInPool))
			{
				continue;
			}

			Rect aZombieRect = aZombie->GetZombieRect();
			if (MortarShroom_TooClose(this, aZombie))
				continue;   // PvZ 1.5 (v4.56): he shoots over the ones close to him
			if (!needPortalCheck && GetRectOverlap(aAttackRect, aZombieRect) < -aExtraRange)
			{
				continue;
			}

			int aWeight = -aZombieRect.mX;
			if (mSeedType == SeedType::SEED_CATTAIL)
			{
				aWeight = -Distance2D(mX + 40.0f, mY + 40.0f, aZombieRect.mX + aZombieRect.mWidth / 2, aZombieRect.mY + aZombieRect.mHeight / 2);
				if (aZombie->IsFlying())
				{
					aWeight += 10000;
				}
			}
			if (aZombie->mSkyDragon)
				aWeight -= 100000;   // PvZ 1.5: the Dark Dragon is only the target when nothing else is

			if (aBestZombie == nullptr || aWeight > aHighestWeight)
			{
				aHighestWeight = aWeight;
				aBestZombie = aZombie;
			}
		}
	}

	return aBestZombie;
}

int Plant::DistanceToClosestZombie()
{
	int aDamageRangeFlags = GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);
	Rect aAttackRect = GetPlantAttackRect(PlantWeapon::WEAPON_PRIMARY);
	int aClosestDistance = 1000;

	for (Zombie* aZombie : mBoard->mZombies)
	{
		if (aZombie->mDead)
			continue;
		if (aZombie->mRow == mRow && aZombie->EffectedByDamage(aDamageRangeFlags))
		{
			Rect aZombieRect = aZombie->GetZombieRect();
			int aDistance = -GetRectOverlap(aAttackRect, aZombieRect);
			if (aDistance < aClosestDistance)
			{
				aClosestDistance = std::max(aDistance, 0);
			}
		}
	}

	return aClosestDistance;
}

void Plant::Die()
{
	if (JuggerNut_IsTough(this) && IsOnBoard() && !mDead && mPlantHealth <= 0)
	{
		JuggerNut_Settle(this);   // PvZ 1.5 (v5.28): that hit takes less off him than it looked like
		if (mPlantHealth > 0)
			return;
	}
	SandboxTiles_PlantDied(this);   // PvZ 1.5: an Endangered tile's plant was eaten
	Blizzard_PlantDied(this);
	// PvZ 1.5 sandbox: an Explode-o-nut that isn't rolling blows up when it's eaten
	if (mSeedType == SeedType::SEED_EXPLODE_O_NUT && !mDead && IsInPlay() && mPlantHealth <= 0 &&
		!mApp->IsWallnutBowlingLevel() && !mSandboxBowling)
	{
		int aPosX = mX + mWidth / 2;
		int aPosY = mY + mHeight / 2;
		mApp->PlayFoley(FoleyType::FOLEY_CHERRYBOMB);
		int aDamageRangeFlags = GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY) | 32U;
		mBoard->KillAllZombiesInRadius(mRow, aPosX, aPosY, 90, 1, true, aDamageRangeFlags);
		mApp->AddPvzpParticle(aPosX, aPosY, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_POWIE);
		mBoard->ShakeBoard(3, -4);
	}

	if (IsOnBoard() && mSeedType == SeedType::SEED_TANGLEKELP)
	{
		Zombie* aZombie = mBoard->ZombieTryToGet(mTargetZombieID);
		if (aZombie)
		{
			aZombie->DieWithLoot();
		}
	}

	KernelNut_Died(this);     // PvZ 1.5 (v5.94): 3x3 butter tiles
	ArmorTitans_Died(this);   // PvZ 1.5 (v5.84): the Butter Pumpkin's butter tile
	mDead = true;
	RemoveEffects();

	if (!Plant::IsFlying(mSeedType) && IsOnBoard())
	{
		GridItem* aLadder = mBoard->GetLadderAt(mPlantCol, mRow);
		if (aLadder)
		{
			aLadder->GridItemDie();
		}
	}

	if (IsOnBoard())
	{
		Plant* aTopPlant = mBoard->GetTopPlantAt(mPlantCol, mRow, PlantPriority::TOPPLANT_BUNGEE_ORDER);
		Plant* aFlowerPot = mBoard->GetFlowerPotAt(mPlantCol, mRow);
		if (aFlowerPot && aTopPlant == aFlowerPot)
		{
			Reanimation* aPotReanim = mApp->ReanimationGet(aFlowerPot->mBodyReanimID);
			aPotReanim->mAnimRate = RandRangeFloat(10.0f, 15.0f);
		}
	}
}

const PlantDefinition& GetPlantDefinition(SeedType theSeedType)
{
	PVZP_ASSERT(theSeedType >= 0 && theSeedType < static_cast<int>(SeedType::NUM_SEED_TYPES));
	PVZP_ASSERT(gPlantDefs[theSeedType].mSeedType == theSeedType);

	return gPlantDefs[theSeedType];
}

int Plant::GetCost(SeedType theSeedType, SeedType theImitaterType)
{
	if (IZDeluxe_IsSeed(theSeedType))
		return IZDeluxe_Cost(theSeedType);   // PvZ 1.5 (v2.93): I, Zombie Endless Deluxe's zombies
	if ((theSeedType == SeedType::SEED_IMITATER ? theImitaterType : theSeedType) == SeedType::SEED_VOLT_SHROOM && Versus_Active() && Versus_LawnIsNight())
		return 250;   // PvZ 1.5 (v4.64, Bubba): 225 everywhere else
	if (gLawnApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED || gLawnApp->mGameMode == GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST)
	{
		if (theSeedType == SeedType::SEED_REPEATER)
		{
			return 1000;
		}
		else if (theSeedType == SeedType::SEED_FUMESHROOM)
		{
			return 500;
		}
		else if (theSeedType == SeedType::SEED_TALLNUT)
		{
			return 250;
		}
		else if (theSeedType == SeedType::SEED_BEGHOULED_BUTTON_SHUFFLE)
		{
			return 100;
		}
		else if (theSeedType == SeedType::SEED_BEGHOULED_BUTTON_CRATER)
		{
			return 200;
		}
	}

	switch (theSeedType)
	{
	case SeedType::SEED_SLOT_MACHINE_SUN:           return 0;
	case SeedType::SEED_SLOT_MACHINE_DIAMOND:       return 0;
	case SeedType::SEED_ZOMBIQUARIUM_SNORKLE:       return 100;
	case SeedType::SEED_ZOMBIQUARIUM_TROPHY:        return 1000;
	case SeedType::SEED_ZOMBIE_NORMAL:              return 50;
	case SeedType::SEED_ZOMBIE_TRAFFIC_CONE:        return 75;
	case SeedType::SEED_ZOMBIE_POLEVAULTER:         return 75;
	case SeedType::SEED_ZOMBIE_PAIL:                return 125;
	case SeedType::SEED_ZOMBIE_LADDER:              return 150;
	case SeedType::SEED_ZOMBIE_DIGGER:              return 125;
	case SeedType::SEED_ZOMBIE_BUNGEE:              return 125;
	case SeedType::SEED_ZOMBIE_FOOTBALL:            return 175;
	case SeedType::SEED_ZOMBIE_BALLOON:             return 150;
	case SeedType::SEED_ZOMBIE_SCREEN_DOOR:         return 100;
	case SeedType::SEED_ZOMBONI:                    return 175;
	case SeedType::SEED_ZOMBIE_POGO:                return 200;
	case SeedType::SEED_ZOMBIE_DANCER:              return 350;
	case SeedType::SEED_ZOMBIE_GARGANTUAR:          return 300;
	case SeedType::SEED_ZOMBIE_IMP:                 return 50;
	default:
	{
		if (theSeedType == SeedType::SEED_IMITATER && theImitaterType != SeedType::SEED_NONE)
		{
			const PlantDefinition& aPlantDef = GetPlantDefinition(theImitaterType);
			return aPlantDef.mSeedCost;
		}
		else
		{
			const PlantDefinition& aPlantDef = GetPlantDefinition(theSeedType);
			return aPlantDef.mSeedCost;
		}
	}
	}
}

std::string Plant::GetNameString(SeedType theSeedType, SeedType theImitaterType)
{
	if (IZDeluxe_IsSeed(theSeedType))
		return IZDeluxe_SeedName(theSeedType);   // PvZ 1.5 (v2.93)
	if (const char* aNewName = Family_NewPlantName(theSeedType))
		return aNewName;   // PvZ 1.5 plants have no string-table entry

	const PlantDefinition& aPlantDef = GetPlantDefinition(theSeedType);
	std::string aName = std::format("[{}]", aPlantDef.mPlantName);
	std::string aTranslatedName(PvzpStringTranslate(aName));

	if (theSeedType == SeedType::SEED_IMITATER && theImitaterType != SeedType::SEED_NONE)
	{
		if (const char* aNewImitated = Family_NewPlantName(theImitaterType))
			return std::format("{} {}", aTranslatedName, aNewImitated);   // PvZ 1.5 (v2.74): an Imitater copying a new plant
		const PlantDefinition& aImitaterDef = GetPlantDefinition(theImitaterType);
		std::string aImitaterName = std::format("[{}]", aImitaterDef.mPlantName);
		std::string aTranslatedImitaterName(PvzpStringTranslate(aImitaterName));
		return std::format("{} {}", aTranslatedName, aTranslatedImitaterName);
	}

	return aTranslatedName;
}

std::string Plant::GetToolTip(SeedType theSeedType)
{
	if (theSeedType == SeedType::SEED_COLDSLAW_PULT)
		return "Lobs freezing lettuce that slows zombies\n(must be planted on cabbage-pults)";
	if (theSeedType == SeedType::SEED_MACADAMIA)
		return "A small, cheap wall\n(must be planted on puff-shrooms)";
	if (theSeedType == SeedType::SEED_HURRIKALE)
		return "Blows back and chills zombies in its lane";
	if (theSeedType == SeedType::SEED_SKYSHOOTER)
		return "Shoots peas twice as fast, sometimes knocks\nzombies back, and can fly";
	if (theSeedType == SeedType::SEED_SPINAPPLE)
		return "Blocks zombies, can fly, and bats\nImp Attacker shots back at them";
	if (theSeedType == SeedType::SEED_MOON_BEAN)
		return "Hurts zombies all around it a little,\nand gives 15 sun when it gets eaten";
	if (theSeedType == SeedType::SEED_GHOST_PEPPER)
		return "Floats and haunts zombies near it,\nthen blows up after 10 seconds";   // PvZ 1.5 (v2.28)
	if (theSeedType == SeedType::SEED_APPLEJACK_SHOOTER)
		return "Shoots cereal. It's just a Peashooter.\nIt costs 999 sun. Happy April Fools!";   // PvZ 1.5 (v2.64)
	if (theSeedType == SeedType::SEED_CORNUCOPIA_PULT)
		return "Lobs 2 or 3 random foods at a time:\nkernels, cabbages, butter, lettuce, melons";   // PvZ 1.5 (v2.32)
	if (theSeedType == SeedType::SEED_METAL_POT)
		return "A Flower Pot that floats. It goes on\nland, water or roof";   // PvZ 1.5 (v3.62)
	if (theSeedType == SeedType::SEED_GLUE_LILY)
		return "A sticky Lily Pad. Fisherman Zombies\ncan't pull plants off it";   // PvZ 1.5 (v3.62)
	if (theSeedType == SeedType::SEED_SOLAR_PEA)
		return "A god. Shoots a beam down his lane that never\nstops and jumps between zombies. Only 1 at a time";   // PvZ 1.5 (v4.01)
	if (theSeedType == SeedType::SEED_CHRONO_ORB)
		return "Put it on a Wall-nut to heal it, a Magnet-shroom\nfor its Plant Food, or a Peashooter for a Chrono Pea";   // PvZ 1.5 (v4.21)
	if (theSeedType == SeedType::SEED_CHRONO_PEA)
		return "Chrono peas knock zombies back,\nslow them and do double damage";   // PvZ 1.5 (v4.21)
	if (theSeedType == SeedType::SEED_JACK_BOX)
		return "Put it on an Umbrella Leaf. It blocks zombie shots\nand sends a balloon after the zombies";   // PvZ 1.5 (v4.30)
	if (theSeedType == SeedType::SEED_JACK_UMBRELLA)
		return "Blocks zombie shots and balloons near it\nand sends a balloon after the zombies";   // PvZ 1.5 (v4.30)
	if (theSeedType == SeedType::SEED_LUMOS_PEA)
		return "Goes on a Chrono Pea. Chrono peas both ways\nand a beam down the lane";   // PvZ 1.5 (v4.21)
	if (theSeedType == SeedType::SEED_FIRE_PEA)
		return "Shoots fire peas. She is stronger and faster\nnext to a Solar Pea";   // PvZ 1.5 (v4.01)
	if (theSeedType == SeedType::SEED_ROOTED_PUMPKIN)
		return "A Pumpkin as tough as a Tall-nut. The tide\ncan't wash away the plant inside";   // PvZ 1.5 (v4.25)
	if (theSeedType == SeedType::SEED_PEA_VINE)
		return "Goes on a plant and shoots peas. Peashooters\nnext to it shoot faster (not gods)";   // PvZ 1.5 (v4.06)
	if (theSeedType == SeedType::SEED_HOLY_VINE)
		return "A god. Goes on a plant, boosts gods next to it\nand hurts zombies around it. Only 1 at a time";   // PvZ 1.5 (v4.06)
	if (theSeedType == SeedType::SEED_LUNAR_SHROOM)
		return "A god. Shoots tons of spores and big Puff-shroom\nspores. Hates the Solar Pea. Only 1 at a time";   // PvZ 1.5 (v4.06)
	if (theSeedType == SeedType::SEED_PULT_SHROOM)
		return "Lobs puffs about 4 tiles far, over shields.\nSleeps in the day";   // PvZ 1.5 (v4.55)
	if (theSeedType == SeedType::SEED_MEGA_BOWLING_BULB)
		return "Rolls seven kinds of balls, small to huge.\nThey get stronger the longer they roll";   // PvZ 1.5 (v4.68)
	if (theSeedType == SeedType::SEED_BOWLING_BULB)
		return "Rolls a red, a blue and a yellow ball.\nThey get stronger the longer they roll";   // PvZ 1.5 (v4.66)
	if (theSeedType == SeedType::SEED_ZAPTAIL)
		return "A mini Lightning Reed. Up to 5 of them\nfit on one tile";   // PvZ 1.5 (v4.65)
	if (theSeedType == SeedType::SEED_SPORE_SHOOTER)
		return "Shoots spores a short way, like a Puff-shroom.\nNever sleeps";   // PvZ 1.5 (v4.77)
	if (theSeedType == SeedType::SEED_MORTAR_ZAPPER)
		return "Lobs electric melons over the zombies close to\nhim, and zaps those like 5 Zaptails";   // PvZ 1.5 (v4.93)
	if (theSeedType == SeedType::SEED_STAR_SHROOM)
		return "Shoots stars in 5 directions, but not far.\nNever sleeps";   // PvZ 1.5 (v4.87)
	if (theSeedType == SeedType::SEED_COCOON_SHROOM)
		return "Turns into the mushroom that fits his tile:\nday, night, water, or roof with or without a pot";   // PvZ 1.5 (v4.77)
	if (theSeedType == SeedType::SEED_UNROOTED_SHROOM)
		return "Lobs puffs down his whole lane. Needs no\nFlower Pot on the roof. Sleeps in the day";   // PvZ 1.5 (v4.65)
	if (theSeedType == SeedType::SEED_MORTAR_SHROOM)
		return "Lobs spores that splash at faraway zombies.\nCan't shoot zombies close to him. Sleeps in the day";   // PvZ 1.5 (v4.56)
	if (theSeedType == SeedType::SEED_LIGHTNING_REED)
		return "Zaps zombies in 3 lanes, and the zap jumps on.\nGreat against Zombie Crows";   // PvZ 1.5 (v4.62)
	if (theSeedType == SeedType::SEED_ELECTRIC_CURRANT)
		return "Makes an electric fence with another one\nin the same row or column";   // PvZ 1.5 (v5.56)
	if (theSeedType == SeedType::SEED_ELECTRIC_PEA)
		return "Shoots orbs that go through every zombie and zap\nthe ones near them. They go up roofs too";   // PvZ 1.5 (v5.64)
	if (theSeedType == SeedType::SEED_ICEBERG)
		return "Freezes the first zombie that touches him\nfor 10 seconds, then he's used up";   // PvZ 1.5 (v5.37)
	if (theSeedType == SeedType::SEED_POPCORN_PULT)
		return "Lobs popcorn. When it lands, a kernel pops out\nonto the next tile";   // PvZ 1.5 (v5.35)
	if (theSeedType == SeedType::SEED_PUMPKIN_PULT)
		return "Lobs a pumpkin that does a lot of damage\nto one zombie";
	if (theSeedType == SeedType::SEED_CANTALOUPE_PULT)
		return "Lobs cantaloupes that burst over the zombies' heads\nand hit everything in a 3x3. Shoots slowly";
	if (theSeedType == SeedType::SEED_GOO_PEASHOOTER)
		return "Shoots goo that keeps hurting zombies, past their armor.\nNever hides";   // PvZ 1.5 (v5.33)
	if (theSeedType == SeedType::SEED_GOO_SHROOM)
		return "Shoots goo that keeps hurting zombies, past their armor.\nHides when zombies are close. Sleeps in the day";   // PvZ 1.5 (v5.32)
	if (theSeedType == SeedType::SEED_MARIGOLD_SPROUT)
		return "Gives silver coins, slower than a Marigold";   // PvZ 1.5 (v5.31)
	if (theSeedType == SeedType::SEED_JICAMAGICKER)
		return "Makes titans. Put him on a Threepeater between Repeaters,\na Chomper between Chompers, a Tall-nut between Wall-nuts,\na Gloom-shroom between Puff-shrooms, a Kernel-pult between Melon-pults,\na Magnet-shroom between Pumpkins, or a Cabbage-pult between Cabbage-pults";   // PvZ 1.5 (v5.21)
	if (theSeedType == SeedType::SEED_CROWN_PUMPKIN)
		return "Protects the plants on 2 tiles and makes them twice as fast.\nPulls metal off zombies, Jack-in-the-Boxes heal him";   // PvZ 1.5 (v5.96)
	if (theSeedType == SeedType::SEED_ARMOR_PUMPKIN)
		return "Protects the plants on 2 tiles, and pulls metal off zombies.\nJack-in-the-Boxes heal him";   // PvZ 1.5 (v5.45)
	if (theSeedType == SeedType::SEED_GATLING_PUMPKIN)
		return "Shoots 3 stacked peas, faster and faster, pulls metal off zombies,\nand Jack-in-the-Boxes heal him. Needs 2 tiles side by side";   // PvZ 1.5 (v5.58)
	if (theSeedType == SeedType::SEED_CHOMP_O_LANTERN)
		return "Swallows a whole crowd at once, pulls metal off zombies,\nand Jack-in-the-Boxes heal him. Needs 2 tiles side by side";
	if (theSeedType == SeedType::SEED_JUGGER_PUMPKIN)
		return "The toughest wall there is. Pulls metal off zombies,\nand Jack-in-the-Boxes heal him. Needs 2 tiles side by side";
	if (theSeedType == SeedType::SEED_BROODKIN)
		return "Fumes and spores all around him, pulls metal off zombies, and\nJack-in-the-Boxes heal him. Sleeps in the day. Needs 2 tiles side by side";
	if (theSeedType == SeedType::SEED_PUMPKIN_CANNON)
		return "Click him and aim 40 melons. Pulls metal off zombies,\nand Jack-in-the-Boxes heal him. Needs 2 tiles side by side";
	if (theSeedType == SeedType::SEED_BROOD_SHROOM)
		return "Fumes in the 3x5 around him, and spores in all\n8 directions. Sleeps in the day. Needs 2 tiles side by side";   // PvZ 1.5 (v5.34)
	if (theSeedType == SeedType::SEED_JUGGER_NUT)
		return "A huge wall nothing can crush. Every nut on the lawn\nmakes him tougher. Needs 2 tiles side by side";   // PvZ 1.5 (v5.28)
	if (theSeedType == SeedType::SEED_PEANUT_TITAN)
		return "A Jugger-nut that shoots 3 stacked peas, faster and faster.\nNothing can crush him. Needs 2 tiles side by side";   // PvZ 1.5 (v5.38)
	if (theSeedType == SeedType::SEED_JUGGERBOARD)
		return "A Jugger-nut with fumes in the 3x5 around him and spores\nin all 8 directions. Sleeps in the day. Needs 2 tiles side by side";   // PvZ 1.5 (v5.39)
	if (theSeedType == SeedType::SEED_CHOMPIZILLA)
		return "A Jugger-nut that swallows a whole crowd at once.\nNothing can crush him. Needs 2 tiles side by side";
	if (theSeedType == SeedType::SEED_FORCE_SHROOM)
		return "Shoots 9 spores at once, faster and faster.\nSleeps in the day. Needs 2 tiles side by side";   // PvZ 1.5 (v5.40)
	if (theSeedType == SeedType::SEED_ANGLER_SHROOM)
		return "Shoots spores, swallows zombies that get close, then shoots\ntheir heads in an X. Sleeps in the day. Needs 2 tiles side by side";
	if (theSeedType == SeedType::SEED_BRUTTER_SHROOM)
		return "Fumes in the 3x5 around him, and spores, kernels and butter\nin all 8 directions. Sleeps in the day. Needs 2 tiles side by side";   // PvZ 1.5 (v5.97)
	if (theSeedType == SeedType::SEED_CABBAGE_KERNEL)
		return "Throws cabbages and butter in his lane and the lanes beside it.\nNeeds 2 tiles side by side";
	if (theSeedType == SeedType::SEED_KERNEL_CANNON)
		return "Click him and aim 80 kernels and butters.\nNeeds 2 tiles side by side";
	if (theSeedType == SeedType::SEED_KERNEL_NUT)
		return "A Jugger-nut that butters whoever bites him, and leaves\n3x3 butter when he falls. Needs 2 tiles side by side";   // PvZ 1.5 (v5.94)
	if (theSeedType == SeedType::SEED_KERNEL_MAW)
		return "Lobs kernels, swallows crowds, butters the 3x3 in front of him\nand pays every zombie back in butter. Needs 2 tiles side by side";
	if (theSeedType == SeedType::SEED_KERNEL_PEA)
		return "Lobs 12 kernels a shot, faster and faster, and up to 3\nof them are butter. Needs 2 tiles side by side";   // PvZ 1.5 (v5.85)
	if (theSeedType == SeedType::SEED_BUTTER_PUMPKIN)
		return "Click him and aim a buttery cob. Pulls metal off zombies,\nand Jack-in-the-Boxes heal him. Needs 2 tiles side by side";   // PvZ 1.5 (v5.84)
	if (theSeedType == SeedType::SEED_CABBAGE_PUMPKIN)
		return "Throws cabbages in 3 lanes, pulls metal off zombies,\nand Jack-in-the-Boxes heal him. Needs 2 tiles side by side";   // PvZ 1.5 (v5.83)
	if (theSeedType == SeedType::SEED_CABBAGE_CANNON)
		return "Throws cabbages in his lane and the lanes beside it.\nNeeds 2 tiles side by side";
	if (theSeedType == SeedType::SEED_CABBAGE_BARRAGE)
		return "Throws 6 cabbages at a time into 3 lanes, faster and faster.\nNeeds 2 tiles side by side";
	if (theSeedType == SeedType::SEED_CABBAGE_TANK)
		return "A Jugger-nut that throws cabbages back for every 100 damage\nhe takes. Nothing can crush him. Needs 2 tiles side by side";
	if (theSeedType == SeedType::SEED_BROOD_CANNON)
		return "Fumes in the 3x5 around him, and cabbages in all\n8 directions. Sleeps in the day. Needs 2 tiles side by side";
	if (theSeedType == SeedType::SEED_SALAD_CANNON)
		return "Click him and aim 40 kernels, cabbages, melons and butters.\nNeeds 2 tiles side by side";
	if (theSeedType == SeedType::SEED_CABBAGE_MAW)
		return "Swallows a whole crowd, and throws cabbages while he chews.\nNeeds 2 tiles side by side";
	if (theSeedType == SeedType::SEED_CRYO_CANNON)
		return "Click him and aim. Every shot freezes the whole lawn.\nNeeds 2 tiles side by side";
	if (theSeedType == SeedType::SEED_PYRO_CANNON)
		return "Click him and aim. Twice the blast of a Cob Cannon, and\nhe reloads in half the time. Needs 2 tiles side by side";
	if (theSeedType == SeedType::SEED_MELON_CANNON)
		return "Click him and aim: 40 melons fall on a 5x3 area.\nNeeds 2 tiles side by side";   // PvZ 1.5 (v5.42)
	if (theSeedType == SeedType::SEED_MELON_TANK)
		return "A Jugger-nut with a Melon Cannon. Click him and aim.\nNothing can crush him. Needs 2 tiles side by side";
	if (theSeedType == SeedType::SEED_GATLING_CANNON)
		return "Shoots 5 melons at a time, faster and faster.\nNeeds 2 tiles side by side";
	if (theSeedType == SeedType::SEED_CHOMPOMELON)
		return "Swallows a whole crowd, or click him and aim 40 melons.\nNot both at once. Needs 2 tiles side by side";
	if (theSeedType == SeedType::SEED_BROAD_CANNON)
		return "Fumes, spores, and 40 melons where you aim.\nSleeps in the day. Needs 2 tiles side by side";
	if (theSeedType == SeedType::SEED_TANK_MAW)
		return "Shoots 3 stacked peas, swallows zombies that get close,\nthen shoots their heads. Needs 2 tiles side by side";   // PvZ 1.5 (v5.25)
	if (theSeedType == SeedType::SEED_TITAN_CHOMPER)
		return "Swallows a whole crowd at once, even Gargantuars,\nthen digests for a long time. Needs 2 tiles side by side";   // PvZ 1.5 (v5.24)
	if (theSeedType == SeedType::SEED_GATLING_TURRET)
		return "Shoots 3 stacked peas, faster and faster.\nNeeds 2 tiles side by side";
	if (theSeedType == SeedType::SEED_COPPER_REED)
		return "Grabs lightning: hurts zombies and powers up\nLightning Reeds near him. His rust makes zombies sick";   // PvZ 1.5 (v5.11)
	if (theSeedType == SeedType::SEED_VOLT_SHROOM)
		return "Shocks every zombie in the 3x5 around him and\nshares the damage between them. Sleeps in the day";   // PvZ 1.5 (v4.63)
	if (theSeedType == SeedType::SEED_MEGA_MAGNET)
		return "Takes 5 things before he rests: metal, cones, papers,\nghosts, even Imps off Gargantuars. Sleeps in the day";   // PvZ 1.5 (v4.63)
	if (theSeedType == SeedType::SEED_BIRD_FEEDER)
		return "Zombie Crows in the 5x5 around it peck it\nand nothing else. They can't hurt it";   // PvZ 1.5 (v4.62)
	if (theSeedType == SeedType::SEED_BLOOD_ORANGE)
		return "Half a Cherry Bomb, and he flies. Zombies\nthat live through it get fast and strong";   // PvZ 1.5 (v4.60)
	if (theSeedType == SeedType::SEED_BLOOM_O_RANG)
		return "Her boomerangs hit zombies twice. On a slanted\nroof they bounce back and hit her";   // PvZ 1.5 (v4.51)
	if (theSeedType == SeedType::SEED_MEGA_JALAPENO)
		return "Destroys every zombie in his row\nand in his column";   // PvZ 1.5 (v4.48)
	if (theSeedType == SeedType::SEED_ACID_SHROOM)
		return "Zombies in the 3x3 around him take 1.5x\ndamage for 6 seconds. Sleeps in the day";   // PvZ 1.5 (v5.09)
	if (theSeedType == SeedType::SEED_LUME_SHROOM)
		return "Lights up 3 tiles every way for 6 seconds.\nZombies there lose buffs and drop small sun";   // PvZ 1.5 (v4.46)
	if (theSeedType == SeedType::SEED_BONK_CHOY)
		return "Punches the closest zombie really fast,\nin front of him or right behind him";   // PvZ 1.5 (v4.43)
	if (theSeedType == SeedType::SEED_CHARD_GUARD)
		return "His 3 leaves throw close zombies back 3 tiles.\nPlant another on him to bring them back";   // PvZ 1.5 (v4.39)
	if (theSeedType == SeedType::SEED_BEESHOOTER)
		return "Shoots bees both ways, even through bushes.\nFlower plants make the bees stronger";   // PvZ 1.5 (v4.36)
	if (theSeedType == SeedType::SEED_BLOVEPEATER)
		return "Shoots 2 peas. His Blovers take turns\nblowing close zombies back 3 tiles";   // PvZ 1.5 (v4.94)
	if (theSeedType == SeedType::SEED_SEASHOOTER)
		return "A Peashooter that can go on water.\nOn water it shoots 3 peas in a V";   // PvZ 1.5 (v3.57)
	if (theSeedType == SeedType::SEED_MOON_BATH_SHROOM)
		return "A sea Sun-shroom. Its suns get bigger\nforever, and start bigger in the sea";   // PvZ 1.5 (v3.56)
	if (theSeedType == SeedType::SEED_SCYLLA)
		return "Goes on a Lily Pad. Shoots tons of homing\nspores. Feed her Lily Pads and Sea-shrooms";   // PvZ 1.5 (v3.67)
	if (theSeedType == SeedType::SEED_GIGA_CATTAIL)
		return "An Electric Cattail you can feed Lily Pads\nand Sea-shrooms to make stronger";   // PvZ 1.5 (v3.28)
	if (theSeedType == SeedType::SEED_ELECTRIC_CATTAIL)
		return "Goes on a Lily Pad. Its spikes paralyze\nzombies, and it fires spike missiles";   // PvZ 1.5 (v3.24)
	if (theSeedType == SeedType::SEED_LEAF_MASK)
		return "Plant it on a Scaredy-shroom and\nit is never scared again";   // PvZ 1.5 (v3.21)
	if (theSeedType == SeedType::SEED_WATER_POT)
		return "A Flower Pot full of water. Sea plants\ngo in it on land or the roof";   // PvZ 1.5 (v3.15)
	if (theSeedType == SeedType::SEED_EARTH_PAD)
		return "A Lily Pad made of earth. Goes on land, water\nor roof and holds any plant but sea plants";   // PvZ 1.5 (v3.10)
	if (theSeedType == SeedType::SEED_SKY_POT)
		return "A Flower Pot with wings. Goes anywhere:\nopen sky, water or roof";
	if (const char* aPrimalTip = Primal_ToolTip(theSeedType))
		return aPrimalTip;   // PvZ 1.5
	if (theSeedType == SeedType::SEED_MEGA_THREEPEATER)
		return "Knockback peas on top, snow peas in the\nmiddle and fire peas on the bottom";
	if (theSeedType == SeedType::SEED_MEGA_DOOM)
		return "Grows, then blows up and leaves lava.\nShrinks back and does it again";
	if (Family_IsMint(theSeedType))
		return std::string("Boosts its whole family for 20 seconds");

	const PlantDefinition& aPlantDef = GetPlantDefinition(theSeedType);
	std::string aToolTip = std::format("[{}_TOOLTIP]", aPlantDef.mPlantName);
	return std::string(PvzpStringTranslate(aToolTip));
}

int Plant::GetRefreshTime(SeedType theSeedType, SeedType theImitaterType)
{
	if (Challenge::IsZombieSeedType(theSeedType))
	{
		return 0;
	}

	if (theSeedType == SeedType::SEED_IMITATER && theImitaterType != SeedType::SEED_NONE)
	{
		const PlantDefinition& aPlantDef = GetPlantDefinition(theImitaterType);
		return aPlantDef.mRefreshTime;
	}
	else
	{
		const PlantDefinition& aPlantDef = GetPlantDefinition(theSeedType);
		return aPlantDef.mRefreshTime;
	}
}

bool Plant::IsNocturnal(SeedType theSeedtype)
{
	return
		theSeedtype == SeedType::SEED_PUFFSHROOM ||
		theSeedtype == SeedType::SEED_SEASHROOM ||
		theSeedtype == SeedType::SEED_SUNSHROOM ||
		theSeedtype == SeedType::SEED_FUMESHROOM ||
		theSeedtype == SeedType::SEED_HYPNOSHROOM ||
		theSeedtype == SeedType::SEED_DOOMSHROOM ||
		theSeedtype == SeedType::SEED_MEGA_DOOM ||   // PvZ 1.5
		theSeedtype == SeedType::SEED_LUME_SHROOM ||   // PvZ 1.5 (v4.46)
		theSeedtype == SeedType::SEED_ACID_SHROOM ||   // PvZ 1.5 (v5.09)
		theSeedtype == SeedType::SEED_GOO_SHROOM ||   // PvZ 1.5 (v5.32)
		theSeedtype == SeedType::SEED_BROOD_SHROOM ||   // PvZ 1.5 (v5.34)
		theSeedtype == SeedType::SEED_JUGGERBOARD ||   // PvZ 1.5 (v5.39)
		theSeedtype == SeedType::SEED_FORCE_SHROOM || theSeedtype == SeedType::SEED_ANGLER_SHROOM ||   // PvZ 1.5 (v5.40)
		theSeedtype == SeedType::SEED_BROAD_CANNON || theSeedtype == SeedType::SEED_BROODKIN || theSeedtype == SeedType::SEED_BROOD_CANNON || theSeedtype == SeedType::SEED_BRUTTER_SHROOM ||   // PvZ 1.5 (v5.42, v5.58, v5.83, v5.97)
		theSeedtype == SeedType::SEED_STAR_SHROOM ||   // PvZ 1.5 (v4.90, Bubba)
		theSeedtype == SeedType::SEED_PULT_SHROOM ||   // PvZ 1.5 (v4.55)
		theSeedtype == SeedType::SEED_MORTAR_SHROOM ||   // PvZ 1.5 (v4.56)
		theSeedtype == SeedType::SEED_UNROOTED_SHROOM ||   // PvZ 1.5 (v4.65)
		theSeedtype == SeedType::SEED_VOLT_SHROOM ||   // PvZ 1.5 (v4.63)
		theSeedtype == SeedType::SEED_MEGA_MAGNET ||
		theSeedtype == SeedType::SEED_LUNAR_SHROOM ||   // PvZ 1.5 (v4.07, Bubba): sleeps in the day; a Coffee Bean or Holy Vine wakes her
		theSeedtype == SeedType::SEED_ICESHROOM ||
		theSeedtype == SeedType::SEED_MAGNETSHROOM ||
		theSeedtype == SeedType::SEED_SCAREDYSHROOM ||
		theSeedtype == SeedType::SEED_GLOOMSHROOM;
}

bool Plant::SleepsByDay() const
{
	return IsNocturnal(mSeedType) || StarShroom_Is(this) || BroodShroom_Shoots(this) || ShroomTitans_Is(this);
}

bool Plant::IsFungus(SeedType theSeedtype)
{
	return
		theSeedtype == SeedType::SEED_SPORE_SHOOTER ||   // PvZ 1.5 (v4.77)
		theSeedtype == SeedType::SEED_ACID_SHROOM ||   // PvZ 1.5 (v5.09)
		theSeedtype == SeedType::SEED_GOO_SHROOM ||   // PvZ 1.5 (v5.32)
		theSeedtype == SeedType::SEED_BROOD_SHROOM ||   // PvZ 1.5 (v5.34)
		theSeedtype == SeedType::SEED_JUGGERBOARD ||   // PvZ 1.5 (v5.39)
		theSeedtype == SeedType::SEED_FORCE_SHROOM || theSeedtype == SeedType::SEED_ANGLER_SHROOM ||   // PvZ 1.5 (v5.40)
		theSeedtype == SeedType::SEED_BROAD_CANNON || theSeedtype == SeedType::SEED_BROODKIN || theSeedtype == SeedType::SEED_BROOD_CANNON || theSeedtype == SeedType::SEED_BRUTTER_SHROOM ||   // PvZ 1.5 (v5.42, v5.58, v5.83, v5.97)
		theSeedtype == SeedType::SEED_COCOON_SHROOM ||
		theSeedtype == SeedType::SEED_STAR_SHROOM ||   // PvZ 1.5 (v4.87)
		theSeedtype == SeedType::SEED_PULT_SHROOM ||   // PvZ 1.5 (v4.55)
		theSeedtype == SeedType::SEED_MORTAR_SHROOM ||   // PvZ 1.5 (v4.56)
		theSeedtype == SeedType::SEED_UNROOTED_SHROOM ||   // PvZ 1.5 (v4.65)
		theSeedtype == SeedType::SEED_VOLT_SHROOM ||   // PvZ 1.5 (v4.63)
		theSeedtype == SeedType::SEED_MEGA_MAGNET ||
		theSeedtype == SeedType::SEED_PUFFSHROOM ||
		theSeedtype == SeedType::SEED_SUNSHROOM ||
		theSeedtype == SeedType::SEED_FUMESHROOM ||
		theSeedtype == SeedType::SEED_HYPNOSHROOM ||
		theSeedtype == SeedType::SEED_SCAREDYSHROOM ||
		theSeedtype == SeedType::SEED_ICESHROOM ||
		theSeedtype == SeedType::SEED_DOOMSHROOM ||
		theSeedtype == SeedType::SEED_MEGA_DOOM ||   // PvZ 1.5
		theSeedtype == SeedType::SEED_SEASHROOM ||
		theSeedtype == SeedType::SEED_MAGNETSHROOM ||
		theSeedtype == SeedType::SEED_GLOOMSHROOM;
}

bool Plant::IsAquatic(SeedType theSeedType)
{
	return
		theSeedType == SeedType::SEED_LILYPAD ||
		theSeedType == SeedType::SEED_TANGLEKELP ||
		theSeedType == SeedType::SEED_SEASHROOM ||
		theSeedType == SeedType::SEED_CATTAIL ||
		theSeedType == SeedType::SEED_MOON_BATH_SHROOM;   // PvZ 1.5 (v3.56): planted on water like a Sea-shroom
}

bool Plant::IsFlying(SeedType theSeedtype)
{
	return theSeedtype == SeedType::SEED_INSTANT_COFFEE || theSeedtype == SeedType::SEED_LEAF_MASK || theSeedtype == SeedType::SEED_CHRONO_ORB || theSeedtype == SeedType::SEED_JACK_BOX ||   // v4.21, v4.30   // PvZ 1.5 (v3.21): the Leaf Mask goes on like one
		theSeedtype == SeedType::SEED_PEA_VINE || theSeedtype == SeedType::SEED_HOLY_VINE;   // PvZ 1.5 (v4.06): the vines go on a plant
}

bool Plant::IsUpgrade(SeedType theSeedtype)
{
	return
		theSeedtype == SeedType::SEED_GATLINGPEA ||
		theSeedtype == SeedType::SEED_WINTERMELON ||
		theSeedtype == SeedType::SEED_TWINSUNFLOWER ||
		theSeedtype == SeedType::SEED_SPIKEROCK ||
		theSeedtype == SeedType::SEED_COBCANNON ||
		theSeedtype == SeedType::SEED_GOLD_MAGNET ||
		theSeedtype == SeedType::SEED_GLOOMSHROOM ||
		theSeedtype == SeedType::SEED_CATTAIL ||
		theSeedtype == SeedType::SEED_COLDSLAW_PULT ||
		theSeedtype == SeedType::SEED_MACADAMIA;
}

Rect Plant::GetPlantRect()
{
	Rect aRect;
	if (mSeedType == SeedType::SEED_TALLNUT)
	{
		aRect = Rect(mX + 10, mY, mWidth, mHeight);
	}
	else if (mSeedType == SeedType::SEED_PUMPKINSHELL)
	{
		aRect = Rect(mX, mY, mWidth - 20, mHeight);
	}
	else if (mSeedType == SeedType::SEED_COBCANNON)
	{
		aRect = Rect(mX, mY, 140, 80);
	}
	else
	{
		aRect = Rect(mX + 10, mY, mWidth - 20, mHeight);
	}

	return aRect;
}

Rect Plant::GetPlantAttackRect(PlantWeapon thePlantWeapon)
{
	Rect aRect = GetPlantAttackRectBase(thePlantWeapon);
	if (mSandboxBackward)
	{
		// Cheats sandbox: mirror the attack area around the plant
		aRect.mX = 2 * mX + (GatlingTurret_HasGun(this) || TitanChomper_Bites(this) || CabbageCannon_Lobs(this) ? 160 : 80) - (aRect.mX + aRect.mWidth);   // (v5.21: the turret is 2 tiles wide)
	}
	return aRect;
}

Rect Plant::GetPlantAttackRectBase(PlantWeapon thePlantWeapon)
{
	Rect aRect;
	if (mApp->IsWallnutBowlingLevel() || mSandboxBowling)
	{
		aRect = Rect(mX, mY, mWidth - 20, mHeight);
	}
	else if (thePlantWeapon == PlantWeapon::WEAPON_SECONDARY && (mSeedType == SeedType::SEED_SPLITPEA || Primal_Is(this, SeedType::SEED_BEESHOOTER)))   // (PvZ 1.5 v4.36)
	{
		aRect = Rect(0, mY, mX + 16, mHeight);
	}
	else if (PultShroom_Is(this))
	{
		aRect = Rect(mX + 60, mY, PULT_SHROOM_RANGE, mHeight);   // PvZ 1.5 (v4.55): a medium range
	}
	else if (UnrootedShroom_Is(this))
	{
		aRect = Rect(mX + 60, mY, LawnRight(), mHeight);   // PvZ 1.5 (v4.65, Bubba): his whole lane
	}
	else if (TitanChomper_Is(this) || Chompizilla_Is(this) || Chompomelon_Is(this) || ChompOLantern_Is(this) || ((TankMaw_KeepsHeads(this) || CabbageMaw_Is(this) || KernelMaw_Is(this)) && thePlantWeapon == PlantWeapon::WEAPON_SECONDARY))
	{
		aRect = Rect(mX + 160, mY, 40, mHeight);   // PvZ 1.5 (v5.24): a Chomper's reach, past his second tile
	}
	else if (MortarShroom_Is(this))
	{
		aRect = Rect(mX + 40 + MORTAR_BLIND_RANGE, mY, LawnRight(), mHeight);   // PvZ 1.5 (v4.56): everything but the 1.5 tiles by him
	}
	else switch (mSeedType)
	{
	case SeedType::SEED_LEFTPEATER:     aRect = Rect(0,             mY,             mX,                 mHeight);               break;
	case SeedType::SEED_SQUASH:         aRect = Rect(mX + 20,       mY,             mWidth - 35,        mHeight);               break;
	case SeedType::SEED_CHOMPER:        aRect = Rect(mX + 80,       mY,             40,                 mHeight);               break;
	case SeedType::SEED_SPIKEWEED:
	case SeedType::SEED_SPIKEROCK:      aRect = Rect(mX + 20,       mY,             mWidth - 50,        mHeight);               break;
	case SeedType::SEED_POTATOMINE:     aRect = Rect(mX,            mY,             mWidth - 25,        mHeight);               break;
	case SeedType::SEED_TORCHWOOD:      aRect = Rect(mX + 50,       mY,             30,                 mHeight);               break;
	case SeedType::SEED_PUFFSHROOM:
	case SeedType::SEED_SEASHROOM:      aRect = Rect(mX + 60,       mY,             230,                mHeight);               break;
	case SeedType::SEED_FUMESHROOM:     aRect = Rect(mX + 60,       mY,             LongLawn_FumeRange(340),                mHeight);               break;
	case SeedType::SEED_GLOOMSHROOM:    aRect = Rect(mX - 80,       mY - 80,        240,                240);                   break;
	case SeedType::SEED_TANGLEKELP:     aRect = Rect(mX,            mY,             mWidth,             mHeight);               break;
	case SeedType::SEED_CATTAIL:        aRect = Rect(-LawnRight(),  -LawnBottom(),  LawnRight() * 2,    LawnBottom() * 2);      break;
	case SeedType::SEED_CABBAGEPULT:
	case SeedType::SEED_KERNELPULT:
	case SeedType::SEED_MELONPULT:
	case SeedType::SEED_WINTERMELON:    aRect = Rect(mX + 60,       mY,             LongLawn_LobRange(mSeedType) ? LongLawn_LobRange(mSeedType) : LawnRight(), mHeight);   break;   // PvZ 1.5 (v4.69)
	default:                            aRect = Rect(mX + 60,       mY,             LawnRight(),        mHeight);               break;
	}

	return aRect;
}

void Plant::PreloadPlantResources(SeedType theSeedType)
{
	const PlantDefinition& aPlantDef = GetPlantDefinition(theSeedType);
	if (aPlantDef.mReanimationType != ReanimationType::REANIM_NONE)
	{
		ReanimatorEnsureDefinitionLoaded(aPlantDef.mReanimationType, true);
	}

	if (theSeedType == SeedType::SEED_CHERRYBOMB || theSeedType == SeedType::SEED_BLOOD_ORANGE)   // PvZ 1.5 (v4.60)
	{
		ReanimatorEnsureDefinitionLoaded(ReanimationType::REANIM_ZOMBIE_CHARRED, true);
	}
	else if (theSeedType == SeedType::SEED_JALAPENO || theSeedType == SeedType::SEED_MEGA_JALAPENO)   // PvZ 1.5 (v4.48)
	{
		ReanimatorEnsureDefinitionLoaded(ReanimationType::REANIM_JALAPENO_FIRE, true);
	}
	else if (theSeedType == SeedType::SEED_TORCHWOOD)
	{
		ReanimatorEnsureDefinitionLoaded(ReanimationType::REANIM_FIRE_PEA, true);
		ReanimatorEnsureDefinitionLoaded(ReanimationType::REANIM_JALAPENO_FIRE, true);
	}
	else if (Plant::IsNocturnal(theSeedType))
	{
		ReanimatorEnsureDefinitionLoaded(ReanimationType::REANIM_SLEEPING, true);
	}
}

void Plant::PlayIdleAnim(float theRate)
{
	Reanimation* aBodyReanim = mApp->ReanimationTryToGet(mBodyReanimID);
	if (aBodyReanim)
	{
		PlayBodyReanim("anim_idle", ReanimLoopType::REANIM_LOOP, 20, theRate);
		if (mApp->IsIZombieLevel())
		{
			aBodyReanim->mAnimRate = 0.0f;
		}
	}
}
