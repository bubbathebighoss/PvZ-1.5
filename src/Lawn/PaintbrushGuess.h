// PvZ 1.5 (v3.86): the Magic Paintbrush's guess, kept apart from the game so it can be tried on sample drawings.
// v3.85 compared only with the plants' packet pictures, and Bubba got "looks like Doom-shroom" whatever he drew.
// Now: an outline is filled in before its shape is looked at (kids draw outlines), each plant also has a hand-made list
// of the colors you'd paint it with (kHints) that counts as much as its picture's colors, black or gray paint alone
// says nothing about color, and if the pictures' colors come out mostly dark (they may not read right in the game),
// only the hand-made colors are used. All numbers are guesses.
#pragma once

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace PaintGuess
{

constexpr int GRID = 8;
constexpr int NUM_COLORS = 11;   // red, orange, yellow, green, cyan, blue, purple, pink, brown, white, black/gray
enum { C_RED, C_ORANGE, C_YELLOW, C_GREEN, C_CYAN, C_BLUE, C_PURPLE, C_PINK, C_BROWN, C_WHITE, C_DARK };

struct Print
{
    float mHist[NUM_COLORS] = {};
    float mCover[GRID * GRID] = {};
    float mR[GRID * GRID] = {}, mG[GRID * GRID] = {}, mB[GRID * GRID] = {};
    float mAspect = 1.0f;
    float mMassX = 0.5f, mMassY = 0.5f;   // v3.87: where the weight sits in the box (a Peashooter's snout pulls it right)
    bool mEmpty = true;
};

inline int Bucket(int r, int g, int b)
{
    int aMax = std::max({ r, g, b }), aMin = std::min({ r, g, b });
    float v = aMax / 255.0f;
    float s = aMax == 0 ? 0.0f : (aMax - aMin) / static_cast<float>(aMax);
    if (v < 0.2f)
        return C_DARK;
    if (s < 0.2f)
        return v > 0.75f ? C_WHITE : C_DARK;
    float h;
    if (aMax == r) h = 60.0f * std::fmod((g - b) / static_cast<float>(aMax - aMin), 6.0f);
    else if (aMax == g) h = 60.0f * ((b - r) / static_cast<float>(aMax - aMin) + 2.0f);
    else h = 60.0f * ((r - g) / static_cast<float>(aMax - aMin) + 4.0f);
    if (h < 0) h += 360.0f;
    if (h < 12.0f || h >= 340.0f) return v < 0.4f ? C_BROWN : C_RED;
    if (h < 42.0f) return v < 0.62f || s < 0.35f ? C_BROWN : C_ORANGE;
    if (h < 70.0f) return v < 0.5f ? C_BROWN : C_YELLOW;
    if (h < 165.0f) return C_GREEN;
    if (h < 200.0f) return C_CYAN;
    if (h < 255.0f) return C_BLUE;
    if (h < 295.0f) return C_PURPLE;
    return C_PINK;
}

// theBits are ARGB; a pixel counts as paint at alpha 128 or more
inline Print MakePrint(const uint32_t* theBits, int theW, int theH)
{
    Print aPrint;
    std::vector<uint8_t> aShape(theW * theH, 0);   // 1 paint, 2 inside an outline
    int aCount = 0;
    for (int i = 0; i < theW * theH; i++)
        if ((theBits[i] >> 24) >= 128)
        {
            aShape[i] = 1;
            aPrint.mHist[Bucket((theBits[i] >> 16) & 255, (theBits[i] >> 8) & 255, theBits[i] & 255)] += 1.0f;
            aCount++;
        }
    if (aCount == 0)
        return aPrint;
    aPrint.mEmpty = false;
    for (float& h : aPrint.mHist)
        h /= aCount;

    // fill in outlines: empty pixels the border can't reach are inside the drawing
    std::vector<uint8_t> aOutside(theW * theH, 0);
    std::vector<int> aStack;
    auto Push = [&](int x, int y)
    {
        if (x < 0 || y < 0 || x >= theW || y >= theH)
            return;
        int i = y * theW + x;
        if (aShape[i] || aOutside[i])
            return;
        aOutside[i] = 1;
        aStack.push_back(i);
    };
    for (int x = 0; x < theW; x++) { Push(x, 0); Push(x, theH - 1); }
    for (int y = 0; y < theH; y++) { Push(0, y); Push(theW - 1, y); }
    while (!aStack.empty())
    {
        int i = aStack.back();
        aStack.pop_back();
        int x = i % theW, y = i / theW;
        Push(x + 1, y); Push(x - 1, y); Push(x, y + 1); Push(x, y - 1);
    }
    int aLeft = theW, aTop = theH, aRight = -1, aBottom = -1;
    for (int y = 0; y < theH; y++)
        for (int x = 0; x < theW; x++)
        {
            int i = y * theW + x;
            if (!aShape[i] && !aOutside[i])
                aShape[i] = 2;
            if (aShape[i])
            {
                aLeft = std::min(aLeft, x); aRight = std::max(aRight, x);
                aTop = std::min(aTop, y); aBottom = std::max(aBottom, y);
            }
        }
    int aW = aRight - aLeft + 1, aH = aBottom - aTop + 1;
    aPrint.mAspect = aH / static_cast<float>(aW);
    {
        double aSumX = 0, aSumY = 0, aN = 0;
        for (int y = aTop; y <= aBottom; y++)
            for (int x = aLeft; x <= aRight; x++)
                if (aShape[y * theW + x])
                {
                    aSumX += x - aLeft + 0.5; aSumY += y - aTop + 0.5; aN++;
                }
        aPrint.mMassX = static_cast<float>(aSumX / aN / aW);
        aPrint.mMassY = static_cast<float>(aSumY / aN / aH);
    }
    // fit the box into a square (keeping its shape, centered) and cut it into GRID x GRID cells
    int aSide = std::max(aW, aH);
    float aOffX = aLeft - (aSide - aW) / 2.0f, aOffY = aTop - (aSide - aH) / 2.0f;
    float aCells[GRID * GRID] = {}, aPaint[GRID * GRID] = {};
    for (int y = aTop; y <= aBottom; y++)
        for (int x = aLeft; x <= aRight; x++)
        {
            int i = y * theW + x;
            if (!aShape[i])
                continue;
            int cx = std::clamp(static_cast<int>((x - aOffX) * GRID / aSide), 0, GRID - 1);
            int cy = std::clamp(static_cast<int>((y - aOffY) * GRID / aSide), 0, GRID - 1);
            int c = cy * GRID + cx;
            aCells[c] += 1.0f;
            if (aShape[i] == 1)
            {
                aPaint[c] += 1.0f;
                aPrint.mR[c] += (theBits[i] >> 16) & 255;
                aPrint.mG[c] += (theBits[i] >> 8) & 255;
                aPrint.mB[c] += theBits[i] & 255;
            }
        }
    float aCellArea = (aSide / static_cast<float>(GRID)) * (aSide / static_cast<float>(GRID));
    for (int c = 0; c < GRID * GRID; c++)
    {
        if (aPaint[c] > 0)
        {
            aPrint.mR[c] /= aPaint[c]; aPrint.mG[c] /= aPaint[c]; aPrint.mB[c] /= aPaint[c];
        }
        aPrint.mCover[c] = std::min(1.0f, aCells[c] / std::max(1.0f, aCellArea));
    }
    return aPrint;
}

// The colors you'd paint each of the 40 normal plants with (Peashooter..Melon-pult, in seed order), as shares of
// { red, orange, yellow, green, cyan, blue, purple, pink, brown, white, black/gray }.
inline const float (&Hint(int theSeed))[NUM_COLORS]
{
    static const float kHints[40][NUM_COLORS] = {
        { 0, 0, 0, .9f, 0, 0, 0, 0, 0, 0, .1f },            // Peashooter
        { 0, 0, .55f, .25f, 0, 0, 0, 0, .2f, 0, 0 },        // Sunflower
        { .8f, 0, 0, .2f, 0, 0, 0, 0, 0, 0, 0 },            // Cherry Bomb
        { 0, .1f, 0, 0, 0, 0, 0, 0, .8f, 0, .1f },          // Wall-nut
        { .15f, 0, 0, 0, 0, 0, 0, 0, .7f, 0, .15f },        // Potato Mine
        { 0, 0, 0, 0, .5f, .4f, 0, 0, 0, .1f, 0 },          // Snow Pea
        { 0, 0, 0, .25f, 0, 0, .6f, .1f, 0, .05f, 0 },      // Chomper
        { 0, 0, 0, .9f, 0, 0, 0, 0, 0, 0, .1f },            // Repeater
        { 0, 0, 0, 0, 0, 0, .6f, .2f, 0, .2f, 0 },          // Puff-shroom
        { 0, .3f, .5f, 0, 0, 0, 0, 0, .2f, 0, 0 },          // Sun-shroom
        { 0, 0, 0, .2f, 0, 0, .7f, .1f, 0, 0, 0 },          // Fume-shroom
        { 0, 0, 0, .8f, 0, 0, .1f, 0, 0, 0, .1f },          // Grave Buster
        { .1f, 0, 0, .1f, 0, 0, .35f, .45f, 0, 0, 0 },      // Hypno-shroom
        { 0, 0, 0, 0, 0, 0, .5f, .2f, 0, .3f, 0 },          // Scaredy-shroom
        { 0, 0, 0, 0, .35f, .5f, 0, 0, 0, .15f, 0 },        // Ice-shroom
        { 0, 0, 0, 0, 0, 0, .3f, 0, 0, 0, .7f },            // Doom-shroom
        { 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0 },                // Lily Pad
        { 0, 0, 0, .9f, 0, 0, 0, 0, 0, 0, .1f },            // Squash
        { 0, 0, 0, .9f, 0, 0, 0, 0, 0, 0, .1f },            // Threepeater
        { 0, 0, 0, .7f, 0, 0, 0, 0, .2f, 0, .1f },          // Tangle Kelp
        { .85f, 0, 0, .15f, 0, 0, 0, 0, 0, 0, 0 },          // Jalapeno
        { 0, 0, 0, .6f, 0, 0, 0, 0, 0, .2f, .2f },          // Spikeweed
        { .05f, .25f, .1f, 0, 0, 0, 0, 0, .6f, 0, 0 },      // Torchwood
        { 0, 0, 0, 0, 0, 0, 0, 0, .9f, 0, .1f },            // Tall-nut
        { 0, 0, 0, .3f, .5f, .2f, 0, 0, 0, 0, 0 },          // Sea-shroom
        { 0, .2f, .5f, .3f, 0, 0, 0, 0, 0, 0, 0 },          // Plantern
        { 0, 0, .05f, .85f, 0, 0, 0, .1f, 0, 0, 0 },        // Cactus
        { 0, 0, 0, .9f, 0, 0, 0, .1f, 0, 0, 0 },            // Blover
        { 0, 0, 0, .9f, 0, 0, 0, 0, 0, 0, .1f },            // Split Pea
        { 0, .15f, .85f, 0, 0, 0, 0, 0, 0, 0, 0 },          // Starfruit
        { 0, .85f, 0, .05f, 0, 0, 0, 0, .1f, 0, 0 },        // Pumpkin
        { .4f, 0, 0, 0, 0, 0, .3f, 0, 0, 0, .3f },          // Magnet-shroom
        { 0, 0, 0, .9f, 0, 0, 0, 0, 0, 0, .1f },            // Cabbage-pult
        { 0, .5f, 0, 0, 0, 0, 0, 0, .5f, 0, 0 },            // Flower Pot
        { 0, 0, .7f, .3f, 0, 0, 0, 0, 0, 0, 0 },            // Kernel-pult
        { 0, 0, 0, 0, 0, 0, 0, 0, .9f, .1f, 0 },            // Coffee Bean
        { 0, 0, .15f, 0, 0, 0, 0, 0, 0, .85f, 0 },          // Garlic
        { 0, 0, .1f, .9f, 0, 0, 0, 0, 0, 0, 0 },            // Umbrella Leaf
        { 0, .35f, .5f, .15f, 0, 0, 0, 0, 0, 0, 0 },        // Marigold
        { 0, 0, 0, .9f, 0, 0, 0, 0, 0, 0, .1f },            // Melon-pult
    };
    static const float kNone[NUM_COLORS] = {};
    return theSeed >= 0 && theSeed < 40 ? kHints[theSeed] : kNone;
}

// v3.87 (Bubba drew a Peashooter and got Umbrella Leaf): when it's close, the plants people paint most win.
inline float Rarity(int theSeed)
{
    switch (theSeed)
    {
    case 0: return 0.0f;                                        // Peashooter
    case 1: case 2: case 3: case 5: case 6: case 7: return 0.05f; // Sunflower, Cherry Bomb, Wall-nut, Snow Pea, Chomper, Repeater
    case 4: case 8: case 15: case 17: case 20: case 23: case 29: case 30: case 39: return 0.1f;
    default: return 0.18f;
    }
}

// true when the plants' pictures look right (not mostly dark): then their own colors count too
inline bool PicturesHaveColor(const std::vector<Print>& thePrints)
{
    if (thePrints.empty())
        return false;
    float aDark = 0;
    for (const Print& p : thePrints)
        aDark += p.mHist[C_DARK];
    return aDark / thePrints.size() < 0.5f;
}

// smaller is closer. theUsePicture: compare colors with the plant's picture as well as its hint.
inline float Distance(const Print& theDrawing, const Print& thePlant, const float (&theHint)[NUM_COLORS], bool theUsePicture)
{
    // black or gray alone (a pencil outline) says nothing about the color
    bool aHasColor = theDrawing.mHist[C_DARK] < 0.85f;
    float aHint = 0, aPic = 0;
    for (int i = 0; i < NUM_COLORS; i++)
    {
        aHint += std::fabs(theDrawing.mHist[i] - theHint[i]);
        aPic += std::fabs(theDrawing.mHist[i] - thePlant.mHist[i]);
    }
    float aColor = theUsePicture ? 0.5f * aHint + 0.5f * aPic : aHint;

    float aShape = 0, aCellColor = 0, aBoth = 0;
    for (int i = 0; i < GRID * GRID; i++)
    {
        aShape += std::fabs(theDrawing.mCover[i] - thePlant.mCover[i]);
        float w = std::min(theDrawing.mCover[i], thePlant.mCover[i]);
        if (w > 0.05f && (theDrawing.mR[i] + theDrawing.mG[i] + theDrawing.mB[i]) > 0)
        {
            float dr = theDrawing.mR[i] - thePlant.mR[i], dg = theDrawing.mG[i] - thePlant.mG[i], db = theDrawing.mB[i] - thePlant.mB[i];
            aCellColor += w * std::sqrt(dr * dr + dg * dg + db * db) / 441.0f;
            aBoth += w;
        }
    }
    aShape /= GRID * GRID;
    aCellColor = aBoth > 0 ? aCellColor / aBoth : 0.5f;
    float aAspect = std::fabs(std::log(std::max(0.05f, theDrawing.mAspect)) - std::log(std::max(0.05f, thePlant.mAspect)));
    float aMass = std::fabs(theDrawing.mMassX - thePlant.mMassX) + std::fabs(theDrawing.mMassY - thePlant.mMassY);
    float aTotal = aShape * 1.2f + aAspect * 0.4f + aMass * 2.0f;
    if (aHasColor)
        aTotal += aColor * 1.0f + (theUsePicture ? aCellColor * 0.3f : 0.0f);
    return aTotal;
}

}
