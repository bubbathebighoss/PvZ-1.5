// PvZ 1.5 (v5.29, Bubba): the new main menu (see MainMenu.h)
#include "MainMenu.h"
#include "MainMenuImages.h"
#include "../LawnApp.h"
#include "graphics/Graphics.h"
#include "PlantFood.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "FileSystem.h"
#include "graphics/GLImage.h"
#include "misc/SexyMatrix.h"
#include <algorithm>
#include <cmath>
#include <format>
#include <fstream>
#include <memory>

using namespace Sexy;

namespace
{
    constexpr float SHEET = 2.0f;          // the pictures have 2 pixels for each of the game's
    constexpr float MOON_MAIN_X = 470.0f;  // the moon moves over for the More menu's title
    constexpr float MOON_MORE_X = 150.0f;

    int   gTicks = 0;         // since the menu opened
    int   gClock = 0;         // never starts over, so the scene doesn't jump
    float gMoonX = MOON_MAIN_X;

    struct MenuPicture
    {
        const char*             mFile;
        const unsigned char*    mData;
        size_t                  mSize;
        std::unique_ptr<Image>  mImage;
        bool                    mTried = false;

        Image* Get()
        {
            if (!mTried)
            {
                mTried = true;
                MkDir(GetAppDataPath("userdata"));
                std::string aPath = GetAppDataPath(std::string("userdata/") + mFile);
                {
                    std::ofstream aFile(aPath, std::ios::binary | std::ios::trunc);
                    aFile.write(reinterpret_cast<const char*>(mData), static_cast<std::streamsize>(mSize));
                }
                InvalidateFileCache();
                mImage.reset(gLawnApp->GetImage(aPath));
            }
            return mImage.get();
        }
    };
    MenuPicture gScene{ "pvz15_menu_scene.jpg", kMenuScene, sizeof(kMenuScene), nullptr };
    MenuPicture gMain{ "pvz15_menu_main.png", kMenuMain, sizeof(kMenuMain), nullptr };
    MenuPicture gMore{ "pvz15_menu_more.png", kMenuMore, sizeof(kMenuMore), nullptr };
    MenuPicture gBits{ "pvz15_menu_bits.png", kMenuBits, sizeof(kMenuBits), nullptr };

    // Cuts theSrc (sheet pixels) out of a picture and draws it with its middle at (x, y)
    void Cut(Graphics* g, MenuPicture& thePicture, const Rect& theSrc, float x, float y, float theScale = 1.0f, const Color& theColor = Color(255, 255, 255),
        bool theAdditive = false, float theAngle = 0.0f)
    {
        Image* aImage = thePicture.Get();
        if (aImage == nullptr)
            return;
        SexyTransform2D aMatrix;
        aMatrix.Scale(theScale / SHEET, theScale / SHEET);
        if (theAngle != 0.0f)
            aMatrix.RotateRad(theAngle);
        aMatrix.Translate(x + g->mTransX, y + g->mTransY);
        PvzpBltMatrix(g, aImage, aMatrix, g->mClipRect, theColor, theAdditive ? Graphics::DRAWMODE_ADDITIVE : Graphics::DRAWMODE_NORMAL, theSrc);
    }

    // A spot of a sheet (in screen pixels), drawn where it is on the sheet, moved by (dx, dy)
    void Piece(Graphics* g, MenuPicture& thePicture, const Rect& r, float dx = 0.0f, float dy = 0.0f, const Color& theColor = Color(255, 255, 255), bool theOver = false)
    {
        Rect aSrc(static_cast<int>(r.mX * SHEET), static_cast<int>(r.mY * SHEET), static_cast<int>(r.mWidth * SHEET), static_cast<int>(r.mHeight * SHEET));
        float aX = r.mX + r.mWidth / 2.0f + dx, aY = r.mY + r.mHeight / 2.0f + dy;
        Cut(g, thePicture, aSrc, aX, aY, 1.0f, theColor);
        if (theOver)
            Cut(g, thePicture, aSrc, aX, aY, 1.0f, Color(255, 255, 255, 55), true);
    }

    float TextWidth(const std::string& theText, float theSize)
    {
        float aWidth = 0.0f;
        for (char c : theText)
            if (c >= 32 && c < 127)
                aWidth += kMenuGlyphs[c - 32].mAdvance;
        return aWidth * theSize / 25.0f;
    }

    // theY is the middle of the letters
    void Text(Graphics* g, const std::string& theText, float x, float theY, float theSize, const Color& theColor)
    {
        constexpr int CELL = 72, MIDDLE = 38;   // sheet pixels
        float aScale = theSize / 25.0f;
        for (char c : theText)
        {
            if (c < 32 || c >= 127)
                continue;
            const MenuGlyph& aGlyph = kMenuGlyphs[c - 32];
            float aHalf = aGlyph.mWidth / SHEET / 2.0f;
            if (c != ' ')
                Cut(g, gBits, Rect(aGlyph.mX, aGlyph.mY, aGlyph.mWidth, CELL), x + (aHalf - 2.0f) * aScale, theY + (CELL / 2 - MIDDLE) / SHEET * aScale, aScale, theColor);
            x += aGlyph.mAdvance * aScale;
        }
    }

    void DrawScene(Graphics* g)
    {
        if (Image* aScene = gScene.Get())
            g->DrawImage(aScene, Rect(0, 0, BOARD_WIDTH, BOARD_HEIGHT), Rect(0, 0, aScene->GetWidth(), aScene->GetHeight()));
        else
        {
            g->SetColor(Color(70, 80, 130));
            g->FillRect(0, 0, BOARD_WIDTH, BOARD_HEIGHT);
        }

        Cut(g, gBits, Rect(16, 0, 288, 280), gMoonX, 66.0f + 4.0f);
        static const float kClouds[4][5] = { { 330, 95, 0.8f, 0, 0.020f }, { 640, 105, 1.1f, 0, 0.028f }, { 90, 185, 1.0f, 1, 0.024f }, { 730, 225, 0.9f, 1, 0.017f } };
        for (const auto& c : kClouds)
        {
            float aX = std::fmod(c[0] + 120.0f + gClock * c[4], 1040.0f) - 120.0f;
            Cut(g, gBits, Rect(24, 300 + static_cast<int>(c[3]) * 100, 312, 92), aX, c[1], c[2]);
        }

        // Bubba's Solar Pea sways, the Lunar-shroom sleeps
        float aSway = std::sin(gClock * 0.02f) * 0.03f;
        Cut(g, gBits, Rect(650, 10, 130, 224), 62.0f + aSway * 50.0f, 527.0f, 1.0f, Color(255, 255, 255), false, -aSway);
        Cut(g, gBits, Rect(828, 10, 120, 184), 699.0f, 543.0f - std::sin(gClock * 0.015f), 1.0f);
        for (int i = 0; i < 2; i++)
        {
            float t = std::fmod(gClock / 260.0f + i * 0.5f, 1.0f);
            int aAlpha = static_cast<int>(255 * std::min(1.0f, std::min(t * 5.0f, (1.0f - t) * 2.5f)));
            Text(g, "z", 728.0f + t * 26.0f + std::sin(t * 9.0f) * 3.0f, 500.0f - t * 42.0f, 26.0f - t * 10.0f, Color(255, 243, 214, aAlpha));
        }

        for (int i = 0; i < 16; i++)
        {
            float aX = 20.0f + (i * 337 % 760) + std::sin(gClock * 0.006f + i * 1.7f) * 22.0f;
            float aY = 455.0f + (i * 53 % 125) + std::sin(gClock * 0.009f + i * 2.9f) * 9.0f;
            float aGlow = 0.55f + 0.45f * std::sin(gClock * 0.03f + i * 2.1f);
            Cut(g, gBits, Rect(442, 42, 36, 36), aX, aY, 1.0f, Color(255, 255, 255, static_cast<int>(255 * aGlow)));
        }
    }

    // 1 before a button slides in, 0 once it is in place
    float SlideLeft(int theDelay)
    {
        float t = std::clamp((gTicks - theDelay) / 30.0f, 0.0f, 1.0f);
        return (1.0f - t) * (1.0f - t) * (1.0f - t);
    }

    const Color LOCKED_COLOR(120, 122, 138);

    void Lock(Graphics* g, float x, float y, float theScale) { Cut(g, gBits, Rect(524, 34, 44, 54), x, y, theScale); }

    void DrawPlayer(Graphics* g, const std::string& thePlayer)
    {
        if (thePlayer.empty())
            return;
        float aSize = 21.0f;
        std::string aHi = "Hi, ";
        float aWidth = TextWidth(aHi + thePlayer, aSize);
        if (aWidth > 230.0f)
        {
            aSize *= 230.0f / aWidth;
            aWidth = 230.0f;
        }
        float aX = 658.0f - aWidth;
        Text(g, aHi + thePlayer, aX + 1.0f, 31.0f, aSize, Color(0, 0, 0, 110));
        Text(g, aHi, aX, 30.0f, aSize, Color(255, 243, 214));
        Text(g, thePlayer, aX + TextWidth(aHi, aSize), 30.0f, aSize, Color(255, 231, 160));
    }
}

void MainMenu_Open()
{
    gTicks = 0;
}

void MainMenu_Update(bool theMoreIsOpen)
{
    gTicks++;
    gClock++;
    gMoonX += ((theMoreIsOpen ? MOON_MORE_X : MOON_MAIN_X) - gMoonX) * 0.05f;
}

bool MainMenu_IsOpen()
{
    return gTicks >= MENU_OPEN_TICKS;
}

Rect MainMenu_Rect(int theButton)
{
    if (theButton <= MENU_MORE)
        return Rect(30, 140 + theButton * 60, 262, 52);
    if (theButton <= MENU_VERSUS)
        return Rect(318 + (theButton - MENU_DAILY) * 236, 140, 218, 292);
    if (theButton <= MENU_ZOMBATAR)
        return Rect(165 + (theButton - MENU_ZEN_GARDEN) * 100, 466, 70, 70);
    return Rect(666 + (theButton - MENU_OPTIONS) * 44, 12, 36, 36);
}

Rect MainMenu_NameRect()
{
    return Rect(520, 14, 142, 32);
}

void MainMenu_Draw(Graphics* g, const MainMenuLook& theLook)
{
    DrawScene(g);
    Piece(g, gMain, Rect(26, 2, 260, 130), 0.0f, -140.0f * SlideLeft(0));   // the logo

    for (int i = 0; i < NUM_MENU_BUTTONS; i++)
    {
        Rect r = MainMenu_Rect(i);
        bool aLocked = theLook.mLocked[i];
        bool aOver = theLook.mOver == i && !aLocked;
        float dx = 0.0f, dy = aOver && theLook.mDown ? 2.0f : 0.0f;
        Rect aPiece(r.mX - 4, r.mY - 2, r.mWidth + 8, r.mHeight + 10);
        if (i <= MENU_MORE)
            dx = -320.0f * SlideLeft(i * 5);
        else if (i <= MENU_VERSUS)
            dy += 480.0f * SlideLeft((i - MENU_DAILY) * 6 + 6);
        else if (i <= MENU_ZOMBATAR)
        {
            dy += 160.0f * SlideLeft((i - MENU_ZEN_GARDEN) * 4 + 8);
            aPiece = Rect(r.mX - 15, r.mY - 2, 100, 104);   // with its name
        }
        Color aColor = i == MENU_ADVENTURE ? theLook.mAdventureColor : aLocked ? LOCKED_COLOR : Color(255, 255, 255);
        Piece(g, gMain, aPiece, dx, dy, aColor, aOver);

        if (i == MENU_ADVENTURE && !theLook.mLevel.empty())
            Text(g, theLook.mLevel, r.mX + r.mWidth - 16 - TextWidth(theLook.mLevel, 20.0f) + dx, r.mY + 27.0f + dy, 20.0f, Color(255, 231, 160));
        if (aLocked)
        {
            if (i <= MENU_MORE)
                Lock(g, r.mX + r.mWidth - 30 + dx, r.mY + 26.0f + dy, 1.0f);
            else if (i <= MENU_VERSUS)
                Lock(g, r.mX + r.mWidth / 2.0f + dx, r.mY + 110.0f + dy, 3.0f);
            else
                Lock(g, r.mX + r.mWidth - 8.0f + dx, r.mY + r.mHeight - 12.0f + dy, 1.0f);
        }
        if (i == MENU_DAILY && theLook.mNewToday && !aLocked)
            Cut(g, gBits, Rect(396, 116, 188, 76), r.mX + 41.0f, r.mY + 26.0f + dy);
    }

    if (gTicks > 30)
        DrawPlayer(g, theLook.mPlayer);
    std::string aVersion = std::format("v{}, made by {}", PLANTFOOD_MOD_VERSION, PLANTFOOD_MOD_AUTHOR);
    Text(g, aVersion, 400.0f - TextWidth(aVersion, 15.0f) / 2.0f, 583.0f, 15.0f, Color(255, 243, 214, 200));
}

Rect MainMenu_MoreRect(int theCard)
{
    if (theCard == MORE_BACK)
        return Rect(320, 512, 160, 44);
    return Rect(94 + theCard % 3 * 208, 84 + theCard / 3 * 138, 196, 128);
}

void MainMenu_DrawMore(Graphics* g, const std::string& thePlayer, int theMouseX, int theMouseY)
{
    DrawScene(g);
    Piece(g, gMore, Rect(300, 10, 200, 70));   // the title
    for (int i = 0; i <= MORE_BACK; i++)
    {
        Rect r = MainMenu_MoreRect(i);
        Piece(g, gMore, Rect(r.mX - 4, r.mY - 2, r.mWidth + 8, r.mHeight + 10), 0.0f, 0.0f, Color(255, 255, 255), r.Contains(theMouseX, theMouseY));
    }
    for (int i = MENU_OPTIONS; i <= MENU_QUIT; i++)
    {
        Rect r = MainMenu_Rect(i);
        Piece(g, gMain, Rect(r.mX - 4, r.mY - 2, r.mWidth + 8, r.mHeight + 10), 0.0f, 0.0f, Color(255, 255, 255), r.Contains(theMouseX, theMouseY));
    }
    DrawPlayer(g, thePlayer);
}
