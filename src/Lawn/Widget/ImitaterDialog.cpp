#include "../Heroes.h"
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
#include <algorithm>
#include <string>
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

// PvZ 1.5 (v2.74, pages in v4.78): more pages with the new plants, except the Power Mints and the upgrades (Iceberg
// Lettuce, Macadamia), which need a plant under them. Picked with the PAGE tabs under the packets. Every plant
// Family_IsNewPlant knows is listed by itself, 40 a page, so new plants need nothing here.
static constexpr int IMITATER_PAGE_SEEDS = 40;   // 5 rows of 8; a 6th row would cover the tabs
static int gImitaterPage = 0;
static std::vector<SeedType> ImitaterNewSeeds(LawnApp* theApp)
{
	std::vector<SeedType> aSeeds;
	for (int i = SeedType::SEED_ICEBERG_LETTUCE; i < SeedType::NUM_SEEDS_IN_CHOOSER; i++)
	{
		SeedType aSeed = static_cast<SeedType>(i);
		if (!Heroes_Is(aSeed) && Family_IsNewPlant(aSeed) && !Family_IsMint(aSeed) && !Plant::IsUpgrade(aSeed) && theApp->HasSeedType(aSeed))
			aSeeds.push_back(aSeed);
	}
	return aSeeds;
}
static int ImitaterNumPages(LawnApp* theApp)
{
	return std::max(3,2+(static_cast<int>(ImitaterNewSeeds(theApp).size())+IMITATER_PAGE_SEEDS-1)/IMITATER_PAGE_SEEDS);
}
static std::vector<SeedType> ImitaterPageSeeds(LawnApp* theApp, int thePage)
{
	std::vector<SeedType> aSeeds;
    if(thePage==2){for(const auto& hero:Heroes_Definitions())if(theApp->HasSeedType(hero.seed))aSeeds.push_back(hero.seed);return aSeeds;}
    if(thePage>2)--thePage;
	if (thePage == 0)
	{
		for (int i = 0; i < SeedType::SEED_GATLINGPEA; i++)
			aSeeds.push_back(static_cast<SeedType>(i));
		return aSeeds;
	}
	std::vector<SeedType> aNew = ImitaterNewSeeds(theApp);
	for (int i = (thePage - 1) * IMITATER_PAGE_SEEDS; i < static_cast<int>(aNew.size()) && i < thePage * IMITATER_PAGE_SEEDS; i++)
		aSeeds.push_back(aNew[i]);
	return aSeeds;
}
static Rect ImitaterPageTab(int theDialogWidth, int i, int theNumPages)
{
    const int gap=6,heroWidth=136;
    int ordinary=(440-heroWidth-gap*(theNumPages-1))/std::max(1,theNumPages-1);
    int left=theDialogWidth/2-220+i*(ordinary+gap)+(i>2?heroWidth-ordinary:0);
    return Rect(left,112+5*(SEED_PACKET_HEIGHT+1)+4,i==2?heroWidth:ordinary,26);
}

SeedType ImitaterDialog::SeedHitTest(int x, int y)
{
	if (gImitaterPage >= ImitaterNumPages(mApp))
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
	int aNumPages = ImitaterNumPages(mApp);
	if (gImitaterPage >= aNumPages)
		gImitaterPage = 0;
	if (aNumPages > 1)
	{
		int aMouseX = mApp->mWidgetManager->mLastMouseX - mX, aMouseY = mApp->mWidgetManager->mLastMouseY - mY;
		for (int t = 0; t < aNumPages; t++)
		{
			Rect aTab = ImitaterPageTab(mWidth, t, aNumPages);
			bool aOn = gImitaterPage == t;
			PvzpDrawString(g, t==2?std::string("HEROES PAGE"):"PAGE " + std::to_string(t + 1), aTab.mX + aTab.mWidth / 2, aTab.mY + 20, Sexy::FONT_BRIANNETOD12,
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
	int aNumPages = ImitaterNumPages(mApp);
	if (aNumPages > 1)
	{
		for (int t = 0; t < aNumPages; t++)
		{
			if (ImitaterPageTab(mWidth, t, aNumPages).Contains(x, y) && gImitaterPage != t)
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
