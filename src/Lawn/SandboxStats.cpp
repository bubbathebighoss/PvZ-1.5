// PvZ 1.5 (v4.52): Sandbox stat displays. See SandboxStats.h. Spots, sizes and colors are guesses.
#include "SandboxStats.h"
#include "MelonCannon.h"
#include "CabbageCannon.h"
#include "KernelTitans.h"
#include "JuggerNut.h"
#include "ShroomTitans.h"
#include "TankMaw.h"
#include "GatlingTurret.h"
#include "LongLawn.h"
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "Hunter.h"
#include "CopperReed.h"
#include "DebugPlants.h"
#include "LumeShroom.h"
#include "AcidShroom.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpCommon.h"
#include "graphics/Graphics.h"
#include <SDL3/SDL.h>
#include <algorithm>
#include <format>
#include <string>
#include <vector>

using namespace Sexy;

namespace
{
    enum { HP_OFF, HP_BAR, HP_NUMBERS, HP_MODES };
    const char* kModeNames[HP_MODES] = { "OFF", "BAR", "NUMBERS" };

    int      gZombieHP = HP_OFF;
    int      gPlantHP = HP_OFF;
    bool     gStats = false;
    std::string gNote;
    uint64_t gNoteUntil = 0;

    void Note(Board* theBoard, const std::string& theText)
    {
        gNote = theText;
        gNoteUntil = SDL_GetTicks() + 2000;
        theBoard->mApp->PlaySample(SOUND_TAP);
    }

    std::string Secs(int theTicks)
    {
        return std::format("{:.1f}s", std::max(0, theTicks) / 100.0f);
    }

    const char* HelmName(HelmType theType)
    {
        switch (theType)
        {
        case HELMTYPE_TRAFFIC_CONE: return "cone";
        case HELMTYPE_PAIL:         return "bucket";
        case HELMTYPE_FOOTBALL:     return "helmet";
        case HELMTYPE_DIGGER:       return "hard hat";
        case HELMTYPE_REDEYES:      return "red eyes";
        case HELMTYPE_HEADBAND:     return "headband";
        case HELMTYPE_BOBSLED:      return "sled";
        case HELMTYPE_WALLNUT:      return "wall-nut";
        case HELMTYPE_TALLNUT:      return "tall-nut";
        default:                    return "helm";
        }
    }

    const char* ShieldName(ShieldType theType)
    {
        switch (theType)
        {
        case SHIELDTYPE_DOOR:      return "door";
        case SHIELDTYPE_NEWSPAPER: return "paper";
        case SHIELDTYPE_LADDER:    return "ladder";
        default:                   return "shield";
        }
    }

    void Text(Graphics* g, const std::string& theText, int x, int y, const Color& theColor)
    {
        PvzpDrawString(g, theText, x + 1, y + 1, FONT_BRIANNETOD12, Color(0, 0, 0, 200), DS_ALIGN_CENTER);
        PvzpDrawString(g, theText, x, y, FONT_BRIANNETOD12, theColor, DS_ALIGN_CENTER);
    }

    // one bar split into parts: each part's width is its share of everything that's left to break
    struct Part { int mHP, mMax; Color mColor; };

    void DrawBar(Graphics* g, int theMidX, int theY, int theWidth, const std::vector<Part>& theParts)
    {
        int aTotalMax = 0;
        for (const Part& p : theParts)
            aTotalMax += std::max(1, p.mMax);
        g->SetColor(Color(0, 0, 0, 190));
        g->FillRect(theMidX - theWidth / 2 - 1, theY - 1, theWidth + 2, 7);
        g->SetColor(Color(60, 20, 20, 200));
        g->FillRect(theMidX - theWidth / 2, theY, theWidth, 5);
        int aX = theMidX - theWidth / 2;
        for (const Part& p : theParts)
        {
            int aSlot = theWidth * std::max(1, p.mMax) / aTotalMax;
            int aFill = aSlot * std::clamp(p.mHP, 0, std::max(1, p.mMax)) / std::max(1, p.mMax);
            g->SetColor(p.mColor);
            g->FillRect(aX, theY, aFill, 5);
            aX += aSlot;
            g->SetColor(Color(0, 0, 0, 160));
            g->FillRect(aX - 1, theY, 1, 5);   // a tick between parts
        }
    }

    Color BodyColor(int theHP, int theMax)
    {
        float f = std::clamp(theMax > 0 ? static_cast<float>(theHP) / theMax : 0.0f, 0.0f, 1.0f);
        return Color(static_cast<int>(255 * (1.0f - f) + 60 * f), static_cast<int>(60 + 170 * f), 50);
    }

    std::vector<std::string> PlantStats(Plant* p)
    {
        std::vector<std::string> aOut;
        if (p->mIsAsleep)
            aOut.push_back("asleep");
        if (LumeShroom_Is(p) && !p->mIsAsleep && LumeShroom_Power(p) > 0.0f && !p->mEndless)
            aOut.push_back("light " + Secs(LumeShroom_TicksLeft(p)));
        if (AcidShroom_Is(p) && !p->mIsAsleep && AcidShroom_Power(p) > 0.0f)
            aOut.push_back("acid " + Secs(AcidShroom_TicksLeft(p)));   // v5.09
        bool aCoins = p->mSeedType == SEED_MARIGOLD || MarigoldSprout_Is(p);   // v5.31: him too
        if ((p->MakesSun() || aCoins) && !p->mIsAsleep)
            aOut.push_back((aCoins ? "coin " : "sun ") + Secs(p->mLaunchCounter));
        if (CopperReed_Is(p))   // v5.11
        {
            if (CopperReed_RustLevel(p) > 0)
                aOut.push_back("rust " + std::to_string(CopperReed_RustLevel(p)) + ": " + std::to_string(CopperReed_RustHealth(p)));
            aOut.push_back("lightning " + Secs(p->mGrabWait));
        }
        if (p->mPowerTicks > 0)
            aOut.push_back("powered " + Secs(p->mPowerTicks));
        if (TankMaw_KeepsHeads(p) && TankMaw_HeadsLeft(p) > 0)   // v5.25
            aOut.push_back("heads " + std::to_string(TankMaw_HeadsLeft(p)));
        if (JuggerNut_IsTough(p))   // v5.28
        {
            int aNuts = JuggerNut_Nuts(p);
            aOut.push_back(std::to_string(aNuts) + (aNuts == 1 ? " nut" : " nuts") + ": -" + std::to_string(static_cast<int>(100.0 - 100.0 * JuggerNut_Share(aNuts) + 0.5)) + "% damage");
        }
        if (MelonCannon_Aims(p))   // v5.42
            aOut.push_back(p->mMelonLeft > 0 ? (KernelCannon_Is(p) ? "corn " : "melons ") + std::to_string(p->mMelonLeft) : p->mMelonLoad > 0 ? "reload " + Secs(p->mMelonLoad) : KernelCannon_Is(p) ? "corn ready" : "melons ready");
        if (GatlingTurret_HasGun(p) && !AnglerShroom_Is(p))   // v5.21
            aOut.push_back(p->mTurretShots >= TURRET_RAPID_SHOTS ? "rapid charge" : "shots " + std::to_string(p->mTurretShots));
        if (CabbageBarrage_Is(p))   // v5.83
            aOut.push_back(p->mTurretShots >= TURRET_RAPID_SHOTS ? "rapid charge" : "shots " + std::to_string(p->mTurretShots));
        if (CabbageTank_Is(p))
            aOut.push_back("cabbages " + std::to_string(p->mCabbageQueue));
        if (KernelMaw_Is(p) && p->mCabbageQueue + p->mCabbageHurt > 0)   // v5.94
            aOut.push_back("butter " + std::to_string(p->mCabbageQueue) + " kernel " + std::to_string(p->mCabbageHurt));
        switch (p->mState)
        {
        case STATE_NOTREADY:
            if (p->mSeedType == SEED_POTATOMINE)
                aOut.push_back("arming " + Secs(p->mStateCountdown));
            break;
        case STATE_CHOMPER_BITING:         if (p->mSeedType == SEED_COBCANNON) aOut.push_back("biting " + Secs(p->mStateCountdown)); break;   // v5.24
        case STATE_CHOMPER_DIGESTING:      aOut.push_back("chewing " + Secs(p->mStateCountdown)); break;
        case STATE_COBCANNON_ARMING:       aOut.push_back("reload " + Secs(p->mStateCountdown)); break;
        case STATE_COBCANNON_READY:        aOut.push_back("cob ready"); break;
        case STATE_MAGNETSHROOM_SUCKING:   aOut.push_back("magnet " + Secs(p->mStateCountdown)); break;
        case STATE_SUNSHROOM_SMALL:        aOut.push_back("grows " + Secs(p->mStateCountdown)); break;
        case STATE_GRAVEBUSTER_EATING:     aOut.push_back("eating " + Secs(p->mStateCountdown)); break;
        default: break;
        }
        if (p->mButtered > 0)
            aOut.push_back("buttered " + Secs(p->mButtered));
        if (p->mJellyFreeze > 0)
            aOut.push_back("frozen " + Secs(p->mJellyFreeze));
        return aOut;
    }

    std::vector<std::string> ZombieStats(Zombie* z)
    {
        std::vector<std::string> aOut;
        if (z->mMindControlled)
            aOut.push_back("hypnotized");
        if (z->mHunter == 1 && z->mHunterTimer > 0)
            aOut.push_back("rifle " + Secs(z->mHunterTimer));
        if (z->mSkeleton)
            aOut.push_back(z->mSkeleton == 2 ? "gets up " + Secs(z->mSkeletonTimer) : "bones " + std::to_string(z->mSkeletonPile));   // v4.58
        if (z->mPhantom == 2)
            aOut.push_back("ghost " + Secs(z->mPhantomTimer));   // v4.63
        if (z->mPossessed)
            aOut.push_back("possessed");
        if (z->mZombieType == ZOMBIE_JACK_IN_THE_BOX && z->mZombiePhase == PHASE_JACK_IN_THE_BOX_RUNNING && z->mHasHead)
            aOut.push_back("pops " + Secs(z->mPhaseCounter));
        if (z->mIceTrapCounter > 0)
            aOut.push_back("frozen " + Secs(z->mIceTrapCounter));
        if (z->mChilledCounter > 0)
            aOut.push_back("chilled " + Secs(z->mChilledCounter));
        if (z->mButteredCounter > 0)
            aOut.push_back("buttered " + Secs(z->mButteredCounter));
        if (z->mSickTicks > 0)
            aOut.push_back("sick " + Secs(z->mSickTicks));   // v5.11
        if (z->mShock > 0)
            aOut.push_back("shocked " + Secs(z->mShock));
        if (z->mBloodRage > 0)
            aOut.push_back("blood moon " + Secs(z->mBloodRage));   // v4.60
        if (z->mGooTicks > 0)
            aOut.push_back("goo " + Secs(z->mGooTicks));   // v5.32
        if (z->mAcid)
            aOut.push_back("acid, 1.5x damage");   // v5.09
        if (z->mLumeMarked)
            aOut.push_back("no buffs (lume)");
        else if (z->mLumeShine)
            aOut.push_back("in lume light");
        return aOut;
    }

    void DrawZombie(Graphics* g, Zombie* z)
    {
        Rect aRect = z->GetZombieRect();
        int aMid = aRect.mX + aRect.mWidth / 2;
        int aY = aRect.mY - 12;
        if (gZombieHP == HP_BAR)
        {
            std::vector<Part> aParts;
            aParts.push_back({ z->mBodyHealth, z->mBodyMaxHealth, BodyColor(z->mBodyHealth, z->mBodyMaxHealth) });
            if (z->mHelmType != HELMTYPE_NONE && z->mHelmMaxHealth > 0)
                aParts.push_back({ z->mHelmHealth, z->mHelmMaxHealth, Color(170, 190, 220) });   // armor: steel blue
            if (z->mShieldType != SHIELDTYPE_NONE && z->mShieldMaxHealth > 0)
                aParts.push_back({ z->mShieldHealth, z->mShieldMaxHealth, Color(200, 150, 80) }); // shield: brown
            if (z->mFlyingHealth > 0 && z->mFlyingMaxHealth > 0)
                aParts.push_back({ z->mFlyingHealth, z->mFlyingMaxHealth, Color(140, 210, 255) });
            DrawBar(g, aMid, aY, 60, aParts);
            aY -= 6;
        }
        else if (gZombieHP == HP_NUMBERS)
        {
            std::string aText = z->mTestZombie ? "infinite" : std::format("{}/{}", std::max(0, z->mBodyHealth), z->mBodyMaxHealth);
            if (z->mHelmType != HELMTYPE_NONE && z->mHelmHealth > 0)
                aText += std::format(" +{} {}", z->mHelmHealth, HelmName(z->mHelmType));
            if (z->mShieldType != SHIELDTYPE_NONE && z->mShieldHealth > 0)
                aText += std::format(" +{} {}", z->mShieldHealth, ShieldName(z->mShieldType));
            if (z->mFlyingHealth > 0)
                aText += std::format(" +{} air", z->mFlyingHealth);
            Text(g, aText, aMid, aY + 4, Color(255, 235, 200));
            aY -= 14;
        }
        if (gStats)
            for (const std::string& s : ZombieStats(z))
            {
                Text(g, s, aMid, aY + 4, Color(200, 230, 255));
                aY -= 13;
            }
    }

    void DrawPlant(Graphics* g, Plant* p)
    {
        int aMid = p->mX + 40;
        int aY = p->mY + 4;
        if (gPlantHP == HP_BAR)
        {
            DrawBar(g, aMid, aY, 56, { { p->mPlantHealth, p->mPlantMaxHealth, BodyColor(p->mPlantHealth, p->mPlantMaxHealth) } });
            aY -= 6;
        }
        else if (gPlantHP == HP_NUMBERS)
        {
            Text(g, std::format("{}/{}", std::max(0, p->mPlantHealth), p->mPlantMaxHealth), aMid, aY + 4, Color(210, 255, 200));
            aY -= 14;
        }
        if (gStats)
            for (const std::string& s : PlantStats(p))
            {
                Text(g, s, aMid, p->mY + 92, Color(255, 245, 170));   // timers go under the plant, so they don't hide its health
                break;   // one line under a plant is room enough; the first is the most useful
            }
        (void)aY;
    }
}

bool SandboxStats_KeyDown(Board* theBoard, KeyCode theKey, bool theShift)
{
    // v4.54 (Bubba: the laptop's F keys are volume / brightness): Shift+7 / 8 / 9 on the number row
    // do the same, and Shift is also read from SDL in case the game missed the Shift key going down.
    if (!theShift && !(SDL_GetModState() & SDL_KMOD_SHIFT))
        return false;
    if (theKey == static_cast<KeyCode>('7')) theKey = KEYCODE_F7;
    else if (theKey == static_cast<KeyCode>('8')) theKey = KEYCODE_F8;
    else if (theKey == static_cast<KeyCode>('9')) theKey = KEYCODE_F9;
    if (theKey == KEYCODE_F7)
    {
        gZombieHP = (gZombieHP + 1) % HP_MODES;
        Note(theBoard, std::format("ZOMBIE HEALTH: {}  (Shift+7 or F7)", kModeNames[gZombieHP]));
        return true;
    }
    if (theKey == KEYCODE_F8)
    {
        gPlantHP = (gPlantHP + 1) % HP_MODES;
        Note(theBoard, std::format("PLANT HEALTH: {}  (Shift+8 or F8)", kModeNames[gPlantHP]));
        return true;
    }
    if (theKey == KEYCODE_F9)
    {
        gStats = !gStats;
        Note(theBoard, std::format("OTHER STATS: {}  (Shift+9 or F9)", gStats ? "ON" : "OFF"));
        return true;
    }
    return false;
}

void SandboxStats_Draw(Board* theBoard, Graphics* g)
{
    if (theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    Graphics aLawnG(*g);
    aLawnG.mTransX -= LawnCam();   // v4.80
    aLawnG.mTransY -= LawnCamY();
    if (gPlantHP != HP_OFF || gStats)
        for (Plant* p : theBoard->mPlants)
            if (!p->mDead && !LongLawn_OffScreen(static_cast<float>(p->mX), static_cast<float>(p->mY)))
                DrawPlant(&aLawnG, p);
    if (gZombieHP != HP_OFF || gStats)
        for (Zombie* z : theBoard->mZombies)
            if (!z->mDead && !z->IsDeadOrDying() && !LongLawn_OffScreen(z->mPosX, z->mPosY))
                DrawZombie(&aLawnG, z);
    if (!gNote.empty() && SDL_GetTicks() < gNoteUntil)
    {
        g->SetColor(Color(0, 0, 0, 150));
        g->FillRect(250, 118, 300, 24);
        PvzpDrawString(g, gNote, 400, 135, FONT_BRIANNETOD12, Color(255, 240, 160), DS_ALIGN_CENTER);
    }
}
