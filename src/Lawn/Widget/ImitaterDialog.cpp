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
#include <memory>

#include "../Plant.h"
#include "GameButton.h"
#include "../SeedPacket.h"
#include "../../LawnApp.h"
#include "ImitaterDialog.h"
#include "SeedChooserScreen.h"
#include "../ToolTipWidget.h"
#include "../../GameConstants.h"
#include "widget/WidgetManager.h"
#include "graphics/Graphics.h"
#include "../Families.h"   // PvZ 1.5 (v2.74): mints
#include "../../Resources.h"
#include "../../PvzpLib/PvzpCommon.h"
#include "../../PvzpLib/PvzpFoley.h"
#include <vector>

constexpr const int IMITATER_DIALOG_WIDTH = 500;
constexpr const int IMITATER_DIALOG_HEIGHT = 600;

ImitaterDialog::ImitaterDialog() :
	LawnDialog(gLawnApp, Dialogs::DIALOG_IMITATER, true, "[CHOOSE_SEED_TO_COPY]", "", "[DIALOG_BUTTON_OK]", Dialog::BUTTONS_YES_NO)
{
	CalcSize(IMITATER_DIALOG_WIDTH - mWidth, IMITATER_DIALOG_HEIGHT - mHeight);
	mToolTip = std::make_unique<ToolTipWidget>();
	mClip = false;
	mToolTipSeed = SeedType::SEED_NONE;
	mLawnYesButton->mBtnNoDraw = true;
	mLawnYesButton->mMouseVisible = false;
	mLawnNoButton->mBtnNoDraw = true;
	mLawnNoButton->mMouseVisible = false;
}

ImitaterDialog::~ImitaterDialog() = default;

// PvZ 1.5 (v2.74): a second page with the new plants (page 2 of the seed chooser), except the Power Mints and the
// upgrades (Iceberg Lettuce, Macadamia), which need a plant under them. Picked with PAGE 1 / PAGE 2 under the packets.
static int gImitaterPage = 0;
static std::vector<SeedType> ImitaterPageSeeds(LawnApp* theApp, int thePage)
{
	std::vector<SeedType> aSeeds;
	if (thePage == 0)
	{
		for (int i = 0; i < SeedType::SEED_GATLINGPEA; i++)
			aSeeds.push_back(static_cast<SeedType>(i));
		return aSeeds;
	}
	for (int i = SeedType::SEED_ICEBERG_LETTUCE; i <= SeedType::SEED_SCYLLA; i++)
	{
		SeedType aSeed = static_cast<SeedType>(i);
		if (!Family_IsMint(aSeed) && !Plant::IsUpgrade(aSeed) && theApp->HasSeedType(aSeed))
			aSeeds.push_back(aSeed);
	}
	if (theApp->HasSeedType(SeedType::SEED_BEESHOOTER))
		aSeeds.push_back(SeedType::SEED_BEESHOOTER);   // PvZ 1.5 (v4.36)
	if (theApp->HasSeedType(SeedType::SEED_CHARD_GUARD))
		aSeeds.push_back(SeedType::SEED_CHARD_GUARD);   // PvZ 1.5 (v4.39)
	if (theApp->HasSeedType(SeedType::SEED_BONK_CHOY))
		aSeeds.push_back(SeedType::SEED_BONK_CHOY);   // PvZ 1.5 (v4.43)
	if (theApp->HasSeedType(SeedType::SEED_LUME_SHROOM))
		aSeeds.push_back(SeedType::SEED_LUME_SHROOM);   // PvZ 1.5 (v4.46)
	if (theApp->HasSeedType(SeedType::SEED_MEGA_JALAPENO))
		aSeeds.push_back(SeedType::SEED_MEGA_JALAPENO);   // PvZ 1.5 (v4.48)
	if (theApp->HasSeedType(SeedType::SEED_BLOOM_O_RANG))
		aSeeds.push_back(SeedType::SEED_BLOOM_O_RANG);    // PvZ 1.5 (v4.51)
	if (theApp->HasSeedType(SeedType::SEED_PULT_SHROOM))
		aSeeds.push_back(SeedType::SEED_PULT_SHROOM);     // PvZ 1.5 (v4.55)
	if (theApp->HasSeedType(SeedType::SEED_MORTAR_SHROOM))
		aSeeds.push_back(SeedType::SEED_MORTAR_SHROOM);   // PvZ 1.5 (v4.56)
	if (theApp->HasSeedType(SeedType::SEED_BLOOD_ORANGE))
		aSeeds.push_back(SeedType::SEED_BLOOD_ORANGE);    // PvZ 1.5 (v4.60)
	if (theApp->HasSeedType(SeedType::SEED_LIGHTNING_REED))
		aSeeds.push_back(SeedType::SEED_LIGHTNING_REED);  // PvZ 1.5 (v4.62)
	if (theApp->HasSeedType(SeedType::SEED_BIRD_FEEDER))
		aSeeds.push_back(SeedType::SEED_BIRD_FEEDER);     // PvZ 1.5 (v4.62)
	if (theApp->HasSeedType(SeedType::SEED_VOLT_SHROOM))
		aSeeds.push_back(SeedType::SEED_VOLT_SHROOM);     // PvZ 1.5 (v4.63)
	if (theApp->HasSeedType(SeedType::SEED_MEGA_MAGNET))
		aSeeds.push_back(SeedType::SEED_MEGA_MAGNET);     // PvZ 1.5 (v4.63)
	if (theApp->HasSeedType(SeedType::SEED_UNROOTED_SHROOM))
		aSeeds.push_back(SeedType::SEED_UNROOTED_SHROOM); // PvZ 1.5 (v4.65)
	if (theApp->HasSeedType(SeedType::SEED_ZAPTAIL))
		aSeeds.push_back(SeedType::SEED_ZAPTAIL);         // PvZ 1.5 (v4.65)
	if (theApp->HasSeedType(SeedType::SEED_BOWLING_BULB))
		aSeeds.push_back(SeedType::SEED_BOWLING_BULB);    // PvZ 1.5 (v4.66)
	if (theApp->HasSeedType(SeedType::SEED_MEGA_BOWLING_BULB))
		aSeeds.push_back(SeedType::SEED_MEGA_BOWLING_BULB); // PvZ 1.5 (v4.68)
	return aSeeds;
}
static Rect ImitaterPageTab(int theDialogWidth, int i)
{
	return Rect(theDialogWidth / 2 - 110 + i * 120, 112 + 5 * (SEED_PACKET_HEIGHT + 1) + 4, 100, 26);
}
static bool ImitaterHasPage2(LawnApp* theApp) { return !ImitaterPageSeeds(theApp, 1).empty(); }

SeedType ImitaterDialog::SeedHitTest(int x, int y)
{
	if (!ImitaterHasPage2(mApp))
		gImitaterPage = 0;
	std::vector<SeedType> aSeeds = ImitaterPageSeeds(mApp, gImitaterPage);
	for (int i = 0; i < static_cast<int>(aSeeds.size()); i++)
	{
		SeedType aSeedType = aSeeds[i];
		if (mApp->HasSeedType(aSeedType))
		{
			int aSeedX, aSeedY;
			GetSeedPosition(gImitaterPage == 0 ? aSeedType : i, aSeedX, aSeedY);
			if (Rect(aSeedX, aSeedY, SEED_PACKET_WIDTH, SEED_PACKET_HEIGHT).Contains(x, y))
			{
				return aSeedType;
			}
		}
	}
	return SeedType::SEED_NONE;
}

void ImitaterDialog::UpdateCursor()
{
	SeedType aSeedType = SeedHitTest(mApp->mWidgetManager->mLastMouseX - mX, mApp->mWidgetManager->mLastMouseY - mY);
	if (aSeedType != SeedType::SEED_NONE && !mApp->mSeedChooserScreen->SeedNotAllowedToPick(aSeedType))
	{
		mApp->SetCursor(CURSOR_HAND);
	}
	else
	{
		mApp->SetCursor(CURSOR_POINTER);
	}
}

void ImitaterDialog::Update()
{
	LawnDialog::Update();
	ShowToolTip();
	UpdateCursor();
}

void ImitaterDialog::GetSeedPosition(int theIndex, int& x, int& y)
{
	x = (theIndex % 8) * (SEED_PACKET_WIDTH + 1) + mWidth / 2 - 210;
	y = (theIndex / 8) * (SEED_PACKET_HEIGHT + 1) + 112;
}

void ImitaterDialog::Draw(Graphics* g)
{
	LawnDialog::Draw(g);
	g->SetLinearBlend(true);
	if (!ImitaterHasPage2(mApp))
		gImitaterPage = 0;
	else
	{
		int aMouseX = mApp->mWidgetManager->mLastMouseX - mX, aMouseY = mApp->mWidgetManager->mLastMouseY - mY;
		for (int t = 0; t < 2; t++)
		{
			Rect aTab = ImitaterPageTab(mWidth, t);
			bool aOn = gImitaterPage == t;
			PvzpDrawString(g, t == 0 ? "PAGE 1" : "PAGE 2", aTab.mX + aTab.mWidth / 2, aTab.mY + 20, Sexy::FONT_BRIANNETOD16,
				aOn ? Color(64, 64, 64) : aTab.Contains(aMouseX, aMouseY) ? Color(220, 220, 0) : Color(255, 240, 0), DS_ALIGN_CENTER);
		}
	}
	std::vector<SeedType> aSeeds = ImitaterPageSeeds(mApp, gImitaterPage);
	for (int i = 0; i < static_cast<int>(aSeeds.size()); i++)
	{
		SeedType aSeedType = aSeeds[i];
		if (mApp->HasSeedType(aSeedType))
		{
			int aSeedX, aSeedY;
			GetSeedPosition(gImitaterPage == 0 ? aSeedType : i, aSeedX, aSeedY);
			bool aGrayed = mApp->mSeedChooserScreen->SeedNotAllowedToPick(aSeedType) || mApp->mSeedChooserScreen->SeedNotRecommendedToPick(aSeedType);
			DrawSeedPacket(g, aSeedX, aSeedY, SeedType::SEED_IMITATER, aSeedType, 0, aGrayed ? 115 : 255, true, false);
		}
	}
	mToolTip->Draw(g);
}

void ImitaterDialog::ShowToolTip()
{
	if (!mApp->mWidgetManager->mMouseIn || !mApp->mActive)
	{
		RemoveToolTip();
		return;
	}

	SeedType aSeedType = SeedHitTest(mApp->mWidgetManager->mLastMouseX - mX, mApp->mWidgetManager->mLastMouseY - mY);
	if (aSeedType == SeedType::SEED_NONE)
	{
		RemoveToolTip();
	}
	else if (aSeedType != mToolTipSeed)
	{
		RemoveToolTip();
		uint32_t aRecFlags = mApp->mSeedChooserScreen->SeedNotRecommendedToPick(aSeedType);
		if (mApp->mSeedChooserScreen->SeedNotAllowedToPick(aSeedType))
		{
			mToolTip->SetWarningText("[NOT_ALLOWED_ON_THIS_LEVEL]");
		}
		else if (aRecFlags)
		{
			if (TestBit(aRecFlags, NotRecommend::NOT_RECOMMENDED_NOCTURNAL))
			{
				mToolTip->SetWarningText("[NOCTURNAL_WARNING]");
			}
			else
			{
				mToolTip->SetWarningText("[NOT_RECOMMENDED_FOR_LEVEL]");
			}
		}
		else
		{
			mToolTip->SetWarningText("");
		}
		mToolTip->SetTitle(Plant::GetNameString(SeedType::SEED_IMITATER, aSeedType));
		mToolTip->SetLabel(Plant::GetToolTip(aSeedType));

		int aSeedX, aSeedY;
		std::vector<SeedType> aSeeds = ImitaterPageSeeds(mApp, gImitaterPage);
		int aIndex = aSeedType;
		for (int i = 0; i < static_cast<int>(aSeeds.size()); i++)
			if (aSeeds[i] == aSeedType && gImitaterPage != 0)
				aIndex = i;
		GetSeedPosition(aIndex, aSeedX, aSeedY);
		mToolTip->mX = (SEED_PACKET_WIDTH - mToolTip->mWidth) / 2 + aSeedX;
		mToolTip->mY = SEED_PACKET_HEIGHT + aSeedY;
		mToolTip->mVisible = true;
		mToolTipSeed = aSeedType;
	}
}

void ImitaterDialog::RemoveToolTip()
{
	mToolTip->mVisible = false;
	mToolTipSeed = SeedType::SEED_NONE;
}

void ImitaterDialog::MouseDown(int x, int y, int theClickCount)
{
	if (ImitaterHasPage2(mApp))
	{
		for (int t = 0; t < 2; t++)
		{
			if (ImitaterPageTab(mWidth, t).Contains(x, y) && gImitaterPage != t)
			{
				mApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
				gImitaterPage = t;
				RemoveToolTip();
				return;
			}
		}
	}
	SeedType aSeedType = SeedHitTest(x, y);
	if (aSeedType != SeedType::SEED_NONE)
	{
		SeedChooserScreen* aSeedChooser = mApp->mSeedChooserScreen.get();
		if (!aSeedChooser->SeedNotAllowedToPick(aSeedType))
		{
			ChosenSeed& aImitater = aSeedChooser->mChosenSeeds[SeedType::SEED_IMITATER];
			aImitater.mSeedState = ChosenSeedState::SEED_IN_CHOOSER;
			aImitater.mImitaterType = aSeedType;
			aImitater.mX = aSeedChooser->mImitaterButton->mX;
			aImitater.mY = aSeedChooser->mImitaterButton->mY;
			aSeedChooser->ClickedSeedInChooser(aImitater);
			aSeedChooser->UpdateImitaterButton();
			mApp->KillDialog(mId);
		}
	}
	else
	{
		Widget::MouseDown(x, y, theClickCount);
	}
}
