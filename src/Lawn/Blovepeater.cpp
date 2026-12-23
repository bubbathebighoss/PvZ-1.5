// PvZ 1.5 (v4.94): the Blovepeater. See Blovepeater.h.
#include "Blovepeater.h"
#include "Board.h"
#include "ChardGuard.h"
#include "MegaGatling.h"
#include "ModArt.h"
#include "PhantomKnight.h"
#include "Plant.h"
#include "Zombie.h"
#include "System/ReanimationLawn.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "graphics/Graphics.h"
#include <algorithm>
#include <cmath>
#include <string>

using namespace Sexy;

static const int NOTICE_RANGE = 75;           // a zombie this close in front of him (about a tile) wakes the wind
static const int BLOW_RANGE = 130;            // and everyone this close is blown back
static const int PUSH_TICKS = 60;
static const float PUSH_SPEED = 4.0f;         // 60 ticks of it: 240 px, three tiles (Bubba)
static const float PUSH_MAX_X = 840.0f;       // not much past the edge of the screen
static const float PUSH_MAX_SWIM_X = 620.0f;  // Snorkel and Dolphin Rider Zombies stay in the pool
static const int REST_TICKS = 2000;           // 20 seconds after the last blow both are awake again

static bool CanBlow(const Plant* thePlant, Zombie* theZombie)
{
    if (theZombie->mJurassicBully || theZombie->mBlowPush != 0)
        return false;   // nothing pushes a Bully Zombie around, like with the Hurrikale
    return ChardGuard_CanThrow(thePlant, theZombie, true);
}

static bool InReach(const Plant* thePlant, Zombie* theZombie, int theRange)
{
    Rect aRect = theZombie->GetZombieRect();
    if (thePlant->mSandboxHypno)   // on the zombies' side: hypnotized zombies come from the left
        return aRect.mX + aRect.mWidth >= thePlant->mX - theRange && aRect.mX <= thePlant->mX + 70;
    return aRect.mX <= thePlant->mX + 80 + theRange && aRect.mX + aRect.mWidth >= thePlant->mX + 10;
}

// Blows everyone in range back; false = there was nobody the wind could move
static bool Blow(Plant* thePlant, int theRange)
{
    bool aAny = false;
    for (Zombie* aZombie : thePlant->mBoard->mZombies)
    {
        if (!aZombie->mDead && PhantomKnight_IsGhost(aZombie) && aZombie->mRow == thePlant->mRow && InReach(thePlant, aZombie, theRange))
        {
            PhantomKnight_RemoveGhost(aZombie);   // any wind blows a ghost away
            continue;
        }
        if (!CanBlow(thePlant, aZombie) || !InReach(thePlant, aZombie, theRange))
            continue;
        if (aZombie->mIsEating)
            aZombie->StopEating();
        aZombie->mBlowPush = thePlant->mSandboxHypno ? -PUSH_TICKS : PUSH_TICKS;
        aAny = true;
    }
    if (aAny)
    {
        thePlant->mBlowTicks = PUSH_TICKS;
        thePlant->mApp->PlaySample(SOUND_BLOVER);
    }
    return aAny;
}

void Blovepeater_Update(Plant* thePlant)
{
    if (!Blovepeater_Is(thePlant))
        return;
    if (thePlant->mBlowRest > 0 && --thePlant->mBlowRest == 0)
        thePlant->mBlovers = BLOVE_BLOVERS;
    if (thePlant->mBlowTicks > 0)
    {
        thePlant->mBlowTicks--;
        return;   // one at a time
    }
    if (thePlant->mBlovers <= 0)
        return;
    bool aNear = false;
    for (Zombie* aZombie : thePlant->mBoard->mZombies)
        if (CanBlow(thePlant, aZombie) && InReach(thePlant, aZombie, NOTICE_RANGE))
            aNear = true;
    if (aNear && Blow(thePlant, BLOW_RANGE))
    {
        thePlant->mBlovers--;
        thePlant->mBlowRest = REST_TICKS;
    }
}

void Blovepeater_PlantFood(Plant* thePlant)
{
    thePlant->mBlovers = BLOVE_BLOVERS;
    thePlant->mBlowRest = 0;
    Blow(thePlant, 5000);
}

void Blovepeater_UpdatePush(Zombie* theZombie)
{
    int aWay = theZombie->mBlowPush > 0 ? 1 : -1;
    theZombie->mBlowPush -= aWay;
    if (theZombie->IsDeadOrDying())
    {
        theZombie->mBlowPush = 0;
        return;
    }
    if (aWay > 0)
    {
        bool aSwimmer = theZombie->mInPool &&
            (theZombie->mZombieType == ZombieType::ZOMBIE_SNORKEL || theZombie->mZombieType == ZombieType::ZOMBIE_DOLPHIN_RIDER);
        float aMaxX = (aSwimmer ? PUSH_MAX_SWIM_X : PUSH_MAX_X) + LawnExtra();
        theZombie->mPosX = std::max(theZombie->mPosX, std::min(theZombie->mPosX + PUSH_SPEED, aMaxX));
    }
    else
        theZombie->mPosX -= PUSH_SPEED;
    if (theZombie->mZombieHeight == ZombieHeight::HEIGHT_ZOMBIE_NORMAL)
        theZombie->mPosY = theZombie->GetPosYBasedOnRow(theZombie->mRow);   // up or down the roof's slope
}

// ---- drawing -----------------------------------------------------------------------------------------------------------

// The right Blover goes first. 'r' ready, 't' tired, 'a' / 'b' blowing.
static char BloverLook(const Plant* thePlant, bool theRight)
{
    char aBlow = thePlant->mBlowTicks / 6 % 2 ? 'a' : 'b';
    if (thePlant->mBlowTicks > 0 && (thePlant->mBlovers >= BLOVE_BLOVERS || (thePlant->mBlovers == 1) == theRight))
        return aBlow;   // (both at once: Plant Food)
    return thePlant->mBlovers >= (theRight ? 2 : 1) ? 'r' : 't';
}

bool Blovepeater_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    std::string aName = "blovepeater_d_";
    aName += BloverLook(thePlant, false);
    aName += BloverLook(thePlant, true);
    return MegaGatling_DrawPlantPicture(thePlant, g, theX, theY, aName.c_str());
}

void Blovepeater_DrawExtras(Plant* thePlant, Graphics* g, float theX, float theY)
{
    if (ModArt_Get("blovepeater_d_rr") == nullptr && thePlant->mStreetScale == 1.0f)
    {
        for (int i = 0; i < BLOVE_BLOVERS; i++)
        {
            char aLook = BloverLook(thePlant, i == 1);
            Graphics aG(*g);
            aG.mScaleX *= 0.55f;
            aG.mScaleY *= aLook == 't' ? 0.42f : 0.55f;
            if (aLook == 't')
            {
                aG.SetColorizeImages(true);
                aG.SetColor(Color(130, 140, 120));
            }
            float aX = theX + (i == 1 ? 38.0f : 0.0f) + (aLook == 'a' ? 3.0f : 0.0f);
            thePlant->mApp->mReanimatorCache->DrawCachedPlant(&aG, aX, theY + (aLook == 't' ? 50.0f : 40.0f), SeedType::SEED_BLOVER, DrawVariation::VARIATION_NORMAL);
        }
    }
    if (thePlant->mBlowTicks <= 0)
        return;

    // gusts of wind flying out over the three tiles
    Graphics aG(*g);
    int aAge = PUSH_TICKS - thePlant->mBlowTicks;
    for (int i = 0; i < 9; i++)
    {
        int aAt = aAge * 7 - (i * 37) % 130;
        if (aAt < 0 || aAt > 300)
            continue;
        int aLength = 34 + (i * 13) % 26;
        int aX = static_cast<int>(theX) + (thePlant->mSandboxHypno ? 10 - aAt - aLength : 72 + aAt);
        float aY = theY + 14.0f + (i * 29) % 60;
        int aAlpha = std::min(150, (300 - aAt) * 2);
        for (int s = 0; s < 6; s++)   // a little wavy
        {
            aG.SetColor(Color(235, 250, 255, aAlpha * (s + 2) / 7));
            aG.FillRect(aX + s * aLength / 6, static_cast<int>(aY + sinf((aAt + s * 8) * 0.06f) * 3.0f), aLength / 6 + 1, 2);
        }
    }
}
