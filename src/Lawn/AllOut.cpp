// PvZ 1.5 (v4.81, Bubba): the All Out Attack mini-game. See AllOut.h.
#include "AllOut.h"
#include "Board.h"
#include "BonkChoy.h"
#include "Cheats.h"
#include "Plant.h"
#include "Zombie.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include <algorithm>
#include <cmath>
#include <format>
#include <string>

using namespace Sexy;

namespace
{
    // Numbers are guesses
    constexpr int   BRAINS = 5;
    constexpr int   START_SUN = 300;
    constexpr int   FIRST_WAVE_ALL = 4;          // waves 1-4 bring in one side each, then they come from everywhere
    constexpr float UP_DOWN_SPEED = 0.75f;       // the lawn is a lot shorter that way
    constexpr float BITE_FROM = 0.65f;           // lanes away from a plant when they start on it
    constexpr float START_AWAY = 1.8f;           // lanes outside the lawn
    constexpr float GONE_AWAY = 1.2f;
    constexpr int   LANES = 5;
    constexpr int   TURN_WAIT = 30;              // ticks between two looks around

    // mAnySide: false = only from the right (they jump, or throw an Imp)
    struct Pick { ZombieType mType; int mWeight; int mFromWave; bool mAnySide; };
    const Pick kPicks[] = {
        { ZombieType::ZOMBIE_NORMAL,         40, 0, true },
        { ZombieType::ZOMBIE_TRAFFIC_CONE,   22, 4, true },
        { ZombieType::ZOMBIE_NEWSPAPER,       8, 5, true },
        { ZombieType::ZOMBIE_POLEVAULTER,     6, 6, false },
        { ZombieType::ZOMBIE_PAIL,           14, 8, true },
        { ZombieType::ZOMBIE_DOOR,            8, 10, true },
        { ZombieType::ZOMBIE_FOOTBALL,        7, 12, true },
        { ZombieType::ZOMBIE_GARGANTUAR,      3, 15, false },
    };

    int  gBrains = BRAINS;
    int  gBrainFlash = 0;
    bool gToldThem = false;

    bool AnySide(ZombieType theType)
    {
        for (const Pick& aPick : kPicks)
            if (aPick.mType == theType)
                return aPick.mAnySide;
        return false;   // the Flag Zombie and anything else
    }

    // Down the lawn or up? A hypnotized one turns around.
    bool GoesDown(const Zombie* theZombie)
    {
        return (theZombie->mAllOut == ALLOUT_ABOVE) != theZombie->mMindControlled;
    }

    // Where he is in lanes: 0 = in lane 1, 4 = in lane 5
    float LaneSpot(const Zombie* theZombie)
    {
        Zombie* aZombie = const_cast<Zombie*>(theZombie);
        float aTop = aZombie->GetPosYBasedOnRow(0);
        return (theZombie->mPosY - aTop) / (aZombie->GetPosYBasedOnRow(1) - aTop);
    }

    void SetLaneSpot(Zombie* theZombie, float theSpot)
    {
        float aTop = theZombie->GetPosYBasedOnRow(0);
        theZombie->mPosY = aTop + theSpot * (theZombie->GetPosYBasedOnRow(1) - aTop);
        theZombie->mY = static_cast<int>(theZombie->mPosY);
    }

    // The lane he's walking into is the one he counts as in; he's drawn by the one he's really in
    void UpdateLane(Zombie* theZombie)
    {
        float aSpot = LaneSpot(theZombie);
        int aRow = static_cast<int>(GoesDown(theZombie) ? std::floor(aSpot + BITE_FROM) : std::ceil(aSpot - BITE_FROM));
        theZombie->mRow = std::clamp(aRow, 0, LANES - 1);
        int aDrawRow = std::clamp(static_cast<int>(std::lround(aSpot)), 0, LANES - 1);
        theZombie->mRenderOrder = Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_ZOMBIE, aDrawRow, 4);
    }

    float ColumnX(const Zombie* theZombie)
    {
        const Rect& r = theZombie->mZombieRect;
        return LAWN_XMIN + theZombie->mAllOutCol * 80 + 40 - (r.mX + r.mWidth / 2);
    }

    void SetSide(Zombie* theZombie, int theFrom)
    {
        theZombie->mAllOut = theFrom;
        if (theFrom == ALLOUT_LEFT)
        {
            theZombie->mSandboxFlip = true;
            theZombie->mPosX = -80.0f - Rand(30);
        }
        else if (theFrom == ALLOUT_ABOVE || theFrom == ALLOUT_BELOW)
        {
            theZombie->mAllOutCol = Rand(MAX_GRID_SIZE_X - 1);   // not the last column: that's where the normal ones come in
            theZombie->mPosX = ColumnX(theZombie);
            float aAway = START_AWAY + Rand(100) / 100.0f;
            SetLaneSpot(theZombie, theFrom == ALLOUT_ABOVE ? -aAway : LANES - 1 + aAway);
            UpdateLane(theZombie);
        }
        theZombie->mX = static_cast<int>(theZombie->mPosX);
    }

    // He made it across: a brain is gone. The last one lets him into the house.
    void TakeBrain(Zombie* theZombie)
    {
        Board* aBoard = theZombie->mBoard;
        if (aBoard->HasLevelAwardDropped() || aBoard->mLevelComplete)
        {
            theZombie->DieNoLoot();
            return;
        }
        gBrains--;
        gBrainFlash = 120;
        if (gBrains <= 0)
        {
            theZombie->mAllOut = ALLOUT_NONE;   // from here on he's a normal zombie at the door
            theZombie->mSandboxFlip = false;
            theZombie->mPosX = -110.0f;
            theZombie->mX = -110;
            theZombie->SetRow(2);
            aBoard->ZombiesWon(theZombie);
            return;
        }
        aBoard->mApp->PlaySample(SOUND_GULP);
        aBoard->ShakeBoard(3, -4);
        aBoard->DisplayAdvice(gBrains == 1 ? "He got a brain! Only 1 left!" : std::format("He got a brain! {} left!", gBrains),
            MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        theZombie->mHasHead = false;            // he doesn't count as on the lawn any more: was he the last one of the level?
        Cheats_BossFightAward(aBoard, theZombie);
        if (!theZombie->mDead)
            theZombie->DieNoLoot();
    }

    // Plants that aim one way. The others hit all around, or don't aim.
    bool CanTurn(const Plant* thePlant)
    {
        if (BonkChoy_Is(thePlant))
            return false;   // he punches both ways
        switch (thePlant->mSeedType)
        {
        case SeedType::SEED_PEASHOOTER:
        case SeedType::SEED_SKYSHOOTER:
        case SeedType::SEED_SNOWPEA:
        case SeedType::SEED_REPEATER:
        case SeedType::SEED_THREEPEATER:
        case SeedType::SEED_SPLITPEA:
        case SeedType::SEED_GATLINGPEA:
        case SeedType::SEED_PUFFSHROOM:
        case SeedType::SEED_FUMESHROOM:
        case SeedType::SEED_SCAREDYSHROOM:
        case SeedType::SEED_SEASHROOM:
        case SeedType::SEED_CACTUS:
        case SeedType::SEED_CHOMPER:
        case SeedType::SEED_CABBAGEPULT:
        case SeedType::SEED_KERNELPULT:
        case SeedType::SEED_MELONPULT:
        case SeedType::SEED_WINTERMELON:
            return true;
        default:
            return false;
        }
    }

    void DrawArrow(Graphics* g, int x, int y, int theDX, int theDY)
    {
        for (int i = 0; i < 14; i++)   // the tip at x, y
        {
            if (theDX != 0)
                g->FillRect(x - theDX * i, y - i, 1, i * 2 + 1);
            else
                g->FillRect(x - i, y - theDY * i, i * 2 + 1, 1);
        }
    }
}

bool AllOut_Active()
{
    return Cheats_IsAllOut();
}

bool AllOut_Vertical(const Zombie* theZombie)
{
    return theZombie->mAllOut == ALLOUT_ABOVE || theZombie->mAllOut == ALLOUT_BELOW;
}

void AllOut_OnInitLevel(Board* theBoard)
{
    gBrains = BRAINS;
    gBrainFlash = 0;
    gToldThem = false;
    if (AllOut_Active())
        theBoard->mSunMoney = std::max(theBoard->mSunMoney, START_SUN);
}

void AllOut_OverrideWaves(Board* theBoard)
{
    if (!AllOut_Active())
        return;
    std::fill(std::begin(theBoard->mZombieAllowed), std::end(theBoard->mZombieAllowed), false);
    theBoard->mZombieAllowed[ZombieType::ZOMBIE_NORMAL] = true;
    for (int w = 0; w < theBoard->mNumWaves && w < MAX_ZOMBIE_WAVES; w++)
    {
        int aGargsLeft = theBoard->IsFlagWave(w) ? 2 : 1;
        int aTotal = 0;
        for (const Pick& aPick : kPicks)
            if (w >= aPick.mFromWave)
                aTotal += aPick.mWeight;
        for (int i = 0; i < MAX_ZOMBIES_IN_WAVE && theBoard->mZombiesInWave[w][i] != ZombieType::ZOMBIE_INVALID; i++)
        {
            ZombieType& aType = theBoard->mZombiesInWave[w][i];
            if (aType == ZombieType::ZOMBIE_FLAG)
                continue;
            int aRoll = Rand(aTotal);
            for (const Pick& aPick : kPicks)
            {
                if (w < aPick.mFromWave)
                    continue;
                if (aRoll < aPick.mWeight)
                {
                    aType = aPick.mType;
                    break;
                }
                aRoll -= aPick.mWeight;
            }
            if (aType == ZombieType::ZOMBIE_GARGANTUAR && aGargsLeft-- <= 0)
                aType = ZombieType::ZOMBIE_PAIL;
            theBoard->mZombieAllowed[aType] = true;
        }
    }
}

void AllOut_OnWave(Board* theBoard, int theWave)
{
    if (!AllOut_Active())
        return;
    static const int kFirst[FIRST_WAVE_ALL] = { ALLOUT_RIGHT, ALLOUT_LEFT, ALLOUT_ABOVE, ALLOUT_BELOW };
    int aNext = Rand(4);
    for (Zombie* aZombie : theBoard->mZombies)
    {
        if (aZombie->mDead || aZombie->mFromWave != theWave || aZombie->mAllOut != ALLOUT_NONE)
            continue;
        int aFrom = ALLOUT_RIGHT;
        if (AnySide(aZombie->mZombieType))
            aFrom = theWave < FIRST_WAVE_ALL ? kFirst[theWave] : ALLOUT_RIGHT + aNext++ % 4;   // spread over the four sides
        SetSide(aZombie, aFrom);
    }
    const char* aMessage = theWave == 1 ? "Behind you! They're coming out of the house!" :
        theWave == 2 ? "Look up! They're coming from above!" :
        theWave == 3 ? "Look down! They're coming from below!" :
        theWave == FIRST_WAVE_ALL ? "ALL OUT ATTACK! Now they come from everywhere!" : nullptr;
    if (aMessage)
        theBoard->DisplayAdvice(aMessage, MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
}

void AllOut_Update(Board* theBoard)
{
    if (!AllOut_Active() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    if (gBrainFlash > 0)
        gBrainFlash--;
    if (!gToldThem)
    {
        gToldThem = true;
        theBoard->DisplayAdvice("Guard your 5 brains! Zombies that get all the way across take one. Your shooters turn around by themselves.",
            MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
    }
}

void AllOut_Draw(Board* theBoard, Graphics* g)
{
    if (!AllOut_Active() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    // Red arrows where somebody is about to walk in
    int aPulse = theBoard->mMainCounter / 6 % 8;
    aPulse = aPulse < 4 ? aPulse : 8 - aPulse;
    g->SetColor(Color(255, 50, 40, 230));
    for (Zombie* aZombie : theBoard->mZombies)
    {
        if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mMindControlled || !AllOut_OffLawn(aZombie))
            continue;
        if (aZombie->mAllOut == ALLOUT_LEFT)
            DrawArrow(g, 24 + aPulse, LAWN_YMIN + aZombie->mRow * 100 + 50, 1, 0);
        else if (aZombie->mAllOut == ALLOUT_ABOVE)
            DrawArrow(g, LAWN_XMIN + aZombie->mAllOutCol * 80 + 40, 108 + aPulse, 0, 1);
        else if (aZombie->mAllOut == ALLOUT_BELOW)
            DrawArrow(g, LAWN_XMIN + aZombie->mAllOutCol * 80 + 40, 556 - aPulse, 0, -1);
    }
    // The brains, right of the money (the spot is a guess)
    g->SetColor(gBrainFlash / 10 % 2 ? Color(170, 30, 30, 210) : Color(40, 30, 20, 170));
    g->FillRect(196, 572, 188, 26);
    for (int i = 0; i < BRAINS; i++)
    {
        bool aLeft = i < gBrains;
        if (IMAGE_BRAIN)
        {
            float aScale = 26.0f / std::max(1, IMAGE_BRAIN->mHeight);
            g->SetColorizeImages(true);
            g->SetColor(aLeft ? Color(255, 255, 255) : Color(60, 60, 60, 150));
            PvzpDrawImageScaledF(g, IMAGE_BRAIN, 202.0f + i * 36, 572.0f, aScale, aScale);
            g->SetColorizeImages(false);
        }
        else
        {
            g->SetColor(aLeft ? Color(245, 150, 170) : Color(70, 60, 60));
            g->FillRect(206 + i * 36, 577, 24, 16);
        }
    }
}

void AllOut_Walk(Zombie* theZombie, float theOldX)
{
    float aStep = std::abs(theZombie->mPosX - theOldX) * UP_DOWN_SPEED;
    theZombie->mPosX = theOldX;
    theZombie->mPosY += GoesDown(theZombie) ? aStep : -aStep;
}

void AllOut_KeepColumn(Zombie* theZombie)
{
    float aAway = ColumnX(theZombie) - theZombie->mPosX;   // a knockback pea or Garlic moved him
    theZombie->mPosX += std::clamp(aAway, -1.0f, 1.0f);
    UpdateLane(theZombie);
}

bool AllOut_ChangeColumn(Zombie* theZombie)
{
    if (!AllOut_Vertical(theZombie))
        return false;
    int aStep = theZombie->mAllOutCol <= 0 ? 1 : theZombie->mAllOutCol >= MAX_GRID_SIZE_X - 1 ? -1 : Rand(2) ? 1 : -1;
    theZombie->mAllOutCol += aStep;
    return true;
}

bool AllOut_CheckEdge(Zombie* theZombie)
{
    if (!AllOut_Active() || theZombie->mBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return false;
    if (theZombie->mAllOut == ALLOUT_NONE)
        theZombie->mAllOut = ALLOUT_RIGHT;   // a Gargantuar's Imp
    bool aAcross;
    if (AllOut_Vertical(theZombie))
    {
        float aSpot = LaneSpot(theZombie);
        aAcross = GoesDown(theZombie) ? aSpot > LANES - 1 + GONE_AWAY : aSpot < -GONE_AWAY;
    }
    else if (theZombie->IsWalkingBackwards())
        aAcross = theZombie->mPosX > 830.0f;
    else if (theZombie->mAllOut == ALLOUT_LEFT)
        aAcross = theZombie->mPosX < -110.0f;   // hypnotized: walks back to the house
    else
    {
        // The normal way: as far as the game lets each kind go
        ZombieType aType = theZombie->mZombieType;
        aAcross = theZombie->mPosX <= (aType == ZombieType::ZOMBIE_FOOTBALL ? -175 :
            aType == ZombieType::ZOMBIE_GARGANTUAR || aType == ZombieType::ZOMBIE_POLEVAULTER ? -150 : BOARD_EDGE);
    }
    if (!aAcross)
        return true;
    if (theZombie->mMindControlled || !theZombie->mHasHead)
        theZombie->DieNoLoot();
    else
        TakeBrain(theZombie);
    return true;
}

bool AllOut_OffLawn(const Zombie* theZombie)
{
    if (AllOut_Vertical(theZombie))
    {
        float aSpot = LaneSpot(theZombie);
        return aSpot < -BITE_FROM || aSpot > LANES - 1 + BITE_FROM;
    }
    return theZombie->mAllOut == ALLOUT_LEFT && theZombie->mPosX < -40.0f;
}

Plant* AllOut_FindPlant(Zombie* theZombie)
{
    if (AllOut_OffLawn(theZombie))
        return nullptr;
    // He starts on a plant BITE_FROM lanes before it, and a plant put down behind his back is safe
    float aPast = (LaneSpot(theZombie) - theZombie->mRow) * (GoesDown(theZombie) ? 1.0f : -1.0f);
    if (aPast > 0.2f)
        return nullptr;
    for (Plant* aPlant : theZombie->mBoard->mPlants)
    {
        if (!aPlant->mDead && aPlant->mRow == theZombie->mRow && aPlant->mPlantCol == theZombie->mAllOutCol &&
            aPlant->mSandboxHypno == false && theZombie->CanTargetPlant(aPlant, ZombieAttackType::ATTACKTYPE_CHEW))
            return aPlant;
    }
    return nullptr;
}

void AllOut_TurnPlant(Plant* thePlant)
{
    if (!AllOut_Active() || !thePlant->IsOnBoard() || thePlant->mIsAsleep || !CanTurn(thePlant) || thePlant->mShootingCounter > 0)
        return;
    if ((thePlant->mBoard->mMainCounter + thePlant->mPlantCol * 7) % TURN_WAIT != 0)
        return;
    if (thePlant->mSeedType == SeedType::SEED_CHOMPER && thePlant->mState != PlantState::STATE_READY)
        return;   // in the middle of a bite
    int aRows = thePlant->mSeedType == SeedType::SEED_THREEPEATER ? 1 : 0;
    int aFlags = thePlant->GetDamageRangeFlags(PlantWeapon::WEAPON_PRIMARY);
    int aBest = 100000, aBestAway = 0;
    for (Zombie* aZombie : thePlant->mBoard->mZombies)
    {
        if (aZombie->mDead || !aZombie->mHasHead || std::abs(aZombie->mRow - thePlant->mRow) > aRows || !aZombie->EffectedByDamage(aFlags))
            continue;
        Rect aRect = aZombie->GetZombieRect();
        int aAway = aRect.mX + aRect.mWidth / 2 - (thePlant->mX + 40);
        if (std::abs(aAway) < aBest)
        {
            aBest = std::abs(aAway);
            aBestAway = aAway;
        }
    }
    if (aBest != 100000)
        thePlant->mSandboxBackward = aBestAway < 0;
}
