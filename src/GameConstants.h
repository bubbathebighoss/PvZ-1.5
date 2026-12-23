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

#ifndef PVZP_GAMECONSTANTS_H
#define PVZP_GAMECONSTANTS_H

constexpr const double PI = 3.141592653589793;

// Constants
constexpr const int MAX_GRID_SIZE_X = 9;
constexpr const int MAX_GRID_SIZE_Y = 6;
// PvZ 1.5 (v4.69): the lawn of the level being played. 9 columns that fit the screen everywhere but in the 19 Columns
// mini-game (LongLawn.cpp), where the lawn is longer and the screen scrolls over it.
constexpr const int MAX_LAWN_COLS = 25;     // for arrays (v4.80, Bubba: up to 25 in Sandbox and the Map Editor, 19 before)
constexpr const int MAX_LAWN_ROWS = 25;     // for arrays (v4.73: 19 Rows and 19 19 19!)
inline int gLawnCols = MAX_GRID_SIZE_X;
inline int gLawnRows = MAX_GRID_SIZE_Y;     // 6 (the 6th is dirt on a 5 lane lawn), or the real number of lanes on a tall lawn
inline bool gLawnTall = false;              // v4.80: more lanes than the level's own lawn has
inline int gLawnLaneH = 100;                // v4.80: a lane's height (85 on a pool or roof lawn) and how many lanes the
inline int gLawnBase = 5;                   // normal lawn has. Only for tall lawns.
inline int gLawnCam = 0;                    // lawn x at the screen's left edge
inline int gLawnCamY = 0;                   // lawn y at the screen's top
inline int LawnCols() { return gLawnCols; }
inline int LawnExtra() { return (gLawnCols - MAX_GRID_SIZE_X) * 80; }   // pixels longer than the normal lawn
inline int LawnRight() { return 800 + LawnExtra(); }                    // instead of BOARD_WIDTH, for things on the lawn
inline int LawnCam() { return gLawnCam; }
// v4.73: the same for the rows. LawnRows() is for loops over the lanes (check mPlantRow for dirt), LawnLanes() counts real lanes.
inline int LawnRows() { return gLawnRows; }
inline bool LawnTall() { return gLawnTall; }
inline int LawnLanes(bool theSixLanes) { return gLawnTall ? gLawnRows : theSixLanes ? 6 : 5; }
inline int LawnExtraY() { return gLawnTall ? (gLawnRows - gLawnBase) * gLawnLaneH : 0; }   // pixels taller than the normal lawn
inline int LawnBottom() { return 600 + LawnExtraY(); }                 // instead of BOARD_HEIGHT, for things on the lawn
inline int LawnCamY() { return gLawnCamY; }
constexpr const int BOARD_WIDTH = 800;
constexpr const int BOARD_HEIGHT = 600;
constexpr const int WIDE_BOARD_WIDTH = 800;
constexpr const int BOARD_OFFSET = 220;
constexpr const int BOARD_EDGE = -100;
constexpr const int BOARD_IMAGE_WIDTH_OFFSET = 1180;
constexpr const int BOARD_ICE_START = 800;
constexpr const int LAWN_XMIN = 40;
constexpr const int LAWN_YMIN = 80;
constexpr const int HIGH_GROUND_HEIGHT = 30;

constexpr const int SEEDBANK_MAX = 10;
constexpr const int SEED_BANK_OFFSET_X = 0;
constexpr const int SEED_BANK_OFFSET_X_END = 10;
constexpr const int SEED_CHOOSER_OFFSET_Y = 516;
constexpr const int SEED_PACKET_WIDTH = 50;
constexpr const int SEED_PACKET_HEIGHT = 70;

// About levels
constexpr const int ADVENTURE_AREAS = 5;
constexpr const int LEVELS_PER_AREA = 10;
constexpr const int NUM_LEVELS = ADVENTURE_AREAS * LEVELS_PER_AREA;
constexpr const int FINAL_LEVEL = NUM_LEVELS;
constexpr const int LAST_STAND_FLAGS = 5;
constexpr const int SURVIVAL_NORMAL_FLAGS = 5;
constexpr const int SURVIVAL_HARD_FLAGS = 10;

#endif
