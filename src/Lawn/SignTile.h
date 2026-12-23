#pragma once

// =====================================================================================
//  PvZ 1.5 (v4.83, Bubba): signs you can type on. This file only draws a sign and holds the
//  typing box; the signs themselves are kept by
//   - SandboxTiles.cpp: the SIGN tile (Sandbox, Map Editor, custom maps), and
//   - Street.cpp:       the SIGN tool of Crazy Dave's Street.
//  Drawn shapes, no art yet.
// =====================================================================================

#include "../SexyAppFramework/misc/KeyCodes.h"
#include <string>

namespace Sexy { class Graphics; }

static constexpr int SIGN_MAX_TEXT = 60;

std::string Sign_CleanText(const std::string& theText);   // only letters a sign can show, at most SIGN_MAX_TEXT, no spaces at the ends
void        Sign_Draw(Sexy::Graphics* g, float x, float y, float theSize, const std::string& theText);   // in a theSize square
void        Sign_DrawBubble(Sexy::Graphics* g, int theCenterX, int theTopY, const std::string& theText); // big and easy to read, for hovering

// The typing box, in the middle of the screen
class SignEditor
{
public:
    enum Result { SIGN_NOTHING, SIGN_OK, SIGN_CANCEL };

    bool        mOpen = false;
    std::string mText;

    void        Open(const std::string& theText);
    void        Close() { mOpen = false; }
    void        Draw(Sexy::Graphics* g);
    void        KeyChar(char theChar);
    Result      KeyDown(Sexy::KeyCode theKey);
    Result      MouseDown(int x, int y);

private:
    int         mBlink = 0;
};
