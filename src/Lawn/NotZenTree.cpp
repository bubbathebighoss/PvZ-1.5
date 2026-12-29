// PvZ 1.5 (v5.93, Bubba): the Tree of Wisdom in Not Very Zen Garden. See NotZenTree.h.
#include "NotZenTree.h"
#include "Board.h"
#include "Zombie.h"
#include "Coin.h"
#include "System/PlayerInfo.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/Reanimator.h"
#include "graphics/Graphics.h"
#include "widget/WidgetManager.h"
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

    // v5.95 (Bubba): sun by how big the tree is, and fertilizer (the numbers are Claude's)
    enum TreeSize { TREE_ROOT, TREE_BLOCKS_SUN, TREE_TOO_TALL };
    constexpr int ROOT_PICTURE = 8;            // up to this picture it's a little root
    constexpr int WHOLE_PICTURE = 22;          // up to this one all of it fits on the screen
    constexpr int SUN_TIME[3] = { 200, 400, 1200 };   // ticks between two suns; a root's are normal ones (25), the others small (15)
    constexpr int SUN_WAITS = 500;             // then a sun picks itself up
    constexpr int FERTILIZER_SUN = 100;
    constexpr int FERTILIZER_HEALTH = 2500;
    const Rect kFertilizer(100, 6, 140, 50);

    ReanimationID gTree = ReanimationID::REANIMATIONID_NULL;
    int gHealth = 0, gMaxHealth = 1;
    float gFeet = 1.0f;                        // as tall as it can be with gMaxHealth
    int gPicture = 0;                          // the picture it has now
    int gShake = 0;                            // ticks since a big bite
    int gSunWait = 0;                          // ticks to the next sun
    int gFed = 0;                              // ticks the "+2500" still shows

    float Left() { return std::clamp(static_cast<float>(gHealth) / gMaxHealth, 0.0f, 1.0f); }
    int   PictureNow() { return std::clamp(static_cast<int>(std::ceil(std::min(gFeet, static_cast<float>(TREE_PICTURES)) * Left() - 0.001f)), 1, TREE_PICTURES); }

    void SetPicture(LawnApp* theApp, int thePicture)
    {
        Reanimation* aTree = theApp->ReanimationTryToGet(gTree);
        if (aTree == nullptr)
            return;
        gPicture = thePicture;
        aTree->PlayReanim(std::format("anim_grow{}", thePicture).c_str(), ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 0, 0.0f);
        aTree->mAnimTime = 0.99f;
    }

    TreeSize SizeNow() { return gPicture <= ROOT_PICTURE ? TREE_ROOT : gPicture <= WHOLE_PICTURE ? TREE_BLOCKS_SUN : TREE_TOO_TALL; }

    void UpdateSun(Board* theBoard)
    {
        gSunWait = std::min(gSunWait, SUN_TIME[SizeNow()]) - 1;   // a tree that just got small doesn't finish the long wait
        if (gSunWait <= 0)
        {
            gSunWait = SUN_TIME[SizeNow()];
            theBoard->AddCoin(RandRangeInt(100, 640), 60, SizeNow() == TREE_ROOT ? CoinType::COIN_SUN : CoinType::COIN_SMALLSUN, CoinMotion::COIN_MOTION_FROM_SKY);
        }
        for (Coin* aCoin : theBoard->mCoins)
            if (!aCoin->mDead && !aCoin->mIsBeingCollected && aCoin->IsSun() && aCoin->mCoinAge > SUN_WAITS)
                aCoin->Collect();
    }

    void Fertilize(Board* theBoard)
    {
        LawnApp* aApp = theBoard->mApp;
        if (gHealth <= 0 || theBoard->mSunMoney < FERTILIZER_SUN)
        {
            aApp->PlaySample(SOUND_BUZZER);
            return;
        }
        theBoard->mSunMoney -= FERTILIZER_SUN;
        gHealth += FERTILIZER_HEALTH;
        if (gHealth > gMaxHealth)   // it was whole: it grows taller than it started
        {
            gFeet *= static_cast<float>(gHealth) / gMaxHealth;
            gMaxHealth = gHealth;
        }
        if (int aNow = PictureNow(); aNow != gPicture)
            SetPicture(aApp, aNow);
        gFed = 120;
        // the Tree of Wisdom's own tree food
        aApp->AddReanimation(340.0f, 300.0f, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_ABOVE_UI, 0, 0), ReanimationType::REANIM_TREEOFWISDOM_TREEFOOD);
        aApp->PlayFoley(FoleyType::FOLEY_FERTILIZER);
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
    int aFeet = std::max(NotZenTree_RealFeet(aApp), TREE_MIN_FEET);
    gFeet = static_cast<float>(aFeet);
    gHealth = gMaxHealth = TREE_HEALTH + TREE_HEALTH_FOOT * std::min(aFeet, TREE_HEALTH_FEET);
    gShake = gFed = 0;
    gSunWait = 400;
    ReanimatorEnsureDefinitionLoaded(ReanimationType::REANIM_TREEOFWISDOM_TREEFOOD, true);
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
    if (gFed > 0)
        gFed--;
    if (gHealth > 0)
    {
        UpdateSun(theBoard);
        return false;
    }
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

bool NotZenTree_MouseDown(Board* theBoard, int x, int y, int theClickCount)
{
    if (theClickCount <= 0)
        return false;
    if (kFertilizer.Contains(x, y))
    {
        Fertilize(theBoard);
        return true;
    }
    HitResult aHit;
    for (Coin* aCoin : theBoard->mCoins)
        if (!aCoin->mDead && aCoin->MouseHitTest(x, y, &aHit))
        {
            aCoin->MouseDown(x, y, theClickCount);
            return true;
        }
    return false;
}

void NotZenTree_DrawBar(Board* theBoard, Graphics* g)
{
    // v5.95: your sun and the fertilizer it buys
    g->DrawImage(IMAGE_SUNBANK, 6, 0);
    PvzpDrawString(g, std::format("{}", theBoard->mSunMoney), 44, 78, FONT_CONTINUUMBOLD14, Color(0, 0, 0), DS_ALIGN_CENTER);
    bool aCan = theBoard->mSunMoney >= FERTILIZER_SUN && gHealth > 0;
    const auto& aMouse = theBoard->mApp->mWidgetManager;
    bool aOver = aCan && kFertilizer.Contains(aMouse->mLastMouseX, aMouse->mLastMouseY);
    g->SetColor(aOver ? Color(120, 165, 70) : aCan ? Color(90, 130, 50) : Color(85, 80, 70));
    g->FillRect(kFertilizer);
    g->SetColor(Color(40, 30, 15));
    g->DrawRect(kFertilizer.mX, kFertilizer.mY, kFertilizer.mWidth - 1, kFertilizer.mHeight - 1);
    g->DrawRect(kFertilizer.mX + 1, kFertilizer.mY + 1, kFertilizer.mWidth - 3, kFertilizer.mHeight - 3);
    Color aText1 = aCan ? Color(255, 250, 215) : Color(165, 160, 150);
    PvzpDrawString(g, "FERTILIZER", kFertilizer.mX + kFertilizer.mWidth / 2, kFertilizer.mY + 22, FONT_HOUSEOFTERROR16, aText1, DS_ALIGN_CENTER);
    PvzpDrawString(g, std::format("{} sun", FERTILIZER_SUN), kFertilizer.mX + kFertilizer.mWidth / 2, kFertilizer.mY + 40, FONT_BRIANNETOD12, aText1, DS_ALIGN_CENTER);
    if (gHealth > 0)
    {
        const char* aSun = SizeNow() == TREE_ROOT ? "A little root: lots of sun!" : SizeNow() == TREE_BLOCKS_SUN ? "It blocks the sun: small suns" : "Too tall to see: small suns, slowly";
        PvzpDrawString(g, aSun, 401, 48, FONT_BRIANNETOD12, Color(0, 0, 0, 200), DS_ALIGN_CENTER);
        PvzpDrawString(g, aSun, 400, 47, FONT_BRIANNETOD12, Color(255, 240, 150), DS_ALIGN_CENTER);
    }
    if (gFed > 0)
        PvzpDrawString(g, std::format("+{}", FERTILIZER_HEALTH), 400, 340 + gFed / 2, FONT_HOUSEOFTERROR20, Color(150, 255, 90, std::min(gFed * 6, 255)), DS_ALIGN_CENTER);
    Rect aBar(250, 10, 300, 18);
    g->SetColor(Color(0, 0, 0, 170));
    g->FillRect(aBar.mX - 3, aBar.mY - 3, aBar.mWidth + 6, aBar.mHeight + 6);
    g->SetColor(Color(110, 70, 35));
    g->FillRect(aBar);
    g->SetColor(Color(80, 190, 70));
    g->FillRect(aBar.mX, aBar.mY, static_cast<int>(aBar.mWidth * Left()), aBar.mHeight);
    int aFeet = static_cast<int>(std::ceil(gFeet * Left() - 0.001f));
    std::string aText = std::format("{} of {} feet   {} / {}", aFeet, static_cast<int>(std::ceil(gFeet - 0.001f)), gHealth, gMaxHealth);
    PvzpDrawString(g, aText, 401, 25, FONT_BRIANNETOD12, Color(0, 0, 0, 200), DS_ALIGN_CENTER);
    PvzpDrawString(g, aText, 400, 24, FONT_BRIANNETOD12, Color(255, 255, 255), DS_ALIGN_CENTER);
}
