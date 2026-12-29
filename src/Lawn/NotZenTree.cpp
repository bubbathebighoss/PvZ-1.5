// PvZ 1.5 (v5.93, Bubba): the Tree of Wisdom in Not Very Zen Garden. See NotZenTree.h.
#include "NotZenTree.h"
#include "Board.h"
#include "Zombie.h"
#include "System/PlayerInfo.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/Reanimator.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include <algorithm>
#include <cmath>
#include <format>
#include <string>

using namespace Sexy;

namespace
{
    constexpr int TREE_HEALTH = 30000;         // "ALOT of hp" (Claude's numbers), and more for a taller tree:
    constexpr int TREE_HEALTH_FOOT = 500;
    constexpr int TREE_HEALTH_FEET = 100;      // up to this many feet
    constexpr int TREE_PICTURES = 50;          // the game's tree has a picture for each of its first 50 feet
    constexpr int BELLY = 300;                 // what a zombie eats before he leaves, times his cost in the waves
    constexpr int TREE_MIN_FEET = 10;          // a tiny tree starts this tall here, so there is something to eat
    constexpr int LANE_STEP = 32;
    constexpr int TREE_X = 400;                // the middle of the trunk

    ReanimationID gTree = ReanimationID::REANIMATIONID_NULL;
    int gHealth = 0, gMaxHealth = 1;
    int gFeet = 1;                             // as tall as it started
    int gPicture = 0;                          // the picture it has now
    int gShake = 0;                            // ticks since a big bite

    float Left() { return std::clamp(static_cast<float>(gHealth) / gMaxHealth, 0.0f, 1.0f); }
    int   PictureNow() { return std::clamp(static_cast<int>(std::ceil(std::min(gFeet, TREE_PICTURES) * Left())), 1, TREE_PICTURES); }

    void SetPicture(LawnApp* theApp, int thePicture)
    {
        Reanimation* aTree = theApp->ReanimationTryToGet(gTree);
        if (aTree == nullptr)
            return;
        gPicture = thePicture;
        aTree->PlayReanim(std::format("anim_grow{}", thePicture).c_str(), ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 0, 0.0f);
        aTree->mAnimTime = 0.99f;
    }

    bool IsGarg(Zombie* z) { return z->mZombieType == ZombieType::ZOMBIE_GARGANTUAR || z->mZombieType == ZombieType::ZOMBIE_REDEYE_GARGANTUAR; }

    void Bite(Zombie* theZombie, int theDamage)
    {
        LawnApp* aApp = theZombie->mApp;
        theDamage = std::min(theDamage, theZombie->mTreeBelly);
        theZombie->mTreeBelly -= theDamage;
        gHealth = std::max(gHealth - theDamage, 0);
        if (int aNow = PictureNow(); aNow < gPicture)
        {
            SetPicture(aApp, aNow);
            gShake = 12;
            aApp->PlayFoley(FoleyType::FOLEY_PLANTGROW);
        }
    }

    void Leave(Zombie* theZombie)
    {
        theZombie->mTreeState = TREE_ZOMBIE_LEAVING;
        theZombie->mSandboxFlip = !theZombie->mSandboxFlip;   // back the way he came
        if (theZombie->mIsEating)
            theZombie->StopEating();
        else
            theZombie->StartWalkAnim(20);
    }
}

bool NotZenTree_Has(LawnApp* theApp)
{
    return theApp->mPlayerInfo != nullptr && theApp->mPlayerInfo->mPurchases[StoreItem::STORE_ITEM_TREE_OF_WISDOM] > 0;
}

int NotZenTree_RealFeet(LawnApp* theApp)
{
    return theApp->mPlayerInfo->mChallengeRecords[static_cast<int>(GameMode::GAMEMODE_TREE_OF_WISDOM) - static_cast<int>(GameMode::GAMEMODE_SURVIVAL_NORMAL_STAGE_1)];
}

int NotZenTree_LaneY(int theRow)
{
    return 345 + theRow * LANE_STEP;
}

float NotZenTree_HillDrop(float theX, int theRow)
{
    // The hill goes down 188 pixels to the sides of the screen, and the lanes come closer together there
    float aSide = std::min((theX - TREE_X) / 395.0f, 1.3f);
    aSide = std::min(aSide * aSide, 1.5f);
    return aSide * (188.0f - 0.8f * LANE_STEP * theRow);
}

void NotZenTree_Init(Board* theBoard)
{
    LawnApp* aApp = theBoard->mApp;
    gFeet = std::max(NotZenTree_RealFeet(aApp), TREE_MIN_FEET);
    gHealth = gMaxHealth = TREE_HEALTH + TREE_HEALTH_FOOT * std::min(gFeet, TREE_HEALTH_FEET);
    gShake = 0;
    // The same groups as Challenge::TreeOfWisdomInit
    ReanimatorEnsureDefinitionLoaded(ReanimationType::REANIM_TREEOFWISDOM, true);
    Reanimation* aTree = aApp->AddReanimation(0.5f, 0.5f, 0, ReanimationType::REANIM_TREEOFWISDOM);
    aTree->mIsAttachment = true;
    aTree->AssignRenderGroupToPrefix("bg", 0);
    aTree->AssignRenderGroupToPrefix("tree", 2);
    aTree->AssignRenderGroupToPrefix("grass", 3);
    aTree->AssignRenderGroupToPrefix("overlay", 4);
    aTree->AssignRenderGroupToPrefix("leaf", 4);
    aTree->AssignRenderGroupToPrefix("bunch", 4);
    aTree->SetTruncateDisappearingFrames(nullptr, false);
    gTree = aApp->ReanimationGetID(aTree);
    SetPicture(aApp, PictureNow());
}

bool NotZenTree_Update(Board* theBoard)
{
    if (gShake > 0)
        gShake--;
    if (gHealth > 0)
        return false;
    for (Zombie* z : theBoard->mZombies)   // nothing left to eat
        if (!z->mDead && (z->mTreeState == TREE_ZOMBIE_COMING || z->mTreeState == TREE_ZOMBIE_EATING) && z->mZombiePhase != ZombiePhase::PHASE_GARGANTUAR_SMASHING)
            Leave(z);
    return true;
}

void NotZenTree_Send(Zombie* theZombie, int theCost)
{
    theZombie->mTreeState = TREE_ZOMBIE_COMING;
    theZombie->mTreeCost = theCost;
    theZombie->mTreeBelly = BELLY * theCost;
    theZombie->mTreeSpot = Rand(40);
    if (Rand(2) == 0)
    {
        theZombie->mSandboxFlip = true;
        theZombie->mPosX = -90.0f - Rand(110);
        theZombie->mX = static_cast<int>(theZombie->mPosX);
    }
    theZombie->mPosY = theZombie->GetPosYBasedOnRow(theZombie->mRow);
    theZombie->mY = static_cast<int>(theZombie->mPosY);
}

void NotZenTree_UpdateZombie(Zombie* theZombie)
{
    LawnApp* aApp = theZombie->mApp;
    bool aGarg = IsGarg(theZombie);
    if (theZombie->mTreeState == TREE_ZOMBIE_COMING)
    {
        // Everybody stops at the trunk, which is wider on a tall tree; a few steps apart so they don't stand in each other
        Rect aRect = theZombie->GetZombieRect();
        int aMiddle = aRect.mX + aRect.mWidth / 2;
        int aReach = 30 + gPicture * 5 / 2 + (aGarg ? 45 : 0) + theZombie->mTreeSpot;
        if (abs(aMiddle - TREE_X) > aReach && (aMiddle > TREE_X) != theZombie->mSandboxFlip)
            return;
        theZombie->mTreeState = TREE_ZOMBIE_EATING;
        if (!aGarg)
            theZombie->StartEating();
    }
    if (theZombie->mTreeState != TREE_ZOMBIE_EATING)
        return;
    if (aGarg)
    {
        // Gargantuars smash it instead (Zombie::UpdateZombieGargantuar does the thump and ends the swing)
        if (theZombie->mZombiePhase == ZombiePhase::PHASE_GARGANTUAR_SMASHING)
        {
            if (aApp->ReanimationGet(theZombie->mBodyReanimID)->ShouldTriggerTimedEvent(0.64f))
                Bite(theZombie, BELLY * theZombie->mTreeCost / 4);
            return;
        }
        if (theZombie->mTreeBelly > 0)
        {
            theZombie->mZombiePhase = ZombiePhase::PHASE_GARGANTUAR_SMASHING;
            theZombie->PlayZombieReanim("anim_smash", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 16.0f);
            aApp->PlayFoley(FoleyType::FOLEY_LOW_GROAN);
            return;
        }
    }
    else
    {
        Bite(theZombie, 1 + theZombie->mTreeCost / 3);
        if (theZombie->mZombieAge % 50 == 0)
            aApp->PlayFoley(FoleyType::FOLEY_CHOMP);
    }
    if (theZombie->mTreeBelly <= 0)
    {
        if (!aGarg)
            aApp->PlaySample(SOUND_GULP);
        Leave(theZombie);   // full
    }
}

void NotZenTree_DrawBackground(Board* theBoard, Graphics* g)
{
    Reanimation* aTree = theBoard->mApp->ReanimationTryToGet(gTree);
    if (aTree == nullptr)
        return;
    aTree->DrawRenderGroup(g, 0);
    Graphics aTreeG(*g);
    aTreeG.mTransX += gShake / 3 % 2 ? 2 : 0;
    aTree->DrawRenderGroup(&aTreeG, 2);
    aTree->DrawRenderGroup(g, 3);
    aTree->DrawRenderGroup(&aTreeG, 4);
}

void NotZenTree_DrawBar(Graphics* g)
{
    Rect aBar(250, 10, 300, 18);
    g->SetColor(Color(0, 0, 0, 170));
    g->FillRect(aBar.mX - 3, aBar.mY - 3, aBar.mWidth + 6, aBar.mHeight + 6);
    g->SetColor(Color(110, 70, 35));
    g->FillRect(aBar);
    g->SetColor(Color(80, 190, 70));
    g->FillRect(aBar.mX, aBar.mY, static_cast<int>(aBar.mWidth * Left()), aBar.mHeight);
    int aFeet = static_cast<int>(std::ceil(gFeet * Left()));
    std::string aText = std::format("{} of {} feet   {} / {}", aFeet, gFeet, gHealth, gMaxHealth);
    PvzpDrawString(g, aText, 401, 25, FONT_BRIANNETOD12, Color(0, 0, 0, 200), DS_ALIGN_CENTER);
    PvzpDrawString(g, aText, 400, 24, FONT_BRIANNETOD12, Color(255, 255, 255), DS_ALIGN_CENTER);
}
