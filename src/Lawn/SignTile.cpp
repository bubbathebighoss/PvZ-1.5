// PvZ 1.5 (v4.86): signs you can type on (see SignTile.h)
#include "SignTile.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include "misc/SexyMatrix.h"
#include <algorithm>
#include <format>
#include <vector>

using namespace Sexy;

static const float LINE_HEIGHT = 17.0f;    // FONT_BRIANNETOD16 at full size
static const float LINE_ASCENT = 13.0f;

// { and [ mean something to the game's text code
static bool CharOk(char theChar)
{
    return theChar >= 32 && theChar < 127 && theChar != '{' && theChar != '}' && theChar != '[' && theChar != ']';
}

std::string Sign_CleanText(const std::string& theText)
{
    std::string aOut;
    for (char c : theText)
        if (CharOk(c) && static_cast<int>(aOut.size()) < SIGN_MAX_TEXT && !(c == ' ' && aOut.empty()))
            aOut += c;
    while (!aOut.empty() && aOut.back() == ' ')
        aOut.pop_back();
    return aOut;
}

// Words go on the next line when they don't fit; a word longer than a line is cut
static std::vector<std::string> Wrap(const std::string& theText, float theWidth, bool& theCutWord)
{
    std::vector<std::string> aLines;
    std::string aLine, aWord;
    theCutWord = false;
    auto aFits = [&](const std::string& s) { return FONT_BRIANNETOD16->StringWidth(s) <= theWidth; };
    auto aAddWord = [&]() {
        if (aWord.empty())
            return;
        std::string aTry = aLine.empty() ? aWord : aLine + " " + aWord;
        if (aFits(aTry))
            aLine = aTry;
        else
        {
            if (!aLine.empty())
                aLines.push_back(aLine);
            aLine.clear();
            for (char c : aWord)
            {
                if (!aLine.empty() && !aFits(aLine + c))
                {
                    aLines.push_back(aLine);
                    aLine.clear();
                    theCutWord = true;
                }
                aLine += c;
            }
        }
        aWord.clear();
    };
    for (char c : theText)
    {
        if (c == ' ')
            aAddWord();
        else
            aWord += c;
    }
    aAddWord();
    if (!aLine.empty())
        aLines.push_back(aLine);
    return aLines;
}

// The text as big as it fits in the box, in the middle of it
static void DrawFittedText(Graphics* g, const std::string& theText, float x, float y, float theWidth, float theHeight, float theMaxScale, const Color& theColor)
{
    if (theText.empty() || theWidth <= 0.0f || theHeight <= 0.0f)
        return;
    std::vector<std::string> aLines;
    float aScale = theMaxScale;
    for (int i = 0; i < 40; i++)
    {
        bool aCutWord;
        aLines = Wrap(theText, theWidth / aScale, aCutWord);
        bool aTall = aLines.size() * LINE_HEIGHT * aScale > theHeight;
        if (!aTall && (!aCutWord || i >= 20))   // rather shrink than cut a word, up to a point
            break;
        aScale *= 0.93f;
    }
    float aY = y + (theHeight - aLines.size() * LINE_HEIGHT * aScale) / 2.0f + LINE_ASCENT * aScale;
    for (const std::string& aLine : aLines)
    {
        float aX = x + (theWidth - FONT_BRIANNETOD16->StringWidth(aLine) * aScale) / 2.0f;
        SexyMatrix3 aMatrix;
        PvzpScaleTransformMatrix(aMatrix, aX + g->mTransX, aY + g->mTransY, aScale, aScale);
        PvzpDrawStringMatrix(g, FONT_BRIANNETOD16, aMatrix, aLine, theColor);
        aY += LINE_HEIGHT * aScale;
    }
}

static void DrawBoard(Graphics* g, int x, int y, int theWidth, int theHeight, int theEdge)
{
    g->SetColor(Color(84, 50, 22));
    g->FillRect(x, y, theWidth, theHeight);
    g->SetColor(Color(196, 142, 82));
    g->FillRect(x + theEdge, y + theEdge, theWidth - 2 * theEdge, theHeight - 2 * theEdge);
    g->SetColor(Color(180, 126, 70));   // the planks
    for (int i = 1; i < 3; i++)
        g->FillRect(x + theEdge, y + theHeight * i / 3, theWidth - 2 * theEdge, std::max(1, theEdge / 2));
}

void Sign_Draw(Graphics* g, float x, float y, float theSize, const std::string& theText)
{
    float s = theSize / 80.0f;
    auto aPart = [&](float bx, float by, float bw, float bh) {
        g->FillRect(static_cast<int>(x + bx * s), static_cast<int>(y + by * s), std::max(1, static_cast<int>(bw * s)), std::max(1, static_cast<int>(bh * s)));
    };
    g->SetColor(Color(0, 0, 0, 70));    aPart(24, 73, 32, 5);    // shadow
    g->SetColor(Color(84, 50, 22));     aPart(35, 50, 10, 26);   // post
    g->SetColor(Color(140, 92, 48));    aPart(37, 50, 5, 25);
    DrawBoard(g, static_cast<int>(x + 1 * s), static_cast<int>(y + 6 * s), static_cast<int>(78 * s), static_cast<int>(50 * s), std::max(1, static_cast<int>(3 * s)));
    if (theSize >= 26.0f)   // zoomed out further than this, nobody could read it
        DrawFittedText(g, theText, x + 6 * s, y + 10 * s, 68 * s, 42 * s, 1.2f * s, Color(45, 24, 8));
}

void Sign_DrawBubble(Graphics* g, int theCenterX, int theTopY, const std::string& theText)
{
    if (theText.empty())
        return;
    const int aW = 260, aH = 84;
    int x = std::clamp(theCenterX - aW / 2, 4, BOARD_WIDTH - 4 - aW), y = std::clamp(theTopY - aH - 4, 4, BOARD_HEIGHT - 4 - aH);
    DrawBoard(g, x, y, aW, aH, 4);
    DrawFittedText(g, theText, x + 10.0f, y + 8.0f, aW - 20.0f, aH - 16.0f, 1.5f, Color(45, 24, 8));
}

// ---- The typing box ----------------------------------------------------------------------

static Rect BoxRect()    { return Rect(200, 170, 400, 260); }
static Rect OkRect()     { return Rect(240, 380, 140, 38); }
static Rect CancelRect() { return Rect(420, 380, 140, 38); }

void SignEditor::Open(const std::string& theText)
{
    mOpen = true;
    mText = theText;
    mBlink = 0;
}

void SignEditor::Draw(Graphics* g)
{
    if (!mOpen)
        return;
    mBlink++;
    Rect r = BoxRect();
    g->SetColor(Color(0, 0, 0, 130));
    g->FillRect(0, 0, BOARD_WIDTH, BOARD_HEIGHT);
    g->SetColor(Color(60, 38, 18));
    g->FillRect(r);
    g->SetColor(Color(150, 100, 50));
    g->DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
    PvzpDrawString(g, "Type what the sign says", 400, 204, FONT_HOUSEOFTERROR20, Color(255, 235, 140), DS_ALIGN_CENTER);
    DrawBoard(g, 225, 218, 350, 124, 5);
    DrawFittedText(g, mText + ((mBlink / 30) % 2 == 0 ? "_" : "."), 239.0f, 228.0f, 322.0f, 104.0f, 1.8f, Color(45, 24, 8));
    PvzpDrawString(g, std::format("{} / {}   Enter: done   Esc: cancel", mText.size(), SIGN_MAX_TEXT), 400, 364, FONT_BRIANNETOD12, Color(220, 210, 180), DS_ALIGN_CENTER);
    for (int i = 0; i < 2; i++)
    {
        Rect b = i == 0 ? OkRect() : CancelRect();
        g->SetColor(i == 0 ? Color(70, 130, 50) : Color(130, 85, 40));
        g->FillRect(b);
        g->SetColor(Color(30, 20, 10));
        g->DrawRect(b.mX, b.mY, b.mWidth - 1, b.mHeight - 1);
        PvzpDrawString(g, i == 0 ? "DONE" : "CANCEL", b.mX + b.mWidth / 2, b.mY + 27, FONT_HOUSEOFTERROR16, Color(255, 240, 200), DS_ALIGN_CENTER);
    }
}

void SignEditor::KeyChar(char theChar)
{
    if (mOpen && CharOk(theChar) && static_cast<int>(mText.size()) < SIGN_MAX_TEXT)
        mText += theChar;
}

SignEditor::Result SignEditor::KeyDown(KeyCode theKey)
{
    if (theKey == KeyCode::KEYCODE_BACK && !mText.empty())
        mText.pop_back();
    else if (theKey == KeyCode::KEYCODE_RETURN)
        return SIGN_OK;
    else if (theKey == KeyCode::KEYCODE_ESCAPE)
        return SIGN_CANCEL;
    return SIGN_NOTHING;
}

SignEditor::Result SignEditor::MouseDown(int x, int y)
{
    return OkRect().Contains(x, y) ? SIGN_OK : CancelRect().Contains(x, y) ? SIGN_CANCEL : SIGN_NOTHING;
}
