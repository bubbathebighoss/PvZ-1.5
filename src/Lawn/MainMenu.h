#pragma once
// PvZ 1.5 (v5.29, Bubba): the new main menu, a calm evening by a pond, and the first page of the More menu in the same look.
// This file only draws and says where the buttons are: GameSelector.cpp still owns the vanilla buttons and what they do,
// Cheats.cpp the MORE / VERSUS / DAILY ones. The pictures (MainMenuImages.h) are made by tools/pvz15/gen_main_menu.py,
// and its spots must match the ones in MainMenu_Rect / MainMenu_MoreRect.
#include "misc/Rect.h"
#include "graphics/Color.h"
#include <string>

namespace Sexy { class Graphics; }

enum MainMenuButton
{
    MENU_ADVENTURE, MENU_MINIGAMES, MENU_PUZZLE, MENU_SURVIVAL, MENU_MORE,
    MENU_DAILY, MENU_VERSUS,
    MENU_ZEN_GARDEN, MENU_ALMANAC, MENU_SHOP, MENU_ACHIEVEMENTS, MENU_ZOMBATAR,
    MENU_OPTIONS, MENU_HELP, MENU_QUIT,
    NUM_MENU_BUTTONS
};

struct MainMenuLook
{
    bool         mLocked[NUM_MENU_BUTTONS] = {};
    int          mOver = -1;            // the button under the mouse
    bool         mDown = false;         // ... and it is being pressed
    Sexy::Color  mAdventureColor = Sexy::Color(255, 255, 255);   // it blinks while a game starts
    std::string  mLevel;                // "5-10" on the Adventure button
    std::string  mPlayer;
    bool         mNewToday = false;     // today's Daily Challenge wasn't played yet
};

constexpr int MENU_OPEN_TICKS = 55;     // the buttons slide in
constexpr int NUM_MORE_CARDS = 9;
constexpr int MORE_BACK = NUM_MORE_CARDS;

void        MainMenu_Open();                        // a new menu: the buttons slide in again
void        MainMenu_Update(bool theMoreIsOpen);    // once a tick
bool        MainMenu_IsOpen();                      // the buttons are in place
Sexy::Rect  MainMenu_Rect(int theButton);
Sexy::Rect  MainMenu_NameRect();                    // "Hi, Bubba", to change player
void        MainMenu_Draw(Sexy::Graphics* g, const MainMenuLook& theLook);
Sexy::Rect  MainMenu_MoreRect(int theCard);         // 0..8 the cards, then MORE_BACK
void        MainMenu_DrawMore(Sexy::Graphics* g, const std::string& thePlayer, int theMouseX, int theMouseY);
