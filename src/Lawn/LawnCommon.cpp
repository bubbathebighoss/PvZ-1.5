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

#include <time.h>
#include <format>
#include <memory>
#include "Board.h"
#include "Plant.h"
#include "../LawnApp.h"
#include "LawnCommon.h"
#include "Cheats.h"   // PvZ 1.5 (v2.71): Blizzard survival save files
#include "Zombotany3.h"
#include "Paintbrush.h"   // PvZ 1.5 (v3.85)
#include "ZombotanyDeluxe.h"   // PvZ 1.5 (v3.32)   // PvZ 1.5 (v2.76)
#include "DeepSea.h"   // PvZ 1.5 (v3.76)
#include "ZombieLab.h"   // PvZ 1.5 (v3.94)
#include "Gods.h"   // PvZ 1.5 (v4.01)
#include "Purgatory.h"   // PvZ 1.5 (v4.17)
#include "PuzzleWorlds.h"   // PvZ 1.5 (v2.79)
#include "IZombieDeluxe.h"
#include "SurvivalDeluxe.h"   // PvZ 1.5 (v3.03)
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "FileSystem.h"
#include "graphics/Font.h"
#include "widget/Dialog.h"
#include "misc/SexyMatrix.h"
#include "widget/Checkbox.h"
#include "graphics/Graphics.h"

static constexpr EditWidgetColorScheme gLawnEditWidgetColors{
	.mBkg = Color(0, 0, 0, 0),
	.mOutline = Color(0, 0, 0, 0),
	.mText = Color(240, 240, 255, 255),
	.mHilite = Color(255, 255, 255, 255),
	.mHiliteText = Color(0, 0, 0, 255),
};

// returns whether [theNumber - theRange, theNumber + theRange] contains a multiple of theMod
bool ModInRange(int theNumber, int theMod, int theRange)
{
	theRange = abs(theRange);
	for (int i = theNumber - theRange; i <= theNumber + theRange; i++)
		if (i % theMod == 0) return true;
	return false;
}

// returns whether (x1, y1) is within (theRangeX, theRangeY) of (x2, y2)
bool GridInRange(int x1, int y1, int x2, int y2, int theRangeX, int theRangeY)
{
	return x1 >= x2 - theRangeX && x1 <= x2 + theRangeX && y1 >= y2 - theRangeY && y1 <= y2 + theRangeY;
}

void TileImageHorizontally(Graphics* g, Image* theImage, int theX, int theY, int theWidth)
{
	while (theWidth > 0)
	{
		int aImageWidth = std::min(theWidth, theImage->GetWidth());
		g->DrawImage(theImage, theX, theY, Rect(0, 0, aImageWidth, theImage->GetHeight()));
		theX += aImageWidth;
		theWidth -= aImageWidth;
	}
}

void TileImageVertically(Graphics* g, Image* theImage, int theX, int theY, int theHeight)
{
	while (theHeight > 0)
	{
		int aImageHeight = std::min(theHeight, theImage->GetHeight());
		g->DrawImage(theImage, theX, theY, Rect(0, 0, theImage->GetWidth(), aImageHeight));
		theY += aImageHeight;
		theHeight -= aImageHeight;
	}
}

LawnEditWidget::LawnEditWidget(int theId, EditListener* theListener, Dialog* theDialog) : EditWidget(theId, theListener)
{
	mDialog = theDialog;
	mAutoCapFirstLetter = true;
}

LawnEditWidget::~LawnEditWidget()
{
}

void LawnEditWidget::KeyDown(KeyCode theKey)
{
	EditWidget::KeyDown(theKey);
	if (theKey == KeyCode::KEYCODE_ESCAPE)
		mDialog->KeyDown(KeyCode::KEYCODE_ESCAPE);
}

// Uppercase ASCII letters in place; locale-independent, safe on UTF-8 bytes.
static bool AutoCapChar(char& theChar)
{
	if (theChar >= 'a' && theChar <= 'z')
	{
		theChar = theChar - 'a' + 'A';
		return true;
	}

	return theChar >= 'A' && theChar <= 'Z';
}

void LawnEditWidget::KeyChar(char theChar)
{
	if (mAutoCapFirstLetter && AutoCapChar(theChar))
		mAutoCapFirstLetter = false;

	EditWidget::KeyChar(theChar);
}

void LawnEditWidget::KeyText(std::string_view theText)
{
	if (!mAutoCapFirstLetter)
	{
		EditWidget::KeyText(theText);
		return;
	}

	std::string aText(theText);
	for (char& aCh : aText)
	{
		if (AutoCapChar(aCh))
		{
			mAutoCapFirstLetter = false;
			break;
		}
	}

	EditWidget::KeyText(aText);
}

std::unique_ptr<LawnEditWidget> CreateEditWidget(int theId, EditListener* theListener, Dialog* theDialog)
{
	auto aEditWidget = std::make_unique<LawnEditWidget>(theId, theListener, theDialog);
	aEditWidget->SetFont(Sexy::FONT_BRIANNETOD16);
	aEditWidget->SetColors(gLawnEditWidgetColors);
	aEditWidget->mBlinkDelay = 14;

	return aEditWidget;
}

void DrawEditBox(Graphics* g, EditWidget* theWidget)
{
	Rect aDest(theWidget->mX - 8, theWidget->mY - 4, theWidget->mWidth + 16, theWidget->mHeight + 8);
	g->DrawImageBox(aDest, IMAGE_EDITBOX);
}

std::unique_ptr<Checkbox> MakeNewCheckbox(int theId, CheckboxListener* theListener, bool theDefault)
{
	auto aCheckbox = std::make_unique<Checkbox>(Sexy::IMAGE_OPTIONS_CHECKBOX0, Sexy::IMAGE_OPTIONS_CHECKBOX1, theId, theListener);
	aCheckbox->mChecked = theDefault;
	aCheckbox->mHasAlpha = true;
	aCheckbox->mHasTransparencies = true;

	return aCheckbox;
}

// PvZ 1.5 (v2.71): Blizzard Survival / Endless save to their own file, so they don't continue (or wipe) the Roof survival game
static const char* BlizzardSaveTag(GameMode theGameMode)
{
	if ((theGameMode == GameMode::GAMEMODE_CHALLENGE_LAST_STAND && Cheats_LastStandEndless()) ||
		(theGameMode == GameMode::GAMEMODE_CHALLENGE_FINAL_BOSS && Cheats_ZombossEndless()))
		return "_endless";   // v2.73: Last Stand Endless / Zomboss Endless
	if (theGameMode == GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS_2 && Zombotany3_Active())
		return "_zt3";   // v2.76: Zombotany 3
	if (*Paintbrush_SaveTag())
		return Paintbrush_SaveTag();   // v3.85: Magic Paintbrush
	if (ZombotanyDeluxe_Active())
		return ZombotanyDeluxe_SaveTag();   // v3.32: Zombotany Deluxe (v3.39: one save per map)
	if (theGameMode == GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_1 && Purgatory_Active())
		return "_zlpurgatory"; // v4.17: Zombie Purgatory
	if (theGameMode == GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_1 && Gods_Active())
		return "_zlgods";      // v4.01: The Gods
	if (theGameMode == GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_1 && ZombieLab_Endless())
		return "_zlendless";   // v3.94: Zombie Lab Endless
	if (theGameMode == GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_4 && DeepSea_DarkEndless())
		return "_ddsendless";   // v3.76: Deep Dark Sea Endless
	if (*PuzzleWorlds_SaveTag())
		return PuzzleWorlds_SaveTag();   // v2.79: a puzzle on another world
	if (*IZDeluxe_SaveTag())
		return IZDeluxe_SaveTag();       // v2.93: I, Zombie Endless Deluxe
	if (theGameMode == GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_3 && *SurvivalDeluxe_SaveTag())
		return SurvivalDeluxe_SaveTag(); // v3.03: Survival Endless Deluxe
	if (theGameMode == GameMode::GAMEMODE_CHALLENGE_LAST_STAND && Cheats_LastStandBoard() > 0)
	{
		static const char* kTags[] = { "", "_lsday", "_lsnight", "_lsfog", "_lsroof", "_lsblizzard" };   // v2.75
		return kTags[Cheats_LastStandBoard()];
	}
	return Cheats_BlizzardSurvival() && (theGameMode == GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_5 ||
		theGameMode == GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_5) ? "_blizzard" : "";
}

std::string GetSavedGameName(GameMode theGameMode, int theProfileId)
{
	if (*BlizzardSaveTag(theGameMode))
		return GetAppDataPath(std::format("userdata/game{}_{}{}.v4", theProfileId, static_cast<int>(theGameMode), BlizzardSaveTag(theGameMode)));
	return GetAppDataPath(std::format("userdata/game{}_{}.v4", theProfileId, static_cast<int>(theGameMode)));
}

std::string GetLegacySavedGameName(GameMode theGameMode, int theProfileId)
{
	if (*BlizzardSaveTag(theGameMode))
		return GetAppDataPath(std::format("userdata/game{}_{}{}.dat", theProfileId, static_cast<int>(theGameMode), BlizzardSaveTag(theGameMode)));
	return GetAppDataPath(std::format("userdata/game{}_{}.dat", theProfileId, static_cast<int>(theGameMode)));
}

int GetCurrentDaysSince2000(time_t theTime)
{
	tm aNowTM = gLawnApp->GetLocalTime(theTime);

	int dy = aNowTM.tm_year - 100;
	return dy * 365 + (dy - 1) / 400 - (dy - 1) / 100 + (dy - 1) / 4 + aNowTM.tm_yday + 1;
}
