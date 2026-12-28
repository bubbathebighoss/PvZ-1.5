// PvZ 1.5 (v5.41): see TitanRig.h and TitanRigDraw.h
#include "TitanRigDraw.h"
#include "TitanRigData.h"
#include "ArmorTitans.h"
#include "Board.h"
#include "GatlingTurret.h"
#include "ModArt.h"
#include "Plant.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include "misc/SexyMatrix.h"
#include <string>

using namespace Sexy;

namespace
{
    float Time(const Plant* thePlant)
    {
        return static_cast<float>((thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41);
    }

    void DrawQuads(Graphics* g, Image* theImage, const std::vector<TitanRig::Quad>& theQuads, float theX, float theY, float theWidth, bool theMirror, const Color& theColor, int theMode)
    {
        for (const TitanRig::Quad& q : theQuads)
        {
            TitanRig::Affine m = q.mAt;
            if (theMirror)
                m = TitanRig::Affine{ -1, 0, 0, 1, theWidth, 0 } * m;
            SexyTransform2D aMatrix;
            aMatrix.LoadIdentity();
            aMatrix.m00 = m.a;
            aMatrix.m01 = m.b;
            aMatrix.m02 = g->mTransX + theX + m.tx;
            aMatrix.m10 = m.c;
            aMatrix.m11 = m.d;
            aMatrix.m12 = g->mTransY + theY + m.ty;
            PvzpBltMatrix(g, theImage, aMatrix, g->mClipRect, theColor, theMode, Rect(q.mPart->mX, q.mPart->mY, q.mPart->mWidth, q.mPart->mHeight));
        }
    }

    // v5.58: the ones in an Armor Pumpkin have his colors
    Image* Picture(const Plant* thePlant, const char* theName)
    {
        Image* anImage = ArmorTitans_Is(thePlant) ? ModArt_Get((std::string(theName) + "_magnet").c_str()) : nullptr;
        return anImage ? anImage : ModArt_Get(theName);
    }

    void DrawTitan(Plant* thePlant, Graphics* g, Image* theImage, const std::vector<TitanRig::Quad>& theQuads, float theX, float theY, bool theMirror, const Color& theNormal = Color(255, 255, 255))
    {
        Color aColor = thePlant->mIsAsleep ? Color(150, 150, 170) : thePlant->mSandboxHypno ? Color(235, 120, 255) : theNormal;
        DrawQuads(g, theImage, theQuads, theX, theY, 160.0f, theMirror, aColor, Graphics::DRAWMODE_NORMAL);
        int aFlash = thePlant->mHighlighted ? 196 : std::clamp(thePlant->mEatenFlashCountdown * 3, 0, 255);
        if (aFlash > 0)
            DrawQuads(g, theImage, theQuads, theX, theY, 160.0f, theMirror, Color(255, 255, 255, aFlash), Graphics::DRAWMODE_ADDITIVE);
    }
}

bool TitanRig_DrawTurret(Plant* thePlant, Graphics* g, float theX, float theY, float theRise, float theSinceShot)
{
    Image* anImage = Picture(thePlant, TitanRig::TURRET_PICTURE);
    if (anImage == nullptr)
        return false;
    TitanRig::TurretState aState;
    aState.mTime = Time(thePlant);
    aState.mRise = theRise;
    aState.mShooting = thePlant->mBoard != nullptr && thePlant->mTurretShots > 0;
    aState.mRapid = thePlant->mTurretShots >= TURRET_RAPID_SHOTS;
    aState.mShots = thePlant->mTurretShots;
    aState.mSinceShot = theSinceShot;
    aState.mAsleep = thePlant->mIsAsleep;
    std::vector<TitanRig::Quad> aQuads;
    TitanRig::Turret(TitanRig::TURRET, aState, aQuads);
    DrawTitan(thePlant, g, anImage, aQuads, theX, theY, thePlant->mSandboxBackward);
    return true;
}

bool TitanRig_DrawMaw(Plant* thePlant, Graphics* g, float theX, float theY, float theJaw, float theLean)
{
    Image* anImage = Picture(thePlant, TitanRig::MAW_PICTURE);
    if (anImage == nullptr)
        return false;
    TitanRig::MawState aState;
    aState.mTime = Time(thePlant);
    aState.mJaw = theJaw;
    aState.mLean = theLean;
    aState.mBiting = thePlant->mBoard != nullptr && thePlant->mState == PlantState::STATE_CHOMPER_BITING;
    std::vector<TitanRig::Quad> aQuads;
    TitanRig::Maw(TitanRig::MAW, aState, aQuads);
    DrawTitan(thePlant, g, anImage, aQuads, theX, theY, thePlant->mSandboxBackward);
    return true;
}

bool TitanRig_DrawBrood(Plant* thePlant, Graphics* g, float theX, float theY, float theBurst)
{
    Image* anImage = Picture(thePlant, TitanRig::BROOD_PICTURE);
    if (anImage == nullptr)
        return false;
    TitanRig::BroodState aState;
    aState.mTime = Time(thePlant);
    aState.mBurst = theBurst;
    aState.mAsleep = thePlant->mIsAsleep;
    std::vector<TitanRig::Quad> aQuads;
    TitanRig::Brood(TitanRig::BROOD, aState, aQuads);
    DrawTitan(thePlant, g, anImage, aQuads, theX, theY, thePlant->mSandboxBackward);
    return true;
}

bool TitanRig_DrawArmor(Plant* thePlant, Graphics* g, float theX, float theY, float theOpen, float theSpark, int theStage, bool theFront)
{
    Image* anImage = ModArt_Get(theFront ? TitanRig::ARMOR_FRONT_PICTURE : TitanRig::ARMOR_BACK_PICTURE);
    if (anImage == nullptr)
        return false;
    TitanRig::ArmorState aState;
    aState.mTime = Time(thePlant);
    aState.mOpen = theOpen;
    aState.mSpark = theSpark;
    aState.mStage = theStage;
    aState.mBitten = thePlant->mBoard != nullptr && thePlant->mRecentlyEatenCountdown > 0;
    aState.mAsleep = thePlant->mIsAsleep;
    std::vector<TitanRig::Quad> aQuads;
    if (theFront)
        TitanRig::Armor(TitanRig::ARMOR_FRONT, aState, aQuads);
    else
        TitanRig::Armor(TitanRig::ARMOR_BACK, aState, aQuads);
    // the Armor Pumpkin himself is never mirrored, but his fusions turn around in one piece. Steel while he has more than his own health
    DrawTitan(thePlant, g, anImage, aQuads, theX, theY, ArmorTitans_Is(thePlant) && thePlant->mSandboxBackward, thePlant->mPlantHealth > thePlant->mPlantMaxHealth ? Color(200, 215, 240) : Color(255, 255, 255));
    return true;
}

bool TitanRig_DrawJicama(Plant* theMiddle, Graphics* g, float theX, float theY, float theSize, float theHat)
{
    Image* anImage = ModArt_Get(TitanRig::JICAMA_PICTURE);
    if (anImage == nullptr)
        return false;
    TitanRig::JicamaState aState;
    aState.mTime = Time(theMiddle);
    aState.mSize = theSize;
    aState.mHat = theHat;
    std::vector<TitanRig::Quad> aQuads;
    TitanRig::Jicama(TitanRig::JICAMA, aState, aQuads);
    DrawQuads(g, anImage, aQuads, theX, theY, 80.0f, false, Color::White, Graphics::DRAWMODE_NORMAL);
    return true;
}
