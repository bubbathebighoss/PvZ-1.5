// PvZ 1.5 (v5.69, Bubba): the Test Zombie. See TestZombie.h.
#include "TestZombie.h"
#include "Board.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/Attachment.h"
#include "../PvzpLib/PvzpCommon.h"
#include "graphics/Graphics.h"
#include <algorithm>
#include <string>

using namespace Sexy;

static const int TEST_ZOMBIE_HEALTH = 10000000;   // full again every tick, so this only has to be more than any one tick can do
static const int TEST_ZOMBIE_KILL = 1800;         // what being taken whole counts as, like a Gargantuar in a Cherry Bomb
static const int LAST_HIT_TICKS = 100;

void TestZombie_Make(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mTestZombie = true;
    theZombie->mTestDamage = theZombie->mTestLastHit = theZombie->mTestHitTicks = 0;
    theZombie->mTestKilledAt = -1;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = TEST_ZOMBIE_HEALTH;
    theZombie->mTestX = theZombie->mPosX;
    theZombie->StartWalkAnim(0);   // his standing one
}

static void Count(Zombie* theZombie)
{
    int aHit = TEST_ZOMBIE_HEALTH - theZombie->mBodyHealth;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = TEST_ZOMBIE_HEALTH;
    if (aHit <= 0)
        return;
    theZombie->mTestDamage = std::min(theZombie->mTestDamage + aHit, 1000000000);
    theZombie->mTestLastHit = aHit;
    theZombie->mTestHitTicks = LAST_HIT_TICKS;
}

void TestZombie_Update(Zombie* theZombie)
{
    if (theZombie->mTestHitTicks > 0)
        theZombie->mTestHitTicks--;
    theZombie->mPosX = theZombie->mTestX;   // nothing pushes or blows him away either
    Count(theZombie);
}

bool TestZombie_Survives(Zombie* theZombie)
{
    if (!theZombie->mTestZombie)
        return false;
    if (theZombie->mZombieHeight == ZombieHeight::HEIGHT_DRAGGED_UNDER || theZombie->mAltitude < 0.0f)   // Tangle Kelp: he comes back up
    {
        AttachmentReanimTypeDie(theZombie->mAttachmentID, ReanimationType::REANIM_TANGLEKELP);
        theZombie->mZombieHeight = ZombieHeight::HEIGHT_ZOMBIE_NORMAL;
        theZombie->mAltitude = theZombie->mInPool ? -40.0f * theZombie->mScaleZombie : 0.0f;
        if (theZombie->mInPool)
            for (const char* aTrack : { "Zombie_duckytube", "Zombie_whitewater", "Zombie_outerarm_hand", "Zombie_innerarm3" })
                theZombie->ReanimIgnoreClipRect(aTrack, true);
        theZombie->StartWalkAnim(0);
    }
    if (theZombie->mTestKilledAt != theZombie->mZombieAge)   // a Tangle Kelp asks twice in the same tick
    {
        theZombie->mTestKilledAt = theZombie->mZombieAge;
        theZombie->TakeDamage(TEST_ZOMBIE_KILL, 0U);
    }
    return true;
}

bool TestZombie_RightClick(Board* theBoard, int x, int y)
{
    Zombie* aClicked = nullptr;
    for (Zombie* aZombie : theBoard->mZombies)   // only Test Zombies, so one behind another zombie can be clicked too
        if (aZombie->mTestZombie && !aZombie->mDead && aZombie->GetZombieRect().Contains(x, y) &&
            (aClicked == nullptr || aZombie->mY > aClicked->mY))
            aClicked = aZombie;
    if (aClicked == nullptr)
        return false;
    aClicked->DieNoLoot();
    theBoard->mApp->PlaySample(SOUND_TAP);
    return true;
}

static std::string WithCommas(int theNumber)
{
    std::string aText = std::to_string(theNumber);
    for (int i = static_cast<int>(aText.size()) - 3; i > 0; i -= 3)
        aText.insert(i, ",");
    return aText;
}

static void Text(Graphics* g, const std::string& theText, int x, int y, _Font* theFont, const Color& theColor)
{
    for (int aSide = 0; aSide < 4; aSide++)   // a dark rim, so it reads on any lawn
        PvzpDrawString(g, theText, x + (aSide == 0) - (aSide == 1), y + (aSide == 2) - (aSide == 3), theFont, Color(0, 0, 0, theColor.mAlpha), DS_ALIGN_CENTER);
    PvzpDrawString(g, theText, x, y, theFont, theColor, DS_ALIGN_CENTER);
}

void TestZombie_DrawNumbers(Board* theBoard, Graphics* g)
{
    for (Zombie* aZombie : theBoard->mZombies)
    {
        if (!aZombie->mTestZombie || aZombie->mDead)
            continue;
        Rect aRect = aZombie->GetZombieRect();
        int aMid = aRect.mX + aRect.mWidth / 2;
        int aY = std::max(aRect.mY - 2, 122);   // the top lane: stay under the seed bank
        Text(g, WithCommas(aZombie->mTestDamage), aMid, aY, FONT_DWARVENTODCRAFT18, Color(255, 230, 90));
        if (aZombie->mTestHitTicks > 0)
            Text(g, "+" + WithCommas(aZombie->mTestLastHit), aMid, aY - 18, FONT_BRIANNETOD12, Color(255, 120, 90, std::min(255, aZombie->mTestHitTicks * 6)));
    }
}
