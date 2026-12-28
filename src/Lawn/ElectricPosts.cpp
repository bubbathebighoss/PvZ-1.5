// PvZ 1.5 (v5.81): see ElectricPosts.h. The damage (an Electric Currant's fence), dropping what he
// picked up and what can share a tile are Claude's picks.
#include "ElectricPosts.h"
#include "Board.h"
#include "Cheats.h"
#include "CustomMaps.h"
#include "LightningReed.h"
#include "SandboxTiles.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/Definition.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/Reanimator.h"
#include "graphics/Graphics.h"
#include "misc/SexyMatrix.h"
#include "widget/WidgetManager.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <utility>

using namespace Sexy;

namespace
{
    constexpr int   CURRENT_TICKS = 50;
    constexpr int   CURRENT_DAMAGE = 20;        // twice a second: 40 a second, like an Electric Currant's fence
    constexpr float WIRE_HALF = 14.0f;          // how wide the current is where it goes from lane to lane, to each side
    constexpr float UPRIGHT = 74.0f * 3.14159f / 180.0f;   // the pictures lie down: this much of a turn stands them up
    constexpr float BASE_X = 79.0f, BASE_Y = 28.0f;        // their foot, from the middle of the picture
    constexpr float BAR_X[2] = { -65.0f, -38.0f }, BAR_Y[2] = { -14.0f, -5.0f };   // a post's two crossbars

    std::vector<PostWire> gWires;
    int gFromCol = -1, gFromRow = -1;           // the post a wire is being pulled from
    bool gPulling = false;                      // dragging from post to post

    bool IsPost(int theCol, int theRow) { return SandboxTiles_PoleAt(theCol, theRow) == POLE_POST; }

    bool SameWire(const PostWire& a, const PostWire& b)
    {
        return (a.mCol1 == b.mCol1 && a.mRow1 == b.mRow1 && a.mCol2 == b.mCol2 && a.mRow2 == b.mRow2) ||
            (a.mCol1 == b.mCol2 && a.mRow1 == b.mRow2 && a.mCol2 == b.mCol1 && a.mRow2 == b.mRow1);
    }

    void DropLooseWires()
    {
        std::erase_if(gWires, [](const PostWire& w) { return !IsPost(w.mCol1, w.mRow1) || !IsPost(w.mCol2, w.mRow2); });
        if (gFromCol >= 0 && !IsPost(gFromCol, gFromRow))
            ElectricPosts_CancelWire();
    }

    void Turn(float x, float y, float theAngle, float theScale, float& theX, float& theY)
    {
        theX = (std::cos(theAngle) * x - std::sin(theAngle) * y) * theScale;
        theY = (std::sin(theAngle) * x + std::cos(theAngle) * y) * theScale;
    }

    // The post's picture is only known by name (a Gargantuar's animation loads it), not in Resources.h
    Image* PoleImage(int theKind)
    {
        if (theKind == POLE_CROSSING)
            return IMAGE_REANIM_ZOMBIE_GARGANTUAR_DUCKXING;
        static Image* sPost = nullptr;
        static bool sTried = false;
        if (theKind == POLE_POST && !sTried)
        {
            sTried = true;
            if (!DefinitionLoadImage(&sPost, "IMAGE_REANIM_ZOMBIE_GARGANTUAR_TELEPHONEPOLE"))
                sPost = nullptr;
        }
        return theKind == POLE_POST ? sPost : nullptr;
    }

    // theX, theY: where the picture's own point (theAtX, theAtY from its middle) goes
    void DrawTurned(Graphics* g, int theKind, float theX, float theY, float theAtX, float theAtY, float theAngle, float theScale, const Color& theColor)
    {
        Image* aImage = PoleImage(theKind);
        if (aImage == nullptr)
            return;
        float aDX, aDY;
        Turn(theAtX, theAtY, theAngle, theScale, aDX, aDY);
        SexyTransform2D aMatrix;
        PvzpScaleRotateTransformMatrix(aMatrix, g->mTransX + theX - aDX, g->mTransY + theY - aDY, -theAngle, theScale, theScale);
        Graphics aG(*g);
        aG.SetLinearBlend(true);
        PvzpBltMatrix(&aG, aImage, aMatrix, aG.mClipRect, theColor, Graphics::DRAWMODE_NORMAL, Rect(0, 0, aImage->GetWidth(), aImage->GetHeight()));
    }

    void BarSpot(Board* theBoard, int theCol, int theRow, int theBar, float& theX, float& theY)
    {
        float aBaseX, aBaseY, aDX, aDY;
        SandboxTiles_PoleSpot(theBoard, theCol, theRow, aBaseX, aBaseY);
        Turn(BAR_X[theBar] - BASE_X, BAR_Y[theBar] - BASE_Y, UPRIGHT, SandboxTiles_PoleScale(POLE_POST), aDX, aDY);
        theX = aBaseX + aDX;
        theY = aBaseY + aDY;
    }

    void DrawWire(Graphics* g, float theX1, float theY1, float theX2, float theY2, float theSag, const Color& theColor)
    {
        g->SetColor(theColor);
        const int PIECES = 12;
        float aX = theX1, aY = theY1;
        for (int i = 1; i <= PIECES; i++)
        {
            float f = i / static_cast<float>(PIECES);
            float aToX = theX1 + (theX2 - theX1) * f, aToY = theY1 + (theY2 - theY1) * f + theSag * 4.0f * f * (1.0f - f);
            bool aSteep = std::abs(aToY - aY) > std::abs(aToX - aX);
            for (int k = 0; k < 2; k++)   // two pixels thick
                g->DrawLine(static_cast<int>(aX) + (aSteep ? k : 0), static_cast<int>(aY) + (aSteep ? 0 : k),
                    static_cast<int>(aToX) + (aSteep ? k : 0), static_cast<int>(aToY) + (aSteep ? 0 : k));
            aX = aToX;
            aY = aToY;
        }
    }

    // is he under this wire?
    bool Under(Board* theBoard, const PostWire& w, Zombie* z)
    {
        int aTop = std::min(w.mRow1, w.mRow2), aBottom = std::max(w.mRow1, w.mRow2);
        bool aAnyRow = z->mZombieType == ZombieType::ZOMBIE_BOSS || z->mSkyDragon;
        if (!aAnyRow && (z->mRow < aTop || z->mRow > aBottom))
            return false;
        float aX1, aX2, aY;
        SandboxTiles_PoleSpot(theBoard, w.mCol1, w.mRow1, aX1, aY);
        SandboxTiles_PoleSpot(theBoard, w.mCol2, w.mRow2, aX2, aY);
        float aLeft = std::min(aX1, aX2), aRight = std::max(aX1, aX2);
        if (w.mRow1 != w.mRow2 && !aAnyRow)
        {
            // the piece of the wire that is over his lane
            float aStep = (aX2 - aX1) / static_cast<float>(w.mRow2 - w.mRow1);
            float aMiddle = aX1 + aStep * static_cast<float>(z->mRow - w.mRow1), aHalf = std::abs(aStep) / 2.0f;
            float aFrom = std::max(aLeft, aMiddle - aHalf), aTo = std::min(aRight, aMiddle + aHalf);
            aLeft = aFrom - WIRE_HALF;
            aRight = aTo + WIRE_HALF;
        }
        Rect aRect = z->GetZombieRect();
        return aRect.mX < aRight && aRect.mX + aRect.mWidth > aLeft;
    }

    void UpdateCurrent(Board* theBoard)
    {
        if (gWires.empty() || theBoard->mMainCounter % CURRENT_TICKS != 0)
            return;
        std::vector<std::pair<Zombie*, const PostWire*>> aHits;   // (once each, however many wires he's under)
        const unsigned int aRange = (1U << static_cast<int>(DamageRangeFlags::DAMAGES_GROUND)) | (1U << static_cast<int>(DamageRangeFlags::DAMAGES_FLYING));
        for (Zombie* z : theBoard->mZombies)
        {
            if (z->mDead || z->IsDeadOrDying() || !z->IsOnBoard() || !z->EffectedByDamage(aRange))
                continue;
            for (const PostWire& w : gWires)
                if (Under(theBoard, w, z))
                {
                    aHits.emplace_back(z, &w);
                    break;
                }
        }
        for (auto& [z, w] : aHits)
        {
            if (z->mDead)
                continue;
            // a spark down from the wire, at the spot nearest to him
            float aX1, aY1, aX2, aY2;
            BarSpot(theBoard, w->mCol1, w->mRow1, 1, aX1, aY1);
            BarSpot(theBoard, w->mCol2, w->mRow2, 1, aX2, aY2);
            Rect aRect = z->GetZombieRect();
            float f = w->mRow1 == w->mRow2 ? (aRect.mX + aRect.mWidth / 2.0f - aX1) / (std::abs(aX2 - aX1) < 1.0f ? 1.0f : aX2 - aX1) :
                static_cast<float>(z->mRow - w->mRow1) / static_cast<float>(w->mRow2 - w->mRow1);
            f = std::clamp(f, 0.0f, 1.0f);
            LightningReed_BoltTo(aX1 + (aX2 - aX1) * f, aY1 + (aY2 - aY1) * f, z, BOLT_BLUE);
            z->TakeDamage(CURRENT_DAMAGE, 0U);
        }
        if (!aHits.empty())
            theBoard->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);   // a short tick
    }

    bool CanCarry(const Zombie* theZombie)
    {
        return (theZombie->mZombieType == ZombieType::ZOMBIE_GARGANTUAR || theZombie->mZombieType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR) &&
            theZombie->mGladiantuar == 0 && theZombie->mPoseidon == 0;   // (those are drawn as pictures, with their hands full)
    }

    void UpdateGargantuars(Board* theBoard)
    {
        for (Zombie* z : theBoard->mZombies)
        {
            if (z->mDead || !CanCarry(z) || !z->IsOnBoard())
                continue;
            Rect aRect = z->GetZombieRect();
            int aMiddle = aRect.mX + aRect.mWidth / 2;
            if (aMiddle < LAWN_XMIN || aMiddle >= LawnRight())
                continue;
            int aCol = (aMiddle - LAWN_XMIN) / 80;
            if (z->IsDeadOrDying())
            {
                if (z->mGargCarry == POLE_NONE)
                    continue;
                for (int aTry : { 0, 1, -1 })   // on his tile, or the one behind or ahead
                    if (SandboxTiles_DropPole(theBoard, aCol + aTry, z->mRow, z->mGargCarry))
                        break;
                z->mGargCarry = POLE_NONE;
            }
            else if (z->mGargCarry == POLE_NONE && z->mZombiePhase == ZombiePhase::PHASE_ZOMBIE_NORMAL && z->mZombieHeight == ZombieHeight::HEIGHT_ZOMBIE_NORMAL &&
                !z->IsImmobilizied())
            {
                z->mGargCarry = SandboxTiles_TakePole(theBoard, aCol, z->mRow);
                if (z->mGargCarry != POLE_NONE)
                    theBoard->mApp->PlayFoley(FoleyType::FOLEY_DIRT_RISE);
            }
        }
    }
}

void ElectricPosts_Reset()
{
    gWires.clear();
    ElectricPosts_CancelWire();
}

void ElectricPosts_CancelWire()
{
    gFromCol = gFromRow = -1;
    gPulling = false;
}

const std::vector<PostWire>& ElectricPosts_Wires()
{
    DropLooseWires();
    return gWires;
}

void ElectricPosts_AddWire(const PostWire& theWire)
{
    if ((theWire.mCol1 == theWire.mCol2 && theWire.mRow1 == theWire.mRow2) || !IsPost(theWire.mCol1, theWire.mRow1) || !IsPost(theWire.mCol2, theWire.mRow2) ||
        std::any_of(gWires.begin(), gWires.end(), [&](const PostWire& w) { return SameWire(w, theWire); }))
        return;
    gWires.push_back(theWire);
}

bool ElectricPosts_WireTool(Board* theBoard, int theCol, int theRow, bool theNewClick)
{
    DropLooseWires();
    if (theNewClick && gPulling)
        ElectricPosts_CancelWire();   // the last drag is over
    if (!IsPost(theCol, theRow))
    {
        if (theNewClick)
        {
            ElectricPosts_CancelWire();
            theBoard->mApp->PlaySample(SOUND_BUZZER);
        }
        return false;
    }
    if (gFromCol < 0)
    {
        if (!theNewClick)
            return false;   // (a click that just finished a wire doesn't start the next one)
        gFromCol = theCol;
        gFromRow = theRow;
        theBoard->mApp->PlaySample(SOUND_TAP);
        return true;
    }
    if (theCol == gFromCol && theRow == gFromRow)
    {
        if (theNewClick)
            ElectricPosts_CancelWire();   // clicked again: never mind
        return false;
    }

    PostWire aWire{ gFromCol, gFromRow, theCol, theRow };
    auto aOld = std::find_if(gWires.begin(), gWires.end(), [&](const PostWire& w) { return SameWire(w, aWire); });
    if (aOld == gWires.end())
    {
        gWires.push_back(aWire);
        theBoard->mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);
    }
    else if (theNewClick)
    {
        gWires.erase(aOld);
        theBoard->mApp->PlayFoley(FoleyType::FOLEY_USE_SHOVEL);
    }
    ElectricPosts_CancelWire();
    if (!theNewClick)
    {
        gFromCol = theCol;   // a drag goes on to the next post
        gFromRow = theRow;
        gPulling = true;
    }
    return true;
}

void ElectricPosts_Update(Board* theBoard)
{
    if (CustomMaps_LawnStill())
        return;
    UpdateGargantuars(theBoard);
    DropLooseWires();
    UpdateCurrent(theBoard);
}

void ElectricPosts_DrawPole(Graphics* g, int theKind, float theBaseX, float theBaseY, float theScale, float theLean)
{
    DrawTurned(g, theKind, theBaseX, theBaseY, theKind == POLE_CROSSING ? 74.0f : BASE_X, BASE_Y - 2.0f, UPRIGHT + theLean, theScale, Color(255, 255, 255));
}

void ElectricPosts_DrawCarried(Zombie* theZombie, Reanimation* theBody, Graphics* g, const Color& theColor)
{
    if (theZombie->mGargCarry == POLE_NONE || theBody == nullptr || !theBody->TrackExists("Zombie_gargantuar_innerarm_hand"))
        return;
    SexyTransform2D aHand;
    theBody->GetTrackMatrix(theBody->FindTrackIndex("Zombie_gargantuar_innerarm_hand"), aHand);
    // held near its foot, sticking out in front of him
    DrawTurned(g, theZombie->mGargCarry, aHand.m02, aHand.m12, 58.0f, 20.0f, UPRIGHT - 0.6f, theBody->mOverlayMatrix.m11, theColor);
}

void ElectricPosts_DrawWires(Board* theBoard, Graphics* theGraphics)
{
    if (!SandboxTiles_Enabled() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    DropLooseWires();
    Graphics aG(*theGraphics);
    aG.ClipRect(LawnCam(), 88 + LawnCamY(), BOARD_WIDTH, BOARD_HEIGHT);   // the top lane's wires go behind the seed bank
    Graphics* g = &aG;
    unsigned int aSeed = static_cast<unsigned int>(theBoard->mMainCounter / 5) * 977u;
    for (const PostWire& w : gWires)
    {
        aSeed += 131u;
        for (int aBar = 0; aBar < 2; aBar++)
        {
            float aX1, aY1, aX2, aY2;
            BarSpot(theBoard, w.mCol1, w.mRow1, aBar, aX1, aY1);
            BarSpot(theBoard, w.mCol2, w.mRow2, aBar, aX2, aY2);
            DrawWire(g, aX1, aY1, aX2, aY2, w.mCol1 == w.mCol2 ? 0.0f : 7.0f, Color(30, 28, 32));
            LightningReed_DrawJagged(g, aX1, aY1, aX2, aY2, aSeed + aBar * 5003u, aBar == 0 ? 150 : 225, BOLT_BLUE);
        }
    }
    if (gPulling && (theBoard->mApp->mWidgetManager->mDownButtons & 1) == 0)
        ElectricPosts_CancelWire();   // let go of the mouse: the drag is over
    if (gFromCol >= 0 && Cheats_HoldsTile(TILE_TOOL_WIRE))
    {
        // the wire being pulled, from its post to the mouse
        float aX, aY;
        BarSpot(theBoard, gFromCol, gFromRow, 0, aX, aY);
        WidgetManager* aWM = theBoard->mApp->mWidgetManager.get();
        DrawWire(g, aX, aY, static_cast<float>(aWM->mLastMouseX - theBoard->mX + LawnCam()), static_cast<float>(aWM->mLastMouseY - theBoard->mY + LawnCamY()), 10.0f,
            Color(255, 225, 90));
    }
}
