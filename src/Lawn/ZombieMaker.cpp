// PvZ 1.5 (v3.96, Bubba): the Zombie Maker (see ZombieMaker.h)
#include "ZombieMaker.h"
#include "ModArt.h"
#include "Board.h"
#include "Zombie.h"
#include "Plant.h"
#include "Projectile.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/Reanimator.h"
#include "System/ReanimationLawn.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include "graphics/MemoryImage.h"
#include "graphics/GLImage.h"
#include "widget/Widget.h"
#include "widget/WidgetManager.h"
#include "FileSystem.h"
#include <SDL3/SDL.h>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <format>
#include <fstream>
#include <map>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

using namespace Sexy;

#include "Cheats.h"   // after the namespace, like the other mod files that use its Graphics*

namespace
{
// ---- The parts ---------------------------------------------------------------------------------
enum { PART_HEAD, PART_BODY, PART_ACC1, PART_ACC2, PART_ACC3, NUM_PARTS };
const char* const kPartNames[NUM_PARTS] = { "HEAD", "BODY", "THING 1", "THING 2", "THING 3" };

struct Part
{
    std::string mSrc;    // "game:<key>", "art:<mod picture>", "file:<png in MY PICTURES>", "" = none
    int  mSize = 100;    // percent
    int  mX = 0, mY = 0; // nudges, game pixels
    bool mShow = false;  // accessories: just for show (true) or doing their real job (false)
};

// ---- Abilities (v3.97, Bubba: "newspaper and jack n the box", "abillity changes, like speed increase on
// newspaper break and imp tile"). Each one is on or off and has one setting, picked with < >. ----------------
enum { AB_NEWSPAPER, AB_JACK, AB_IMP, AB_VAULT, AB_PEAS, AB_PORTAL, AB_SMASH, AB_SPEED, AB_HEALTH, NUM_AB };
struct AbilityDef
{
    const char* mKey;       // in the save file
    const char* mName;
    const char* mText;      // one line under it
    int         mNum;       // how many settings
    const char* mSet[9];
    int         mDefault;
};
const AbilityDef kAbilities[NUM_AB] = {
    { "newspaper", "NEWSPAPER", "Gets angry when his paper or door breaks", 4, { "2x FAST", "3x FAST", "4x FAST", "6x FAST" }, 1 },
    { "jack",      "JACK-IN-THE-BOX", "Blows up the 3x3 around him after a time", 5, { "RANDOM", "5 S", "10 S", "20 S", "30 S" }, 0 },
    { "imp",       "THROW IMP", "Throws an Imp at half health (1 = house side)", 9,
        { "TILE 1", "TILE 2", "TILE 3", "TILE 4", "TILE 5", "TILE 6", "TILE 7", "TILE 8", "TILE 9" }, 3 },
    { "vault",     "POLE VAULT", "Jumps over plants (not over a Tall-nut)", 4, { "1 PLANT", "2 PLANTS", "3 PLANTS", "5 PLANTS" }, 0 },
    { "peas",      "SHOOT PEAS", "Shoots a pea at your plants every...", 4, { "0.75 S", "1.5 S", "3 S", "5 S" }, 1 },
    { "portal",    "PORTAL", "A zombie comes out of his portal every...", 4, { "3 S", "6 S", "10 S", "20 S" }, 1 },
    { "smash",     "SMASH", "Smashes the plant he bites after...", 4, { "0.5 S", "1 S", "2 S", "4 S" }, 2 },
    { "speed",     "SPEED", "How fast he walks", 4, { "SLOW", "FAST", "FASTER", "FASTEST" }, 1 },
    { "health",    "MORE HEALTH", "Extra health", 5, { "+500", "+1000", "+2000", "+4000", "+8000" }, 1 },
};
// v3.99 (Bubba): "add what rally flag will spawn make it so you can change that"
struct RallyKind { const char* mKey; const char* mLabel; ZombieType mType; int mPrice; };
const RallyKind kRallyKinds[] = {
    { "usual",    "USUAL MIX",    ZombieType::ZOMBIE_INVALID,      70 },   // 4 Basic, 3 Conehead, 2 Buckethead in 9
    { "basic",    "ZOMBIES",      ZombieType::ZOMBIE_NORMAL,       50 },
    { "cone",     "CONEHEADS",    ZombieType::ZOMBIE_TRAFFIC_CONE, 85 },
    { "bucket",   "BUCKETHEADS",  ZombieType::ZOMBIE_PAIL,         160 },
    { "door",     "SCREEN DOORS", ZombieType::ZOMBIE_DOOR,         160 },
    { "paper",    "NEWSPAPERS",   ZombieType::ZOMBIE_NEWSPAPER,    75 },
    { "pole",     "POLE VAULTERS",ZombieType::ZOMBIE_POLEVAULTER,  75 },
    { "football", "FOOTBALLS",    ZombieType::ZOMBIE_FOOTBALL,     225 },
    { "dancer",   "DANCERS",      ZombieType::ZOMBIE_DANCER,       175 },
    { "imp",      "IMPS",         ZombieType::ZOMBIE_IMP,          50 },
    { "jack",     "JACK-IN-BOXES",ZombieType::ZOMBIE_JACK_IN_THE_BOX, 125 },
    { "garg",     "GARGANTUARS",  ZombieType::ZOMBIE_GARGANTUAR,   500 },
};
const int kRallyCounts[] = { 5, 10, 14, 20, 30 };
const float kAngrySpeed[] = { 2.0f, 3.0f, 4.0f, 6.0f };
const int   kJackTicks[]  = { 0, 500, 1000, 2000, 3000 };
const int   kVaults[]     = { 1, 2, 3, 5 };
const int   kPeaTicks[]   = { 75, 150, 300, 500 };
const int   kPortalTicks[]= { 300, 600, 1000, 2000 };
const int   kSmashTicks[] = { 50, 100, 200, 400 };
const float kWalkSpeed[]  = { 0.5f, 1.5f, 2.0f, 3.0f };
const int   kHealth[]     = { 500, 1000, 2000, 4000, 8000 };

struct MadeZombie
{
    int         mId = 1;
    std::string mName = "My Zombie";
    Part        mPart[NUM_PARTS];
    std::string mRallyKind = "usual";   // v3.99: what a REAL rally flag calls (kRallyKinds key, or "made:<id>")
    int         mRallyCount = 2;        // index in kRallyCounts (14, the usual)
    bool        mInLab = false;     // v3.98: SAVE ON = in the Zombie Lab waves too (off = Lab Sandbox only)
    bool        mAbOn[NUM_AB] = {};
    int         mAbSet[NUM_AB] = {};
    MadeZombie() { for (int i = 0; i < NUM_AB; i++) mAbSet[i] = kAbilities[i].mDefault; }
    bool On(int a) const { return mAbOn[a]; }
    int  Set(int a) const { return std::clamp(mAbSet[a], 0, kAbilities[a].mNum - 1); }
};

std::vector<MadeZombie> gZombies;
bool gLoaded = false;

// game pictures, drawn from the zombies' own animations
enum AccKind { ACC_NONE, ACC_HAT, ACC_DOOR, ACC_PAPER, ACC_FLAG, ACC_RALLY, ACC_LOOK, ACC_IMP };
struct GameKind
{
    const char* mKey;
    const char* mLabel;
    ZombieType  mType;       // whose animation
    const char* mShow[3];    // heads / accessories: only these tracks (prefixes)
    const char* mHide[4];    // bodies: these tracks hidden (the head)
};
const GameKind kHeads[] = {
    { "basic",    "Zombie head",       ZombieType::ZOMBIE_NORMAL,     { "anim_head", "anim_hair" }, {} },
    { "imp",      "Imp head",          ZombieType::ZOMBIE_IMP,        { "anim_head" }, {} },
    { "football", "Football head",     ZombieType::ZOMBIE_FOOTBALL,   { "anim_head", "anim_hair" }, {} },
    { "paper",    "Newspaper head",    ZombieType::ZOMBIE_NEWSPAPER,  { "anim_head", "anim_hair" }, {} },
    { "dancer",   "Dancer head",       ZombieType::ZOMBIE_DANCER,     { "anim_head", "anim_hair" }, {} },
    { "garg",     "Gargantuar head",   ZombieType::ZOMBIE_GARGANTUAR, { "anim_head" }, {} },
};
const GameKind kBodies[] = {
    { "basic",    "Zombie body",       ZombieType::ZOMBIE_NORMAL,     {}, { "anim_head", "anim_hair" } },
    { "imp",      "Imp body",          ZombieType::ZOMBIE_IMP,        {}, { "anim_head" } },
    { "football", "Football body",     ZombieType::ZOMBIE_FOOTBALL,   {}, { "anim_head", "anim_hair", "zombie_football_helmet" } },
    { "paper",    "Newspaper body",    ZombieType::ZOMBIE_NEWSPAPER,  {}, { "anim_head", "anim_hair", "Zombie_paper_paper" } },
    { "dancer",   "Dancer body",       ZombieType::ZOMBIE_DANCER,     {}, { "anim_head", "anim_hair" } },
    { "garg",     "Gargantuar body",   ZombieType::ZOMBIE_GARGANTUAR, {}, { "anim_head" } },
};
struct GameAcc { const char* mKey; const char* mLabel; ZombieType mType; const char* mShow; AccKind mKind; };
const GameAcc kAccs[] = {
    { "cone",    "Cone",           ZombieType::ZOMBIE_TRAFFIC_CONE, "anim_cone",              ACC_HAT   },
    { "bucket",  "Bucket",         ZombieType::ZOMBIE_PAIL,         "anim_bucket",            ACC_HAT   },
    { "helmet",  "Football helmet",ZombieType::ZOMBIE_FOOTBALL,     "zombie_football_helmet", ACC_HAT   },
    { "hardhat", "Hard hat",       ZombieType::ZOMBIE_DIGGER,       "Zombie_digger_hardhat",  ACC_HAT   },
    { "door",    "Screen door",    ZombieType::ZOMBIE_DOOR,         "anim_screendoor",        ACC_DOOR  },
    { "paper",   "Newspaper",      ZombieType::ZOMBIE_NEWSPAPER,    "Zombie_paper_paper",     ACC_PAPER },
    { "flag",    "Flag",           ZombieType::ZOMBIE_FLAG,         nullptr,                  ACC_FLAG  },
    { "rally",   "Rally flag",     ZombieType::ZOMBIE_FLAG,         nullptr,                  ACC_RALLY },
    { "imp",     "Imp",            ZombieType::ZOMBIE_IMP,          nullptr,                  ACC_IMP   },   // v3.97: rides on his back
};

// ---- Pictures ----------------------------------------------------------------------------------
constexpr int CANVAS = 320;
constexpr float ORIGIN = 90.0f;   // where every game animation is drawn in its canvas, so the parts line up

struct PartImage
{
    std::unique_ptr<MemoryImage> mImage;
    float mAX = 0, mAY = 0;      // the anchor: bodies and heads their bottom middle, door / flag their middle
    float mNX = 0, mNY = 0;      // bodies: the neck; heads: the crown (where a hat sits)
    float mOffX = 0, mOffY = 0;  // door / flag: their middle from a Zombie body's feet (game ones)
    bool  mOk = false;
};
std::map<std::string, PartImage> gCache;
std::map<std::string, std::unique_ptr<Image>> gFiles;   // MY PICTURES, loaded once

std::unique_ptr<MemoryImage> BlankImage(int w, int h)
{
    auto aImage = std::make_unique<MemoryImage>();
    int aCount = w * h;
    aImage->mBits = std::make_unique<uint32_t[]>(aCount + 1);
    aImage->mWidth = w;
    aImage->mHeight = h;
    aImage->mHasTrans = true;
    aImage->mHasAlpha = true;
    std::memset(aImage->mBits.get(), 0, aCount * 4);
    aImage->mBits[aCount] = Sexy::MEMORYCHECK_ID;
    return aImage;
}

struct Box { int x0 = 0, y0 = 0, x1 = -1, y1 = -1; bool Empty() const { return x1 < x0; } };

Box Bounds(MemoryImage* theImage)
{
    Box b;
    b.x0 = theImage->mWidth;
    b.y0 = theImage->mHeight;
    uint32_t* aBits = theImage->GetBits();
    for (int y = 0; y < theImage->mHeight; y++)
        for (int x = 0; x < theImage->mWidth; x++)
            if ((aBits[y * theImage->mWidth + x] >> 24) > 8)
            {
                b.x0 = std::min(b.x0, x);
                b.y0 = std::min(b.y0, y);
                b.x1 = std::max(b.x1, x);
                b.y1 = std::max(b.y1, y);
            }
    return b;
}

std::unique_ptr<MemoryImage> Crop(MemoryImage* theImage, const Box& b)
{
    int w = b.x1 - b.x0 + 1, h = b.y1 - b.y0 + 1;
    auto aOut = BlankImage(w, h);
    uint32_t* aSrc = theImage->GetBits();
    for (int y = 0; y < h; y++)
        std::memcpy(&aOut->mBits[y * w], &aSrc[(b.y0 + y) * theImage->mWidth + b.x0], w * 4);
    aOut->BitsChanged();
    return aOut;
}

// one of the game's zombie animations, standing still, with only some tracks (theShow) or without some (theHide)
std::unique_ptr<MemoryImage> RenderZombie(ZombieType theType, const char* const* theShow, int theNumShow, const char* const* theHide, int theNumHide, bool theFlag)
{
    auto aCanvas = BlankImage(CANVAS, CANVAS);
    Graphics aG(aCanvas.get());
    aG.SetLinearBlend(true);
    if (theFlag)
    {
        Reanimation aFlag;
        aFlag.ReanimationInitializeType(ORIGIN, ORIGIN, ReanimationType::REANIM_FLAG);
        aFlag.SetFramesForLayer("Zombie_flag");
        aFlag.Draw(&aG);
        return aCanvas;
    }
    const ZombieDefinition& aDef = GetZombieDefinition(theType);
    if (aDef.mReanimationType == ReanimationType::REANIM_NONE)
        return aCanvas;
    Reanimation aReanim;
    aReanim.ReanimationInitializeType(ORIGIN, ORIGIN, aDef.mReanimationType);
    if (aReanim.TrackExists("anim_idle"))
        aReanim.SetFramesForLayer("anim_idle");
    else if (aReanim.TrackExists("anim_walk"))
        aReanim.SetFramesForLayer("anim_walk");
    if (aDef.mReanimationType == ReanimationType::REANIM_ZOMBIE)
    {
        Zombie::SetupReanimLayers(&aReanim, theType);
        if (theType == ZombieType::ZOMBIE_DOOR)
            aReanim.AssignRenderGroupToTrack("anim_screendoor", RENDER_GROUP_NORMAL);
    }
    if (theNumShow > 0)
    {
        aReanim.AssignRenderGroupToPrefix("", RENDER_GROUP_HIDDEN);
        for (int i = 0; i < theNumShow; i++)
            if (theShow[i])
                aReanim.AssignRenderGroupToPrefix(theShow[i], RENDER_GROUP_NORMAL);
    }
    for (int i = 0; i < theNumHide; i++)
        if (theHide[i])
            aReanim.AssignRenderGroupToPrefix(theHide[i], RENDER_GROUP_HIDDEN);
    aReanim.Draw(&aG);
    return aCanvas;
}

int Count(const char* const* theList, int theMax)
{
    int n = 0;
    while (n < theMax && theList[n])
        n++;
    return n;
}

std::string PicturesFolder()
{
    return GetAppDataPath("userdata/pvz15_zombie_maker/pictures");
}

std::filesystem::path ToPath(const std::string& theUtf8)
{
    return std::filesystem::path(std::u8string(theUtf8.begin(), theUtf8.end()));
}

// a picture (mod art or MY PICTURES) put in a canvas of its own size, at most 200 tall
std::unique_ptr<MemoryImage> RenderPicture(Image* theImage)
{
    if (theImage == nullptr || theImage->GetWidth() <= 0 || theImage->GetHeight() <= 0)
        return nullptr;
    float aScale = std::min(1.0f, 200.0f / std::max(theImage->GetWidth(), theImage->GetHeight()));
    int w = std::max(1, (int)(theImage->GetWidth() * aScale)), h = std::max(1, (int)(theImage->GetHeight() * aScale));
    auto aCanvas = BlankImage(w, h);
    Graphics aG(aCanvas.get());
    aG.SetLinearBlend(true);
    aG.DrawImage(theImage, Rect(0, 0, w, h), Rect(0, 0, theImage->GetWidth(), theImage->GetHeight()));
    return aCanvas;
}

Image* FileImage(const std::string& theName)
{
    auto it = gFiles.find(theName);
    if (it != gFiles.end())
        return it->second.get();
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    Image* aImage = nullptr;
    if (aApp)
    {
        InvalidateFileCache();
        aImage = aApp->GetImage(PicturesFolder() + "/" + theName);
        if (aImage && (aImage->GetWidth() <= 0 || aImage->GetHeight() <= 0))
        {
            delete aImage;
            aImage = nullptr;
        }
    }
    gFiles[theName].reset(aImage);
    return aImage;
}

const GameKind* FindKind(const GameKind* theList, int theCount, const std::string& theKey)
{
    for (int i = 0; i < theCount; i++)
        if (theKey == theList[i].mKey)
            return &theList[i];
    return nullptr;
}

const GameAcc* FindAcc(const std::string& theKey)
{
    for (const GameAcc& a : kAccs)
        if (theKey == a.mKey)
            return &a;
    return nullptr;
}

Box gBasicFeet;   // the Zombie body's bounds in its canvas (for the door and flag)
bool gBasicFeetDone = false;

void BasicBody()
{
    if (gBasicFeetDone)
        return;
    gBasicFeetDone = true;
    auto aBody = RenderZombie(ZombieType::ZOMBIE_NORMAL, nullptr, 0, kBodies[0].mHide, Count(kBodies[0].mHide, 4), false);
    gBasicFeet = Bounds(aBody.get());
}

// theWhich: PART_HEAD / PART_BODY / an accessory
const PartImage* GetPart(int theWhich, const std::string& theSrc)
{
    if (theSrc.empty())
        return nullptr;
    std::string aKey = std::format("{}|{}", theWhich == PART_HEAD ? 0 : theWhich == PART_BODY ? 1 : 2, theSrc);
    auto it = gCache.find(aKey);
    if (it != gCache.end())
        return it->second.mOk ? &it->second : nullptr;
    PartImage& p = gCache[aKey];
    if (theSrc.rfind("game:", 0) == 0)
    {
        std::string k = theSrc.substr(5);
        std::unique_ptr<MemoryImage> aCanvas;
        if (theWhich == PART_HEAD)
        {
            const GameKind* g = FindKind(kHeads, (int)std::size(kHeads), k);
            if (g == nullptr)
                return nullptr;
            aCanvas = RenderZombie(g->mType, g->mShow, Count(g->mShow, 3), nullptr, 0, false);
            Box b = Bounds(aCanvas.get());
            if (b.Empty())
                return nullptr;
            p.mImage = Crop(aCanvas.get(), b);
            p.mAX = (b.x1 - b.x0) / 2.0f;
            p.mAY = (float)(b.y1 - b.y0);
            p.mNX = p.mAX;
            p.mNY = (b.y1 - b.y0) * 0.25f;
            if (g->mType == ZombieType::ZOMBIE_NORMAL)
            {
                // the crown is where the game's own cone sits on this head
                const char* aCone[] = { "anim_cone" };
                auto aConeCanvas = RenderZombie(ZombieType::ZOMBIE_TRAFFIC_CONE, aCone, 1, nullptr, 0, false);
                Box c = Bounds(aConeCanvas.get());
                if (!c.Empty())
                {
                    p.mNX = (c.x0 + c.x1) / 2.0f - b.x0;
                    p.mNY = (float)(c.y1 - b.y0);
                }
            }
        }
        else if (theWhich == PART_BODY)
        {
            const GameKind* g = FindKind(kBodies, (int)std::size(kBodies), k);
            if (g == nullptr)
                return nullptr;
            aCanvas = RenderZombie(g->mType, nullptr, 0, g->mHide, Count(g->mHide, 4), false);
            Box b = Bounds(aCanvas.get());
            if (b.Empty())
                return nullptr;
            p.mImage = Crop(aCanvas.get(), b);
            p.mAX = (b.x1 - b.x0) / 2.0f;
            p.mAY = (float)(b.y1 - b.y0);
            p.mNX = p.mAX;
            p.mNY = 0;
            // the neck is where this zombie's own head sat
            const GameKind* h = FindKind(kHeads, (int)std::size(kHeads), k);
            if (h)
            {
                auto aHead = RenderZombie(h->mType, h->mShow, Count(h->mShow, 3), nullptr, 0, false);
                Box hb = Bounds(aHead.get());
                if (!hb.Empty())
                {
                    p.mNX = (hb.x0 + hb.x1) / 2.0f - b.x0;
                    p.mNY = (float)(hb.y1 - b.y0);
                }
            }
        }
        else
        {
            const GameAcc* a = FindAcc(k);
            if (a == nullptr)
                return nullptr;
            const char* aShow[] = { a->mShow };
            bool aFlag = a->mKind == ACC_FLAG || a->mKind == ACC_RALLY;
            aCanvas = RenderZombie(a->mType, aShow, a->mShow ? 1 : 0, nullptr, 0, aFlag);
            Box b = Bounds(aCanvas.get());
            if (b.Empty())
                return nullptr;
            p.mImage = Crop(aCanvas.get(), b);
            if (a->mKind == ACC_RALLY)
            {
                // the Rally Zombie's purple flag (only the cloth; the pole stays brown-ish)
                uint32_t* aBits = p.mImage->GetBits();
                for (int i = 0; i < p.mImage->mWidth * p.mImage->mHeight; i++)
                {
                    uint32_t c = aBits[i];
                    int r = (c >> 16) & 255, gg = (c >> 8) & 255, bb = c & 255;
                    if (r > 150 && gg < 120 && bb < 120)   // the red cloth
                        aBits[i] = (c & 0xFF000000) | ((uint32_t)std::min(255, r * 3 / 4) << 16) | ((uint32_t)(r / 3) << 8) | (uint32_t)std::min(255, r);
                }
                p.mImage->BitsChanged();
            }
            if (a->mKind == ACC_HAT || a->mKind == ACC_IMP)
            {
                p.mAX = (b.x1 - b.x0) / 2.0f;
                p.mAY = (float)(b.y1 - b.y0);
            }
            else
            {
                BasicBody();
                p.mAX = (b.x1 - b.x0) / 2.0f;
                p.mAY = (b.y1 - b.y0) / 2.0f;
                if (!gBasicFeet.Empty())
                {
                    p.mOffX = (b.x0 + b.x1) / 2.0f - (gBasicFeet.x0 + gBasicFeet.x1) / 2.0f;
                    p.mOffY = (b.y0 + b.y1) / 2.0f - gBasicFeet.y1;
                }
            }
        }
    }
    else
    {
        Image* aImage = nullptr;
        if (theSrc.rfind("art:", 0) == 0)
            aImage = ModArt_Get(theSrc.substr(4).c_str());
        else if (theSrc.rfind("file:", 0) == 0)
            aImage = FileImage(theSrc.substr(5));
        auto aCanvas = RenderPicture(aImage);
        if (aCanvas == nullptr)
            return nullptr;
        Box b = Bounds(aCanvas.get());
        if (b.Empty())
            return nullptr;
        p.mImage = Crop(aCanvas.get(), b);
        int w = b.x1 - b.x0, h = b.y1 - b.y0;
        p.mAX = w / 2.0f;
        p.mAY = (float)h;     // bottom middle
        p.mNX = w / 2.0f;
        p.mNY = theWhich == PART_HEAD ? h * 0.25f : 0.0f;   // a head's crown / a body's neck (guesses)
    }
    p.mOk = p.mImage != nullptr;
    return p.mOk ? &p : nullptr;
}

AccKind KindOf(const std::string& theSrc)
{
    if (theSrc.rfind("game:", 0) == 0)
        if (const GameAcc* a = FindAcc(theSrc.substr(5)))
            return a->mKind;
    return theSrc.empty() ? ACC_NONE : ACC_LOOK;
}

std::string Label(const std::string& theSrc, int theWhich)
{
    if (theSrc.empty())
        return "(none)";
    if (theSrc.rfind("game:", 0) == 0)
    {
        std::string k = theSrc.substr(5);
        if (theWhich == PART_HEAD)
        {
            if (const GameKind* g = FindKind(kHeads, (int)std::size(kHeads), k))
                return g->mLabel;
        }
        else if (theWhich == PART_BODY)
        {
            if (const GameKind* g = FindKind(kBodies, (int)std::size(kBodies), k))
                return g->mLabel;
        }
        else if (const GameAcc* a = FindAcc(k))
            return a->mLabel;
        return k;
    }
    if (theSrc.rfind("art:", 0) == 0)
        return "Mod: " + theSrc.substr(4);
    if (theSrc.rfind("file:", 0) == 0)
        return "Mine: " + theSrc.substr(5);
    return theSrc;
}

// ---- Layout: where each part goes, from the feet (0, 0), in game pixels ----------------------------
struct Placed { const PartImage* mPart; float x, y, s; int mWhich; };

std::vector<Placed> MakeLayout(const MadeZombie& z)
{
    std::vector<Placed> aOut;
    const PartImage* aBody = GetPart(PART_BODY, z.mPart[PART_BODY].mSrc);
    const PartImage* aHead = GetPart(PART_HEAD, z.mPart[PART_HEAD].mSrc);
    float bs = z.mPart[PART_BODY].mSize / 100.0f, hs = z.mPart[PART_HEAD].mSize / 100.0f;
    float aBodyX = z.mPart[PART_BODY].mX, aBodyY = z.mPart[PART_BODY].mY;
    float aNeckX = aBodyX, aNeckY = aBodyY - 80.0f * bs;
    if (aBody)
    {
        float x = aBodyX - aBody->mAX * bs, y = aBodyY - aBody->mAY * bs;
        aNeckX = x + aBody->mNX * bs;
        aNeckY = y + aBody->mNY * bs;
        aOut.push_back({ aBody, x, y, bs, PART_BODY });
    }
    float aCrownX = aNeckX, aCrownY = aNeckY - 40.0f * hs;
    if (aHead)
    {
        float x = aNeckX - aHead->mAX * hs + z.mPart[PART_HEAD].mX, y = aNeckY - aHead->mAY * hs + z.mPart[PART_HEAD].mY;
        aCrownX = x + aHead->mNX * hs;
        aCrownY = y + aHead->mNY * hs;
        aOut.push_back({ aHead, x, y, hs, PART_HEAD });
    }
    for (int a = PART_ACC1; a <= PART_ACC3; a++)
    {
        const Part& q = z.mPart[a];
        const PartImage* p = GetPart(a, q.mSrc);
        if (p == nullptr)
            continue;
        AccKind k = KindOf(q.mSrc);
        float s, x, y;
        if (k == ACC_DOOR || k == ACC_PAPER || k == ACC_FLAG || k == ACC_RALLY)
        {
            s = q.mSize / 100.0f * bs;
            x = aBodyX + p->mOffX * bs - p->mAX * s + q.mX;
            y = aBodyY + p->mOffY * bs - p->mAY * s + q.mY;
        }
        else
        {
            s = q.mSize / 100.0f * hs;
            x = aCrownX - p->mAX * s + q.mX;
            y = aCrownY - p->mAY * s + q.mY;
        }
        if (k == ACC_IMP)
        {
            // v3.97: sitting on his shoulders, a bit behind him (a guess)
            s = q.mSize / 100.0f * bs * 0.8f;
            x = aNeckX + 18.0f * bs - p->mAX * s + q.mX;
            y = aNeckY + 30.0f * bs - p->mAY * s + q.mY;
        }
        Placed aPlaced{ p, x, y, s, a };
        if (k == ACC_FLAG || k == ACC_RALLY || k == ACC_IMP)
            aOut.insert(aOut.begin(), aPlaced);   // a flag is held behind him
        else
            aOut.push_back(aPlaced);
    }
    return aOut;
}

void DrawLayout(Graphics* g, const std::vector<Placed>& theParts, float theFeetX, float theFeetY, float theScale, const MadeZombie* z = nullptr, Zombie* theZombie = nullptr)
{
    for (const Placed& p : theParts)
    {
        if (theZombie && z)
        {
            // a real accessory comes off when it's used up, and the head falls off
            if (p.mWhich == PART_HEAD && !theZombie->mHasHead)
                continue;
            if (p.mWhich >= PART_ACC1 && !z->mPart[p.mWhich].mShow)
            {
                AccKind k = KindOf(z->mPart[p.mWhich].mSrc);
                if (k == ACC_HAT && theZombie->mHelmType == HelmType::HELMTYPE_NONE)
                    continue;
                if ((k == ACC_DOOR || k == ACC_PAPER) && theZombie->mShieldType == ShieldType::SHIELDTYPE_NONE)
                    continue;
                if (k == ACC_IMP && theZombie->mMadeImp)
                    continue;   // v3.97: he threw it
            }
        }
        MemoryImage* aImage = p.mPart->mImage.get();
        Rect aDest((int)(theFeetX + p.x * theScale), (int)(theFeetY + p.y * theScale),
            std::max(1, (int)(aImage->mWidth * p.s * theScale)), std::max(1, (int)(aImage->mHeight * p.s * theScale)));
        g->DrawImage(aImage, aDest, Rect(0, 0, aImage->mWidth, aImage->mHeight));
    }
}

// ---- Price (v3.98): how strong a made zombie is, for the Zombie Lab waves -------------------------
const MadeZombie* FindById(int theId);
int Price(const MadeZombie& z, int theDepth = 0);
int RallyPrice(const MadeZombie& z, int theDepth);

int Price(const MadeZombie& z, int theDepth)
{
    float p = 50.0f;   // a Basic Zombie
    for (int a = PART_ACC1; a <= PART_ACC3; a++)
    {
        const Part& q = z.mPart[a];
        if (q.mSrc.empty() || q.mShow)
            continue;
        std::string k = q.mSrc.rfind("game:", 0) == 0 ? q.mSrc.substr(5) : "";
        if (k == "cone") p += 37;
        else if (k == "bucket") p += 110;
        else if (k == "helmet") p += 140;
        else if (k == "hardhat") p += 10;
        else if (k == "door") p += 110;
        else if (k == "paper") p += 15;
        else if (k == "flag") p += 0;
        else if (k == "rally") p += RallyPrice(z, theDepth);   // v3.99: what it calls
        else if (k == "imp") p += 50;
        else p += 37;
    }
    if (z.On(AB_NEWSPAPER)) p += 20.0f * kAngrySpeed[z.Set(AB_NEWSPAPER)];
    if (z.On(AB_JACK))      p += 150;
    if (z.On(AB_IMP))       p += 50;
    if (z.On(AB_VAULT))     p += 25.0f * kVaults[z.Set(AB_VAULT)];
    if (z.On(AB_PEAS))      p += 100.0f * 150.0f / kPeaTicks[z.Set(AB_PEAS)];
    if (z.On(AB_PORTAL))    p += 150.0f * 600.0f / kPortalTicks[z.Set(AB_PORTAL)];
    if (z.On(AB_SMASH))     p += 100.0f + 50.0f * 100.0f / kSmashTicks[z.Set(AB_SMASH)];
    if (z.On(AB_SPEED))     p *= 0.5f + 0.5f * kWalkSpeed[z.Set(AB_SPEED)];
    if (z.On(AB_HEALTH))    p += kHealth[z.Set(AB_HEALTH)] / 10.0f;
    int aPrice = (int)std::lround(p / 25.0f) * 25;
    return std::max(25, aPrice);
}

int RallyPrice(const MadeZombie& z, int theDepth)
{
    int aEach = 70;
    if (z.mRallyKind.rfind("made:", 0) == 0)
    {
        const MadeZombie* o = FindById(std::atoi(z.mRallyKind.c_str() + 5));
        aEach = o && theDepth < 1 ? Price(*o, theDepth + 1) : 100;   // (a made one he calls doesn't call again)
    }
    else
        for (const RallyKind& k : kRallyKinds)
            if (z.mRallyKind == k.mKey)
                aEach = k.mPrice;
    return kRallyCounts[std::clamp(z.mRallyCount, 0, 4)] * aEach / 4;
}

// the first wave he can come in (wave 1 = 0): one more wave for every 50 of price, at most wave 25
int FirstWave(int thePrice) { return std::min(24, thePrice / 50 - 1); }

// ---- Saving ----------------------------------------------------------------------------------------
std::string SaveFile()
{
    return GetAppDataPath("userdata/pvz15_zombie_maker/zombies.txt");
}

void Save()
{
    MkDir(GetAppDataPath("userdata"));
    MkDir(GetAppDataPath("userdata/pvz15_zombie_maker"));
    std::ofstream aOut(ToPath(SaveFile()), std::ios::trunc);
    if (!aOut.good())
        return;
    static const char* kKeys[NUM_PARTS] = { "HEAD", "BODY", "ACC1", "ACC2", "ACC3" };
    aOut << "# PvZ 1.5 Zombie Maker (one block per zombie; unknown lines are kept out of the way for later versions)\n";
    for (const MadeZombie& z : gZombies)
    {
        aOut << "ZOMBIE " << z.mId << "\nNAME " << z.mName << "\nLAB " << (z.mInLab ? 1 : 0) << "\nRALLY " << z.mRallyCount << " " << z.mRallyKind << "\n";
        for (int i = 0; i < NUM_PARTS; i++)
        {
            const Part& p = z.mPart[i];
            aOut << kKeys[i] << " " << p.mSize << " " << p.mX << " " << p.mY << " " << (p.mShow ? 1 : 0) << " " << p.mSrc << "\n";
        }
        for (int a = 0; a < NUM_AB; a++)   // v3.97
            aOut << "ABIL " << kAbilities[a].mKey << " " << (z.mAbOn[a] ? 1 : 0) << " " << z.mAbSet[a] << "\n";
        aOut << "END\n";
    }
    InvalidateFileCache();
}

void Load()
{
    if (gLoaded)
        return;
    gLoaded = true;
    std::ifstream aIn(ToPath(SaveFile()));
    std::string aLine;
    MadeZombie* z = nullptr;
    while (std::getline(aIn, aLine))
    {
        if (!aLine.empty() && aLine.back() == '\r')
            aLine.pop_back();
        std::istringstream aS(aLine);
        std::string aKey;
        aS >> aKey;
        if (aKey == "ZOMBIE")
        {
            if ((int)gZombies.size() >= ZOMBIE_MAKER_MAX)
            {
                z = nullptr;
                continue;
            }
            gZombies.emplace_back();
            z = &gZombies.back();
            aS >> z->mId;
            continue;
        }
        if (z == nullptr)
            continue;
        if (aKey == "NAME")
        {
            z->mName = aLine.size() > 5 ? aLine.substr(5) : "";
            continue;
        }
        if (aKey == "END")
        {
            z = nullptr;
            continue;
        }
        if (aKey == "RALLY")   // v3.99
        {
            aS >> z->mRallyCount >> z->mRallyKind;
            z->mRallyCount = std::clamp(z->mRallyCount, 0, (int)std::size(kRallyCounts) - 1);
            if (z->mRallyKind.empty())
                z->mRallyKind = "usual";
            continue;
        }
        if (aKey == "LAB")   // v3.98
        {
            int aOn = 0;
            aS >> aOn;
            z->mInLab = aOn != 0;
            continue;
        }
        if (aKey == "ABIL")   // v3.97
        {
            std::string aName;
            int aOn = 0, aSet = 0;
            aS >> aName >> aOn >> aSet;
            for (int a = 0; a < NUM_AB; a++)
                if (aName == kAbilities[a].mKey)
                {
                    z->mAbOn[a] = aOn != 0;
                    z->mAbSet[a] = std::clamp(aSet, 0, kAbilities[a].mNum - 1);
                }
            continue;
        }
        int aWhich = aKey == "HEAD" ? PART_HEAD : aKey == "BODY" ? PART_BODY : aKey == "ACC1" ? PART_ACC1 : aKey == "ACC2" ? PART_ACC2 : aKey == "ACC3" ? PART_ACC3 : -1;
        if (aWhich < 0)
            continue;   // something a later version added
        Part& p = z->mPart[aWhich];
        int aShow = 0;
        aS >> p.mSize >> p.mX >> p.mY >> aShow;
        p.mShow = aShow != 0;
        std::string aRest;
        std::getline(aS, aRest);
        size_t aStart = aRest.find_first_not_of(' ');
        p.mSrc = aStart == std::string::npos ? "" : aRest.substr(aStart);
        p.mSize = std::clamp(p.mSize, 20, 300);
    }
}

MadeZombie NewZombie()
{
    MadeZombie z;
    int aId = 1;
    for (const MadeZombie& o : gZombies)
        aId = std::max(aId, o.mId + 1);
    z.mId = aId;
    z.mName = std::format("Zombie {}", aId);
    z.mPart[PART_HEAD].mSrc = "game:basic";
    z.mPart[PART_BODY].mSrc = "game:basic";
    return z;
}

std::vector<std::string> ListFiles()
{
    std::vector<std::string> aNames;
    std::error_code aError;
    std::filesystem::path aDir = ToPath(PicturesFolder());
    if (!std::filesystem::is_directory(aDir, aError))
        return aNames;
    for (const auto& aEntry : std::filesystem::directory_iterator(aDir, aError))
    {
        if (!aEntry.is_regular_file(aError))
            continue;
        std::u8string aExt = aEntry.path().extension().u8string();
        std::string e(aExt.begin(), aExt.end());
        std::transform(e.begin(), e.end(), e.begin(), ::tolower);
        if (e != ".png" && e != ".jpg" && e != ".jpeg")
            continue;
        std::u8string aFile = aEntry.path().filename().u8string();
        aNames.emplace_back(aFile.begin(), aFile.end());
    }
    std::sort(aNames.begin(), aNames.end());
    return aNames;
}

// ---- The screen ------------------------------------------------------------------------------------
class ZombieMakerWidget : public Widget
{
public:
    LawnApp* mApp;
    int mSel = 0;
    int mMouseX = 0, mMouseY = 0;
    int mConfirmDelete = -1;
    bool mRenaming = false;
    std::string mRenameText;
    std::vector<std::string> mChoices[3];   // heads, bodies, accessories
    int mArtStart[3] = {}, mFileStart[3] = {};
    std::string mNote;
    int mNoteTimer = 0;
    int mCounter = 0;
    int mTab = 0;   // v3.97: 0 = parts, 1 = abilities

    explicit ZombieMakerWidget(LawnApp* theApp) : mApp(theApp)
    {
        mWantsFocus = true;
        Load();
        Refresh();
    }

    void Refresh()
    {
        std::vector<std::string> aArt = ModArt_Names(), aFiles = ListFiles();
        for (int c = 0; c < 3; c++)
        {
            std::vector<std::string>& v = mChoices[c];
            v.clear();
            if (c == 2)
                v.push_back("");
            if (c == 0)
                for (const GameKind& g : kHeads) v.push_back(std::string("game:") + g.mKey);
            else if (c == 1)
                for (const GameKind& g : kBodies) v.push_back(std::string("game:") + g.mKey);
            else
                for (const GameAcc& a : kAccs) v.push_back(std::string("game:") + a.mKey);
            mArtStart[c] = (int)v.size();
            for (const std::string& a : aArt) v.push_back("art:" + a);
            mFileStart[c] = (int)v.size();
            for (const std::string& f : aFiles) v.push_back("file:" + f);
        }
        // a picture may have been changed in the folder: load it again
        for (auto it = gCache.begin(); it != gCache.end();)
            it = it->first.find("|file:") != std::string::npos ? gCache.erase(it) : std::next(it);
        gFiles.clear();
    }

    static int ChoiceList(int thePart) { return thePart == PART_HEAD ? 0 : thePart == PART_BODY ? 1 : 2; }

    MadeZombie* Cur() { return mSel >= 0 && mSel < (int)gZombies.size() ? &gZombies[mSel] : nullptr; }

    // rects
    static Rect BackRect()     { return Rect(15, 552, 130, 36); }
    static Rect PicturesRect() { return Rect(155, 552, 160, 36); }
    static Rect RefreshRect()  { return Rect(325, 552, 120, 36); }
    static Rect NewRect()      { return Rect(15, 62, 205, 26); }
    static Rect RowRect(int i) { return Rect(15, 96 + i * 27, 180, 25); }
    static Rect DelRect(int i) { return Rect(198, 96 + i * 27, 22, 25); }
    static Rect PreviewRect()  { return Rect(232, 62, 280, 480); }
    static int  PartY(int p)   { return 62 + p * 96; }
    static Rect PrevRect(int p){ return Rect(522, PartY(p) + 18, 26, 24); }
    static Rect NextRect(int p){ return Rect(764, PartY(p) + 18, 26, 24); }
    static Rect JumpRect(int p, int i) { return Rect(522 + i * 46, PartY(p) + 46, 44, 20); }
    static Rect SizeRect(int p, int i) { return Rect(664 + i * 104, PartY(p) + 46, 22, 20); }   // 0 = -, 1 = +
    static Rect MoveRect(int p, int i) { return Rect(522 + i * 26, PartY(p) + 70, 24, 20); }    // left, up, down, right
    static Rect ResetRect(int p)       { return Rect(628, PartY(p) + 70, 50, 20); }
    static Rect ShowRect(int p)        { return Rect(682, PartY(p) + 70, 108, 20); }
    static Rect RallyPrev(int i)       { return Rect(340, 466 + i * 26, 22, 22); }   // v3.99: 0 = what, 1 = how many
    static Rect RallyNext(int i)       { return Rect(484, 466 + i * 26, 22, 22); }
    bool HasRealRally(const MadeZombie& z) const
    {
        for (int a = PART_ACC1; a <= PART_ACC3; a++)
            if (!z.mPart[a].mShow && KindOf(z.mPart[a].mSrc) == ACC_RALLY)
                return true;
        return false;
    }
    // the rally choices: the game's kinds, then every made zombie
    std::vector<std::string> RallyChoices() const
    {
        std::vector<std::string> v;
        for (const RallyKind& k : kRallyKinds)
            v.push_back(k.mKey);
        for (const MadeZombie& o : gZombies)
            v.push_back(std::format("made:{}", o.mId));
        return v;
    }
    static std::string RallyLabel(const std::string& theKind)
    {
        if (theKind.rfind("made:", 0) == 0)
        {
            const MadeZombie* o = FindById(std::atoi(theKind.c_str() + 5));
            return o ? o->mName : "(gone)";
        }
        for (const RallyKind& k : kRallyKinds)
            if (theKind == k.mKey)
                return k.mLabel;
        return theKind;
    }
    static Rect SaveRect()             { return Rect(15, 28, 205, 28); }   // v3.98
    static Rect TabRect(int i)         { return Rect(560 + i * 118, 28, 112, 26); }
    static int  AbY(int a)             { return 62 + a * 53; }
    static Rect AbOnRect(int a)        { return Rect(522, AbY(a), 150, 24); }
    static Rect AbPrevRect(int a)      { return Rect(676, AbY(a), 22, 24); }
    static Rect AbNextRect(int a)      { return Rect(768, AbY(a), 22, 24); }
    bool Over(const Rect& r) const { return r.Contains(mMouseX, mMouseY); }

    void Note(const std::string& theText)
    {
        mNote = theText;
        mNoteTimer = 300;
    }

    void Update() override
    {
        Widget::Update();
        mCounter++;
        if (mNoteTimer > 0)
            mNoteTimer--;
        MarkDirty();
    }

    void Button(Graphics* g, const Rect& r, const std::string& theText, bool theOn = false, _Font* theFont = nullptr)
    {
        g->SetColor(theOn ? Color(120, 170, 70) : Over(r) ? Color(150, 115, 60) : Color(110, 80, 40));
        g->FillRect(r);
        g->SetColor(Color(40, 25, 10));
        g->DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
        _Font* f = theFont ? theFont : FONT_BRIANNETOD12;
        PvzpDrawString(g, theText, r.mX + r.mWidth / 2, r.mY + r.mHeight / 2 + f->GetAscent() / 2 - 1, f, Color(255, 240, 200), DS_ALIGN_CENTER);
    }

    void Draw(Graphics* g) override
    {
        g->SetColor(Color(34, 30, 48));
        g->FillRect(0, 0, mWidth, mHeight);
        PvzpDrawString(g, "ZOMBIE MAKER", 400, 40, FONT_HOUSEOFTERROR28, Color(180, 255, 140), DS_ALIGN_CENTER);

        // left: the zombies
        Button(g, NewRect(), (int)gZombies.size() >= ZOMBIE_MAKER_MAX ? "FULL (16)" : "+ NEW ZOMBIE");
        for (int i = 0; i < (int)gZombies.size(); i++)
        {
            Rect r = RowRect(i);
            g->SetColor(i == mSel ? Color(90, 130, 60) : Over(r) ? Color(70, 60, 90) : Color(55, 48, 72));
            g->FillRect(r);
            std::string aName = gZombies[i].mName;
            if (i == mSel && mRenaming)
                aName = mRenameText + ((mCounter / 30) % 2 ? "_" : " ");
            PvzpDrawString(g, aName, r.mX + 6, r.mY + 18, FONT_BRIANNETOD12, Color(255, 245, 220), DS_ALIGN_LEFT);
            Button(g, DelRect(i), mConfirmDelete == i ? "?" : "X", mConfirmDelete == i);
            if (gZombies[i].mInLab)
            {
                // v3.98: a green check mark = saved to the Zombie Lab
                int cx = r.mX + r.mWidth - 20, cy = r.mY + 13;
                g->SetColor(Color(120, 255, 90));
                for (int t = 0; t < 3; t++)
                {
                    g->DrawLine(cx, cy + t - 1, cx + 4, cy + 4 + t - 1);
                    g->DrawLine(cx + 4, cy + 4 + t - 1, cx + 12, cy - 5 + t - 1);
                }
            }
        }
        if (!gZombies.empty())
            PvzpDrawString(g, mRenaming ? "Type a name, Enter when done" : "Click the picked name to rename it",
                15, 96 + (int)gZombies.size() * 27 + 16, FONT_BRIANNETOD12, Color(190, 180, 220), DS_ALIGN_LEFT);

        // middle: the preview
        Rect pr = PreviewRect();
        for (int y = 0; y < pr.mHeight; y += 20)
            for (int x = 0; x < pr.mWidth; x += 20)
            {
                g->SetColor(((x + y) / 20) % 2 ? Color(70, 105, 55) : Color(80, 118, 62));
                g->FillRect(pr.mX + x, pr.mY + y, std::min(20, pr.mWidth - x), std::min(20, pr.mHeight - y));
            }
        g->SetColor(Color(20, 15, 10));
        g->DrawRect(pr.mX, pr.mY, pr.mWidth - 1, pr.mHeight - 1);
        MadeZombie* z = Cur();
        if (z)
        {
            Graphics aG(*g);
            aG.SetLinearBlend(true);
            aG.ClipRect(pr.mX + 1, pr.mY + 1, pr.mWidth - 2, pr.mHeight - 2);
            DrawLayout(&aG, MakeLayout(*z), pr.mX + pr.mWidth / 2.0f, pr.mY + pr.mHeight - 40.0f, 2.0f);
            if (HasRealRally(*z))
            {
                // v3.99: what his rally flag calls
                g->SetColor(Color(25, 22, 35, 220));
                g->FillRect(236, 462, 274, 54);
                PvzpDrawString(g, "RALLY CALLS", 242, 482, FONT_BRIANNETOD12, Color(220, 170, 255), DS_ALIGN_LEFT);
                PvzpDrawString(g, "HOW MANY", 242, 508, FONT_BRIANNETOD12, Color(220, 170, 255), DS_ALIGN_LEFT);
                std::string aWhat = RallyLabel(z->mRallyKind);
                if (aWhat.size() > 16)
                    aWhat = aWhat.substr(0, 15) + "...";
                PvzpDrawString(g, aWhat, 423, 482, FONT_BRIANNETOD12, Color(255, 255, 255), DS_ALIGN_CENTER);
                PvzpDrawString(g, std::format("{}", kRallyCounts[std::clamp(z->mRallyCount, 0, 4)]), 423, 508, FONT_BRIANNETOD12, Color(255, 255, 255), DS_ALIGN_CENTER);
                for (int i = 0; i < 2; i++)
                {
                    Button(g, RallyPrev(i), "<");
                    Button(g, RallyNext(i), ">");
                }
            }
            PvzpDrawString(g, "Shown 2x. Place it in LAB SANDBOX (Zombies tab).", pr.mX + pr.mWidth / 2, pr.mY + pr.mHeight - 12, FONT_BRIANNETOD12, Color(240, 255, 220), DS_ALIGN_CENTER);
        }
        else
            PvzpDrawString(g, "Make a new zombie on the left", pr.mX + pr.mWidth / 2, pr.mY + pr.mHeight / 2, FONT_BRIANNETOD16, Color(240, 255, 220), DS_ALIGN_CENTER);

        // v3.97: PARTS / ABILITIES tabs
        if (z)
        {
            // v3.98: SAVE turns the Zombie Lab on or off for this zombie
            int aPrice = Price(*z);
            Button(g, SaveRect(), z->mInLab ? std::format("SAVE: ON (PRICE {})", aPrice) : "SAVE: OFF (SANDBOX ONLY)", z->mInLab);
            PvzpDrawString(g, std::format("Price {}: comes in Zombie Lab waves from wave {}", aPrice, FirstWave(aPrice) + 1),
                pr.mX + pr.mWidth / 2, pr.mY + 18, FONT_BRIANNETOD12, z->mInLab ? Color(170, 255, 140) : Color(220, 220, 220), DS_ALIGN_CENTER);
            Button(g, TabRect(0), "PARTS", mTab == 0);
            Button(g, TabRect(1), "ABILITIES", mTab == 1);
        }
        if (z && mTab == 1)
            for (int a = 0; a < NUM_AB; a++)
            {
                const AbilityDef& d = kAbilities[a];
                int y = AbY(a);
                Button(g, AbOnRect(a), std::string(d.mName) + (z->On(a) ? ": ON" : ": OFF"), z->On(a));
                Button(g, AbPrevRect(a), "<");
                Button(g, AbNextRect(a), ">");
                g->SetColor(Color(25, 22, 35));
                g->FillRect(700, y, 66, 24);
                PvzpDrawString(g, d.mSet[z->Set(a)], 733, y + 17, FONT_BRIANNETOD12, z->On(a) ? Color(255, 255, 255) : Color(140, 140, 150), DS_ALIGN_CENTER);
                PvzpDrawString(g, d.mText, 522, y + 40, FONT_BRIANNETOD12, Color(200, 220, 255), DS_ALIGN_LEFT);
            }
        // right: the parts
        if (z && mTab == 0)
            for (int p = 0; p < NUM_PARTS; p++)
            {
                const Part& q = z->mPart[p];
                int y = PartY(p);
                PvzpDrawString(g, kPartNames[p], 522, y + 12, FONT_HOUSEOFTERROR16, Color(255, 220, 120), DS_ALIGN_LEFT);
                if (p >= PART_ACC1)
                {
                    AccKind k = KindOf(q.mSrc);
                    const char* aWhat = k == ACC_NONE ? "" : q.mShow ? "just for show" :
                        k == ACC_HAT ? "protects his head" : k == ACC_DOOR || k == ACC_PAPER ? "a shield" :
                        k == ACC_FLAG ? "flag zombie" : k == ACC_RALLY ? "calls a huge wave" : k == ACC_IMP ? "thrown at half health" : "+370 health";
                    PvzpDrawString(g, aWhat, 790, y + 12, FONT_BRIANNETOD12, Color(200, 220, 255), DS_ALIGN_RIGHT);
                }
                Button(g, PrevRect(p), "<");
                Button(g, NextRect(p), ">");
                g->SetColor(Color(25, 22, 35));
                g->FillRect(550, y + 18, 212, 24);
                std::string aLabel = Label(q.mSrc, p);
                if (aLabel.size() > 28)
                    aLabel = aLabel.substr(0, 27) + "...";
                PvzpDrawString(g, aLabel, 656, y + 35, FONT_BRIANNETOD12, Color(255, 255, 255), DS_ALIGN_CENTER);
                Button(g, JumpRect(p, 0), "GAME");
                Button(g, JumpRect(p, 1), "MOD");
                Button(g, JumpRect(p, 2), "MINE");
                Button(g, SizeRect(p, 0), "-");
                Button(g, SizeRect(p, 1), "+");
                PvzpDrawString(g, std::format("{}%", q.mSize), 727, y + 61, FONT_BRIANNETOD12, Color(255, 255, 255), DS_ALIGN_CENTER);
                static const char* kArrows[4] = { "<", "^", "v", ">" };
                for (int i = 0; i < 4; i++)
                    Button(g, MoveRect(p, i), kArrows[i]);
                Button(g, ResetRect(p), "RESET");
                if (p >= PART_ACC1)
                    Button(g, ShowRect(p), q.mShow ? "JUST FOR SHOW" : "REAL", q.mShow);
            }

        Button(g, BackRect(), "BACK", false, FONT_HOUSEOFTERROR16);
        Button(g, PicturesRect(), "MY PICTURES", false, FONT_HOUSEOFTERROR16);
        Button(g, RefreshRect(), "REFRESH", false, FONT_HOUSEOFTERROR16);
        PvzpDrawString(g, "MY PICTURES opens a folder: put PNGs there, then REFRESH. Right click < > to jump 10.",
            455, 566, FONT_BRIANNETOD12, Color(200, 190, 230), DS_ALIGN_LEFT);
        if (mNoteTimer > 0)
            PvzpDrawString(g, mNote, 455, 584, FONT_BRIANNETOD12, Color(255, 230, 120), DS_ALIGN_LEFT);
    }

    void MouseMove(int x, int y) override { mMouseX = x; mMouseY = y; }
    void MouseDrag(int x, int y) override { mMouseX = x; mMouseY = y; }

    void Changed()
    {
        Save();
    }

    void FinishRename()
    {
        if (!mRenaming)
            return;
        mRenaming = false;
        if (MadeZombie* z = Cur())
        {
            std::string t = mRenameText;
            while (!t.empty() && t.back() == ' ')
                t.pop_back();
            if (!t.empty())
                z->mName = t;
            Changed();
        }
    }

    void MouseDown(int x, int y, int theBtnNum, int theClickCount) override
    {
        (void)theClickCount;
        mMouseX = x;
        mMouseY = y;
        bool aRight = theBtnNum != 0;
        if (BackRect().Contains(x, y))
        {
            mApp->PlaySample(SOUND_TAP);
            FinishRename();
            ZombieMaker_Close(mApp);
            return;
        }
        if (PicturesRect().Contains(x, y))
        {
            mApp->PlaySample(SOUND_TAP);
            MkDir(GetAppDataPath("userdata"));
            MkDir(GetAppDataPath("userdata/pvz15_zombie_maker"));
            MkDir(PicturesFolder());
            std::string aUrl = "file:///" + PicturesFolder();
            std::replace(aUrl.begin(), aUrl.end(), '\\', '/');
            if (!SDL_OpenURL(aUrl.c_str()))
                Note("Couldn't open it. The folder is: " + PicturesFolder());
            else
                Note("Put PNG pictures in that folder, then click REFRESH.");
            return;
        }
        if (RefreshRect().Contains(x, y))
        {
            mApp->PlaySample(SOUND_TAP);
            Refresh();
            Note(std::format("{} of your pictures found.", (int)mChoices[0].size() - mFileStart[0]));
            return;
        }
        if (NewRect().Contains(x, y))
        {
            FinishRename();
            if ((int)gZombies.size() >= ZOMBIE_MAKER_MAX)
            {
                mApp->PlaySample(SOUND_BUZZER);
                return;
            }
            mApp->PlaySample(SOUND_PLANT);
            gZombies.push_back(NewZombie());
            mSel = (int)gZombies.size() - 1;
            mConfirmDelete = -1;
            Changed();
            return;
        }
        for (int i = 0; i < (int)gZombies.size(); i++)
        {
            if (DelRect(i).Contains(x, y))
            {
                if (mConfirmDelete != i)
                {
                    mApp->PlaySample(SOUND_TAP);
                    mConfirmDelete = i;   // a second click deletes
                    Note("Click ? again to delete " + gZombies[i].mName + ".");
                    return;
                }
                mApp->PlaySample(SOUND_SHOVEL);
                mRenaming = false;
                gZombies.erase(gZombies.begin() + i);
                mConfirmDelete = -1;
                mSel = std::clamp(mSel, 0, std::max(0, (int)gZombies.size() - 1));
                Changed();
                return;
            }
            if (RowRect(i).Contains(x, y))
            {
                mApp->PlaySample(SOUND_TAP);
                mConfirmDelete = -1;
                if (i == mSel && !mRenaming)
                {
                    mRenaming = true;
                    mRenameText = gZombies[i].mName;
                }
                else
                {
                    FinishRename();
                    mSel = i;
                }
                return;
            }
        }
        mConfirmDelete = -1;
        MadeZombie* z = Cur();
        if (z == nullptr)
            return;
        if (HasRealRally(*z))
            for (int i = 0; i < 2; i++)
            {
                int aStep = RallyNext(i).Contains(x, y) ? 1 : RallyPrev(i).Contains(x, y) ? -1 : 0;
                if (aStep == 0)
                    continue;
                if (i == 0)
                {
                    std::vector<std::string> v = RallyChoices();
                    int aAt = (int)(std::find(v.begin(), v.end(), z->mRallyKind) - v.begin());
                    if (aAt >= (int)v.size())
                        aAt = 0;
                    z->mRallyKind = v[(aAt + aStep + (int)v.size()) % (int)v.size()];
                }
                else
                    z->mRallyCount = (std::clamp(z->mRallyCount, 0, 4) + aStep + 5) % 5;
                mApp->PlaySample(SOUND_TAP);
                Changed();
                return;
            }
        if (SaveRect().Contains(x, y))
        {
            z->mInLab = !z->mInLab;
            mApp->PlaySample(z->mInLab ? SOUND_PLANT : SOUND_TAP);
            Changed();
            Note(z->mInLab ? std::format("{} is in the Zombie Lab now (price {}).", z->mName, Price(*z))
                           : z->mName + " is only in the Lab Sandbox now.");
            return;
        }
        for (int i = 0; i < 2; i++)
            if (TabRect(i).Contains(x, y))
            {
                mTab = i;
                mApp->PlaySample(SOUND_TAP);
                return;
            }
        if (mTab == 1)
        {
            for (int a = 0; a < NUM_AB; a++)
            {
                int n = kAbilities[a].mNum;
                if (AbOnRect(a).Contains(x, y)) { z->mAbOn[a] = !z->mAbOn[a]; }
                else if (AbPrevRect(a).Contains(x, y)) { z->mAbSet[a] = (z->Set(a) + n - 1) % n; z->mAbOn[a] = true; }
                else if (AbNextRect(a).Contains(x, y)) { z->mAbSet[a] = (z->Set(a) + 1) % n; z->mAbOn[a] = true; }
                else continue;
                mApp->PlaySample(SOUND_TAP);
                Changed();
                return;
            }
            return;
        }
        for (int p = 0; p < NUM_PARTS; p++)
        {
            Part& q = z->mPart[p];
            std::vector<std::string>& v = mChoices[ChoiceList(p)];
            int c = ChoiceList(p);
            int aAt = (int)(std::find(v.begin(), v.end(), q.mSrc) - v.begin());
            bool aIn = aAt < (int)v.size();
            auto Pick = [&](int theIndex) {
                if (v.empty())
                    return;
                theIndex = ((theIndex % (int)v.size()) + (int)v.size()) % (int)v.size();
                q.mSrc = v[theIndex];
                mApp->PlaySample(SOUND_TAP);
                Changed();
            };
            if (PrevRect(p).Contains(x, y)) { Pick(aIn ? aAt - (aRight ? 10 : 1) : 0); return; }
            if (NextRect(p).Contains(x, y)) { Pick(aIn ? aAt + (aRight ? 10 : 1) : 0); return; }
            if (JumpRect(p, 0).Contains(x, y)) { Pick(c == 2 ? 1 : 0); return; }
            if (JumpRect(p, 1).Contains(x, y)) { Pick(mArtStart[c]); return; }
            if (JumpRect(p, 2).Contains(x, y))
            {
                if (mFileStart[c] >= (int)v.size())
                {
                    mApp->PlaySample(SOUND_BUZZER);
                    Note("No pictures yet: click MY PICTURES, put PNGs there, then REFRESH.");
                    return;
                }
                Pick(mFileStart[c]);
                return;
            }
            int aStep = aRight ? 50 : 10;
            if (SizeRect(p, 0).Contains(x, y)) { q.mSize = std::max(20, q.mSize - aStep); mApp->PlaySample(SOUND_TAP); Changed(); return; }
            if (SizeRect(p, 1).Contains(x, y)) { q.mSize = std::min(300, q.mSize + aStep); mApp->PlaySample(SOUND_TAP); Changed(); return; }
            int aMove = aRight ? 12 : 3;
            static const int kDX[4] = { -1, 0, 0, 1 }, kDY[4] = { 0, -1, 1, 0 };
            for (int i = 0; i < 4; i++)
                if (MoveRect(p, i).Contains(x, y))
                {
                    q.mX = std::clamp(q.mX + kDX[i] * aMove, -150, 150);
                    q.mY = std::clamp(q.mY + kDY[i] * aMove, -150, 150);
                    mApp->PlaySample(SOUND_TAP);
                    Changed();
                    return;
                }
            if (ResetRect(p).Contains(x, y))
            {
                q.mSize = 100;
                q.mX = q.mY = 0;
                mApp->PlaySample(SOUND_TAP);
                Changed();
                return;
            }
            if (p >= PART_ACC1 && ShowRect(p).Contains(x, y))
            {
                q.mShow = !q.mShow;
                mApp->PlaySample(SOUND_TAP);
                Changed();
                return;
            }
        }
    }

    void KeyChar(char theChar) override
    {
        if (!mRenaming)
            return;
        bool aOk = (theChar >= 'a' && theChar <= 'z') || (theChar >= 'A' && theChar <= 'Z') || (theChar >= '0' && theChar <= '9') ||
            theChar == ' ' || theChar == '-' || theChar == '_' || theChar == '!' || theChar == '\'' || theChar == '&';
        if (aOk && mRenameText.size() < 20)
            mRenameText += theChar;
    }

    void KeyDown(KeyCode theKey) override
    {
        if (mRenaming)
        {
            if (theKey == KeyCode::KEYCODE_BACK && !mRenameText.empty())
                mRenameText.pop_back();
            else if (theKey == KeyCode::KEYCODE_RETURN)
                FinishRename();
            else if (theKey == KeyCode::KEYCODE_ESCAPE)
                mRenaming = false;
            return;
        }
        if (theKey == KeyCode::KEYCODE_ESCAPE)
            ZombieMaker_Close(mApp);
    }
};

ZombieMakerWidget* gMaker = nullptr;
}   // namespace

void ZombieMaker_Open(LawnApp* theApp)
{
    if (gMaker)
        return;
    gMaker = new ZombieMakerWidget(theApp);
    gMaker->Resize(0, 0, BOARD_WIDTH, BOARD_HEIGHT);
    theApp->mWidgetManager->AddWidget(gMaker);
    theApp->mWidgetManager->BringToFront(gMaker);
    theApp->mWidgetManager->SetFocus(gMaker);
}

void ZombieMaker_Close(LawnApp* theApp)
{
    if (gMaker == nullptr)
        return;
    ZombieMakerWidget* aMaker = gMaker;
    gMaker = nullptr;
    theApp->mWidgetManager->RemoveWidget(aMaker);
    theApp->SafeDeleteWidget(aMaker);
    Cheats_FocusMoreMenu(theApp);
}

bool ZombieMaker_IsOpen()
{
    return gMaker != nullptr;
}

std::unique_ptr<MemoryImage> ZombieMaker_RenderHead(ZombieType theType)
{
    const char* const aShow[] = { "anim_head", "anim_hair" };
    auto aCanvas = RenderZombie(theType, aShow, 2, nullptr, 0, false);
    Box b = Bounds(aCanvas.get());
    return b.Empty() ? nullptr : Crop(aCanvas.get(), b);
}

int ZombieMaker_Count()
{
    Load();
    return (int)gZombies.size();
}

std::string ZombieMaker_Name(int theIndex)
{
    Load();
    return theIndex >= 0 && theIndex < (int)gZombies.size() ? gZombies[theIndex].mName : "";
}

void ZombieMaker_DrawIcon(Graphics* g, int theIndex, float x, float y, float theScale)
{
    Load();
    if (theIndex < 0 || theIndex >= (int)gZombies.size())
        return;
    std::vector<Placed> aParts = MakeLayout(gZombies[theIndex]);
    // fit it in the slot
    float aTop = 0, aLeft = 0, aRight = 0;
    for (const Placed& p : aParts)
    {
        aTop = std::min(aTop, p.y);
        aLeft = std::min(aLeft, p.x);
        aRight = std::max(aRight, p.x + p.mPart->mImage->mWidth * p.s);
    }
    float aSize = std::max({ -aTop, aRight - aLeft, 1.0f });
    float s = 46.0f * theScale / aSize;
    Graphics aG(*g);
    aG.SetLinearBlend(true);
    DrawLayout(&aG, aParts, x + 25.0f * theScale - (aLeft + aRight) / 2.0f * s, y + 48.0f * theScale, s);
}

namespace
{
const MadeZombie* FindById(int theId)
{
    for (const MadeZombie& z : gZombies)
        if (z.mId == theId)
            return &z;
    return nullptr;
}
}

Zombie* ZombieMaker_Spawn(Board* theBoard, int theIndex, int theRow, float theX)
{
    Load();
    if (theBoard == nullptr || theIndex < 0 || theIndex >= (int)gZombies.size())
        return nullptr;
    const MadeZombie& z = gZombies[theIndex];
    // the real (not just for show) accessories do their job
    bool aFlag = false, aRally = false;
    int aHelm = 0, aShield = 0, aExtra = 0;
    HelmType aHelmType = HelmType::HELMTYPE_NONE;
    ShieldType aShieldType = ShieldType::SHIELDTYPE_NONE;
    for (int a = PART_ACC1; a <= PART_ACC3; a++)
    {
        const Part& q = z.mPart[a];
        if (q.mSrc.empty() || q.mShow)
            continue;
        std::string k = q.mSrc.rfind("game:", 0) == 0 ? q.mSrc.substr(5) : "";
        if (k == "cone")        { aHelm += 370;  if (aHelmType == HelmType::HELMTYPE_NONE) aHelmType = HelmType::HELMTYPE_TRAFFIC_CONE; }
        else if (k == "bucket") { aHelm += 1100; aHelmType = HelmType::HELMTYPE_PAIL; }
        else if (k == "helmet") { aHelm += 1400; aHelmType = HelmType::HELMTYPE_PAIL; }   // metal, like the bucket
        else if (k == "hardhat"){ aHelm += 100;  if (aHelmType == HelmType::HELMTYPE_NONE) aHelmType = HelmType::HELMTYPE_DIGGER; }
        else if (k == "door")   { aShield += 1100; aShieldType = ShieldType::SHIELDTYPE_DOOR; }
        else if (k == "paper")  { aShield += 150; if (aShieldType == ShieldType::SHIELDTYPE_NONE) aShieldType = ShieldType::SHIELDTYPE_NEWSPAPER; }
        else if (k == "flag")   aFlag = true;
        else if (k == "rally")  aRally = true;
        else if (k == "imp")    {}   // v3.97: thrown at half health (ZombieMaker_Update)
        else                    aExtra += 370;   // one of the mod's or your pictures: extra health (a guess)
    }
    Zombie* aZombie = theBoard->AddZombieInRow(aFlag || aRally ? ZombieType::ZOMBIE_FLAG : ZombieType::ZOMBIE_NORMAL, theRow, Zombie::ZOMBIE_WAVE_DEBUG);
    if (aZombie == nullptr)
        return nullptr;
    aZombie->mPosX = std::clamp(theX, -40.0f, 900.0f);   // v3.98: wave ones come in from off the screen
    aZombie->mX = (int)aZombie->mPosX;
    aZombie->mMadeZombie = z.mId;
    if (aHelm > 0)
    {
        aZombie->mHelmType = aHelmType;
        aZombie->mHelmHealth = aZombie->mHelmMaxHealth = aHelm;
    }
    if (aShield > 0)
    {
        aZombie->mShieldType = aShieldType;
        aZombie->mShieldHealth = aZombie->mShieldMaxHealth = aShield;
    }
    if (aExtra > 0)
    {
        aZombie->mBodyHealth += aExtra;
        aZombie->mBodyMaxHealth += aExtra;
    }
    if (aRally)
        Cheats_MakeRally(aZombie);
    // v3.97: abilities
    if (z.On(AB_HEALTH))
    {
        aZombie->mBodyHealth += kHealth[z.Set(AB_HEALTH)];
        aZombie->mBodyMaxHealth += kHealth[z.Set(AB_HEALTH)];
    }
    aZombie->mMadeHadShield = aShield > 0 ? 1 : 0;
    aZombie->mMadeVaults = z.On(AB_VAULT) ? kVaults[z.Set(AB_VAULT)] : 0;
    aZombie->mMadeShot = z.On(AB_PEAS) ? kPeaTicks[z.Set(AB_PEAS)] : 0;
    aZombie->mMadeCall = z.On(AB_PORTAL) ? kPortalTicks[z.Set(AB_PORTAL)] : 0;
    return aZombie;
}

// ---- Abilities at play time (v3.97) ---------------------------------------------------------------
namespace
{
constexpr float IMP_GRAVITY = 0.05f;        // like THOWN_ZOMBIE_GRAVITY in Zombie.cpp
constexpr int   VAULT_TIME = 45;
constexpr float VAULT_DIST = 110.0f;        // about one tile and a bit, like the Surfboard Zombie's hop
constexpr int   JACK_POP_TIME = 110;        // like the Jack-in-the-Box Zombie

bool HasRealImp(const MadeZombie& z)
{
    for (int a = PART_ACC1; a <= PART_ACC3; a++)
        if (!z.mPart[a].mShow && KindOf(z.mPart[a].mSrc) == ACC_IMP)
            return true;
    return false;
}

float Dir(Zombie* theZombie) { return theZombie->mMindControlled ? -1.0f : 1.0f; }   // a hypnotized one goes right

bool Walking(Zombie* theZombie)
{
    return theZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_NORMAL && !theZombie->mIsEating && !theZombie->IsImmobilizied() &&
        theZombie->mMadeJackPop == 0 && theZombie->mMadeJump == 0;
}

void ThrowImp(Zombie* theZombie, int theTile)
{
    Board* aBoard = theZombie->mBoard;
    Zombie* aImp = aBoard->AddZombieInRow(ZombieType::ZOMBIE_IMP, theZombie->mRow, Zombie::ZOMBIE_WAVE_DEBUG);
    if (aImp == nullptr)
        return;
    // where an Imp's mPosX is when he stands on that tile (a guess: his feet are about 40 px in)
    float aToX = aBoard->GridToPixelX(theTile, theZombie->mRow) - 20.0f;
    aImp->mPosX = theZombie->mPosX;
    aImp->mPosY = theZombie->mPosY;
    aImp->mVariant = false;
    aImp->mAltitude = 60.0f;
    aImp->mRenderOrder = theZombie->mRenderOrder + 1;
    aImp->mZombiePhase = ZombiePhase::PHASE_IMP_GETTING_THROWN;
    float aDist;
    if (theZombie->mMindControlled)
    {
        aImp->StartMindControlled();
        aImp->mVelX = -3.0f;
        aDist = std::max(20.0f, aToX - aImp->mPosX);
    }
    else
    {
        aImp->mVelX = 3.0f;
        aDist = std::max(20.0f, aImp->mPosX - aToX);   // a tile behind him: just a short hop
    }
    aImp->mVelZ = 0.5f * (aDist / 3.0f) * IMP_GRAVITY;
    aImp->PlayZombieReanim("anim_thrown", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 0, 18.0f);
    aImp->UpdateReanim();
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_IMP);
}

void Shoot(Zombie* theZombie)
{
    Board* aBoard = theZombie->mBoard;
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_THROW);
    float aX = theZombie->mPosX + 10.0f, aY = theZombie->mPosY + 20.0f - theZombie->mAltitude;   // his mouth (a guess)
    if (theZombie->mMindControlled)
    {
        Projectile* aPea = aBoard->AddProjectile(aX + 60.0f, aY, theZombie->mRenderOrder, theZombie->mRow, ProjectileType::PROJECTILE_PEA);
        aPea->mDamageRangeFlags = 1;
        return;
    }
    Projectile* aPea = aBoard->AddProjectile(aX, aY, theZombie->mRenderOrder, theZombie->mRow, ProjectileType::PROJECTILE_ZOMBIE_PEA);
    aPea->mMotionType = ProjectileMotion::MOTION_BACKWARDS;
}

void CallFromPortal(Zombie* theZombie)
{
    static const ZombieType kTypes[] = { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_TRAFFIC_CONE,
                                         ZombieType::ZOMBIE_PAIL, ZombieType::ZOMBIE_DOOR };
    Zombie* aNew = theZombie->mBoard->AddZombieInRow(kTypes[RandRangeInt(0, 3)], theZombie->mRow, Zombie::ZOMBIE_WAVE_DEBUG);
    if (aNew == nullptr)
        return;
    aNew->mPosX = std::max(-40.0f, theZombie->mPosX - Dir(theZombie) * 30.0f);
    aNew->mX = static_cast<int>(aNew->mPosX);
    if (theZombie->mMindControlled)
        aNew->StartMindControlled();
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_PORTAL);
    theZombie->mApp->AddPvzpParticle(static_cast<int>(theZombie->mPosX + 30.0f), static_cast<int>(theZombie->mPosY + 80.0f),
        theZombie->mRenderOrder + 1, ParticleEffect::PARTICLE_PLANTING);
}

void JackExplode(Zombie* theZombie)
{
    Board* aBoard = theZombie->mBoard;
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_EXPLOSION);
    int aPosX = theZombie->mX + theZombie->mWidth / 2, aPosY = theZombie->mY + theZombie->mHeight / 2;
    // the Jack-in-the-Box Zombie's own blast
    if (theZombie->mMindControlled)
        aBoard->KillAllZombiesInRadius(theZombie->mRow, aPosX, aPosY, 115, 1, true, 127);
    else
    {
        aBoard->KillAllZombiesInRadius(theZombie->mRow, aPosX, aPosY, 115, 1, true, 255);
        aBoard->KillAllPlantsInRadius(aPosX, aPosY, 115);
    }
    theZombie->mApp->AddPvzpParticle(aPosX, aPosY, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 0), ParticleEffect::PARTICLE_JACKEXPLODE);
    aBoard->ShakeBoard(4, -6);
    theZombie->DieNoLoot();
}
}

void ZombieMaker_Update(Zombie* theZombie)
{
    const MadeZombie* z = FindById(theZombie->mMadeZombie);
    if (z == nullptr || theZombie->mDead || theZombie->IsDeadOrDying() || theZombie->mBoard == nullptr ||
        theZombie->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    Board* aBoard = theZombie->mBoard;
    float aDir = Dir(theZombie);
    bool aOnLawn = theZombie->mPosX < 760.0f;
    float aChill = theZombie->mChilledCounter > 0 ? 0.5f : 1.0f;

    // Jack-in-the-Box: pops, then blows up
    if (theZombie->mMadeJackPop > 0)
    {
        theZombie->mPosX = theZombie->mMadeHoldX;
        if (theZombie->mIsEating)
            theZombie->StopEating();
        if (theZombie->mMadeJackPop == 80)
            theZombie->mApp->PlayFoley(FoleyType::FOLEY_JACK_SURPRISE);
        if (--theZombie->mMadeJackPop == 0)
            JackExplode(theZombie);
        return;
    }
    if (z->On(AB_JACK) && aOnLawn && theZombie->mHasHead && !theZombie->IsImmobilizied())
    {
        if (theZombie->mMadeJack == 0)
        {
            int t = kJackTicks[z->Set(AB_JACK)];
            if (t == 0)
            {
                // RANDOM, like the real one: walks 450-750 px worth, 1 in 20 goes off early
                int aDist = 450 + Rand(300);
                if (Rand(20) == 0)
                    aDist /= 3;
                t = static_cast<int>(aDist / std::max(0.1f, theZombie->mVelX));
            }
            theZombie->mMadeJack = std::max(1, t);
        }
        else if (--theZombie->mMadeJack == 0)
        {
            theZombie->mMadeJackPop = JACK_POP_TIME;
            theZombie->mMadeHoldX = theZombie->mPosX;
            theZombie->mApp->PlaySample(SOUND_BOING);
            return;
        }
    }

    // Pole vault
    if (theZombie->mMadeJump > 0)
    {
        theZombie->mMadeJump--;
        theZombie->mPosX -= aDir * VAULT_DIST / VAULT_TIME;
        float aT = 1.0f - static_cast<float>(theZombie->mMadeJump) / VAULT_TIME;
        theZombie->mAltitude = theZombie->mMadeJump > 0 ? std::sin(aT * 3.14159f) * 60.0f : 0.0f;
        if (theZombie->mIsEating)
            theZombie->StopEating();
        return;
    }

    // Newspaper: angry once his real paper / door is gone, or at half health without one
    if (z->On(AB_NEWSPAPER) && !theZombie->mMadeAngry)
    {
        bool aMad = theZombie->mMadeHadShield ? theZombie->mShieldType == ShieldType::SHIELDTYPE_NONE
                                               : theZombie->mBodyHealth * 2 < theZombie->mBodyMaxHealth;
        if (aMad)
        {
            theZombie->mMadeAngry = 1;
            if (theZombie->mHasHead)
                theZombie->mApp->PlayFoley(FoleyType::FOLEY_NEWSPAPER_RARRGH);
        }
    }

    // Throw an Imp at half health (the ability, or a real Imp on his back)
    if (!theZombie->mMadeImp && (z->On(AB_IMP) || HasRealImp(*z)) && aOnLawn && !theZombie->IsImmobilizied() &&
        theZombie->mBodyHealth * 2 < theZombie->mBodyMaxHealth)
    {
        theZombie->mMadeImp = 1;
        ThrowImp(theZombie, z->Set(AB_IMP));
    }

    // walking speed: the game moves him at his own speed, this adds the rest
    if (Walking(theZombie))
    {
        float aMult = z->On(AB_SPEED) ? kWalkSpeed[z->Set(AB_SPEED)] : 1.0f;
        if (theZombie->mMadeAngry && !theZombie->mLumeLit)   // v4.46: calm in a Lume-shroom's light
            aMult *= kAngrySpeed[z->Set(AB_NEWSPAPER)];
        if (aMult != 1.0f)
            theZombie->mPosX -= aDir * theZombie->mVelX * (aMult - 1.0f) * aChill;
    }

    if (!aOnLawn || theZombie->IsImmobilizied())
        return;
    if (z->On(AB_PEAS) && --theZombie->mMadeShot <= 0)
    {
        theZombie->mMadeShot = kPeaTicks[z->Set(AB_PEAS)];
        Shoot(theZombie);
    }
    if (z->On(AB_PORTAL) && --theZombie->mMadeCall <= 0)
    {
        theZombie->mMadeCall = kPortalTicks[z->Set(AB_PORTAL)];
        CallFromPortal(theZombie);
    }
    // Smash: the plant he's biting is squished after a moment
    if (z->On(AB_SMASH) && theZombie->mIsEating && !theZombie->mMindControlled)
    {
        if (++theZombie->mMadeSmash >= kSmashTicks[z->Set(AB_SMASH)])
        {
            theZombie->mMadeSmash = 0;
            if (Plant* aPlant = theZombie->FindPlantTarget(ZombieAttackType::ATTACKTYPE_CHEW))
            {
                aPlant->Squish();
                theZombie->mApp->PlayFoley(FoleyType::FOLEY_THUMP);
                aBoard->ShakeBoard(0, 3);
            }
        }
    }
    else
        theZombie->mMadeSmash = 0;
}

bool ZombieMaker_RallyCall(Zombie* theZombie, const std::vector<int>& theRows)
{
    const MadeZombie* z = FindById(theZombie->mMadeZombie);
    if (z == nullptr || theRows.empty())
        return false;
    Board* aBoard = theZombie->mBoard;
    int aCount = kRallyCounts[std::clamp(z->mRallyCount, 0, 4)];
    int aMadeIndex = -1;
    ZombieType aType = ZombieType::ZOMBIE_INVALID;
    if (z->mRallyKind.rfind("made:", 0) == 0)
    {
        int aId = std::atoi(z->mRallyKind.c_str() + 5);
        for (int i = 0; i < (int)gZombies.size(); i++)
            if (gZombies[i].mId == aId)
                aMadeIndex = i;
        if (aMadeIndex < 0)
            return false;   // that one was deleted: the usual wave
    }
    else
    {
        bool aFound = false;
        for (const RallyKind& k : kRallyKinds)
            if (z->mRallyKind == k.mKey)
            {
                aType = k.mType;
                aFound = true;
            }
        if (!aFound || aType == ZombieType::ZOMBIE_INVALID)
        {
            if (aCount == 14)
                return false;   // the usual mix and size: the game's own code
        }
    }
    for (int i = 0; i < aCount; i++)
    {
        int aRow = theRows[Rand((int)theRows.size())];
        float aX = 800.0f + (float)Rand(140);
        Zombie* aNew = nullptr;
        if (aMadeIndex >= 0)
        {
            aNew = ZombieMaker_Spawn(aBoard, aMadeIndex, aRow, aX);
            if (aNew && aNew->mRally == 1)
                aNew->mRally = 2;   // a called rally zombie doesn't call again
        }
        else
        {
            ZombieType t = aType;
            if (t == ZombieType::ZOMBIE_INVALID)
            {
                int aRoll = Rand(9);
                t = aRoll < 4 ? ZombieType::ZOMBIE_NORMAL : aRoll < 7 ? ZombieType::ZOMBIE_TRAFFIC_CONE : ZombieType::ZOMBIE_PAIL;
            }
            aNew = aBoard->AddZombieInRow(t, aRow, Zombie::ZOMBIE_WAVE_DEBUG);
            if (aNew)
            {
                aNew->mPosX = aX;
                aNew->mX = (int)aX;
            }
        }
        if (aNew && theZombie->mMindControlled)
            aNew->StartMindControlled();
    }
    return true;
}

void ZombieMaker_LabWave(Board* theBoard, int theWave, bool theFlagWave)
{
    // v3.98: each saved zombie whose first wave has come rolls to join this wave; pricier ones come less often
    Load();
    if (theBoard == nullptr)
        return;
    int aMax = 1 + theWave / 10 + (theFlagWave ? 1 : 0);
    int aCount = 0;
    int aRows = LawnLanes(theBoard->StageHas6Rows());
    for (int i = 0; i < (int)gZombies.size() && aCount < aMax; i++)
    {
        const MadeZombie& z = gZombies[i];
        if (!z.mInLab)
            continue;
        int aPrice = Price(z);
        if (theWave < FirstWave(aPrice))
            continue;
        int aChance = std::clamp(3000 / aPrice, 8, 60);   // percent: 60 at price 50, 15 at 200, 8 from 375 on (guesses)
        if (theFlagWave)
            aChance = std::min(90, aChance * 2);
        if (Rand(100) >= aChance)
            continue;
        for (int aTry = 0; aTry < 20; aTry++)
        {
            int aRow = Rand(aRows);
            if (theBoard->mPlantRow[aRow] == PlantRowType::PLANTROW_DIRT || theBoard->mPlantRow[aRow] == PlantRowType::PLANTROW_POOL)
                continue;
            if (ZombieMaker_Spawn(theBoard, i, aRow, 800.0f + Rand(60)))
                aCount++;
            break;
        }
    }
}

bool ZombieMaker_EatPlant(Zombie* theZombie, Plant* thePlant)
{
    if (theZombie->mMadeJump > 0 || theZombie->mMadeJackPop > 0)
    {
        if (theZombie->mIsEating)
            theZombie->StopEating();
        return true;
    }
    if (theZombie->mMadeVaults > 0 && thePlant && thePlant->mSeedType != SeedType::SEED_TALLNUT &&
        theZombie->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_NORMAL && !theZombie->IsImmobilizied())
    {
        theZombie->mMadeVaults--;
        theZombie->mMadeJump = VAULT_TIME;
        if (theZombie->mIsEating)
            theZombie->StopEating();
        theZombie->mApp->PlaySample(SOUND_POLEVAULT);
        return true;
    }
    return false;
}

bool ZombieMaker_DrawZombie(Zombie* theZombie, Graphics* g)
{
    const MadeZombie* z = FindById(theZombie->mMadeZombie);
    if (z == nullptr)
        return false;
    std::vector<Placed> aParts = MakeLayout(*z);
    if (aParts.empty())
        return false;
    int aAlpha = 255;
    float aSink = 0.0f;
    if (theZombie->IsDeadOrDying())
    {
        Reanimation* aBody = theZombie->mApp->ReanimationTryToGet(theZombie->mBodyReanimID);
        float aDone = aBody ? std::clamp(aBody->mAnimTime, 0.0f, 1.0f) : 1.0f;
        aSink = aDone * 30.0f;
        aAlpha = (int)(255 * (1.0f - aDone));
    }
    float aBob = theZombie->IsDeadOrDying() || theZombie->IsImmobilizied() ? 0.0f : std::sin(theZombie->mZombieAge * 0.08f) * 1.5f;
    Graphics aG(*g);
    aG.SetLinearBlend(true);
    Color aColor(255, 255, 255, aAlpha);
    bool aTint = aAlpha < 255;
    if (theZombie->mChilledCounter > 0 || theZombie->mIceTrapCounter > 0) { aColor = Color(75, 75, 255, aAlpha); aTint = true; }
    if (theZombie->mMadeAngry && !theZombie->mLumeLit && !theZombie->mMindControlled) { aColor = Color(255, 120, 110, aAlpha); aTint = true; }   // v3.97: angry
    if (theZombie->mMindControlled) { aColor = Color(196, 0, 255, aAlpha); aTint = true; }
    aG.SetColorizeImages(aTint);
    aG.SetColor(aColor);
    // his feet: the middle of the zombie's spot, on the ground (a guess, like the other picture zombies)
    float aFeetX = 48.0f, aFeetY = 124.0f - theZombie->mAltitude + aSink + aBob;
    if (theZombie->mMadeJackPop > 0)   // v3.97: shaking before he blows up
    {
        aFeetX += RandRangeFloat(-2.5f, 2.5f);
        aFeetY += RandRangeFloat(-1.5f, 1.5f);
    }
    if (theZombie->mInPool)
    {
        aFeetY += 30.0f;
        aG.ClipRect(-200, -400, 600, (int)(400 + 112));
    }
    DrawLayout(&aG, aParts, aFeetX, aFeetY, 1.0f, z, theZombie);
    if (theZombie->mJustGotShotCounter > 0 && aAlpha == 255)
    {
        Graphics aFlash(aG);
        aFlash.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
        aFlash.SetColorizeImages(true);
        aFlash.SetColor(Color(255, 255, 255, std::min(255, theZombie->mJustGotShotCounter * 10)));
        DrawLayout(&aFlash, aParts, aFeetX, aFeetY, 1.0f, z, theZombie);
    }
    return true;
}
