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

#include "../PotFight.h" // PvZ 1.5 (v5.01)
#include "../Leaderboard.h"   // PvZ 1.5 (v3.52)
#include "../Zombotany3.h"   // PvZ 1.5 (v2.76)
#include "../Paintbrush.h"   // PvZ 1.5 (v3.85)
#include "../Daily.h"        // PvZ 1.5 (v4.34)
#include "../ZombotanyDeluxe.h"   // PvZ 1.5 (v3.32)
#include "../PuzzleWorlds.h"   // PvZ 1.5 (v2.79)
#include "../IZombieDeluxe.h"   // PvZ 1.5 (v2.93)
#include "../SurvivalDeluxe.h"   // PvZ 1.5 (v3.03)
#include "GameButton.h"
#include "../../LawnApp.h"
#include "../System/Music.h"
#include "ChallengeScreen.h"
#include "../Cheats.h"   // PvZ 1.5 (v2.70): Blizzard survival
#include "../System/ReanimationLawn.h"   // PvZ 1.5 (v3.88): plant icons on the Fusion Lab button
#include "../../GameConstants.h"   // PvZ 1.5 (v2.71): SURVIVAL_NORMAL_FLAGS
#include "../../Resources.h"
#include "../NotZen.h"   // PvZ 1.5 (v5.47)
#include "../NotZenTree.h"   // PvZ 1.5 (v5.93)
#include "../ToolTipWidget.h"
#include "../System/PlayerInfo.h"
#include "../../PvzpLib/PvzpDebug.h"
#include "../../PvzpLib/PvzpFoley.h"
#include "../../PvzpLib/PvzpCommon.h"
#include "misc/Debug.h"
#include "../../PvzpLib/PvzpStringFile.h"
#include "widget/WidgetManager.h"
#include <SDL3/SDL.h>
#include <algorithm>
#include <format>
#include <memory>

constinit const ChallengeDefinition gChallengeDefs[NUM_CHALLENGE_MODES] = {
	{ .mChallengeMode = GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_1, .mChallengeIconIndex = 0, .mPage = ChallengePage::CHALLENGE_PAGE_SURVIVAL, .mRow = 0, .mCol = 0, .mChallengeName = "[SURVIVAL_DAY_NORMAL]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_2, .mChallengeIconIndex = 1, .mPage = ChallengePage::CHALLENGE_PAGE_SURVIVAL, .mRow = 0, .mCol = 1, .mChallengeName = "[SURVIVAL_NIGHT_NORMAL]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_3, .mChallengeIconIndex = 2, .mPage = ChallengePage::CHALLENGE_PAGE_SURVIVAL, .mRow = 0, .mCol = 2, .mChallengeName = "[SURVIVAL_POOL_NORMAL]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_4, .mChallengeIconIndex = 3, .mPage = ChallengePage::CHALLENGE_PAGE_SURVIVAL, .mRow = 0, .mCol = 3, .mChallengeName = "[SURVIVAL_FOG_NORMAL]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_5, .mChallengeIconIndex = 4, .mPage = ChallengePage::CHALLENGE_PAGE_SURVIVAL, .mRow = 0, .mCol = 4, .mChallengeName = "[SURVIVAL_ROOF_NORMAL]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SURVIVAL_HARD_STAGE_1, .mChallengeIconIndex = 5, .mPage = ChallengePage::CHALLENGE_PAGE_SURVIVAL, .mRow = 1, .mCol = 0, .mChallengeName = "[SURVIVAL_DAY_HARD]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SURVIVAL_HARD_STAGE_2, .mChallengeIconIndex = 6, .mPage = ChallengePage::CHALLENGE_PAGE_SURVIVAL, .mRow = 1, .mCol = 1, .mChallengeName = "[SURVIVAL_NIGHT_HARD]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SURVIVAL_HARD_STAGE_3, .mChallengeIconIndex = 7, .mPage = ChallengePage::CHALLENGE_PAGE_SURVIVAL, .mRow = 1, .mCol = 2, .mChallengeName = "[SURVIVAL_POOL_HARD]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SURVIVAL_HARD_STAGE_4, .mChallengeIconIndex = 8, .mPage = ChallengePage::CHALLENGE_PAGE_SURVIVAL, .mRow = 1, .mCol = 3, .mChallengeName = "[SURVIVAL_FOG_HARD]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SURVIVAL_HARD_STAGE_5, .mChallengeIconIndex = 9, .mPage = ChallengePage::CHALLENGE_PAGE_SURVIVAL, .mRow = 1, .mCol = 4, .mChallengeName = "[SURVIVAL_ROOF_HARD]" },
	// PvZ 1.5 (v2.70): the hidden Day/Night/Fog/Roof Endless survivals sit on the Survival page next to Pool Endless
	{ .mChallengeMode = GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_1, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_SURVIVAL, .mRow = 2, .mCol = 0, .mChallengeName = "[SURVIVAL_DAY_ENDLESS]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_2, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_SURVIVAL, .mRow = 2, .mCol = 1, .mChallengeName = "[SURVIVAL_NIGHT_ENDLESS]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_3, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_SURVIVAL, .mRow = 2, .mCol = 2, .mChallengeName = "[SURVIVAL_POOL_ENDLESS]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_4, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_SURVIVAL, .mRow = 2, .mCol = 3, .mChallengeName = "[SURVIVAL_FOG_ENDLESS]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_5, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_SURVIVAL, .mRow = 2, .mCol = 4, .mChallengeName = "[SURVIVAL_ROOF_ENDLESS]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS, .mChallengeIconIndex = 0, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 0, .mCol = 0, .mChallengeName = "[WAR_AND_PEAS]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_WALLNUT_BOWLING, .mChallengeIconIndex = 6, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 0, .mCol = 1, .mChallengeName = "[WALL_NUT_BOWLING]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_SLOT_MACHINE, .mChallengeIconIndex = 2, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 0, .mCol = 2, .mChallengeName = "[SLOT_MACHINE]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_RAINING_SEEDS, .mChallengeIconIndex = 3, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 0, .mCol = 3, .mChallengeName = "[ITS_RAINING_SEEDS]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_BEGHOULED, .mChallengeIconIndex = 1, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 0, .mCol = 4, .mChallengeName = "[BEGHOULED]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_INVISIGHOUL, .mChallengeIconIndex = 8, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 1, .mCol = 0, .mChallengeName = "[INVISIGHOUL]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_SEEING_STARS, .mChallengeIconIndex = 5, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 1, .mCol = 1, .mChallengeName = "[SEEING_STARS]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_ZOMBIQUARIUM, .mChallengeIconIndex = 7, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 1, .mCol = 2, .mChallengeName = "[ZOMBIQUARIUM]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_BEGHOULED_TWIST, .mChallengeIconIndex = 20, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 1, .mCol = 3, .mChallengeName = "[BEGHOULED_TWIST]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_LITTLE_TROUBLE, .mChallengeIconIndex = 12, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 1, .mCol = 4, .mChallengeName = "[LITTLE_TROUBLE]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_PORTAL_COMBAT, .mChallengeIconIndex = 15, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 2, .mCol = 0, .mChallengeName = "[PORTAL_COMBAT]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_COLUMN, .mChallengeIconIndex = 4, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 2, .mCol = 1, .mChallengeName = "[COLUMN_AS_YOU_SEE_EM]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_BOBSLED_BONANZA, .mChallengeIconIndex = 17, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 2, .mCol = 2, .mChallengeName = "[BOBSLED_BONANZA]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_SPEED, .mChallengeIconIndex = 18, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 2, .mCol = 3, .mChallengeName = "[ZOMBIES_ON_SPEED]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_WHACK_A_ZOMBIE, .mChallengeIconIndex = 16, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 2, .mCol = 4, .mChallengeName = "[WHACK_A_ZOMBIE]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_LAST_STAND, .mChallengeIconIndex = 21, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 3, .mCol = 0, .mChallengeName = "[LAST_STAND]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_WAR_AND_PEAS_2, .mChallengeIconIndex = 0, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 3, .mCol = 1, .mChallengeName = "[WAR_AND_PEAS_2]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_WALLNUT_BOWLING_2, .mChallengeIconIndex = 6, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 3, .mCol = 2, .mChallengeName = "[WALL_NUT_BOWLING_EXTREME]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_POGO_PARTY, .mChallengeIconIndex = 14, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 3, .mCol = 3, .mChallengeName = "[POGO_PARTY]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_FINAL_BOSS, .mChallengeIconIndex = 19, .mPage = ChallengePage::CHALLENGE_PAGE_CHALLENGE, .mRow = 3, .mCol = 4, .mChallengeName = "[FINAL_BOSS]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_ART_CHALLENGE_WALLNUT, .mChallengeIconIndex = 0, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 0, .mCol = 0, .mChallengeName = "[ART_CHALLENGE_WALL_NUT]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_SUNNY_DAY, .mChallengeIconIndex = 1, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 0, .mCol = 1, .mChallengeName = "[SUNNY_DAY]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_RESODDED, .mChallengeIconIndex = 2, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 0, .mCol = 2, .mChallengeName = "[UNSODDED]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_BIG_TIME, .mChallengeIconIndex = 3, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 0, .mCol = 3, .mChallengeName = "[BIG_TIME]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_ART_CHALLENGE_SUNFLOWER, .mChallengeIconIndex = 4, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 0, .mCol = 4, .mChallengeName = "[ART_CHALLENGE_SUNFLOWER]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_AIR_RAID, .mChallengeIconIndex = 5, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 1, .mCol = 0, .mChallengeName = "[AIR_RAID]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_ICE, .mChallengeIconIndex = 6, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 1, .mCol = 1, .mChallengeName = "[ICE_LEVEL]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_ZEN_GARDEN, .mChallengeIconIndex = 7, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 1, .mCol = 2, .mChallengeName = "[ZEN_GARDEN]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_HIGH_GRAVITY, .mChallengeIconIndex = 8, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 1, .mCol = 3, .mChallengeName = "[HIGH_GRAVITY]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_GRAVE_DANGER, .mChallengeIconIndex = 11, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 1, .mCol = 4, .mChallengeName = "[GRAVE_DANGER]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_SHOVEL, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 2, .mCol = 0, .mChallengeName = "[CAN_YOU_DIG_IT]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_STORMY_NIGHT, .mChallengeIconIndex = 13, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 2, .mCol = 1, .mChallengeName = "[DARK_STORMY_NIGHT]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_BUNGEE_BLITZ, .mChallengeIconIndex = 9, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 2, .mCol = 2, .mChallengeName = "[BUNGEE_BLITZ]" },
	{ .mChallengeMode = GameMode::GAMEMODE_CHALLENGE_SQUIRREL, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 2, .mCol = 3, .mChallengeName = "Squirrel" },
	{ .mChallengeMode = GameMode::GAMEMODE_TREE_OF_WISDOM, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 2, .mCol = 4, .mChallengeName = "Tree of Wisdom" },
	{ .mChallengeMode = GameMode::GAMEMODE_SCARY_POTTER_1, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 0, .mCol = 0, .mChallengeName = "[SCARY_POTTER_1]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SCARY_POTTER_2, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 0, .mCol = 1, .mChallengeName = "[SCARY_POTTER_2]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SCARY_POTTER_3, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 0, .mCol = 2, .mChallengeName = "[SCARY_POTTER_3]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SCARY_POTTER_4, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 0, .mCol = 3, .mChallengeName = "[SCARY_POTTER_4]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SCARY_POTTER_5, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 0, .mCol = 4, .mChallengeName = "[SCARY_POTTER_5]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SCARY_POTTER_6, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 1, .mCol = 0, .mChallengeName = "[SCARY_POTTER_6]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SCARY_POTTER_7, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 1, .mCol = 1, .mChallengeName = "[SCARY_POTTER_7]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SCARY_POTTER_8, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 1, .mCol = 2, .mChallengeName = "[SCARY_POTTER_8]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SCARY_POTTER_9, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 1, .mCol = 3, .mChallengeName = "[SCARY_POTTER_9]" },
	{ .mChallengeMode = GameMode::GAMEMODE_SCARY_POTTER_ENDLESS, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 1, .mCol = 4, .mChallengeName = "[SCARY_POTTER_ENDLESS]" },
	{ .mChallengeMode = GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_1, .mChallengeIconIndex = 11, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 2, .mCol = 0, .mChallengeName = "[I_ZOMBIE_1]" },
	{ .mChallengeMode = GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_2, .mChallengeIconIndex = 11, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 2, .mCol = 1, .mChallengeName = "[I_ZOMBIE_2]" },
	{ .mChallengeMode = GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_3, .mChallengeIconIndex = 11, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 2, .mCol = 2, .mChallengeName = "[I_ZOMBIE_3]" },
	{ .mChallengeMode = GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_4, .mChallengeIconIndex = 11, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 2, .mCol = 3, .mChallengeName = "[I_ZOMBIE_4]" },
	{ .mChallengeMode = GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_5, .mChallengeIconIndex = 11, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 2, .mCol = 4, .mChallengeName = "[I_ZOMBIE_5]" },
	{ .mChallengeMode = GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_6, .mChallengeIconIndex = 11, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 3, .mCol = 0, .mChallengeName = "[I_ZOMBIE_6]" },
	{ .mChallengeMode = GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_7, .mChallengeIconIndex = 11, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 3, .mCol = 1, .mChallengeName = "[I_ZOMBIE_7]" },
	{ .mChallengeMode = GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_8, .mChallengeIconIndex = 11, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 3, .mCol = 2, .mChallengeName = "[I_ZOMBIE_8]" },
	{ .mChallengeMode = GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_9, .mChallengeIconIndex = 11, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 3, .mCol = 3, .mChallengeName = "[I_ZOMBIE_9]" },
	{ .mChallengeMode = GameMode::GAMEMODE_PUZZLE_I_ZOMBIE_ENDLESS, .mChallengeIconIndex = 11, .mPage = ChallengePage::CHALLENGE_PAGE_PUZZLE, .mRow = 3, .mCol = 4, .mChallengeName = "[I_ZOMBIE_ENDLESS]" },
	{ .mChallengeMode = GameMode::GAMEMODE_UPSELL, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 3, .mCol = 4, .mChallengeName = "Upsell" },
	{ .mChallengeMode = GameMode::GAMEMODE_INTRO, .mChallengeIconIndex = 10, .mPage = ChallengePage::CHALLENGE_PAGE_LIMBO, .mRow = 2, .mCol = 3, .mChallengeName = "Intro" }
};

ChallengeScreen::ChallengeScreen(LawnApp* theApp, ChallengePage thePage)
{
	mLockShakeX = 0;
	mLockShakeY = 0;
	mPageIndex = thePage;
	mApp = theApp;
	mClip = false;
	mCheatEnableChallenges = false;
	mUnlockState = UNLOCK_OFF;
	mUnlockChallengeIndex = -1;
	mUnlockStateCounter = 0;
	mLimboPageUnlocked = false;
	mClickCount = 0;
	mLastClickUpdateCnt = 0;
	mLoadedResourceNames.push_back("DelayLoad_ChallengeScreen");

	for (std::string& resource : mLoadedResourceNames)
		PvzpLoadResources(resource.c_str());

	Leaderboard_Close();   // PvZ 1.5 (v3.52): never left open from last time
	mBackButton = MakeNewButton(ChallengeScreen::ChallengeScreen_Back, this, "[BACK_TO_MENU]", nullptr, Sexy::IMAGE_SEEDCHOOSER_BUTTON2,
		Sexy::IMAGE_SEEDCHOOSER_BUTTON2_GLOW, Sexy::IMAGE_SEEDCHOOSER_BUTTON2_GLOW);
	mBackButton->mTextDownOffsetX = 1;
	mBackButton->mTextDownOffsetY = 1;
	mBackButton->SetLabelColor(Color(42, 42, 90));
	mBackButton->SetLabelHiliteColor(Color(42, 42, 90));
	mBackButton->Resize(18, 568, 111, 26);

	for (int aPageIdx = CHALLENGE_PAGE_SURVIVAL; aPageIdx < MAX_CHALLANGE_PAGES; aPageIdx++)
	{
		mPageButton[aPageIdx] = std::make_unique<ButtonWidget>(ChallengeScreen::ChallengeScreen_Page + aPageIdx, this);
		ButtonWidget* aPageButton = mPageButton[aPageIdx].get();
		aPageButton->mDoFinger = true;
		if (aPageIdx == CHALLENGE_PAGE_LIMBO)
			aPageButton->mLabel = mApp->GetString("LIMBO_PAGE_BUTTON", "Limbo Page");
		else
			aPageButton->mLabel = PvzpReplaceNumberString("[PAGE_X]", "{PAGE}", aPageIdx);
		aPageButton->mButtonImage = Sexy::IMAGE_BLANK;
		aPageButton->mOverImage = Sexy::IMAGE_BLANK;
		aPageButton->mDownImage = Sexy::IMAGE_BLANK;
		aPageButton->SetFont(Sexy::FONT_BRIANNETOD12);
		aPageButton->SetLabelColor(Color(255, 240, 0));
		aPageButton->SetLabelHiliteColor(Color(220, 220, 0));
		aPageButton->Resize(200 + 100 * aPageIdx, 540, 100, 75);
	}

	for (int aChallengeMode = 0; aChallengeMode < NUM_CHALLENGE_MODES; aChallengeMode++)
	{
		const ChallengeDefinition& aChlDef = GetChallengeDefinition(aChallengeMode);
		mChallengeButtons[aChallengeMode] = std::make_unique<ButtonWidget>(ChallengeScreen::ChallengeScreen_Mode + aChallengeMode, this);
		ButtonWidget* aChallengeButton = mChallengeButtons[aChallengeMode].get();
		aChallengeButton->mDoFinger = true;
		aChallengeButton->mFrameNoDraw = true;
		if (aChlDef.mPage == CHALLENGE_PAGE_CHALLENGE || aChlDef.mPage == CHALLENGE_PAGE_LIMBO || aChlDef.mPage == CHALLENGE_PAGE_PUZZLE)
			aChallengeButton->Resize(38 + aChlDef.mCol * 155, 93 + aChlDef.mRow * 119, 104, 115);
		else
			aChallengeButton->Resize(38 + aChlDef.mCol * 155, 125 + aChlDef.mRow * 145, 104, 115);
		if (MoreTrophiesNeeded(aChallengeMode))
		{
			aChallengeButton->mDoFinger = false;
			aChallengeButton->mDisabled = true;
		}
	}

	mToolTip = std::make_unique<ToolTipWidget>();
	mToolTip->mCenter = true;
	mToolTip->mVisible = false;
	UpdateButtons();

	if (mApp->mGameMode != GAMEMODE_UPSELL || mApp->mGameScene != SCENE_LEVEL_INTRO)
		mApp->mMusic->MakeSureMusicIsPlaying(MUSIC_TUNE_CHOOSE_YOUR_SEEDS);

	// bool aIsIZombie = false; // Unused
	if (mPageIndex == CHALLENGE_PAGE_SURVIVAL && mApp->mPlayerInfo->mHasNewSurvival)
	{
		SetUnlockChallengeIndex(mPageIndex, false);
		mApp->mPlayerInfo->mHasNewSurvival = false;
	}
	else if (mPageIndex == CHALLENGE_PAGE_CHALLENGE && mApp->mPlayerInfo->mHasNewMiniGame)
	{
		SetUnlockChallengeIndex(mPageIndex, false);
		mApp->mPlayerInfo->mHasNewMiniGame = false;
	}
	else if (mPageIndex == CHALLENGE_PAGE_PUZZLE)
	{
		if (mApp->mPlayerInfo->mHasNewScaryPotter)
		{
			SetUnlockChallengeIndex(mPageIndex, false);
			mApp->mPlayerInfo->mHasNewScaryPotter = false;
		}
		else if (mApp->mPlayerInfo->mHasNewIZombie)
		{
			SetUnlockChallengeIndex(mPageIndex, true);
			mApp->mPlayerInfo->mHasNewIZombie = false;
		}
	}
}

ChallengeScreen::~ChallengeScreen() = default;

const ChallengeDefinition& GetChallengeDefinition(int theChallengeMode)
{
	PVZP_ASSERT(theChallengeMode >= 0 && theChallengeMode < NUM_CHALLENGE_MODES);

	[[maybe_unused]] const ChallengeDefinition& aDef = gChallengeDefs[theChallengeMode];  // Unused in Release mode
	PVZP_ASSERT(aDef.mChallengeMode == theChallengeMode + GAMEMODE_SURVIVAL_NORMAL_STAGE_1);

	return gChallengeDefs[theChallengeMode];
}

bool ChallengeScreen::IsScaryPotterLevel(GameMode theGameMode)
{
	return theGameMode >= GAMEMODE_SCARY_POTTER_1 && theGameMode <= GAMEMODE_SCARY_POTTER_ENDLESS;
}

bool ChallengeScreen::IsIZombieLevel(GameMode theGameMode)
{
	return theGameMode >= GAMEMODE_PUZZLE_I_ZOMBIE_1 && theGameMode <= GAMEMODE_PUZZLE_I_ZOMBIE_ENDLESS;
}

void ChallengeScreen::SetUnlockChallengeIndex(ChallengePage thePage, bool theIsIZombie)
{
	mUnlockState = UNLOCK_SHAKING;
	mUnlockStateCounter = 100;
	mUnlockChallengeIndex = 0;
	for (int aChallengeMode = 0; aChallengeMode < NUM_CHALLENGE_MODES; aChallengeMode++)
	{
		const ChallengeDefinition& aDef = GetChallengeDefinition(aChallengeMode);
		if (aDef.mPage == thePage)
		{
			if (thePage != CHALLENGE_PAGE_PUZZLE || (!theIsIZombie && IsScaryPotterLevel(aDef.mChallengeMode)) || (theIsIZombie && IsIZombieLevel(aDef.mChallengeMode)))
			{
				if (AccomplishmentsNeeded(aChallengeMode) <= 0)
				{
					mUnlockChallengeIndex = aChallengeMode;
				}
			}
		}
	}
}

int ChallengeScreen::MoreTrophiesNeeded(int theChallengeIndex)
{
	const ChallengeDefinition& aDef = GetChallengeDefinition(theChallengeIndex);
	if (mApp->mGameMode == GAMEMODE_UPSELL && mApp->mGameScene == SCENE_LEVEL_INTRO)
	{
		return aDef.mChallengeMode == GAMEMODE_CHALLENGE_FINAL_BOSS ? 1 : 0;
	}

	if (mApp->IsTrialStageLocked())
	{
		if (mPageIndex == CHALLENGE_PAGE_PUZZLE && aDef.mChallengeMode >= GAMEMODE_SCARY_POTTER_4)
		{
			return aDef.mChallengeMode == GAMEMODE_SCARY_POTTER_4 ? 1 : 2;
		}
		else if (mPageIndex == CHALLENGE_PAGE_CHALLENGE && aDef.mChallengeMode >= GAMEMODE_CHALLENGE_RAINING_SEEDS)
		{
			return aDef.mChallengeMode == GAMEMODE_CHALLENGE_RAINING_SEEDS ? 1 : 2;
		}
		else if (mPageIndex == CHALLENGE_PAGE_SURVIVAL && aDef.mChallengeMode >= GAMEMODE_SURVIVAL_NORMAL_STAGE_4)
		{
			return aDef.mChallengeMode == GAMEMODE_SURVIVAL_NORMAL_STAGE_4 ? 1 : 2;
		}
	}

	if (aDef.mPage == CHALLENGE_PAGE_PUZZLE)
	{
		if (IsScaryPotterLevel(aDef.mChallengeMode))
		{
			int aLevelsCompleted = 0;
			for (const ChallengeDefinition& aSPDef : gChallengeDefs)
			{
				if (IsScaryPotterLevel(aSPDef.mChallengeMode) && mApp->HasBeatenChallenge(aSPDef.mChallengeMode))
				{
					aLevelsCompleted++;
				}
			}

			if (aDef.mChallengeMode < GAMEMODE_SCARY_POTTER_4 || mApp->HasFinishedAdventure() || aLevelsCompleted < 3)
			{
				return std::clamp(aDef.mChallengeMode - GAMEMODE_SCARY_POTTER_1 - aLevelsCompleted, 0, 9);
			}
			else
			{
				return aDef.mChallengeMode == GAMEMODE_SCARY_POTTER_4 ? 1 : 2;
			}
		}
		else if (IsIZombieLevel(aDef.mChallengeMode))
		{
			int aLevelsCompleted = 0;
			for (const ChallengeDefinition& aIZDef : gChallengeDefs)
			{
				if (IsIZombieLevel(aIZDef.mChallengeMode) && mApp->HasBeatenChallenge(aIZDef.mChallengeMode))
				{
					aLevelsCompleted++;
				}
			}

			if (aDef.mChallengeMode < GAMEMODE_PUZZLE_I_ZOMBIE_4 || mApp->HasFinishedAdventure() || aLevelsCompleted < 3)
			{
				return std::clamp(aDef.mChallengeMode - GAMEMODE_PUZZLE_I_ZOMBIE_1 - aLevelsCompleted, 0, 9);
			}
			else
			{
				return aDef.mChallengeMode == GAMEMODE_PUZZLE_I_ZOMBIE_4 ? 1 : 2;
			}
		}
	}
	else
	{
		int aIdxInPage = aDef.mRow * 5 + aDef.mCol;
		if ((aDef.mPage == CHALLENGE_PAGE_CHALLENGE || aDef.mPage == CHALLENGE_PAGE_SURVIVAL) && !mApp->HasFinishedAdventure())
		{
			return aIdxInPage < 3 ? 0 : aIdxInPage == 3 ? 1 : 2;
		}
		else
		{
			int aNumTrophies = mApp->GetNumTrophies(aDef.mPage);
			if (aDef.mPage == CHALLENGE_PAGE_LIMBO)
			{
				return 0;
			}
			if (mApp->IsSurvivalEndless(aDef.mChallengeMode))
			{
				return 10 - aNumTrophies;
			}
			if (aDef.mPage == CHALLENGE_PAGE_SURVIVAL || aDef.mPage == CHALLENGE_PAGE_CHALLENGE)
			{
				aNumTrophies += 3;
			}
			else
			{
				PVZP_ASSERT(false);
			}

			return aIdxInPage >= aNumTrophies ? aIdxInPage - aNumTrophies + 1 : 0;
		}
	}

	Sexy::Unreachable();
}

void ChallengeScreen::UpdateButtons()
{
	for (int aChallengeMode = 0; aChallengeMode < NUM_CHALLENGE_MODES; aChallengeMode++)
	{
		mChallengeButtons[aChallengeMode]->SetVisible(
			GetChallengeDefinition(aChallengeMode).mPage == mPageIndex &&
			(mPageIndex != CHALLENGE_PAGE_SURVIVAL || mSurvivalPage == 0) &&   // PvZ 1.5 (v2.70): survival page 2 has its own buttons
			(mPageIndex != CHALLENGE_PAGE_CHALLENGE || mMiniGamePage == 0) &&   // v2.76: so does Mini-games page 2
			(mPageIndex != CHALLENGE_PAGE_PUZZLE || mPuzzlePage == 0));         // v2.79: and Puzzle page 2
	}

	const bool aCheatPagingEnabled =
		mApp->mCheatKeys &&
		(mPageIndex == CHALLENGE_PAGE_CHALLENGE ||
		 mPageIndex == CHALLENGE_PAGE_LIMBO);

	for (int aPage = 0; aPage < MAX_CHALLANGE_PAGES; aPage++)
	{
		ButtonWidget* aPageButton = mPageButton[aPage].get();
		const bool aIsCurrentPage = aPage == mPageIndex;

		aPageButton->SetVisible(
			(aPage == CHALLENGE_PAGE_CHALLENGE && aCheatPagingEnabled) ||
			(aPage == CHALLENGE_PAGE_LIMBO &&
			 (aCheatPagingEnabled || mLimboPageUnlocked)));

		aPageButton->SetDisabled(aIsCurrentPage);
		aPageButton->SetLabelColor(
			aIsCurrentPage ? Color(64, 64, 64) : Color(255, 240, 0));
	}
}

int ChallengeScreen::AccomplishmentsNeeded(int theChallengeIndex)
{
	int aTrophiesNeeded = MoreTrophiesNeeded(theChallengeIndex);
	GameMode aGameMode = GetChallengeDefinition(theChallengeIndex).mChallengeMode;
	if (mApp->IsSurvivalEndless(aGameMode) && aTrophiesNeeded <= 3 && mApp->GetNumTrophies(CHALLENGE_PAGE_SURVIVAL) < 10 &&
		mApp->HasFinishedAdventure() && !mApp->IsTrialStageLocked()) aTrophiesNeeded = 1;
	return mCheatEnableChallenges ? 0 : aTrophiesNeeded;
}

void ChallengeScreen::DrawButton(Graphics* g, int theChallengeIndex)
{
	ButtonWidget* aChallengeButton = mChallengeButtons[theChallengeIndex].get();
	if (aChallengeButton->mVisible)
	{
		const ChallengeDefinition& aDef = GetChallengeDefinition(theChallengeIndex);
		int aPosX = aChallengeButton->mX;
		int aPosY = aChallengeButton->mY;
		if (aChallengeButton->mIsDown)
		{
			aPosX++;
			aPosY++;
		}

		if (AccomplishmentsNeeded(theChallengeIndex) <= 1)
		{
			// draw the minigame icon on the button
			if (aChallengeButton->mDisabled)
			{
				g->SetColor(Color(92, 92, 92));
				g->SetColorizeImages(true);
			}
			if (theChallengeIndex == mUnlockChallengeIndex)
			{
				if (mUnlockState == UNLOCK_SHAKING)
				{
					g->SetColor(Color(92, 92, 92));
				}
				else if (mUnlockState == UNLOCK_FADING)
				{
					int aColor = PvzpAnimateCurve(50, 25, mUnlockStateCounter, 92, 255, CURVE_LINEAR);
					g->SetColor(Color(aColor, aColor, aColor));
				}
				g->SetColorizeImages(true);
			}

			if (mPageIndex == CHALLENGE_PAGE_SURVIVAL)
			{
				g->DrawImageCel(Sexy::IMAGE_SURVIVAL_THUMBNAILS, aPosX + 13, aPosY + 4, aDef.mChallengeIconIndex);
			}
			else
			{
				g->DrawImageCel(Sexy::IMAGE_CHALLENGE_THUMBNAILS, aPosX + 13, aPosY + 4, aDef.mChallengeIconIndex);
			}

			// draw the button frame
			bool aHighLight = aChallengeButton->mIsOver && theChallengeIndex != mUnlockChallengeIndex;
			g->SetColorizeImages(false);
			g->DrawImage(aHighLight ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aPosX - 6, aPosY - 2);

			// draw the challenge name
			Color aTextColor = aHighLight ? Color(250, 40, 40) : Color(42, 42, 90);
			std::string aName(PvzpStringTranslate(aDef.mChallengeName));
			if (aChallengeButton->mDisabled || (theChallengeIndex == mUnlockChallengeIndex && mUnlockState == UNLOCK_SHAKING))
			{
				aName = "?";
			}

			// std::string::size() counts bytes; use the UTF-8 code-point count for the wrap decision.
			int aNameCharLen = 0;
			for (size_t aOffset = 0; ; )
			{
				char32_t aChar = 0;
				if (!UTF8DecodeNext(aName, aOffset, aChar))
					break;
				aNameCharLen++;
			}

			const int aAutoWrapNum = mApp->GetInteger("CHALLENGE_SCREEN_BUTTON_AUTO_WRAP_NUM", 13);
			if (aNameCharLen < aAutoWrapNum)
			{
				PvzpDrawString(g, aName, aPosX + 52, aPosY + 96, Sexy::FONT_BRIANNETOD12, aTextColor, DS_ALIGN_CENTER);
			}
			else
			{
				// Split at a space in the second half, else any space; if none, the whole name stays on one line.
				const int aHalfPosChar = (mPageIndex == CHALLENGE_PAGE_SURVIVAL && !aChallengeButton->mDisabled) ? 7 : (aNameCharLen / 2 - 1);
				size_t aSplitBytePos = std::string::npos;
				size_t aFallbackSpacePos = std::string::npos;
				{
					size_t aOffset = 0;
					char32_t aChar = 0;
					int aCharIdx = 0;
					while (true)
					{
						const size_t aCharStart = aOffset;
						if (!UTF8DecodeNext(aName, aOffset, aChar))
							break;
						if (aChar == U' ')
						{
							if (aCharIdx >= aHalfPosChar)
							{
								aSplitBytePos = aCharStart;
								break;
							}
							if (aFallbackSpacePos == std::string::npos)
								aFallbackSpacePos = aCharStart;
						}
						aCharIdx++;
					}
					if (aSplitBytePos == std::string::npos)
						aSplitBytePos = aFallbackSpacePos;
				}

				size_t aLine1Len;
				size_t aLine2Len;
				if (aSplitBytePos != std::string::npos)
				{
					aLine1Len = aSplitBytePos;
					aLine2Len = aName.size() - aSplitBytePos;
					if (aName[aSplitBytePos] == ' ')
						aLine2Len--;
				}
				else
				{
					aLine1Len = aName.size();
					aLine2Len = 0;
				}

				PvzpDrawString(g, std::string_view(aName).substr(0, aLine1Len), aPosX + 52, aPosY + 88, Sexy::FONT_BRIANNETOD12, aTextColor, DS_ALIGN_CENTER);
				if (aLine2Len > 0)
				{
					const size_t aLine2Offset = (aName[aSplitBytePos] == ' ') ? aSplitBytePos + 1 : aSplitBytePos;
					PvzpDrawString(g, std::string_view(aName).substr(aLine2Offset, aLine2Len), aPosX + 52, aPosY + 102, Sexy::FONT_BRIANNETOD12, aTextColor, DS_ALIGN_CENTER);
				}
			}

			// draw the lock or completion images and the best record text
			uint32_t aRecord = mApp->mPlayerInfo->mChallengeRecords[theChallengeIndex];
			if (theChallengeIndex == mUnlockChallengeIndex)
			{
				Image* aLockImage = Sexy::IMAGE_LOCK;
				if (mUnlockState == UNLOCK_FADING)
				{
					aLockImage = Sexy::IMAGE_LOCK_OPEN;
					g->SetColor(Color(255, 255, 255, PvzpAnimateCurve(25, 0, mUnlockStateCounter, 255, 0, CURVE_LINEAR)));
					g->SetColorizeImages(true);
				}
				PvzpDrawImageScaledF(g, aLockImage, aPosX + 24 + mLockShakeX, aPosY + 9 + mLockShakeY, 0.7f, 0.7f);
				g->SetColorizeImages(false);
			}
			else if (aRecord > 0)
			{
				if (mApp->HasBeatenChallenge(aDef.mChallengeMode))
				{
					g->DrawImage(Sexy::IMAGE_MINIGAME_TROPHY, aPosX - 6, aPosY - 2);
				}
				else if (mApp->IsEndlessScaryPotter(aDef.mChallengeMode) || mApp->IsEndlessIZombie(aDef.mChallengeMode))
				{
					std::string aAchievement = mApp->Pluralize(aRecord, "[ONE_FLAG]", "[COUNT_FLAGS]");
					PvzpDrawString(g, aAchievement, aPosX + 48, aPosY + 48, Sexy::FONT_CONTINUUMBOLD14OUTLINE, Color::White, DS_ALIGN_CENTER);
					PvzpDrawString(g, aAchievement, aPosX + 48, aPosY + 48, Sexy::FONT_CONTINUUMBOLD14, Color(255, 0, 0), DS_ALIGN_CENTER);
				}
				else if (mApp->IsSurvivalEndless(aDef.mChallengeMode))
				{
					std::string aAchievement = PvzpReplaceNumberString("[LONGEST_STREAK]", "{STREAK}", aRecord);
					Rect aRect(aPosX, aPosY + 15, 96, 200);
					PvzpDrawStringWrapped(g, aAchievement, aRect, Sexy::FONT_CONTINUUMBOLD14OUTLINE, Color::White, DS_ALIGN_CENTER);
					PvzpDrawStringWrapped(g, aAchievement, aRect, Sexy::FONT_CONTINUUMBOLD14, Color(255, 0, 0), DS_ALIGN_CENTER);
				}
			}
			else if (aChallengeButton->mDisabled)
			{
				PvzpDrawImageScaledF(g, Sexy::IMAGE_LOCK, aPosX + 24, aPosY + 9, 0.7f, 0.7f);
			}
		}
		else
		{
			g->DrawImage(Sexy::IMAGE_CHALLENGE_BLANK, aPosX, aPosY);
		}
	}
}

void ChallengeScreen::Draw(Graphics* g)
{
	g->SetLinearBlend(true);
	g->DrawImage(Sexy::IMAGE_CHALLENGE_BACKGROUND, 0, 0);

	std::string aTitleString =
		mPageIndex == CHALLENGE_PAGE_SURVIVAL ? "[PICK_AREA]" :
		mPageIndex == CHALLENGE_PAGE_PUZZLE ? "[SCARY_POTTER]" : "[PICK_CHALLENGE]";
	PvzpDrawString(g, aTitleString, 400, 58, Sexy::FONT_HOUSEOFTERROR28, Color(220, 220, 220), DS_ALIGN_CENTER);

	int aTrophiesGot = mApp->GetNumTrophies(mPageIndex);
	int aTrophiesTotal = mPageIndex == CHALLENGE_PAGE_SURVIVAL ? 10 : mPageIndex == CHALLENGE_PAGE_CHALLENGE ? 20 : mPageIndex == CHALLENGE_PAGE_PUZZLE ? 18 : 0;
	if (aTrophiesTotal > 0)
	{
		std::string aTrophyString = std::format("{}/{}", aTrophiesGot, aTrophiesTotal);
		PvzpDrawString(g, aTrophyString, 739, 73, Sexy::FONT_DWARVENTODCRAFT15, Color(255, 240, 0), DS_ALIGN_CENTER);
	}
	PvzpDrawImageScaledF(g, Sexy::IMAGE_TROPHY, 718, 26, 0.5f, 0.5f);

	for (int aChallengeMode = 0; aChallengeMode < NUM_CHALLENGE_MODES; aChallengeMode++)
		DrawButton(g, aChallengeMode);
	if (mPageIndex == CHALLENGE_PAGE_SURVIVAL)
		DrawSurvivalPage2(g);   // PvZ 1.5 (v2.70)
	if (mPageIndex == CHALLENGE_PAGE_CHALLENGE)
		DrawMiniGamePage2(g);   // PvZ 1.5 (v2.76)
	if (mPageIndex == CHALLENGE_PAGE_PUZZLE)
		DrawPuzzlePage2(g);     // PvZ 1.5 (v2.79)
	// PvZ 1.5 (v3.52): the Endless Deluxe pages get a LEADERBOARD button and its panel
	{
		int aMouseX = mWidgetManager ? mWidgetManager->mLastMouseX - mX : -1, aMouseY = mWidgetManager ? mWidgetManager->mLastMouseY - mY : -1;
		if (LeaderboardPage() >= 0)
			Leaderboard_DrawButton(g, aMouseX, aMouseY);
		if (Leaderboard_IsOpen())
		{
			Leaderboard_Draw(g, mApp, aMouseX, aMouseY);
			return;   // no tooltips over the panel
		}
	}

	mToolTip->Draw(g);
}

void ChallengeScreen::Update()
{
	Widget::Update();
	UpdateToolTip();

	if (mUnlockStateCounter > 0) mUnlockStateCounter--;
	if (mUnlockState == UNLOCK_SHAKING)
	{
		if (mUnlockStateCounter == 0)
		{
			mApp->PlayFoley(FOLEY_PAPER);
			mUnlockState = UNLOCK_FADING;
			mUnlockStateCounter = 50;
			mLockShakeX = 0;
			mLockShakeY = 0;
		}
		else
		{
			mLockShakeX = RandRangeFloat(-2, 2);
			mLockShakeY = RandRangeFloat(-2, 2);
		}
	}
	else if (mUnlockState == UNLOCK_FADING && mUnlockStateCounter == 0)
	{
		mUnlockState = UNLOCK_OFF;
		mUnlockStateCounter = 0;
		mUnlockChallengeIndex = -1;
	}

	MarkDirty();
}

void ChallengeScreen::AddedToManager(WidgetManager* theWidgetManager)
{
	Widget::AddedToManager(theWidgetManager);
	AddWidget(mBackButton.get());
	for (const std::unique_ptr<ButtonWidget>& aButton : mPageButton) AddWidget(aButton.get());
	for (const std::unique_ptr<ButtonWidget>& aButton : mChallengeButtons) AddWidget(aButton.get());
}

void ChallengeScreen::RemovedFromManager(WidgetManager* theWidgetManager)
{
	Widget::RemovedFromManager(theWidgetManager);
	RemoveWidget(mBackButton.get());
	for (const std::unique_ptr<ButtonWidget>& aButton : mPageButton) RemoveWidget(aButton.get());
	for (const std::unique_ptr<ButtonWidget>& aButton : mChallengeButtons) RemoveWidget(aButton.get());
}

void ChallengeScreen::ButtonPress([[maybe_unused]] int theId)
{
	mApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
}

void ChallengeScreen::ButtonDepress(int theId)
{
	if (theId == ChallengeScreen::ChallengeScreen_Back)
	{
		mApp->KillChallengeScreen();
		mApp->DoBackToMain();
	}

	int aChallengeMode = theId - ChallengeScreen::ChallengeScreen_Mode;
	if (aChallengeMode >= 0 && aChallengeMode < NUM_CHALLENGE_MODES)
	{
		mApp->KillChallengeScreen();
		mApp->PreNewGame((GameMode)(aChallengeMode + 1), true);
	}

	int aPageIndex = theId - ChallengeScreen::ChallengeScreen_Page;
	if (aPageIndex >= 0 && aPageIndex < MAX_CHALLANGE_PAGES)
	{
		mPageIndex = (ChallengePage)aPageIndex;
		UpdateButtons();
	}
}

void ChallengeScreen::KeyDown(KeyCode theKey)
{
	if (theKey == KeyCode::KEYCODE_ESCAPE && Leaderboard_IsOpen())
	{
		Leaderboard_Close();   // PvZ 1.5 (v3.52)
		return;
	}
	if (theKey == KeyCode::KEYCODE_ESCAPE)
	{
		ButtonDepress(ChallengeScreen::ChallengeScreen_Back);
	}
}

void ChallengeScreen::UpdateToolTip()
{
	if (!mApp->mWidgetManager->mMouseIn || !mApp->mActive)
	{
		mToolTip->mVisible = false;
		return;
	}

	for (int aChallengeMode = 0; aChallengeMode < NUM_CHALLENGE_MODES; aChallengeMode++)
	{
		const ChallengeDefinition& aDef = GetChallengeDefinition(aChallengeMode);
		ButtonWidget* aChallengeButton = mChallengeButtons[aChallengeMode].get();
		if (aChallengeButton->mVisible && aChallengeButton->mDisabled &&
			aChallengeButton->Contains(mApp->mWidgetManager->mLastMouseX, mApp->mWidgetManager->mLastMouseY) &&
			AccomplishmentsNeeded(aChallengeMode) <= 1)
		{
			mToolTip->mX = aChallengeButton->mWidth / 2 + aChallengeButton->mX;
			mToolTip->mY = aChallengeButton->mY;
			if (MoreTrophiesNeeded(aChallengeMode) > 0)
			{
				std::string aLabel;
				if (mPageIndex == CHALLENGE_PAGE_PUZZLE)
				{
					if (IsScaryPotterLevel(aDef.mChallengeMode))
					{
						if (!mApp->HasFinishedAdventure() && aDef.mChallengeMode == GAMEMODE_SCARY_POTTER_4)
						{
							aLabel = "[FINISH_ADVENTURE_TOOLTIP]";
						}
						else
						{
							aLabel = "[ONE_MORE_SCARY_POTTER_TOOLTIP]";
						}
					}
					else if (IsIZombieLevel(aDef.mChallengeMode))
					{
						if (!mApp->HasFinishedAdventure() && aDef.mChallengeMode == GAMEMODE_PUZZLE_I_ZOMBIE_4)
						{
							aLabel = "[FINISH_ADVENTURE_TOOLTIP]";
						}
						else
						{
							aLabel = "[ONE_MORE_IZOMBIE_TOOLTIP]";
						}
					}
				}
				else if (!mApp->HasFinishedAdventure() || mApp->IsTrialStageLocked())
				{
					aLabel = "[FINISH_ADVENTURE_TOOLTIP]";
				}
				else if (mApp->IsSurvivalEndless(aDef.mChallengeMode))
				{
					aLabel = "[10_SURVIVAL_TOOLTIP]";
				}
				else if (mPageIndex == CHALLENGE_PAGE_SURVIVAL)
				{
					aLabel = "[ONE_MORE_SURVIVAL_TOOLTIP]";
				}
				else if (mPageIndex == CHALLENGE_PAGE_CHALLENGE)
				{
					aLabel = "[ONE_MORE_CHALLENGE_TOOLTIP]";
				}
				else continue;

				mToolTip->SetLabel(aLabel);
				mToolTip->mVisible = true;
				return;
			} // end if (MoreTrophiesNeeded(aChallengeMode) > 0)
		} // end if (label needs to be shown)
	}

	mToolTip->mVisible = false;
}

// PvZ 1.5 (v2.70): page 2 of the Survival screen, Blizzard Survival and Blizzard Endless (the Roof survivals on the
// snowy roof in a blizzard). PAGE 1 / PAGE 2 tabs at the bottom.
static constexpr int kNumSurvivalPages = 4;   // v2.75: page 3 has Last Stand on the other boards (v3.03: page 4 Endless Deluxe)
// v3.03: page 4, Survival Endless Deluxe: Normal / 5 Lanes / 6 Lanes
static Rect SurvivalDeluxeButton(int i) { return Rect(38 + i * 2 * 155, 190, 104, 115); }
static Rect SurvivalTab(int i) { return Rect(245 + i * 110, 548, 100, 30); }
// v2.75: page 3, Last Stand Day / Night / Fog / Roof / Blizzard (LAST_STAND_DAY + i)
static Rect LastStandButton(int i) { return Rect(38 + (i < 3 ? i * 2 : (i - 3) * 2 + 1) * 155, 125 + (i < 3 ? 0 : 175), 104, 115); }
// v2.73: row 2 has Last Stand Endless (2) and Zomboss Endless (3)
static constexpr int kNumPage2Buttons = 4;
static Rect BlizzardButton(int i) { return Rect(38 + (i % 2 == 0 ? 1 : 3) * 155, 125 + (i / 2) * 175, 104, 115); }

bool ChallengeScreen::BlizzardOpen(int i)
{
	if (mCheatEnableChallenges)
		return true;
	if (i == 0)
		return mApp->HasBeatenChallenge(GAMEMODE_SURVIVAL_NORMAL_STAGE_5);   // beat Roof survival
	if (i == 2)
		return mApp->HasBeatenChallenge(GAMEMODE_CHALLENGE_LAST_STAND);      // v2.73: beat Last Stand
	if (i == 3)
		return mApp->HasBeatenChallenge(GAMEMODE_CHALLENGE_FINAL_BOSS);      // v2.73: beat Dr. Zomboss's Revenge
	return mApp->GetNumTrophies(CHALLENGE_PAGE_SURVIVAL) >= 10;              // like the Endless ones
}

static void DrawPage2Record(Graphics* g, const Rect& theRect, const std::string& theText)
{
	Rect aRect(theRect.mX + 6, theRect.mY + 15, 96, 200);
	PvzpDrawStringWrapped(g, theText, aRect, Sexy::FONT_CONTINUUMBOLD14OUTLINE, Color::White, DS_ALIGN_CENTER);
	PvzpDrawStringWrapped(g, theText, aRect, Sexy::FONT_CONTINUUMBOLD14, Color(255, 0, 0), DS_ALIGN_CENTER);
}

bool ChallengeScreen::LastStandOpen()
{
	return mCheatEnableChallenges || mApp->HasBeatenChallenge(GAMEMODE_CHALLENGE_LAST_STAND);
}

void ChallengeScreen::DrawLastStandPage(Graphics* g, int theMouseX, int theMouseY)
{
	static const char* kNames[] = { "Day", "Night", "Fog", "Roof", "Blizzard" };
	static const int kCels[] = { 0, 1, 3, 4, 4 };
	uint32_t* aRecords = mApp->mPlayerInfo ? mApp->mPlayerInfo->mChallengeRecords : nullptr;
	bool aOpen = LastStandOpen();
	for (int i = 0; i < NUM_LAST_STAND_BOARDS - 1; i++)
	{
		Rect aRect = LastStandButton(i);
		bool aOver = aOpen && aRect.Contains(theMouseX, theMouseY);
		bool aBlizzard = i == 4;
		g->SetColorizeImages(true);
		g->SetColor(!aOpen ? Color(92, 92, 110) : aBlizzard ? Color(200, 225, 255) : Color(255, 255, 255));
		g->DrawImageCel(Sexy::IMAGE_SURVIVAL_THUMBNAILS, aRect.mX + 13, aRect.mY + 4, kCels[i]);
		g->SetColorizeImages(false);
		if (aOpen && aBlizzard)
		{
			for (int f = 0; f < 14; f++)   // snowflakes
			{
				int aFx = aRect.mX + 16 + (f * 37 + 7) % 74;
				int aFy = aRect.mY + 8 + (f * 23 + mApp->mUpdateCount / 6 + f * 7) % 70;
				g->SetColor(Color(255, 255, 255, 220));
				g->FillRect(aFx, aFy, 3, 3);
			}
		}
		g->DrawImage(aOver ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aRect.mX - 6, aRect.mY - 2);
		Color aText = aOver ? Color(250, 40, 40) : Color(42, 42, 90);
		if (!aOpen)
			PvzpDrawString(g, "?", aRect.mX + 52, aRect.mY + 96, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
		else
		{
			PvzpDrawString(g, "Last Stand", aRect.mX + 52, aRect.mY + 88, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
			PvzpDrawString(g, std::format("({})", kNames[i]), aRect.mX + 52, aRect.mY + 104, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
			if (aRecords && aRecords[LAST_STAND_BOARD_RECORD + i] > 0)
				g->DrawImage(Sexy::IMAGE_MINIGAME_TROPHY, aRect.mX - 6, aRect.mY - 2);
		}
	}
	PvzpDrawString(g, "Last Stand on every board! Beat Last Stand to open them.", 400, 470,
		Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
}

static void DrawSurvivalDeluxePage(Graphics* g, LawnApp* theApp, bool theCheat, int theMouseX, int theMouseY)
{
	static const int kCels[NUM_SD_VERSIONS][6] = { { 0, 1, 2, 3, 4, 4 }, { 0, 1, 4, 4 }, { 3, 2 } };
	static const int kNumCels[NUM_SD_VERSIONS] = { 6, 4, 2 };
	uint32_t* aRecords = theApp->mPlayerInfo ? theApp->mPlayerInfo->mChallengeRecords : nullptr;
	bool aOpen = theCheat || SurvivalDeluxe_Open(theApp);
	for (int i = 0; i < NUM_SD_VERSIONS; i++)
	{
		Rect aRect = SurvivalDeluxeButton(i);
		bool aOver = aOpen && aRect.Contains(theMouseX, theMouseY);
		int aStep = (theApp->mUpdateCount / 120 + i) % kNumCels[i];   // the worlds it can be, in turn
		bool aBlizzard = kCels[i][aStep] == 4 && (i == 0 ? aStep == 5 : i == 1 && aStep == 3);
		g->SetColorizeImages(true);
		g->SetColor(!aOpen ? Color(92, 92, 110) : aBlizzard ? Color(200, 225, 255) : Color(255, 255, 255));
		g->DrawImageCel(Sexy::IMAGE_SURVIVAL_THUMBNAILS, aRect.mX + 13, aRect.mY + 4, kCels[i][aStep]);
		g->SetColorizeImages(false);
		if (aOpen && aBlizzard)
		{
			for (int f = 0; f < 14; f++)   // snowflakes
			{
				int aFx = aRect.mX + 16 + (f * 37 + 7) % 74;
				int aFy = aRect.mY + 8 + (f * 23 + theApp->mUpdateCount / 6 + f * 7) % 70;
				g->SetColor(Color(255, 255, 255, 220));
				g->FillRect(aFx, aFy, 3, 3);
			}
		}
		g->DrawImage(aOver ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aRect.mX - 6, aRect.mY - 2);
		Color aText = aOver ? Color(250, 40, 40) : Color(42, 42, 90);
		if (!aOpen)
			PvzpDrawString(g, "?", aRect.mX + 52, aRect.mY + 96, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
		else
		{
			PvzpDrawString(g, "Endless Deluxe", aRect.mX + 52, aRect.mY + 88, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
			PvzpDrawString(g, std::format("({})", SurvivalDeluxe_VersionName(i)), aRect.mX + 52, aRect.mY + 104, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
			uint32_t aRecord = aRecords ? aRecords[SURVIVAL_DELUXE_RECORD + i] : 0;
			if (aRecord > 0)
				DrawPage2Record(g, aRect, std::format("Best: {} {}", aRecord, aRecord == 1 ? "flag" : "flags"));
		}
	}
	PvzpDrawString(g, "Survival Endless Deluxe: every zombie but the bosses, and a new world every round!", 400, 140,
		Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
	PvzpDrawString(g, "Normal: any world.   5 Lanes: Day, Night, Roof, Blizzard.   6 Lanes: Fog, Pool.", 400, 370,
		Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
	PvzpDrawString(g, "5 to 6 lanes: your top lane is copied to the new bottom lane. 6 to 5: the bottom lane is refunded.", 400, 392,
		Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
	PvzpDrawString(g, "Water gets free Lily Pads, the roof free Flower Pots. Plants that can't stay are refunded.", 400, 414,
		Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
	if (!aOpen)
		PvzpDrawString(g, "Beat Roof survival to open them.", 400, 440, Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
}

void ChallengeScreen::DrawSurvivalPage2(Graphics* g)
{
	int aMouseX = mWidgetManager ? mWidgetManager->mLastMouseX - mX : -1, aMouseY = mWidgetManager ? mWidgetManager->mLastMouseY - mY : -1;
	for (int i = 0; i < kNumSurvivalPages; i++)
	{
		Rect aTab = SurvivalTab(i);
		bool aOn = mSurvivalPage == i;
		PvzpDrawString(g, std::format("PAGE {}", i + 1), aTab.mX + aTab.mWidth / 2, aTab.mY + 20, Sexy::FONT_BRIANNETOD16,
			aOn ? Color(64, 64, 64) : aTab.Contains(aMouseX, aMouseY) ? Color(220, 220, 0) : Color(255, 240, 0), DS_ALIGN_CENTER);
	}
	if (mSurvivalPage == 2)
	{
		DrawLastStandPage(g, aMouseX, aMouseY);
		return;
	}
	if (mSurvivalPage == 3)
	{
		DrawSurvivalDeluxePage(g, mApp, mCheatEnableChallenges, aMouseX, aMouseY);   // v3.03
		return;
	}
	if (mSurvivalPage != 1)
		return;
	uint32_t* aRecords = mApp->mPlayerInfo ? mApp->mPlayerInfo->mChallengeRecords : nullptr;
	for (int i = 0; i < kNumPage2Buttons; i++)
	{
		Rect aRect = BlizzardButton(i);
		bool aOpen = BlizzardOpen(i);
		bool aOver = aOpen && aRect.Contains(aMouseX, aMouseY);
		bool aBlizzard = i < 2;
		if (aBlizzard)
		{
			// the Roof thumbnail, frosted
			g->SetColorizeImages(true);
			g->SetColor(aOpen ? Color(200, 225, 255) : Color(92, 92, 110));
			g->DrawImageCel(Sexy::IMAGE_SURVIVAL_THUMBNAILS, aRect.mX + 13, aRect.mY + 4, i == 0 ? 4 : 10);
			g->SetColorizeImages(false);
		}
		else
		{
			// v2.73: the Last Stand / Dr. Zomboss's Revenge mini-game pictures
			if (!aOpen)
			{
				g->SetColorizeImages(true);
				g->SetColor(Color(92, 92, 92));
			}
			g->DrawImageCel(Sexy::IMAGE_CHALLENGE_THUMBNAILS, aRect.mX + 13, aRect.mY + 4, i == 2 ? 21 : 19);
			g->SetColorizeImages(false);
		}
		if (aOpen && aBlizzard)
		{
			for (int f = 0; f < 14; f++)   // snowflakes
			{
				int aFx = aRect.mX + 16 + (f * 37 + i * 11) % 74;
				int aFy = aRect.mY + 8 + (f * 23 + mApp->mUpdateCount / 6 + f * 7) % 70;
				g->SetColor(Color(255, 255, 255, 220));
				g->FillRect(aFx, aFy, 3, 3);
			}
		}
		g->DrawImage(aOver ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aRect.mX - 6, aRect.mY - 2);
		Color aText = aOver ? Color(250, 40, 40) : Color(42, 42, 90);
		if (!aOpen)
			PvzpDrawString(g, "?", aRect.mX + 52, aRect.mY + 96, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
		else if (i == 0)
		{
			PvzpDrawString(g, "Blizzard", aRect.mX + 52, aRect.mY + 96, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
			// v2.71: its own trophy (beating it no longer counts as Roof survival, and the other way round)
			if (aRecords && aRecords[BLIZZARD_SURVIVAL_RECORD] >= SURVIVAL_NORMAL_FLAGS)
				g->DrawImage(Sexy::IMAGE_MINIGAME_TROPHY, aRect.mX - 6, aRect.mY - 2);
		}
		else
		{
			const char* aName = i == 1 ? "Blizzard" : i == 2 ? "Last Stand" : "Zomboss";
			PvzpDrawString(g, aName, aRect.mX + 52, aRect.mY + 88, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
			PvzpDrawString(g, "(Endless)", aRect.mX + 52, aRect.mY + 104, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
			// v2.71: its own best streak, like the Endless buttons on page 1 (v2.73: best flags / most damage)
			int aSlot = i == 1 ? BLIZZARD_ENDLESS_RECORD : i == 2 ? LAST_STAND_ENDLESS_RECORD : ZOMBOSS_ENDLESS_RECORD;
			uint32_t aRecord = aRecords ? aRecords[aSlot] : 0;
			if (aRecord > 0)
			{
				if (i == 1)
					DrawPage2Record(g, aRect, PvzpReplaceNumberString("[LONGEST_STREAK]", "{STREAK}", aRecord));
				else if (i == 2)
					DrawPage2Record(g, aRect, std::format("Best: {} {}", aRecord, aRecord == 1 ? "flag" : "flags"));
				else
					DrawPage2Record(g, aRect, std::format("Most damage: {}", aRecord));
			}
		}
	}
	PvzpDrawString(g, "Blizzard: beat Roof survival to open. Blizzard Endless: get all 10 survival trophies.", 400, 270,
		Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
	PvzpDrawString(g, "Last Stand Endless: beat Last Stand. Zomboss Endless: beat Dr. Zomboss's Revenge.", 400, 445,
		Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
	PvzpDrawString(g, "Zomboss Endless: he can't be beaten, so do as much damage as you can!", 400, 465,
		Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
}

// PvZ 1.5 (v2.76): page 2 of the Mini-games, with Zombotany 3. PAGE 1 / PAGE 2 tabs at the bottom (a guess: under
// the last row, right of the Back button).
static constexpr int kNumMiniGamePages = 3;   // v4.73: page 3 is 19 Rows and 19 19 19!
static Rect MiniGameTab(int i) { return Rect(300 + i * 110, 568, 100, 28); }
static Rect Zombotany3Button() { return Rect(38, 93, 104, 115); }   // where Zombotany is on page 1
static Rect ZombotanyDeluxeButton() { return Rect(193, 93, 104, 115); }   // v3.32: next to it
static Rect PaintbrushButton() { return Rect(348, 93, 104, 115); }   // v3.85: Magic Paintbrush (a guess)
static Rect FusionLabButton() { return Rect(503, 93, 104, 115); }    // v3.88: Fusion Lab, next to it (a guess)
static Rect RandomRunButton() { return Rect(658, 93, 104, 115); }    // v4.34: Random Run, next to it (a guess)
static Rect LightsOutButton() { return Rect(193, 462, 104, 115); }   // v4.44: Lights Out!, at the bottom, left of the page tabs (a guess)
static Rect LongLawnButton() { return Rect(684, 462, 104, 115); }   // v4.69: 19 Columns, at the bottom right (a guess)
static Rect LongRowsButton(bool theCols) { return Rect(theCols ? 503 : 193, 160, 104, 115); }   // v4.73: 19 Rows and 19 19 19!, page 3 (a guess)
static Rect AllOutButton() { return Rect(348, 160, 104, 115); }   // v4.81: All Out Attack, page 3, between those two (a guess)
static Rect ThunderstrikeButton() { return Rect(38, 160, 104, 115); }   // v4.92: Thunderstrike, page 3, left of 19 Rows (a guess)
static Rect PotFightButton() { return Rect(658, 160, 104, 115); }   // v5.01: Pot Fight, page 3, right of 19 19 19! (a guess)
static Rect NotZenButton() { return Rect(38, 440, 104, 115); }   // PvZ 1.5 (v5.47): Not Very Zen Garden, page 3, the second row
static Rect NotZenGardenButton(int i) { return Rect(160 + i * 156, 512, 148, 34); }   // PvZ 1.5 (v5.80, Bubba): its three gardens, (v5.93) then the Tree of Wisdom
static const GardenType kNotZenGardens[3] = { GardenType::GARDEN_MAIN, GardenType::GARDEN_MUSHROOM, GardenType::GARDEN_AQUARIUM };
static Rect ZombotanyDeluxeWorldButton(int i) { return Rect(52 + i * 118, 428, 110, 34); }   // v3.39: its maps (a guess)

static void StartNotZenIn(LawnApp* theApp, GardenType theGarden)   // PvZ 1.5 (v5.80)
{
	theApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
	theApp->KillChallengeScreen();
	NotZen_PickGarden(theGarden);
	Cheats_StartNotZen(theApp);
}

static void StartNotZenTree(LawnApp* theApp)   // PvZ 1.5 (v5.93)
{
	theApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
	theApp->KillChallengeScreen();
	NotZen_PickTree();
	Cheats_StartNotZen(theApp);
}

static bool Zombotany3Open(LawnApp* theApp, bool theCheat)
{
	return theCheat || theApp->HasBeatenChallenge(GAMEMODE_CHALLENGE_WAR_AND_PEAS_2);   // beat Zombotany 2
}

void ChallengeScreen::DrawMiniGamePage2(Graphics* g)
{
	int aMouseX = mWidgetManager ? mWidgetManager->mLastMouseX - mX : -1, aMouseY = mWidgetManager ? mWidgetManager->mLastMouseY - mY : -1;
	for (int i = 0; i < kNumMiniGamePages; i++)
	{
		Rect aTab = MiniGameTab(i);
		bool aOn = mMiniGamePage == i;
		PvzpDrawString(g, std::format("PAGE {}", i + 1), aTab.mX + aTab.mWidth / 2, aTab.mY + 20, Sexy::FONT_BRIANNETOD16,
			aOn ? Color(64, 64, 64) : aTab.Contains(aMouseX, aMouseY) ? Color(220, 220, 0) : Color(255, 240, 0), DS_ALIGN_CENTER);
	}
	if (mMiniGamePage == 2)   // PvZ 1.5 (v4.73): 19 Rows and 19 19 19!, always open
	{
		for (bool aCols : { false, true })
		{
			Rect aRect = LongRowsButton(aCols);
			bool aOver = aRect.Contains(aMouseX, aMouseY);
			int aNumCols = aCols ? 19 : 9;
			g->SetColor(Color(120, 190, 235));
			g->FillRect(aRect.mX + 8, aRect.mY + 4, 90, 70);
			for (int c = 0; c < aNumCols; c++)   // a tiny lawn with all its tiles
				for (int r = 0; r < 19; r++)
				{
					g->SetColor((c + r) % 2 ? Color(60, 140, 40) : Color(85, 175, 55));
					g->FillRect(aRect.mX + 53 - aNumCols * 2 + c * 4, aRect.mY + 10 + r * 3, 4, 3);
				}
			g->DrawImage(aOver ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aRect.mX - 6, aRect.mY - 2);
			Color aText = aOver ? Color(250, 40, 40) : Color(42, 42, 90);
			if (aCols)
				PvzpDrawString(g, "19 19 19!", aRect.mX + 52, aRect.mY + 96, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
			else
			{
				PvzpDrawString(g, "19", aRect.mX + 52, aRect.mY + 88, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
				PvzpDrawString(g, "Rows", aRect.mX + 52, aRect.mY + 104, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
			}
		}
		{
			// PvZ 1.5 (v4.81): All Out Attack, always open: a tiny lawn with arrows from all four sides
			Rect aRect = AllOutButton();
			bool aOver = aRect.Contains(aMouseX, aMouseY);
			g->SetColor(Color(120, 190, 235));
			g->FillRect(aRect.mX + 8, aRect.mY + 4, 90, 70);
			for (int c = 0; c < 9; c++)
				for (int r = 0; r < 5; r++)
				{
					g->SetColor((c + r) % 2 ? Color(60, 140, 40) : Color(85, 175, 55));
					g->FillRect(aRect.mX + 26 + c * 6, aRect.mY + 22 + r * 7, 6, 7);
				}
			g->SetColor(Color(230, 40, 30));
			for (int i = 0; i < 9; i++)
			{
				g->FillRect(aRect.mX + 34 - i, aRect.mY + 39 - i, 1, i * 2 + 1);
				g->FillRect(aRect.mX + 72 + i, aRect.mY + 39 - i, 1, i * 2 + 1);
				g->FillRect(aRect.mX + 53 - i, aRect.mY + 30 - i, i * 2 + 1, 1);
				g->FillRect(aRect.mX + 53 - i, aRect.mY + 49 + i, i * 2 + 1, 1);
			}
			g->DrawImage(aOver ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aRect.mX - 6, aRect.mY - 2);
			Color aText = aOver ? Color(250, 40, 40) : Color(42, 42, 90);
			PvzpDrawString(g, "All Out", aRect.mX + 52, aRect.mY + 88, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
			PvzpDrawString(g, "Attack", aRect.mX + 52, aRect.mY + 104, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
			PvzpDrawString(g, "All Out Attack: zombies come from the right, the left, above and below! Guard your 5 brains.", 400, 314,
				Sexy::FONT_BRIANNETOD12, Color(70, 45, 25), DS_ALIGN_CENTER);
		}
		{
			// PvZ 1.5 (v4.92): Thunderstrike, always open: a dark lawn and a lightning bolt
			Rect aRect = ThunderstrikeButton();
			bool aOver = aRect.Contains(aMouseX, aMouseY);
			g->SetColor(Color(45, 50, 80));
			g->FillRect(aRect.mX + 8, aRect.mY + 4, 90, 70);
			for (int c = 0; c < 15; c++)
				for (int r = 0; r < 3; r++)
				{
					g->SetColor((c + r) % 2 ? Color(30, 75, 40) : Color(40, 95, 50));
					g->FillRect(aRect.mX + 8 + c * 6, aRect.mY + 53 + r * 7, 6, 7);
				}
			g->SetColor(Color(110, 115, 140));
			g->FillRect(aRect.mX + 26, aRect.mY + 10, 54, 9);
			g->FillRect(aRect.mX + 36, aRect.mY + 6, 32, 5);
			g->SetColor(Color(255, 240, 90));
			for (int i = 0; i < 20; i++)   // the bolt: down left, a step right, down left
			{
				g->FillRect(aRect.mX + 56 - i / 2, aRect.mY + 19 + i, 7, 1);
				g->FillRect(aRect.mX + 58 - i / 2, aRect.mY + 39 + i, std::max(1, 8 - i * 2 / 5), 1);
			}
			g->DrawImage(aOver ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aRect.mX - 6, aRect.mY - 2);
			PvzpDrawString(g, "Thunderstrike", aRect.mX + 52, aRect.mY + 96, Sexy::FONT_BRIANNETOD12, aOver ? Color(250, 40, 40) : Color(42, 42, 90), DS_ALIGN_CENTER);
			PvzpDrawString(g, "Thunderstrike: lightning hits plants AND zombies! It powers up the Lightning Reed.", 400, 392,
				Sexy::FONT_BRIANNETOD12, Color(70, 45, 25), DS_ALIGN_CENTER);
		}
		{
			// PvZ 1.5 (v5.01): Pot Fight, always open: the night sky with a Gatling Pea in a pot
			Rect aRect = PotFightButton();
			bool aOver = aRect.Contains(aMouseX, aMouseY);
			g->SetColor(Color(22, 26, 74));
			g->FillRect(aRect.mX + 8, aRect.mY + 4, 90, 70);
			g->SetColor(Color(235, 235, 255));
			for (int i = 0; i < 12; i++)
				g->FillRect(aRect.mX + 12 + (i * 37) % 82, aRect.mY + 8 + (i * 23) % 60, 2, 2);
			g->SetColor(Color(255, 70, 50));   // the Zombot's eyes in the dark
			g->FillRect(aRect.mX + 72, aRect.mY + 28, 8, 6);
			g->FillRect(aRect.mX + 85, aRect.mY + 28, 8, 6);
			if (mApp->mReanimatorCache)
			{
				Graphics aIcon(*g);
				aIcon.mScaleX = aIcon.mScaleY = 0.5f;
				mApp->mReanimatorCache->DrawCachedPlant(&aIcon, aRect.mX + 16, aRect.mY + 26, SEED_FLOWERPOT, DrawVariation::VARIATION_NORMAL);
				mApp->mReanimatorCache->DrawCachedPlant(&aIcon, aRect.mX + 16, aRect.mY + 11, SEED_GATLINGPEA, DrawVariation::VARIATION_NORMAL);
			}
			g->DrawImage(aOver ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aRect.mX - 6, aRect.mY - 2);
			PvzpDrawString(g, "Pot Fight", aRect.mX + 52, aRect.mY + 96, Sexy::FONT_BRIANNETOD12, aOver ? Color(250, 40, 40) : Color(42, 42, 90), DS_ALIGN_CENTER);
			if (PotFight_Beaten(mApp))
				g->DrawImage(Sexy::IMAGE_MINIGAME_TROPHY, aRect.mX - 6, aRect.mY - 2);
			PvzpDrawString(g, "Pot Fight: fly a Gatling Pea on a Flower Pot drone and shoot Dr. Zomboss out of the night sky!", 400, 418,
				Sexy::FONT_BRIANNETOD12, Color(70, 45, 25), DS_ALIGN_CENTER);
		}
		{
			// PvZ 1.5 (v5.47): Not Very Zen Garden: the greenhouse floor, two pots and a zombie
			Rect aRect = NotZenButton();
			bool aOver = aRect.Contains(aMouseX, aMouseY);
			bool aHas[4], aOpen = false, aEmptyOver = false;
			for (int i = 0; i < 3; i++)
			{
				aHas[i] = NotZen_HasFighters(mApp, kNotZenGardens[i]);
				aOpen |= aHas[i];
				aEmptyOver |= !aHas[i] && NotZenGardenButton(i).Contains(aMouseX, aMouseY);
			}
			aHas[3] = NotZenTree_Has(mApp);   // v5.93
			bool aNoTreeOver = !aHas[3] && NotZenGardenButton(3).Contains(aMouseX, aMouseY);
			bool aTreeOver = aHas[3] && NotZenGardenButton(3).Contains(aMouseX, aMouseY);
			g->SetColor(Color(150, 200, 170));
			g->FillRect(aRect.mX + 8, aRect.mY + 4, 90, 40);
			g->SetColor(Color(165, 120, 75));
			g->FillRect(aRect.mX + 8, aRect.mY + 44, 90, 30);
			g->SetColor(Color(215, 235, 225));
			for (int i = 0; i < 4; i++)   // the greenhouse's glass
				g->FillRect(aRect.mX + 20 + i * 22, aRect.mY + 4, 2, 40);
			g->FillRect(aRect.mX + 8, aRect.mY + 22, 90, 2);
			if (mApp->mReanimatorCache)
			{
				Graphics aIcon(*g);
				aIcon.mScaleX = aIcon.mScaleY = 0.5f;
				for (int i = 0; i < 2; i++)
				{
					mApp->mReanimatorCache->DrawCachedPlant(&aIcon, aRect.mX + 8 + i * 24, aRect.mY + 34, SEED_FLOWERPOT, DrawVariation::VARIATION_ZEN_GARDEN);
					mApp->mReanimatorCache->DrawCachedPlant(&aIcon, aRect.mX + 8 + i * 24, aRect.mY + 20, i ? SEED_PEASHOOTER : SEED_SUNFLOWER, DrawVariation::VARIATION_NORMAL);
				}
				aIcon.mScaleX = aIcon.mScaleY = 0.4f;
				mApp->mReanimatorCache->DrawCachedZombie(&aIcon, aRect.mX + 58, aRect.mY + 14, ZombieType::ZOMBIE_NORMAL);
			}
			g->DrawImage(aOver && aOpen ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aRect.mX - 6, aRect.mY - 2);
			Color aText = aOver && aOpen ? Color(250, 40, 40) : Color(42, 42, 90);
			PvzpDrawString(g, "Not Very", aRect.mX + 52, aRect.mY + 88, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
			PvzpDrawString(g, "Zen Garden", aRect.mX + 52, aRect.mY + 104, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
			Color aLine(70, 45, 25);
			PvzpDrawString(g, "Not Very Zen Garden: zombies break into your Zen Garden!", 160, 476, Sexy::FONT_BRIANNETOD12, aLine, DS_ALIGN_LEFT);
			PvzpDrawString(g, aNoTreeOver ? "Get the Tree of Wisdom in Crazy Dave's shop first." :
				aTreeOver ? "Zombies eat your Tree of Wisdom smaller and smaller. Your real tree is safe." : aEmptyOver ? "Grow a plant in that garden first. A sprout is too little to fight." :
				aOpen ? "Your own plants fight them all by themselves. Pick a garden, then sit back and watch." :
				"Grow a plant in your Zen Garden first. A sprout is too little to fight.", 160, 500, Sexy::FONT_BRIANNETOD12, aTreeOver || (aOpen && !aEmptyOver && !aNoTreeOver) ? aLine : Color(170, 30, 20), DS_ALIGN_LEFT);
			for (int i = 0; i < 4; i++)   // PvZ 1.5 (v5.80, Bubba): "select night garden or sea garden"
			{
				static const char* const kNames[4] = { "Normal Garden", "Night Garden", "Sea Garden", "Tree of Wisdom" };
				static const Color kFills[4] = { Color(60, 125, 60, 230), Color(75, 55, 130, 230), Color(35, 100, 150, 230), Color(130, 85, 40, 230) };
				static const Color kLit[4] = { Color(85, 165, 80, 240), Color(110, 85, 175, 240), Color(55, 140, 195, 240), Color(175, 120, 60, 240) };
				Rect aG = NotZenGardenButton(i);
				bool aGOver = aHas[i] && aG.Contains(aMouseX, aMouseY);
				g->SetColor(!aHas[i] ? Color(95, 95, 95, 210) : aGOver ? kLit[i] : kFills[i]);
				g->FillRect(aG);
				g->SetColor(aHas[i] ? Color(255, 225, 120) : Color(140, 140, 140));
				g->DrawRect(aG);
				PvzpDrawString(g, kNames[i], aG.mX + aG.mWidth / 2, aG.mY + 22, Sexy::FONT_BRIANNETOD12, aHas[i] ? Color(255, 255, 255) : Color(175, 175, 175), DS_ALIGN_CENTER);
			}
		}
		PvzpDrawString(g, "19 Rows: 19 lanes to defend! Every lane has a lawn mower, and your seeds come back faster.", 400, 340,
			Sexy::FONT_BRIANNETOD12, Color(70, 45, 25), DS_ALIGN_CENTER);
		PvzpDrawString(g, "19 19 19!: 19 columns AND 19 rows. That's 361 tiles! You start with 1900 sun.", 400, 366,
			Sexy::FONT_BRIANNETOD12, Color(70, 45, 25), DS_ALIGN_CENTER);
		return;
	}
	if (mMiniGamePage != 1)
		return;

	Rect aRect = Zombotany3Button();
	bool aOpen = Zombotany3Open(mApp, mCheatEnableChallenges);
	bool aOver = aOpen && aRect.Contains(aMouseX, aMouseY);
	// the Zombotany picture, a bit greener
	g->SetColorizeImages(true);
	g->SetColor(aOpen ? Color(200, 255, 200) : Color(92, 92, 92));
	g->DrawImageCel(Sexy::IMAGE_CHALLENGE_THUMBNAILS, aRect.mX + 13, aRect.mY + 4, 0);
	g->SetColorizeImages(false);
	g->DrawImage(aOver ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aRect.mX - 6, aRect.mY - 2);
	Color aText = aOver ? Color(250, 40, 40) : Color(42, 42, 90);
	if (!aOpen)
		PvzpDrawString(g, "?", aRect.mX + 52, aRect.mY + 96, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
	else
	{
		PvzpDrawString(g, "Zombotany 3", aRect.mX + 52, aRect.mY + 96, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
		uint32_t* aRecords = mApp->mPlayerInfo ? mApp->mPlayerInfo->mChallengeRecords : nullptr;
		if (aRecords && aRecords[ZOMBOTANY3_RECORD] > 0)
			g->DrawImage(Sexy::IMAGE_MINIGAME_TROPHY, aRect.mX - 6, aRect.mY - 2);
	}
	// PvZ 1.5 (v3.32): Zombotany Deluxe, endless
	{
		Rect aDRect = ZombotanyDeluxeButton();
		bool aDOpen = ZombotanyDeluxe_Open(mApp, mCheatEnableChallenges);
		bool aDOver = aDOpen && aDRect.Contains(aMouseX, aMouseY);
		g->SetColorizeImages(true);
		g->SetColor(aDOpen ? Color(255, 225, 120) : Color(92, 92, 92));   // the Zombotany picture, golden
		g->DrawImageCel(Sexy::IMAGE_CHALLENGE_THUMBNAILS, aDRect.mX + 13, aDRect.mY + 4, 0);
		g->SetColorizeImages(false);
		g->DrawImage(aDOver ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aDRect.mX - 6, aDRect.mY - 2);
		Color aDText = aDOver ? Color(250, 40, 40) : Color(42, 42, 90);
		if (!aDOpen)
			PvzpDrawString(g, "?", aDRect.mX + 52, aDRect.mY + 96, Sexy::FONT_BRIANNETOD12, aDText, DS_ALIGN_CENTER);
		else
		{
			PvzpDrawString(g, "Zombotany", aDRect.mX + 52, aDRect.mY + 88, Sexy::FONT_BRIANNETOD12, aDText, DS_ALIGN_CENTER);
			PvzpDrawString(g, "Deluxe", aDRect.mX + 52, aDRect.mY + 104, Sexy::FONT_BRIANNETOD12, aDText, DS_ALIGN_CENTER);
			uint32_t* aRecords = mApp->mPlayerInfo ? mApp->mPlayerInfo->mChallengeRecords : nullptr;
			if (aRecords && aRecords[ZT_DELUXE_RECORD] > 0)
				PvzpDrawString(g, std::format("Best: {} {}", aRecords[ZT_DELUXE_RECORD], aRecords[ZT_DELUXE_RECORD] == 1 ? "flag" : "flags"),
					aDRect.mX + 52, aDRect.mY + 128, Sexy::FONT_BRIANNETOD12, Color(255, 240, 0), DS_ALIGN_CENTER);
		}
		PvzpDrawString(g, "Zombotany Deluxe (endless, beat Zombotany 2 to open): plant zombies round after round!", 400, 340,
			Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
		PvzpDrawString(g, "Sunflower Zombies make zombies, Twin Sunflowers make more, Cherry Bomb Zombies pop like Jacks,", 400, 362,
			Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
		PvzpDrawString(g, "Snow Pea Zombies slow your plants, Repeater Zombies shoot twice, Chomper Zombies swallow plants,", 400, 384,
			Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
		PvzpDrawString(g, "...and lots more plant zombies. Pick a map to play it on:", 400, 406,
			Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
		// v3.39 (Bubba): one button per map
		for (int i = 0; i < NUM_ZTD_WORLDS; i++)
		{
			Rect aW = ZombotanyDeluxeWorldButton(i);
			bool aWOver = aDOpen && aW.Contains(aMouseX, aMouseY);
			g->SetColor(aDOpen ? (aWOver ? Color(120, 90, 30, 230) : Color(70, 50, 20, 210)) : Color(60, 60, 60, 200));
			g->FillRect(aW);
			g->SetColor(aDOpen ? Color(255, 225, 120) : Color(120, 120, 120));
			g->DrawRect(aW);
			PvzpDrawString(g, ZombotanyDeluxe_WorldName(i), aW.mX + aW.mWidth / 2, aW.mY + 23, Sexy::FONT_BRIANNETOD12,
				aDOpen ? (aWOver ? Color(255, 255, 255) : Color(255, 240, 0)) : Color(150, 150, 150), DS_ALIGN_CENTER);
		}
	}
	// PvZ 1.5 (v3.85): Magic Paintbrush, always open
	{
		Rect aPRect = PaintbrushButton();
		bool aPOver = aPRect.Contains(aMouseX, aMouseY);
		g->SetColorizeImages(true);
		g->SetColor(Color(255, 170, 230));   // the first thumbnail, pink
		g->DrawImageCel(Sexy::IMAGE_CHALLENGE_THUMBNAILS, aPRect.mX + 13, aPRect.mY + 4, 0);
		g->SetColorizeImages(false);
		static const Color kDabs[4] = { Color(220, 30, 30), Color(255, 225, 0), Color(40, 170, 40), Color(30, 90, 230) };
		for (int i = 0; i < 4; i++)
		{
			g->SetColor(kDabs[i]);
			g->FillRect(aPRect.mX + 20 + i * 17, aPRect.mY + 56 + (i % 2) * 6, 12, 10);   // paint dabs
		}
		g->DrawImage(aPOver ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aPRect.mX - 6, aPRect.mY - 2);
		Color aPText = aPOver ? Color(250, 40, 40) : Color(42, 42, 90);
		PvzpDrawString(g, "Magic", aPRect.mX + 52, aPRect.mY + 88, Sexy::FONT_BRIANNETOD12, aPText, DS_ALIGN_CENTER);
		PvzpDrawString(g, "Paintbrush", aPRect.mX + 52, aPRect.mY + 104, Sexy::FONT_BRIANNETOD12, aPText, DS_ALIGN_CENTER);
		uint32_t* aRecords = mApp->mPlayerInfo ? mApp->mPlayerInfo->mChallengeRecords : nullptr;
		if (aRecords && aRecords[PAINTBRUSH_RECORD] > 0)
			g->DrawImage(Sexy::IMAGE_MINIGAME_TROPHY, aPRect.mX - 6, aPRect.mY - 2);
		if (!FusionLabButton().Contains(aMouseX, aMouseY) && !RandomRunButton().Contains(aMouseX, aMouseY))
			PvzpDrawString(g, "Magic Paintbrush: paint your plants! 25 sun with main colors, 100 with the color wheel.", 400, 236,
				Sexy::FONT_BRIANNETOD12, Color(255, 200, 240), DS_ALIGN_CENTER);
	}
	// PvZ 1.5 (v3.88): Fusion Lab, always open
	{
		Rect aFRect = FusionLabButton();
		bool aFOver = aFRect.Contains(aMouseX, aMouseY);
		g->SetColorizeImages(true);
		g->SetColor(Color(170, 255, 150));   // the first thumbnail, lab green
		g->DrawImageCel(Sexy::IMAGE_CHALLENGE_THUMBNAILS, aFRect.mX + 13, aFRect.mY + 4, 0);
		g->SetColorizeImages(false);
		Graphics aIcon(*g);
		aIcon.mScaleX = aIcon.mScaleY = 0.35f;
		mApp->mReanimatorCache->DrawCachedPlant(&aIcon, aFRect.mX + 18, aFRect.mY + 30, SEED_PEASHOOTER, DrawVariation::VARIATION_NORMAL);
		mApp->mReanimatorCache->DrawCachedPlant(&aIcon, aFRect.mX + 60, aFRect.mY + 30, SEED_PEASHOOTER, DrawVariation::VARIATION_NORMAL);
		PvzpDrawString(g, "+", aFRect.mX + 54, aFRect.mY + 58, Sexy::FONT_HOUSEOFTERROR16, Color(255, 255, 120), DS_ALIGN_CENTER);
		g->DrawImage(aFOver ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aFRect.mX - 6, aFRect.mY - 2);
		Color aFText = aFOver ? Color(250, 40, 40) : Color(42, 42, 90);
		PvzpDrawString(g, "Fusion", aFRect.mX + 52, aFRect.mY + 88, Sexy::FONT_BRIANNETOD12, aFText, DS_ALIGN_CENTER);
		PvzpDrawString(g, "Lab", aFRect.mX + 52, aFRect.mY + 104, Sexy::FONT_BRIANNETOD12, aFText, DS_ALIGN_CENTER);
		if (aFOver)
			PvzpDrawString(g, "Fusion Lab: only basic plants! Plant one on another to fuse them into strong ones.", 400, 236,
				Sexy::FONT_BRIANNETOD12, Color(200, 255, 150), DS_ALIGN_CENTER);
	}
	// PvZ 1.5 (v4.34): Random Run, always open
	{
		Rect aRRect = RandomRunButton();
		bool aROver = aRRect.Contains(aMouseX, aMouseY);
		g->SetColorizeImages(true);
		g->SetColor(Color(255, 220, 140));   // the first thumbnail, gold
		g->DrawImageCel(Sexy::IMAGE_CHALLENGE_THUMBNAILS, aRRect.mX + 13, aRRect.mY + 4, 0);
		g->SetColorizeImages(false);
		g->SetColor(Color(250, 250, 250));
		g->FillRect(aRRect.mX + 34, aRRect.mY + 22, 36, 36);   // a die
		g->SetColor(Color(40, 40, 40));
		for (int d = 0; d < 5; d++)
		{
			static const int kPips[5][2] = { {8, 8}, {24, 8}, {16, 16}, {8, 24}, {24, 24} };
			g->FillRect(aRRect.mX + 34 + kPips[d][0] - 2, aRRect.mY + 22 + kPips[d][1] - 2, 6, 6);
		}
		g->DrawImage(aROver ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aRRect.mX - 6, aRRect.mY - 2);
		Color aRText = aROver ? Color(250, 40, 40) : Color(42, 42, 90);
		PvzpDrawString(g, "Random", aRRect.mX + 52, aRRect.mY + 88, Sexy::FONT_BRIANNETOD12, aRText, DS_ALIGN_CENTER);
		PvzpDrawString(g, "Run", aRRect.mX + 52, aRRect.mY + 104, Sexy::FONT_BRIANNETOD12, aRText, DS_ALIGN_CENTER);
		if (aROver)
			PvzpDrawString(g, std::format("Random Run: a new random map, plants and zombies every time! Best score: {}", Daily_RandomBest(mApp)),
				400, 236, Sexy::FONT_BRIANNETOD12, Color(255, 230, 150), DS_ALIGN_CENTER);
	}
	// PvZ 1.5 (v4.44): Lights Out!, always open
	{
		Rect aLRect = LightsOutButton();
		bool aLOver = aLRect.Contains(aMouseX, aMouseY);
		g->SetColor(Color(0, 0, 0));
		g->FillRect(aLRect.mX + 8, aLRect.mY + 4, 90, 70);
		g->SetColor(Color(150, 200, 90));   // a round patch of light on the lawn
		for (int y = -26; y <= 26; y += 2)
		{
			int aHalf = static_cast<int>(sqrtf(26.0f * 26.0f - y * y));
			g->FillRect(aLRect.mX + 53 - aHalf, aLRect.mY + 39 + y, aHalf * 2, 2);
		}
		Graphics aIcon(*g);
		aIcon.mScaleX = aIcon.mScaleY = 0.45f;
		mApp->mReanimatorCache->DrawCachedPlant(&aIcon, aLRect.mX + 34, aLRect.mY + 20, SEED_PLANTERN, DrawVariation::VARIATION_NORMAL);
		g->DrawImage(aLOver ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aLRect.mX - 6, aLRect.mY - 2);
		Color aLText = aLOver ? Color(250, 40, 40) : Color(42, 42, 90);
		PvzpDrawString(g, "Lights", aLRect.mX + 52, aLRect.mY + 88, Sexy::FONT_BRIANNETOD12, aLText, DS_ALIGN_CENTER);
		PvzpDrawString(g, "Out!", aLRect.mX + 52, aLRect.mY + 104, Sexy::FONT_BRIANNETOD12, aLText, DS_ALIGN_CENTER);
		PvzpDrawString(g, "Lights Out! It's pitch black, and your mouse is the light.", 312, 505, Sexy::FONT_BRIANNETOD12, Color(255, 240, 170), DS_ALIGN_LEFT);
		PvzpDrawString(g, "Planterns and Jalapenos help you see. Plants come on a belt.", 312, 527, Sexy::FONT_BRIANNETOD12, Color(255, 240, 170), DS_ALIGN_LEFT);
	}
	// PvZ 1.5 (v4.69): 19 Columns, always open
	{
		Rect aCRect = LongLawnButton();
		bool aCOver = aCRect.Contains(aMouseX, aMouseY);
		g->SetColor(Color(120, 190, 235));
		g->FillRect(aCRect.mX + 8, aCRect.mY + 4, 90, 70);
		for (int c = 0; c < 19; c++)   // a tiny lawn with all 19 columns
			for (int r = 0; r < 5; r++)
			{
				g->SetColor((c + r) % 2 ? Color(60, 140, 40) : Color(85, 175, 55));
				g->FillRect(aCRect.mX + 15 + c * 4, aCRect.mY + 26 + r * 8, 4, 8);
			}
		g->DrawImage(aCOver ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aCRect.mX - 6, aCRect.mY - 2);
		Color aCText = aCOver ? Color(250, 40, 40) : Color(42, 42, 90);
		PvzpDrawString(g, "19", aCRect.mX + 52, aCRect.mY + 88, Sexy::FONT_BRIANNETOD12, aCText, DS_ALIGN_CENTER);
		PvzpDrawString(g, "Columns", aCRect.mX + 52, aCRect.mY + 104, Sexy::FONT_BRIANNETOD12, aCText, DS_ALIGN_CENTER);
		PvzpDrawString(g, "19 Columns: a super long lawn! Some plants get buffs there.", 312, 549, Sexy::FONT_BRIANNETOD12, Color(200, 255, 170), DS_ALIGN_LEFT);
	}
	PvzpDrawString(g, "Zombotany 3: beat Zombotany 2 to open.", 400, 260, Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
	PvzpDrawString(g, "Lobbed shots bounce off Umbrella Leaf Zombies, peas fly over tiny Puff-shroom Zombies,", 400, 285,
		Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
	PvzpDrawString(g, "and Imitater Zombies make a hypnotized plant every 45 seconds!", 400, 305,
		Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
}

// PvZ 1.5 (v2.79): page 2 of the Puzzles, Vasebreaker and I, Zombie on Day / Fog / Roof / Blizzard. PAGE 1 / PAGE 2
// tabs at the bottom, in the same spot as the Mini-games ones (a guess).
static constexpr int kNumPuzzlePages = 4;   // v2.93: page 3 is I, Zombie Endless Deluxe (v2.96: page 4 Vasebreaker Endless Deluxe)
static Rect PuzzleTab(int i) { return Rect(300 + i * 110, 568, 100, 28); }
static Rect PuzzleWorldButton(bool theIZombie, int i) { return Rect(38 + i * 155, theIZombie ? 335 : 125, 104, 115); }   // v2.80: 5 columns

bool ChallengeScreen::PuzzleWorldOpen(bool theIZombie)
{
	return mCheatEnableChallenges || mApp->HasBeatenChallenge(theIZombie ? GAMEMODE_PUZZLE_I_ZOMBIE_9 : GAMEMODE_SCARY_POTTER_9);
}

void ChallengeScreen::DrawPuzzlePage2(Graphics* g)
{
	int aMouseX = mWidgetManager ? mWidgetManager->mLastMouseX - mX : -1, aMouseY = mWidgetManager ? mWidgetManager->mLastMouseY - mY : -1;
	for (int i = 0; i < kNumPuzzlePages; i++)
	{
		Rect aTab = PuzzleTab(i);
		bool aOn = mPuzzlePage == i;
		PvzpDrawString(g, std::format("PAGE {}", i + 1), aTab.mX + aTab.mWidth / 2, aTab.mY + 20, Sexy::FONT_BRIANNETOD16,
			aOn ? Color(64, 64, 64) : aTab.Contains(aMouseX, aMouseY) ? Color(220, 220, 0) : Color(255, 240, 0), DS_ALIGN_CENTER);
	}
	if (mPuzzlePage == 2)
	{
		IZDeluxe_DrawPicker(g, mApp, aMouseX, aMouseY);   // v2.93
		return;
	}
	if (mPuzzlePage == 3)
	{
		VaseDeluxe_DrawPage(g, mApp, aMouseX, aMouseY);   // v2.96
		return;
	}
	if (mPuzzlePage != 1)
		return;

	static const Color kTints[NUM_PUZZLE_WORLDS] = { Color(255, 255, 255), Color(255, 250, 200), Color(165, 175, 200), Color(255, 210, 185),
		Color(200, 225, 255), Color(170, 220, 255) };
	uint32_t* aRecords = mApp->mPlayerInfo ? mApp->mPlayerInfo->mChallengeRecords : nullptr;
	for (int aKind = 0; aKind < 2; aKind++)
	{
		bool aIZombie = aKind == 1;
		bool aOpen = PuzzleWorldOpen(aIZombie);
		const char* aName = aIZombie ? "I, Zombie" : "Vasebreaker";
		Rect aFirst = PuzzleWorldButton(aIZombie, 0);
		PvzpDrawString(g, aOpen ? std::format("{} on other worlds", aName) : std::format("Beat {} 9 to open these", aName),
			400, aFirst.mY - 12, Sexy::FONT_BRIANNETOD16, Color(255, 240, 0), DS_ALIGN_CENTER);
		for (int i = 0; i < NUM_PUZZLE_WORLD_LEVELS; i++)
		{
			Rect aRect = PuzzleWorldButton(aIZombie, i);
			int aWorld = PuzzleWorlds_ScreenWorld(i);
			bool aOver = aOpen && aRect.Contains(aMouseX, aMouseY);
			g->SetColorizeImages(true);
			g->SetColor(aOpen ? kTints[aWorld] : Color(92, 92, 110));
			g->DrawImageCel(Sexy::IMAGE_CHALLENGE_THUMBNAILS, aRect.mX + 13, aRect.mY + 4, aIZombie ? 11 : 10);
			g->SetColorizeImages(false);
			if (aOpen && aWorld == PUZZLE_WORLD_FOG)
			{
				g->SetColor(Color(200, 210, 230, 110));   // a fog band over the right of the picture
				g->FillRect(aRect.mX + 50, aRect.mY + 6, 40, 72);
			}
			if (aOpen && aWorld == PUZZLE_WORLD_POOL)
			{
				g->SetColor(Color(60, 140, 230, 110));   // a strip of pool across the middle
				g->FillRect(aRect.mX + 16, aRect.mY + 34, 74, 18);
			}
			if (aOpen && aWorld == PUZZLE_WORLD_BLIZZARD)
			{
				for (int f = 0; f < 14; f++)   // snowflakes
				{
					int aFx = aRect.mX + 16 + (f * 37 + aKind * 11) % 74;
					int aFy = aRect.mY + 8 + (f * 23 + mApp->mUpdateCount / 6 + f * 7) % 70;
					g->SetColor(Color(255, 255, 255, 220));
					g->FillRect(aFx, aFy, 3, 3);
				}
			}
			g->DrawImage(aOver ? Sexy::IMAGE_CHALLENGE_WINDOW : Sexy::IMAGE_CHALLENGE_WINDOW_HIGHLIGHT, aRect.mX - 6, aRect.mY - 2);
			Color aText = aOver ? Color(250, 40, 40) : Color(42, 42, 90);
			if (!aOpen)
				PvzpDrawString(g, "?", aRect.mX + 52, aRect.mY + 96, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
			else
			{
				// v2.80: their own names, with the world under the picture's top
				PvzpDrawString(g, PuzzleWorlds_LevelName(aIZombie, aWorld, 0), aRect.mX + 52, aRect.mY + 88, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
				PvzpDrawString(g, PuzzleWorlds_LevelName(aIZombie, aWorld, 1), aRect.mX + 52, aRect.mY + 104, Sexy::FONT_BRIANNETOD12, aText, DS_ALIGN_CENTER);
				PvzpDrawString(g, PuzzleWorlds_WorldName(aWorld), aRect.mX + 52, aRect.mY + 20, Sexy::FONT_BRIANNETOD12, Color(255, 255, 255), DS_ALIGN_CENTER);
				if (aRecords && aRecords[PuzzleWorlds_RecordSlot(aIZombie, aWorld)] > 0)
					g->DrawImage(Sexy::IMAGE_MINIGAME_TROPHY, aRect.mX - 6, aRect.mY - 2);
			}
		}
	}
	PvzpDrawString(g, "The Pool has water lanes, Fog hides what's coming, the Roof needs lobbers, and a Blizzard slows your plants!", 400, 480,
		Sexy::FONT_BRIANNETOD12, Color(220, 230, 255), DS_ALIGN_CENTER);
}

// PvZ 1.5 (v3.51): scroll the I, Zombie Endless Deluxe zombie picker (Puzzle page 3)
void ChallengeScreen::MouseWheel(int theDelta)
{
	Widget::MouseWheel(theDelta);
	if (mPageIndex == CHALLENGE_PAGE_PUZZLE && mPuzzlePage == 2 && !Leaderboard_IsOpen())
		IZDeluxe_PickerWheel(theDelta);
}

void ChallengeScreen::MouseDrag(int x, int y)
{
	Widget::MouseDrag(x, y);
	if (mPageIndex == CHALLENGE_PAGE_PUZZLE && mPuzzlePage == 2)
		IZDeluxe_PickerDrag(x, y);
}

void ChallengeScreen::MouseUp(int x, int y, int theClickCount)
{
	Widget::MouseUp(x, y, theClickCount);
	IZDeluxe_PickerUp();
}

// PvZ 1.5 (v3.52): which leaderboard this page opens on, or -1 (not an Endless Deluxe page)
int ChallengeScreen::LeaderboardPage()
{
	if (mPageIndex == CHALLENGE_PAGE_PUZZLE && mPuzzlePage == 2)
		return LB_IZ_DELUXE;
	if (mPageIndex == CHALLENGE_PAGE_PUZZLE && mPuzzlePage == 3)
		return LB_VASE_DELUXE;
	if (mPageIndex == CHALLENGE_PAGE_SURVIVAL && mSurvivalPage == 3)
		return LB_SURVIVAL_NORMAL;
	if (mPageIndex == CHALLENGE_PAGE_CHALLENGE && mMiniGamePage == 1)
		return LB_ZTD_FIRST;
	if (mPageIndex == CHALLENGE_PAGE_LIMBO)
		return LB_TREE_OF_WISDOM;   // PvZ 1.5 (v3.76): the Tree of Wisdom is on the Limbo page
	return -1;
}

void ChallengeScreen::MouseDown(int x, int y, int theClickCount)
{
	Widget::MouseDown(x, y, theClickCount);

	// PvZ 1.5 (v3.52): the leaderboard panel takes every click while it's open
	if (Leaderboard_IsOpen())
	{
		Leaderboard_Click(mApp, x, y);
		return;
	}
	if (LeaderboardPage() >= 0 && Leaderboard_ButtonHit(x, y))
	{
		mApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
		Leaderboard_Open(mApp, LeaderboardPage());
		return;
	}

	if (mPageIndex == CHALLENGE_PAGE_PUZZLE)
	{
		// PvZ 1.5 (v2.79): Puzzle page tabs and the world buttons
		for (int i = 0; i < kNumPuzzlePages; i++)
		{
			if (PuzzleTab(i).Contains(x, y) && mPuzzlePage != i)
			{
				mApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
				mPuzzlePage = i;
				UpdateButtons();
				return;
			}
		}
		if (mPuzzlePage == 2)
		{
			// v2.93: I, Zombie Endless Deluxe's zombie picker
			if (IZDeluxe_PickerClick(mApp, x, y) == 1)
			{
				LawnApp* aApp = mApp;
				aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
				aApp->KillChallengeScreen();   // deletes this screen
				IZDeluxe_Start(aApp);
			}
			return;
		}
		if (mPuzzlePage == 3)
		{
			// v2.96: Vasebreaker Endless Deluxe (v2.97: a random world each round)
			if (VaseDeluxe_PageClick(mApp, x, y))
			{
				LawnApp* aApp = mApp;
				aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
				aApp->KillChallengeScreen();   // deletes this screen
				VaseDeluxe_Start(aApp);
			}
			return;
		}
		if (mPuzzlePage == 1)
		{
			for (int aKind = 0; aKind < 2; aKind++)
			{
				for (int i = 0; i < NUM_PUZZLE_WORLD_LEVELS; i++)
				{
					if (!PuzzleWorldButton(aKind == 1, i).Contains(x, y))
						continue;
					if (!PuzzleWorldOpen(aKind == 1))
					{
						mApp->PlaySample(Sexy::SOUND_BUZZER);
						return;
					}
					LawnApp* aApp = mApp;
					aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
					aApp->KillChallengeScreen();   // deletes this screen
					PuzzleWorlds_Start(aApp, aKind == 1, PuzzleWorlds_ScreenWorld(i));
					return;
				}
			}
		}
	}

	if (mPageIndex == CHALLENGE_PAGE_CHALLENGE)
	{
		// PvZ 1.5 (v2.76): Mini-games page tabs and Zombotany 3
		for (int i = 0; i < kNumMiniGamePages; i++)
		{
			if (MiniGameTab(i).Contains(x, y) && mMiniGamePage != i)
			{
				mApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
				mMiniGamePage = i;
				UpdateButtons();
				return;
			}
		}
		if (mMiniGamePage == 1 && Zombotany3Button().Contains(x, y))
		{
			if (!Zombotany3Open(mApp, mCheatEnableChallenges))
			{
				mApp->PlaySample(Sexy::SOUND_BUZZER);
				return;
			}
			LawnApp* aApp = mApp;
			aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
			aApp->KillChallengeScreen();   // deletes this screen
			Zombotany3_Start(aApp);
			return;
		}
		if (mMiniGamePage == 1 && RandomRunButton().Contains(x, y))   // PvZ 1.5 (v4.34)
		{
			LawnApp* aApp = mApp;
			aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
			aApp->KillChallengeScreen();
			Daily_StartRandom(aApp);
			return;
		}
		if (mMiniGamePage == 1 && LightsOutButton().Contains(x, y))   // PvZ 1.5 (v4.44)
		{
			LawnApp* aApp = mApp;
			aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
			aApp->KillChallengeScreen();
			Cheats_StartLightsOut(aApp);
			return;
		}
		if (mMiniGamePage == 1 && LongLawnButton().Contains(x, y))   // PvZ 1.5 (v4.69)
		{
			LawnApp* aApp = mApp;
			aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
			aApp->KillChallengeScreen();
			Cheats_StartLongLawn(aApp, true, false);
			return;
		}
		for (bool aCols : { false, true })   // PvZ 1.5 (v4.73): 19 Rows and 19 19 19!
		{
			if (mMiniGamePage != 2 || !LongRowsButton(aCols).Contains(x, y))
				continue;
			LawnApp* aApp = mApp;
			aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
			aApp->KillChallengeScreen();
			Cheats_StartLongLawn(aApp, aCols, true);
			return;
		}
		if (mMiniGamePage == 2 && PotFightButton().Contains(x, y))   // PvZ 1.5 (v5.01): over this screen, like Chess
		{
			mApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
			PotFight_Open(mApp);
			return;
		}
		if (mMiniGamePage == 2 && NotZenButton().Contains(x, y))   // PvZ 1.5 (v5.47)
		{
			for (GardenType aGarden : kNotZenGardens)   // the picture: the first garden with somebody in it
				if (NotZen_HasFighters(mApp, aGarden))
				{
					StartNotZenIn(mApp, aGarden);
					return;
				}
			mApp->PlaySample(Sexy::SOUND_BUZZER);
			return;
		}
		if (mMiniGamePage == 2 && NotZenGardenButton(3).Contains(x, y))   // PvZ 1.5 (v5.93)
		{
			if (NotZenTree_Has(mApp))
				StartNotZenTree(mApp);
			else
				mApp->PlaySample(Sexy::SOUND_BUZZER);
			return;
		}
		for (int i = 0; mMiniGamePage == 2 && i < 3; i++)   // PvZ 1.5 (v5.80)
		{
			if (!NotZenGardenButton(i).Contains(x, y))
				continue;
			if (NotZen_HasFighters(mApp, kNotZenGardens[i]))
				StartNotZenIn(mApp, kNotZenGardens[i]);
			else
				mApp->PlaySample(Sexy::SOUND_BUZZER);
			return;
		}
		if (mMiniGamePage == 2 && ThunderstrikeButton().Contains(x, y))   // PvZ 1.5 (v4.92)
		{
			LawnApp* aApp = mApp;
			aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
			aApp->KillChallengeScreen();
			Cheats_StartThunderstrike(aApp);
			return;
		}
		if (mMiniGamePage == 2 && AllOutButton().Contains(x, y))   // PvZ 1.5 (v4.81)
		{
			LawnApp* aApp = mApp;
			aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
			aApp->KillChallengeScreen();
			Cheats_StartAllOut(aApp);
			return;
		}
		if (mMiniGamePage == 1 && FusionLabButton().Contains(x, y))   // PvZ 1.5 (v3.88)
		{
			LawnApp* aApp = mApp;
			aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
			aApp->KillChallengeScreen();
			Cheats_StartFusionLab(aApp);
			return;
		}
		if (mMiniGamePage == 1 && PaintbrushButton().Contains(x, y))   // PvZ 1.5 (v3.85)
		{
			LawnApp* aApp = mApp;
			aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
			aApp->KillChallengeScreen();
			Paintbrush_Start(aApp);
			return;
		}
		if (mMiniGamePage == 1 && ZombotanyDeluxeButton().Contains(x, y))   // PvZ 1.5 (v3.32)
		{
			if (!ZombotanyDeluxe_Open(mApp, mCheatEnableChallenges))
			{
				mApp->PlaySample(Sexy::SOUND_BUZZER);
				return;
			}
			LawnApp* aApp = mApp;
			aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
			aApp->KillChallengeScreen();
			ZombotanyDeluxe_Start(aApp);
			return;
		}
		for (int i = 0; mMiniGamePage == 1 && i < NUM_ZTD_WORLDS; i++)   // PvZ 1.5 (v3.39): its maps
		{
			if (!ZombotanyDeluxeWorldButton(i).Contains(x, y))
				continue;
			if (!ZombotanyDeluxe_Open(mApp, mCheatEnableChallenges))
			{
				mApp->PlaySample(Sexy::SOUND_BUZZER);
				return;
			}
			LawnApp* aApp = mApp;
			aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
			aApp->KillChallengeScreen();
			ZombotanyDeluxe_Start(aApp, i);
			return;
		}
	}

	if (mPageIndex == CHALLENGE_PAGE_SURVIVAL)
	{
		// PvZ 1.5 (v2.70): survival page tabs and the Blizzard buttons
		for (int i = 0; i < kNumSurvivalPages; i++)
		{
			if (SurvivalTab(i).Contains(x, y) && mSurvivalPage != i)
			{
				mApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
				mSurvivalPage = i;
				UpdateButtons();
				return;
			}
		}
		if (mSurvivalPage == 3)
		{
			for (int i = 0; i < NUM_SD_VERSIONS; i++)   // v3.03
			{
				if (!SurvivalDeluxeButton(i).Contains(x, y))
					continue;
				if (!mCheatEnableChallenges && !SurvivalDeluxe_Open(mApp))
				{
					mApp->PlaySample(Sexy::SOUND_BUZZER);
					return;
				}
				LawnApp* aApp = mApp;
				aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
				aApp->KillChallengeScreen();   // deletes this screen
				SurvivalDeluxe_Start(aApp, i);
				return;
			}
		}
		if (mSurvivalPage == 2)
		{
			for (int i = 0; i < NUM_LAST_STAND_BOARDS - 1; i++)   // v2.75
			{
				if (!LastStandButton(i).Contains(x, y))
					continue;
				if (!LastStandOpen())
				{
					mApp->PlaySample(Sexy::SOUND_BUZZER);
					return;
				}
				LawnApp* aApp = mApp;
				aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
				aApp->KillChallengeScreen();   // deletes this screen
				Cheats_StartLastStandBoard(aApp, LAST_STAND_DAY + i);
				return;
			}
		}
		if (mSurvivalPage == 1)
		{
			for (int i = 0; i < kNumPage2Buttons; i++)
			{
				if (!BlizzardButton(i).Contains(x, y))
					continue;
				if (!BlizzardOpen(i))
				{
					mApp->PlaySample(Sexy::SOUND_BUZZER);
					return;
				}
				LawnApp* aApp = mApp;
				aApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
				aApp->KillChallengeScreen();   // deletes this screen
				if (i == 2)
					Cheats_StartLastStandEndless(aApp);   // v2.73
				else if (i == 3)
					Cheats_StartZombossEndless(aApp);     // v2.73
				else
					Cheats_StartBlizzardSurvival(aApp, i == 1);
				return;
			}
		}
	}

	if (mLimboPageUnlocked)
		return;

	constexpr uint32_t MAX_GAP_TICKS = 20; // 200 ms at 100 update ticks/sec
	constexpr int CLICKS_NEEDED = 5;

	uint32_t aNow = mApp->mUpdateCount;
	if (aNow - mLastClickUpdateCnt > MAX_GAP_TICKS)
		mClickCount = 0;
	mLastClickUpdateCnt = aNow;
	mClickCount++;
	if (mClickCount >= CLICKS_NEEDED)
	{
		mLimboPageUnlocked = true;
		UpdateButtons();
	}
}
