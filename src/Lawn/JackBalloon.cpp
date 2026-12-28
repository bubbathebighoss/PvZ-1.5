// PvZ 1.5 (v3.89, Bubba): the Jack in the Ball-oon Zombie. See JackBalloon.h.
// Bubba: "he shoots ballons that have ballons that they send out then they go down and they drop to expolde the plant
// under it". The balloons aren't game objects: they live in a list here (not in the mid-level save) and are drawn over
// the lawn with Bubba's balloon (`mod-art/jack_balloon_ball.png`, cut from his picture).
#include "JackBalloon.h"
#include "ArmorTitans.h"   // PvZ 1.5 (v5.58)
#include "ArmorPumpkin.h"   // PvZ 1.5 (v5.45)
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "ModArt.h"
#include "CustomMaps.h"
#include "Projectile.h"   // v4.30: the Jack Umbrella Leaf blocks zombie shots
#include "Coin.h"         // v4.30: the Jack in the Box packet
#include "PlantFood.h"    // v4.30: PlantFood_UmbrellaRange
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "graphics/Graphics.h"
#include <algorithm>
#include <cmath>
#include <vector>

using namespace Sexy;

bool DeepSea_DrawPictureZombie(Zombie* theZombie, Graphics* g, const char* theName, float theScale);   // DeepSea.cpp

namespace
{
    constexpr int   JACK_BALLOONS = 6;          // big balloons he carries (a Catapult Zombie has 20 basketballs)
    constexpr int   SMALL_PER_BIG = 3;          // little balloons each big one sends out
    constexpr int   BIG_FLY_TICKS = 110;        // the big balloon floats this long before it pops
    constexpr float SMALL_SPEED = 1.6f;         // px a tick
    constexpr int   SMALL_GIVE_UP = 400;        // ticks of looking for a plant before it floats away
    constexpr int   DROP_TICKS = 28;
    constexpr float HOVER_ABOVE = 70.0f;        // how high over the plant the little balloon waits

    enum Phase { BIG_FLY, SMALL_FLY, SMALL_DROP, FLOAT_AWAY };

    struct Balloon
    {
        Board*  mBoard;
        Phase   mPhase;
        float   mX, mY;           // middle of the balloon, board pixels
        float   mFromX, mFromY, mToX, mToY;
        int     mTimer;
        PlantID mTarget;
        int     mTargetCol, mTargetRow;
        float   mBobAt;
        bool    mFriend = false;                        // v4.30: sent out by a Jack Umbrella Leaf, goes after zombies
        ZombieID mZTarget = ZombieID::ZOMBIEID_NULL;
    };

    std::vector<Balloon> gBalloons;
    std::vector<Balloon> gPendingFriends;              // v4.30: joins gBalloons at the end of JackBalloon_Update

    // v4.30 (Bubba): the Jack Umbrella Leaf
    constexpr int   FRIEND_WAIT = 200;                  // a leaf sends at most one balloon every 2 s (it still blocks everything)
    constexpr float FRIEND_SPEED = 2.2f;
    constexpr int   FRIEND_GIVE_UP = 600;
    constexpr int   FRIEND_DAMAGE = 900;                // to every enemy zombie under it (a guess)
    constexpr float FRIEND_RADIUS = 70.0f;
    struct LeafWait { Board* mBoard; PlantID mLeaf; int mUntil; };
    std::vector<LeafWait> gLeafWaits;

    bool IsJackUmbrella(const Plant* thePlant)
    {
        return thePlant && !thePlant->mDead && thePlant->mSeedType == SeedType::SEED_UMBRELLA &&
            thePlant->mMegaFusion == SeedType::SEED_JACK_UMBRELLA && !const_cast<Plant*>(thePlant)->NotOnGround();
    }

    // the Jack Umbrella Leaf whose cover (the Umbrella Leaf's 3x3, bigger with Plant Food) has this tile in it
    Plant* JackUmbrellaOver(Board* theBoard, int theCol, int theRow)
    {
        for (Plant* aPlant : theBoard->mPlants)
        {
            if (!IsJackUmbrella(aPlant))
                continue;
            int aRange = PlantFood_UmbrellaRange(aPlant);
            if (std::abs(aPlant->mPlantCol - theCol) <= aRange && std::abs(aPlant->mRow - theRow) <= aRange)
                return aPlant;
        }
        return nullptr;
    }

    Zombie* PickZombie(Board* theBoard, float theX, float theY)
    {
        Zombie* aBest = nullptr;
        float aBestDist = 1e9f;
        for (Zombie* aZombie : theBoard->mZombies)
        {
            if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mMindControlled || !aZombie->EffectedByDamage(127U) ||
                aZombie->mPosX > 800.0f + LawnExtra())
                continue;
            float dx = aZombie->mPosX + 40.0f - theX, dy = aZombie->mPosY + 40.0f - theY;
            float aDist = dx * dx + dy * dy;
            if (aDist < aBestDist)
            {
                aBestDist = aDist;
                aBest = aZombie;
            }
        }
        return aBest;
    }

    void SendFriend(Plant* theLeaf)
    {
        Board* aBoard = theLeaf->mBoard;
        PlantID aID = static_cast<PlantID>(aBoard->mPlants.DataArrayGetID(theLeaf));
        for (auto it = gLeafWaits.begin(); it != gLeafWaits.end();)
        {
            if (it->mBoard != aBoard || aBoard->mPlants.DataArrayTryToGet(it->mLeaf) == nullptr)
            {
                it = gLeafWaits.erase(it);
                continue;
            }
            if (it->mLeaf == aID)
            {
                if (static_cast<int>(aBoard->mMainCounter) < it->mUntil)
                    return;   // still waiting: the shot is blocked, but no new balloon
                it->mUntil = static_cast<int>(aBoard->mMainCounter) + FRIEND_WAIT;
                break;
            }
            ++it;
        }
        if (std::none_of(gLeafWaits.begin(), gLeafWaits.end(), [&](const LeafWait& w) { return w.mBoard == aBoard && w.mLeaf == aID; }))
            gLeafWaits.push_back({ aBoard, aID, static_cast<int>(aBoard->mMainCounter) + FRIEND_WAIT });
        Balloon b{};
        b.mBoard = aBoard;
        b.mPhase = SMALL_FLY;
        b.mFriend = true;
        b.mX = theLeaf->mX + 40.0f;
        b.mY = theLeaf->mY - 10.0f;
        b.mTimer = 0;
        b.mTarget = PlantID::PLANTID_NULL;
        b.mTargetCol = b.mTargetRow = -1;
        b.mBobAt = static_cast<float>(aBoard->mMainCounter % 100);
        gPendingFriends.push_back(b);   // never straight into gBalloons: this can run while that list is being walked
        aBoard->mApp->PlayFoley(FoleyType::FOLEY_BALLOONINFLATE);
    }

    void ExplodeFriend(Balloon& b)
    {
        Board* aBoard = b.mBoard;
        LawnApp* aApp = aBoard->mApp;
        aApp->PlayFoley(FoleyType::FOLEY_CHERRYBOMB);
        aApp->AddPvzpParticle(static_cast<int>(b.mX), static_cast<int>(b.mY), static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_POWIE);
        std::vector<Zombie*> aHit;   // listed first, then hurt, so nothing changes the list while it's walked
        for (Zombie* aZombie : aBoard->mZombies)
        {
            if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mMindControlled || !aZombie->EffectedByDamage(127U))
                continue;
            float dx = aZombie->mPosX + 40.0f - b.mX, dy = aZombie->mPosY + 60.0f - b.mY;
            if (dx * dx + dy * dy <= FRIEND_RADIUS * FRIEND_RADIUS * 1.6f)
                aHit.push_back(aZombie);
        }
        for (Zombie* aZombie : aHit)
            if (!aZombie->mDead && !aZombie->IsDeadOrDying())
                aZombie->TakeDamage(FRIEND_DAMAGE, 0U);
    }

    void UpdateFriend(Board* theBoard, Balloon& b, bool& theGone)
    {
        if (b.mPhase == SMALL_DROP)
        {
            float t = std::min(1.0f, b.mTimer / static_cast<float>(DROP_TICKS));
            b.mY = b.mFromY + HOVER_ABOVE * t * t;
            if (b.mTimer >= DROP_TICKS)
            {
                ExplodeFriend(b);
                theGone = true;
            }
            return;
        }
        Zombie* aZombie = theBoard->ZombieTryToGet(b.mZTarget);
        if (aZombie == nullptr || aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mMindControlled)
        {
            aZombie = PickZombie(theBoard, b.mX, b.mY);
            b.mZTarget = aZombie ? theBoard->ZombieGetID(aZombie) : ZombieID::ZOMBIEID_NULL;
            if (aZombie == nullptr)
            {
                b.mPhase = FLOAT_AWAY;
                return;
            }
        }
        // follows the zombie, hovering over its head
        float aToX = aZombie->mPosX + 40.0f, aToY = aZombie->mPosY + 60.0f - HOVER_ABOVE;
        float dx = aToX - b.mX, dy = aToY - b.mY;
        float aDist = std::sqrt(dx * dx + dy * dy);
        if (aDist <= FRIEND_SPEED * 2.0f)
        {
            b.mX = aToX;
            b.mY = aToY;
            b.mPhase = SMALL_DROP;
            b.mTimer = 0;
            b.mFromY = b.mY;
        }
        else
        {
            b.mX += dx / aDist * FRIEND_SPEED;
            b.mY += dy / aDist * FRIEND_SPEED;
        }
        if (b.mTimer > FRIEND_GIVE_UP)
            b.mPhase = FLOAT_AWAY;
    }

    bool Targeted(const Plant* thePlant)
    {
        for (const Balloon& b : gBalloons)
            if ((b.mPhase == SMALL_FLY || b.mPhase == SMALL_DROP) && b.mTargetCol == thePlant->mPlantCol && b.mTargetRow == thePlant->mRow)
                return true;
        return false;
    }

    // the top plant of the nearest tile with a plant that no other little balloon is after
    Plant* PickTarget(Board* theBoard, float theX, float theY)
    {
        Plant* aBest = nullptr;
        float aBestDist = 1e9f;
        for (Plant* aPlant : theBoard->mPlants)
        {
            if (aPlant->mDead || aPlant->mSandboxHypno || aPlant->NotOnGround() || Targeted(aPlant))
                continue;
            Plant* aTop = theBoard->GetTopPlantAt(aPlant->mPlantCol, aPlant->mRow, PlantPriority::TOPPLANT_EATING_ORDER);
            if (aTop != aPlant)
                continue;
            float dx = aPlant->mX + 40.0f - theX, dy = aPlant->mY + 40.0f - theY;
            float aDist = dx * dx + dy * dy;
            if (aDist < aBestDist)
            {
                aBestDist = aDist;
                aBest = aPlant;
            }
        }
        return aBest;
    }

    void Aim(Balloon& b, Plant* thePlant)
    {
        b.mTarget = thePlant ? static_cast<PlantID>(thePlant->mBoard->mPlants.DataArrayGetID(thePlant)) : PlantID::PLANTID_NULL;
        if (thePlant)
        {
            b.mTargetCol = thePlant->mPlantCol;
            b.mTargetRow = thePlant->mRow;
            b.mToX = thePlant->mX + 40.0f;
            b.mToY = thePlant->mY + 40.0f - HOVER_ABOVE;
        }
        else
        {
            b.mTargetCol = b.mTargetRow = -1;
            b.mPhase = FLOAT_AWAY;
        }
    }

    void Explode(Balloon& b)
    {
        Board* aBoard = b.mBoard;
        LawnApp* aApp = aBoard->mApp;
        aApp->PlayFoley(FoleyType::FOLEY_CHERRYBOMB);
        aApp->AddPvzpParticle(static_cast<int>(b.mX), static_cast<int>(b.mY), static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_POWIE);
        if (b.mTargetCol >= 0)
        {
            // only the top plant goes: a Pumpkin takes the blast for the plant inside it
            if (Plant* aPlant = aBoard->GetTopPlantAt(b.mTargetCol, b.mTargetRow, PlantPriority::TOPPLANT_EATING_ORDER))
            {
                if (ArmorPumpkin_Armored(aPlant))
                    ArmorPumpkin_Heal(aPlant, ARMOR_BLAST_HEAL);   // v5.45: a Jack-in-the-Box is a Jack-in-the-Box
                else
                    aPlant->Die();
            }
        }
    }
}

void JackBalloon_Make(Zombie* theZombie)
{
    if (theZombie == nullptr || theZombie->mZombieType != ZombieType::ZOMBIE_CATAPULT)
        return;
    theZombie->mJackBalloon = 1;
    theZombie->mSummonCounter = JACK_BALLOONS;
}

void JackBalloon_Reset()
{
    gBalloons.clear();
    gPendingFriends.clear();   // v4.30
    gLeafWaits.clear();
}

void JackBalloon_Launch(Zombie* theZombie, Plant* theTarget)
{
    Board* aBoard = theZombie->mBoard;
    if (aBoard == nullptr)
        return;
    Balloon b{};
    b.mBoard = aBoard;
    b.mPhase = BIG_FLY;
    b.mX = b.mFromX = theZombie->mPosX + 60.0f;   // over his cart (a guess)
    b.mY = b.mFromY = theZombie->mPosY - 30.0f;
    float aAimX = theTarget ? theTarget->mX + 40.0f : theZombie->mPosX - 250.0f;
    float aAimY = theTarget ? theTarget->mY : theZombie->mPosY;
    b.mToX = std::max(40.0f, aAimX + 40.0f);   // pops just short of the plant he aimed at
    b.mToY = std::max(20.0f, aAimY - 90.0f);
    b.mTimer = 0;
    b.mTarget = PlantID::PLANTID_NULL;
    b.mTargetCol = b.mTargetRow = -1;
    b.mBobAt = static_cast<float>(aBoard->mMainCounter % 100);
    gBalloons.push_back(b);
    aBoard->mApp->PlayFoley(FoleyType::FOLEY_BALLOONINFLATE);
}

void JackBalloon_BlowAway(Board* theBoard)
{
    for (Balloon& b : gBalloons)
        if (b.mBoard == theBoard && !b.mFriend)   // v4.30: your own balloons stay
        {
            b.mPhase = FLOAT_AWAY;
            b.mTargetCol = b.mTargetRow = -1;
        }
}

void JackBalloon_Update(Board* theBoard)
{
    if (CustomMaps_LawnStill())
        return;   // the Map Editor / a frozen Sandbox: they hang where they are
    std::vector<Balloon> aNew;
    for (auto it = gBalloons.begin(); it != gBalloons.end();)
    {
        Balloon& b = *it;
        if (b.mBoard != theBoard)
        {
            it = gBalloons.erase(it);   // left over from another board
            continue;
        }
        bool aGone = false;
        b.mTimer++;
        if (b.mFriend && b.mPhase != FLOAT_AWAY)
        {
            UpdateFriend(theBoard, b, aGone);   // v4.30: a balloon on your side
            if (aGone)
                it = gBalloons.erase(it);
            else
                ++it;
            continue;
        }
        switch (b.mPhase)
        {
        case BIG_FLY:
        {
            float t = std::min(1.0f, b.mTimer / static_cast<float>(BIG_FLY_TICKS));
            b.mX = b.mFromX + (b.mToX - b.mFromX) * t;
            b.mY = b.mFromY + (b.mToY - b.mFromY) * t - std::sin(t * 3.14159f) * 30.0f;
            if (b.mTimer >= BIG_FLY_TICKS)
            {
                // pops and sends out the little balloons
                theBoard->mApp->PlaySample(Sexy::SOUND_BALLOON_POP);
                for (int i = 0; i < SMALL_PER_BIG; i++)
                {
                    Balloon s = b;
                    s.mPhase = SMALL_FLY;
                    s.mTimer = 0;
                    s.mX += (i - 1) * 16.0f;
                    s.mY += (i == 1 ? -10.0f : 6.0f);
                    s.mBobAt = b.mBobAt + i * 33.0f;
                    aNew.push_back(s);   // added after the loop, so the iterator stays good
                }
                aGone = true;
            }
            break;
        }
        case SMALL_FLY:
        {
            Plant* aPlant = theBoard->mPlants.DataArrayTryToGet(b.mTarget);
            if (aPlant == nullptr || aPlant->mDead)
            {
                Aim(b, PickTarget(theBoard, b.mX, b.mY));
                if (b.mPhase == FLOAT_AWAY)
                    break;
            }
            float dx = b.mToX - b.mX, dy = b.mToY - b.mY;
            float aDist = std::sqrt(dx * dx + dy * dy);
            if (aDist <= SMALL_SPEED)
            {
                b.mX = b.mToX;
                b.mY = b.mToY;
                b.mPhase = SMALL_DROP;
                b.mTimer = 0;
                b.mFromY = b.mY;
            }
            else
            {
                b.mX += dx / aDist * SMALL_SPEED;
                b.mY += dy / aDist * SMALL_SPEED;
            }
            if (b.mTimer > SMALL_GIVE_UP)
                b.mPhase = FLOAT_AWAY;
            break;
        }
        case SMALL_DROP:
        {
            float t = std::min(1.0f, b.mTimer / static_cast<float>(DROP_TICKS));
            b.mY = b.mFromY + HOVER_ABOVE * t * t;   // falls faster and faster
            if (b.mTimer >= DROP_TICKS)
            {
                if (Plant* aLeaf = b.mTargetCol >= 0 ? JackUmbrellaOver(theBoard, b.mTargetCol, b.mTargetRow) : nullptr)
                {
                    // v4.30 (Bubba): a Jack Umbrella Leaf bounces it off, pops it and sends a balloon of its own
                    theBoard->mApp->PlaySample(Sexy::SOUND_BALLOON_POP);
                    JackBalloon_Blocked(aLeaf);
                }
                else
                    Explode(b);
                aGone = true;
            }
            break;
        }
        case FLOAT_AWAY:
            b.mY -= 1.5f;
            b.mX += 0.3f;
            aGone = b.mY < -60.0f;
            break;
        }
        if (aGone)
            it = gBalloons.erase(it);
        else
            ++it;
    }
    // the little balloons go in once nothing points into the list any more
    for (Balloon& s : aNew)
    {
        gBalloons.push_back(s);
        Aim(gBalloons.back(), PickTarget(theBoard, s.mX, s.mY));
    }
    for (Balloon& f : gPendingFriends)   // v4.30
        if (f.mBoard == theBoard)
            gBalloons.push_back(f);
    gPendingFriends.clear();
}

static void DrawOneBalloon(Graphics* g, float theX, float theY, float theScale, int theString, bool theFriend = false)
{
    // the string first, then Bubba's balloon (a red / white / blue circle if the picture can't load)
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    if (theFriend)
    {
        aG.SetColorizeImages(true);   // v4.30: yours are tinted green (a guess at how to tell them apart)
        aG.SetColor(Color(150, 255, 150));
    }
    int aR = static_cast<int>(22.0f * theScale);
    if (!theFriend)
        aG.SetColor(Color(240, 240, 240, 220));
    aG.DrawLine(static_cast<int>(theX), static_cast<int>(theY) + aR, static_cast<int>(theX) + 3, static_cast<int>(theY) + aR + theString);
    if (Image* aImage = ModArt_Get("jack_balloon_ball"))
    {
        int aSize = static_cast<int>(aImage->GetWidth() * theScale);
        aG.DrawImage(aImage, Rect(static_cast<int>(theX) - aSize / 2, static_cast<int>(theY) - aSize / 2, aSize, aSize),
            Rect(0, 0, aImage->GetWidth(), aImage->GetHeight()));
        return;
    }
    aG.SetColor(Color(210, 40, 40));
    aG.FillRect(static_cast<int>(theX) - aR, static_cast<int>(theY) - aR, aR * 2, aR);
    aG.SetColor(Color(70, 110, 220));
    aG.FillRect(static_cast<int>(theX) - aR, static_cast<int>(theY), aR * 2, aR);
}

void JackBalloon_Draw(Board* theBoard, Graphics* g)
{
    for (const Balloon& b : gBalloons)
    {
        if (b.mBoard != theBoard)
            continue;
        float aBob = (b.mPhase == SMALL_DROP) ? 0.0f : std::sin((theBoard->mMainCounter + b.mBobAt) * 0.07f) * 3.0f;
        if (b.mPhase == BIG_FLY)
            DrawOneBalloon(g, b.mX, b.mY + aBob, 1.1f, 22);
        else
            DrawOneBalloon(g, b.mX, b.mY + aBob, 0.6f, 14, b.mFriend);
        if (b.mPhase == SMALL_FLY && b.mTimer > 0 && b.mTargetCol >= 0 && !b.mFriend)
        {
            // a small shadow on the plant it's after, so you can see which one is in danger
            Graphics aG(*g);
            aG.SetColorizeImages(false);
            aG.SetColor(Color(0, 0, 0, 60));
            aG.FillRect(static_cast<int>(b.mToX) - 14, static_cast<int>(b.mToY + HOVER_ABOVE) + 34, 28, 6);
        }
    }
}

bool JackBalloon_DrawZombie(Zombie* theZombie, Graphics* g)
{
    // Bubba's picture (mod-art/jack_balloon.png, cut from his screenshot), drawn like the Lifeguard's
    return DeepSea_DrawPictureZombie(theZombie, g, "jack_balloon", 1.0f);
}

// PvZ 1.5 (v3.90, Bubba): "make him expolde like a jack in the box on spikeweed kill also he sends out a tiny ballon".
// From Plant::DoRowAreaDamage's spike branch, instead of the cart just popping: the Jack-in-the-Box Zombie's blast
// (same radii, sound, particle and shake), then one tiny balloon goes after the nearest plant like the others.
void JackBalloon_SpikeExplode(Zombie* theZombie)
{
    Board* aBoard = theZombie->mBoard;
    if (aBoard == nullptr)
        return;
    LawnApp* aApp = aBoard->mApp;
    int aPosX = theZombie->mX + theZombie->mWidth / 2;
    int aPosY = theZombie->mY + theZombie->mHeight / 2;
    bool aHypno = theZombie->mMindControlled;
    int aRow = theZombie->mRow;
    aApp->PlayFoley(FoleyType::FOLEY_EXPLOSION);
    theZombie->DieNoLoot();
    if (aHypno)
        aBoard->KillAllZombiesInRadius(aRow, aPosX, aPosY, 115, 1, true, 127);
    else
    {
        aBoard->KillAllZombiesInRadius(aRow, aPosX, aPosY, 115, 1, true, 255);
        aBoard->KillAllPlantsInRadius(aPosX, aPosY, 90);
    }
    aApp->AddPvzpParticle(aPosX, aPosY, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 0), ParticleEffect::PARTICLE_JACKEXPLODE);
    aBoard->ShakeBoard(4, -6);

    if (aHypno)
        return;   // a hypnotized one is on your side: no balloon after your plants
    Balloon b{};
    b.mBoard = aBoard;
    b.mPhase = SMALL_FLY;
    b.mX = static_cast<float>(aPosX);
    b.mY = static_cast<float>(aPosY) - 40.0f;
    b.mTimer = 0;
    b.mBobAt = static_cast<float>(aBoard->mMainCounter % 100);
    gBalloons.push_back(b);
    Aim(gBalloons.back(), PickTarget(aBoard, b.mX, b.mY));
}

// ---- v4.30 (Bubba): the Jack in the Box and the Jack Umbrella Leaf --------------------------------------------------
// "when you kill a jack in the ball-on zombie, it gives you a jack in the box, put it on an umbrella leaf and when
// something attacks it (a basketball zombie or a jack in the ball-oon zombie) he removes the attack and sends a ballon
// on his side, works for shots from other zombies."

void JackBalloon_Died(Zombie* theZombie)
{
    if (theZombie == nullptr || !theZombie->mJackBalloon || theZombie->mMindControlled || theZombie->mBoard == nullptr)
        return;
    Coin* aCoin = theZombie->mBoard->AddCoin(static_cast<int>(theZombie->mPosX + 30.0f), static_cast<int>(theZombie->mPosY + 30.0f),
        CoinType::COIN_USABLE_SEED_PACKET, CoinMotion::COIN_MOTION_FROM_PLANT);
    if (aCoin)
        aCoin->mUsableSeedType = SeedType::SEED_JACK_BOX;
}

bool JackBalloon_BoxTarget(const Plant* thePlant)
{
    return thePlant && !thePlant->mDead && thePlant->mSeedType == SeedType::SEED_UMBRELLA && thePlant->mMegaFusion == SeedType::SEED_NONE;
}

void JackBalloon_BoxApply(Plant* thePlant)
{
    if (!JackBalloon_BoxTarget(thePlant))
        return;
    thePlant->mMegaFusion = SeedType::SEED_JACK_UMBRELLA;
    LawnApp* aApp = thePlant->mApp;
    aApp->PlaySample(SOUND_PLANTGROW);
    aApp->AddPvzpParticle(thePlant->mX + 40, thePlant->mY + 40, thePlant->mRenderOrder + 1, ParticleEffect::PARTICLE_POWIE);
}

bool JackBalloon_IsJackUmbrella(const Plant* thePlant)
{
    return IsJackUmbrella(thePlant);
}

void JackBalloon_Blocked(Plant* theLeaf)
{
    if (!IsJackUmbrella(theLeaf))
        return;
    if (theLeaf->mState != PlantState::STATE_UMBRELLA_TRIGGERED && theLeaf->mState != PlantState::STATE_UMBRELLA_REFLECTING)
    {
        theLeaf->mApp->PlayFoley(FoleyType::FOLEY_UMBRELLA);
        theLeaf->DoSpecial();   // the leaf's block animation
    }
    SendFriend(theLeaf);
}

bool JackBalloon_BlockShot(Projectile* theProjectile)
{
    // straight zombie shots (Peashooter Zombies' peas, the Zombotany zombies' peas, spikes and stars, chrono peas):
    // the lobbed ones are bounced in Projectile::UpdateLobMotion like any Umbrella Leaf's
    if (theProjectile->mDead || theProjectile->mProjectileType != ProjectileType::PROJECTILE_ZOMBIE_PEA ||
        theProjectile->mMotionType == ProjectileMotion::MOTION_LOBBED)
        return false;
    Board* aBoard = theProjectile->mBoard;
    int aCol = aBoard->PixelToGridX(static_cast<int>(theProjectile->mPosX) + 20, static_cast<int>(theProjectile->mPosY));
    if (aCol < 0)
        return false;
    Plant* aLeaf = JackUmbrellaOver(aBoard, aCol, theProjectile->mRow);
    if (aLeaf == nullptr)
        return false;
    aBoard->mApp->AddPvzpParticle(theProjectile->mPosX + 20.0f, theProjectile->mPosY + 20.0f,
        Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_TOP, 0, 1), ParticleEffect::PARTICLE_UMBRELLA_REFLECT);
    theProjectile->Die();
    JackBalloon_Blocked(aLeaf);
    return true;
}

void JackBalloon_DrawLeaf(Plant* thePlant, Graphics* g, float theX, float theY)
{
    if (!IsJackUmbrella(thePlant))
        return;
    // a little Jack balloon tied over the leaf (size and spot are guesses)
    float aBob = std::sin((thePlant->mBoard ? thePlant->mBoard->mMainCounter : 0) * 0.07f) * 2.0f;
    DrawOneBalloon(g, theX + 58.0f * thePlant->mStreetScale, theY - 4.0f * thePlant->mStreetScale + aBob, 0.4f * thePlant->mStreetScale,
        static_cast<int>(10 * thePlant->mStreetScale), true);
}
