// PvZ 1.5 (v5.24): see TitanChomper.h
#include "TitanChomper.h"
#include "ArmorTitans.h"
#include "Board.h"
#include "Cheats.h"
#include "Football.h"
#include "Forest.h"
#include "GatlingTurret.h"
#include "Gladiantuar.h"
#include "KernelTitans.h"
#include "JuggerNut.h"
#include "MelonCannon.h"
#include "CabbageCannon.h"
#include "ModArt.h"
#include "NutTitans.h"
#include "Plant.h"
#include "Primal.h"
#include "SandboxTiles.h"
#include "Scarecrow.h"
#include "ShroomTitans.h"
#include "TankMaw.h"
#include "TitanRigDraw.h"
#include "Zombie.h"
#include "../ConstEnums.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "System/PlayerInfo.h"
#include "graphics/Graphics.h"
#include "graphics/Image.h"
#include "misc/SexyMatrix.h"
#include <algorithm>
#include <cmath>
#include <vector>

using namespace Sexy;

namespace
{
    constexpr int   CLOSE_TICKS = 40;          // his mouth stays shut after a miss
    constexpr int   SNAP_TICKS = 6;            // how long his mouth takes to snap shut
    constexpr int   FOOD_ZOMBIES = 5;          // Plant Food (Claude's pick)
    constexpr int   ZILLA_HEAL = 4000;         // v5.41 (Bubba: "Make chompzilla heal with each bite"): an eighth of his health (Claude's pick)
    constexpr int   HEAL_SHOW_TICKS = 80;
    constexpr float HINGE_X = 66.7f, HINGE_Y = 70.5f;   // where the jaw turns, in the pictures (gen_titan_chomper.py prints it)
    constexpr float JAW_WIDE = -9.0f, JAW_SHUT = 26.0f;  // degrees; 0 is how Bubba drew it
    constexpr float ANGLER_HINGE_X = 82.63f, ANGLER_HINGE_Y = 89.45f;   // v5.40 (gen_shroom_titans.py)

    // v5.25: a Tank Maw's first weapon is his gun (v5.40: and the Angler-shroom's; v5.83: and the Cabbage Maw's)
    PlantWeapon Mouth(const Plant* thePlant)
    {
        return TankMaw_KeepsHeads(thePlant) || CabbageMaw_Is(thePlant) || KernelMaw_Is(thePlant) ? PlantWeapon::WEAPON_SECONDARY : PlantWeapon::WEAPON_PRIMARY;
    }

    // what a Chomper could bite, whichever tile it's on
    bool CanBite(Plant* thePlant, Zombie* z)
    {
        return !z->mDead && z->mHasHead && !z->IsTangleKelpTarget() && z->EffectedByDamage(thePlant->GetDamageRangeFlags(Mouth(thePlant))) &&
            !Scarecrow_IsCrow(z);
    }

    // jumping over him right now, so he bites air (like a Chomper)
    bool Jumping(Zombie* z)
    {
        return !z->IsImmobilizied() && (z->IsBouncingPogo() || z->mZombiePhase == ZombiePhase::PHASE_POLEVAULTER_IN_VAULT || z->mZombiePhase == ZombiePhase::PHASE_POLEVAULTER_PRE_VAULT);
    }

    bool TooBig(Zombie* z)
    {
        return z->mZombieType == ZombieType::ZOMBIE_BOSS || z->mSkyDragon || FootballMech_IsMech(z) || z->mGladiantuar == GLAD_BOSS || z->mPoseidon >= 3 || z->mTestZombie;
    }

    Zombie* FindLock(Plant* thePlant)
    {
        Rect aReach = thePlant->GetPlantAttackRect(Mouth(thePlant));
        Zombie* aBest = nullptr;
        for (Zombie* z : thePlant->mBoard->mZombies)
        {
            if ((z->mRow != thePlant->mRow && !z->CoversRow(thePlant->mRow)) || !CanBite(thePlant, z) || Jumping(z) ||
                SandboxTiles_ZombieHidden(z) || Forest_ZombieHidden(thePlant, z))
                continue;
            if (GetRectOverlap(aReach, z->GetZombieRect()) < (z->mIsEating ? -60 : 0))
                continue;
            if (aBest == nullptr || (TooBig(aBest) && !TooBig(z)) || (TooBig(aBest) == TooBig(z) && z->GetZombieRect().mX < aBest->GetZombieRect().mX))
                aBest = z;
        }
        return aBest;
    }

    bool InReach(Plant* thePlant, Zombie* z)
    {
        Rect aRect = z->GetZombieRect();
        float aMouth = thePlant->mX + (thePlant->mSandboxBackward ? 10.0f : 150.0f);
        float aX = (aRect.mX + aRect.mWidth / 2.0f - aMouth) / 80.0f;
        float aY = static_cast<float>(z->mRow - thePlant->mRow);
        return aX * aX + aY * aY <= TITAN_CHOMPER_REACH * TITAN_CHOMPER_REACH;
    }

    // everything a zombie has to be shot through, whole (so a Buckethead counts the same with a dented bucket)
    double Toughness(Zombie* z)
    {
        double aSum = std::max(z->mBodyHealth, z->mBodyMaxHealth);
        if (z->mHelmHealth > 0)
            aSum += std::max(z->mHelmHealth, z->mHelmMaxHealth);
        if (z->mShieldHealth > 0)
            aSum += std::max(z->mShieldHealth, z->mShieldMaxHealth);
        return aSum;
    }

    PlantID gHealed = PlantID::PLANTID_NULL;   // who healed last, and when, for the green pluses
    int gHealedAt = 0;

    void Heal(Plant* thePlant)
    {
        if (!Chompizilla_Is(thePlant))
            return;
        JuggerNut_Settle(thePlant);
        if (thePlant->mPlantHealth >= thePlant->mPlantMaxHealth)   // his Plant Food's extra health stays
            return;
        thePlant->mPlantHealth = std::min(thePlant->mPlantHealth + ZILLA_HEAL, thePlant->mPlantMaxHealth);
        JuggerNut_SyncHealth(thePlant);
        gHealed = static_cast<PlantID>(thePlant->mBoard->mPlants.DataArrayGetID(thePlant));
        gHealedAt = thePlant->mBoard->mMainCounter;
    }

    void DrawHeal(Plant* thePlant, Graphics* g, float theX, float theY)
    {
        if (thePlant->mBoard == nullptr || !thePlant->mIsOnBoard || gHealed != static_cast<PlantID>(thePlant->mBoard->mPlants.DataArrayGetID(thePlant)))
            return;
        int aTick = thePlant->mBoard->mMainCounter - gHealedAt;
        if (aTick < 0 || aTick >= HEAL_SHOW_TICKS)
            return;
        Graphics aG(*g);
        static const int kSpots[][3] = { {24, 40, 0}, {62, 22, 12}, {98, 44, 5}, {130, 28, 18} };   // x, y, starts at
        for (const auto& s : kSpots)
        {
            int aT = aTick - s[2];
            if (aT < 0 || aT >= 60)
                continue;
            int anAlpha = std::min(255, (60 - aT) * 9);
            int aX = static_cast<int>(theX) + s[0], aY = static_cast<int>(theY) + s[1] - aT * 2 / 3;
            for (int aRim : { 2, 0 })
            {
                aG.SetColor(aRim ? Color(10, 70, 20, anAlpha) : Color(110, 255, 110, anAlpha));
                aG.FillRect(aX - 2 - aRim, aY - 7 - aRim, 5 + 2 * aRim, 15 + 2 * aRim);
                aG.FillRect(aX - 7 - aRim, aY - 2 - aRim, 15 + 2 * aRim, 5 + 2 * aRim);
            }
        }
    }

    double Swallow(Plant* thePlant, Zombie* z)
    {
        if (TooBig(z))
        {
            z->TakeDamage(TITAN_CHOMPER_BOSS_BITE, 0U);
            return TITAN_CHOMPER_BOSS_BITE;
        }
        double aToughness = Toughness(z);
        if (TankMaw_KeepsHeads(thePlant))
            TankMaw_KeepHead(thePlant, z);   // v5.25
        KernelMaw_Ate(thePlant, z);          // v5.94
        Rect aRect = z->GetZombieRect();
        thePlant->mApp->AddPvzpParticle(aRect.mX + aRect.mWidth / 2.0f, aRect.mY + aRect.mHeight / 2.0f, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_PRESENT_PICKUP);
        z->DieWithLoot();
        return aToughness;
    }

    void Bite(Plant* thePlant)
    {
        Board* aBoard = thePlant->mBoard;
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_BIGCHOMP);
        Zombie* aLocked = aBoard->ZombieTryToGet(thePlant->mTargetZombieID);
        thePlant->mTargetZombieID = ZombieID::ZOMBIEID_NULL;

        std::vector<ZombieID> aBitten;   // ids: swallowing one can take others along (a Dancer's, a bobsled's)
        for (Zombie* z : aBoard->mZombies)
            if (CanBite(thePlant, z) && !Jumping(z) && (z == aLocked || InReach(thePlant, z)))
                aBitten.push_back(aBoard->ZombieGetID(z));
        double aToughness = 0.0;
        for (ZombieID anId : aBitten)
            if (Zombie* z = aBoard->ZombieTryToGet(anId); z && !z->mDead)
                aToughness += Swallow(thePlant, z);

        if (aBitten.empty())
            if (Plant* anEnemy = Cheats_ChomperEnemyPlant(thePlant))   // the other side's plants, like a Chomper
            {
                if (anEnemy->mSeedType == SeedType::SEED_HYPNOSHROOM)
                {
                    thePlant->mSandboxHypno = !thePlant->mSandboxHypno;
                    thePlant->mSandboxBackward = !thePlant->mSandboxBackward;
                    thePlant->mApp->PlaySample(SOUND_MINDCONTROLLED);
                }
                aToughness = std::max(anEnemy->mPlantMaxHealth, 1);
                anEnemy->Die();
            }

        if (aToughness > 0.0)
        {
            Heal(thePlant);
            KernelMaw_Chomped(thePlant);   // v5.94
        }
        thePlant->mState = aToughness > 0.0 ? PlantState::STATE_CHOMPER_DIGESTING : PlantState::STATE_CHOMPER_BITING_MISSED;
        thePlant->mStateCountdown = aToughness > 0.0 ? static_cast<int>(TitanChomper_DigestTicks(aToughness) * (TankMaw_KeepsHeads(thePlant) ? TANK_CHEW : 1.0)) : CLOSE_TICKS;
        thePlant->mLaunchCounter = SNAP_TICKS;
    }

    float JawAngle(const Plant* thePlant, int theCounter)
    {
        float aLeft = static_cast<float>(thePlant->mStateCountdown);
        switch (thePlant->mBoard ? thePlant->mState : PlantState::STATE_READY)
        {
        case PlantState::STATE_CHOMPER_BITING:   // opens wider and wider, shaking a little at the end
        {
            float aT = std::min(1.0f, (TITAN_CHOMPER_WINDUP - aLeft) / 40.0f);
            return JAW_WIDE * aT + (aLeft < 40.0f ? (theCounter % 4 < 2 ? 0.8f : -0.8f) : 0.0f);
        }
        case PlantState::STATE_CHOMPER_DIGESTING:
        {
            if (thePlant->mLaunchCounter > 0)
                return JAW_WIDE + (JAW_SHUT - JAW_WIDE) * (SNAP_TICKS - thePlant->mLaunchCounter) / SNAP_TICKS;
            float aChew = JAW_SHUT - 5.0f + 5.0f * std::cos(theCounter * 0.13f);
            return aLeft < 40.0f ? aChew * aLeft / 40.0f : aChew;
        }
        case PlantState::STATE_CHOMPER_BITING_MISSED:
            return JAW_SHUT * std::min(1.0f, aLeft / 20.0f);
        default:
            return 1.5f + 1.5f * std::sin(theCounter * 0.045f);
        }
    }
}

bool TitanChomper_Is(const Plant* thePlant)
{
    return Primal_Is(thePlant, SeedType::SEED_TITAN_CHOMPER);
}

bool TitanChomper_Bites(const Plant* thePlant)
{
    return TitanChomper_Is(thePlant) || TankMaw_Is(thePlant) || Chompizilla_Is(thePlant) || AnglerShroom_Is(thePlant) || Chompomelon_Is(thePlant) || ChompOLantern_Is(thePlant) || CabbageMaw_Is(thePlant) || KernelMaw_Is(thePlant);
}

int TitanChomper_DigestTicks(double theToughness)
{
    return static_cast<int>(std::lround(100.0 * (8.0 + 3.0 * std::log(std::max(theToughness, 1.0)))));   // Bubba's formula
}

void TitanChomper_Setup(Plant* thePlant)
{
    thePlant->mPlantHealth = TITAN_HEALTH;
    thePlant->mPlantMaxHealth = TITAN_HEALTH;
    thePlant->mState = PlantState::STATE_READY;
    thePlant->mStateCountdown = 0;
    thePlant->mLaunchCounter = 0;
    thePlant->mTargetZombieID = ZombieID::ZOMBIEID_NULL;
}

bool TitanChomper_ZombieClose(Plant* thePlant)
{
    return FindLock(thePlant) != nullptr;
}

bool TitanChomper_Lock(Plant* thePlant)
{
    Zombie* aZombie = FindLock(thePlant);
    if (aZombie == nullptr && Cheats_ChomperEnemyPlant(thePlant) == nullptr)
        return false;
    thePlant->mTargetZombieID = aZombie ? thePlant->mBoard->ZombieGetID(aZombie) : ZombieID::ZOMBIEID_NULL;
    thePlant->mState = PlantState::STATE_CHOMPER_BITING;
    thePlant->mStateCountdown = TITAN_CHOMPER_WINDUP;
    return true;
}

void TitanChomper_Update(Plant* thePlant)
{
    if (thePlant->mLaunchCounter > 0)
        thePlant->mLaunchCounter--;
    if (thePlant->mState == PlantState::STATE_READY)
    {
        if (!MelonCannon_Busy(thePlant))   // v5.42 (Bubba): a Chompomelon can't eat while he reloads
            TitanChomper_Lock(thePlant);
        return;
    }
    if (thePlant->mStateCountdown > 0)
        return;
    if (thePlant->mState == PlantState::STATE_CHOMPER_BITING)
        Bite(thePlant);
    else
        thePlant->mState = PlantState::STATE_READY;
}

// Plant Food (Claude's pick): swallows the 5 closest zombies on the lawn and has nothing to digest
void TitanChomper_PlantFood(Plant* thePlant)
{
    Board* aBoard = thePlant->mBoard;
    std::vector<std::pair<float, ZombieID>> aClosest;
    for (Zombie* z : aBoard->mZombies)
        if (CanBite(thePlant, z))
        {
            Rect aRect = z->GetZombieRect();
            float aX = aRect.mX + aRect.mWidth / 2.0f, aY = aRect.mY + aRect.mHeight / 2.0f;
            if (aX < LawnRight())
                aClosest.push_back({ Distance2D(thePlant->mX + 80.0f, thePlant->mY + 40.0f, aX, aY), aBoard->ZombieGetID(z) });
        }
    std::sort(aClosest.begin(), aClosest.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    if (aClosest.size() > FOOD_ZOMBIES)
        aClosest.resize(FOOD_ZOMBIES);
    for (const auto& [aDistance, anId] : aClosest)
        if (Zombie* z = aBoard->ZombieTryToGet(anId); z && !z->mDead)
            Swallow(thePlant, z);
    thePlant->mApp->PlayFoley(FoleyType::FOLEY_BIGCHOMP);
    thePlant->mTargetZombieID = ZombieID::ZOMBIEID_NULL;
    thePlant->mState = PlantState::STATE_CHOMPER_BITING_MISSED;   // his mouth snaps shut, and he's ready again
    thePlant->mStateCountdown = CLOSE_TICKS;
}

float TitanChomper_Jaw(const Plant* thePlant)
{
    return JawAngle(thePlant, (thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41);
}

bool TitanChomper_Draw(Plant* thePlant, Graphics* g, float theX, float theY)
{
    // v5.25: a Tank Maw is the same drawing in green (gen_tank_maw.py), with the turret's barrels in his mouth while he shoots
    bool aTank = TankMaw_Is(thePlant);
    bool aGunOut = aTank && (thePlant->mBoard == nullptr || thePlant->mState == PlantState::STATE_READY);
    bool aZilla = Chompizilla_Is(thePlant);   // v5.38: the same mouth in a Jugger-nut's shell (gen_nut_titans.py)
    static const char* const kZilla[] = { "chompizilla_1", "chompizilla_2", "chompizilla_3" };
    bool aMelon = Chompomelon_Is(thePlant);   // v5.42: the same mouth with the Melon Cannon's barrels behind it (gen_melon_cannon.py)
    bool aCabbage = CabbageMaw_Is(thePlant);   // v5.83: and with the Cabbage Cannon's (gen_cabbage_cannon.py)
    bool aKernel = KernelMaw_Is(thePlant);   // v5.94: and with cobs of corn (gen_kernel_titans.py)
    bool anAngler = AnglerShroom_Is(thePlant);   // v5.40: and in a Brood-shroom (gen_shroom_titans.py), with his cap and light on the jaw
    Image* aBody = ModArt_Get(aKernel ? "kernel_maw_body" : aCabbage ? "cabbage_maw_body" : aMelon ? "chompomelon_body" : anAngler ? "angler_shroom_body" : aZilla ? kZilla[JuggerNut_Stage(thePlant->mPlantHealth, thePlant->mPlantMaxHealth) - 1] : aGunOut ? "tank_maw_idle" : aTank ? "tank_maw_body" : "titan_chomper_body");
    Image* aJaw = ModArt_Get(aKernel ? "kernel_maw_jaw" : aCabbage ? "cabbage_maw_jaw" : aMelon ? "chompomelon_jaw" : anAngler ? "angler_shroom_jaw" : aZilla ? "chompizilla_jaw" : aTank ? "tank_maw_jaw" : "titan_chomper_jaw");
    Image* aLip = ModArt_Get(aKernel ? "kernel_maw_lip" : aCabbage ? "cabbage_maw_lip" : aMelon ? "chompomelon_lip" : anAngler ? "angler_shroom_lip" : aZilla ? "chompizilla_lip" : aGunOut ? "tank_maw_idle_lip" : aTank ? "tank_maw_lip" : "titan_chomper_lip");
    Image* aGun = aTank ? ModArt_Get("tank_maw_gun") : nullptr;
    Image* aBarrels = aKernel ? ModArt_Get("kernel_maw_gun") : aCabbage ? ModArt_Get("cabbage_maw_gun") : aMelon ? ModArt_Get("chompomelon_gun") : nullptr;
    float aBarrelsDown = aCabbage || aKernel ? CabbageCannon_Kick(thePlant) : aMelon && thePlant->mBoard && thePlant->mMelonLeft > 0 ? 2.0f + thePlant->mBoard->mMainCounter % MELON_GAP : 0.0f;
    int aBarrelsShade = aMelon && thePlant->mBoard && thePlant->mMelonLeft == 0 && thePlant->mMelonLoad > 0 ? 5 : 8;   // dark while he reloads
    if (aBody == nullptr || aJaw == nullptr || aLip == nullptr)
        return false;

    int aCounter = (thePlant->mBoard ? thePlant->mBoard->mMainCounter : thePlant->mApp->mAppCounter) + thePlant->mPlantCol * 23 + thePlant->mRow * 41;
    float aSide = thePlant->mSandboxBackward ? -1.0f : 1.0f;
    float aHalfW = aBody->GetWidth() / 2.0f, aHalfH = aBody->GetHeight() / 2.0f;
    float aAngle = JawAngle(thePlant, aCounter) * (aGunOut ? 0.4f : 1.0f);
    if (anAngler && thePlant->mBoard && thePlant->mState == PlantState::STATE_READY && thePlant->mTurretShots > 0)
        aAngle = JAW_WIDE * 0.6f * thePlant->mLaunchCounter / ANGLER_SPORE_GAP;   // his mouth opens for each spore
    float aGunBack = 0.0f;   // px the barrels are pulled back: a kick for each shot, and all the way in before he bites
    int aGunAlpha = 255;
    if (aGunOut)
        aGunBack = thePlant->mBoard && thePlant->mTurretShots > 0 && thePlant->mLaunchCounter > TURRET_WAIT_RAPID - 6 && thePlant->mLaunchCounter % TURRET_WAIT_RAPID > TURRET_WAIT_RAPID - 6 ? 2.0f : 0.0f;
    else if (aTank)
    {
        int aLeft = thePlant->mStateCountdown;
        float aOut = thePlant->mState == PlantState::STATE_CHOMPER_BITING ? (aLeft - TITAN_CHOMPER_WINDUP + 25) / 25.0f : (15 - aLeft) / 15.0f;
        aOut = std::clamp(aOut, 0.0f, 1.0f);
        aGunBack = 22.0f * (1.0f - aOut);
        aGunAlpha = static_cast<int>(255.0f * aOut);
    }
    float aCX = theX + 80.0f, aCY = theY + 88.0f - aHalfH;
    if (thePlant->mBoard && thePlant->mState == PlantState::STATE_CHOMPER_BITING)
        aCX -= aSide * 5.0f * std::min(1.0f, (TITAN_CHOMPER_WINDUP - thePlant->mStateCountdown) / 40.0f);   // leans back...
    else if (thePlant->mBoard && thePlant->mState != PlantState::STATE_READY && thePlant->mLaunchCounter > 0)
        aCX += aSide * 2.0f * thePlant->mLaunchCounter;                                                    // ...and lunges

    // v5.41: the Maw himself moves piece by piece (the Tank Maw and Chompizilla have their own pictures)
    if ((TitanChomper_Is(thePlant) || thePlant->mOgSkin) && TitanRig_DrawMaw(thePlant, g, theX, theY, aAngle, aSide * (aCX - theX - 80.0f)))
        return true;

    // the jaw picture's middle, turned around the hinge
    float aRad = aSide * aAngle * static_cast<float>(PI) / 180.0f;
    float aDX = aSide * (aHalfW - (anAngler ? ANGLER_HINGE_X : HINGE_X)), aDY = aHalfH - (anAngler ? ANGLER_HINGE_Y : HINGE_Y);
    float aJawX = aCX - aDX + aDX * std::cos(aRad) - aDY * std::sin(aRad);
    float aJawY = aCY - aDY + aDX * std::sin(aRad) + aDY * std::cos(aRad);

    auto aDraw = [&](const Color& theColor, int theMode)
    {
        auto aPart = [&](Image* theImage, float theCX, float theCY, float theRad, const Color& theColor)
        {
            SexyTransform2D aMatrix;
            PvzpScaleRotateTransformMatrix(aMatrix, g->mTransX + theCX, g->mTransY + theCY, theRad, aSide, 1.0f);
            PvzpBltMatrix(g, theImage, aMatrix, g->mClipRect, theColor, theMode, Rect(0, 0, theImage->mWidth, theImage->mHeight));
        };
        aPart(aBody, aCX, aCY, 0.0f, theColor);
        if (aBarrels)
            aPart(aBarrels, aCX, aCY + aBarrelsDown, 0.0f, Color(theColor.mRed * aBarrelsShade / 8, theColor.mGreen * aBarrelsShade / 8, theColor.mBlue * aBarrelsShade / 8, theColor.mAlpha));
        aPart(aJaw, aJawX, aJawY, -aRad, theColor);   // (that matrix turns the other way)
        if (aGun && aGunAlpha > 0)
            aPart(aGun, aCX - aSide * aGunBack, aCY, 0.0f, Color(theColor.mRed, theColor.mGreen, theColor.mBlue, theColor.mAlpha * aGunAlpha / 255));
        aPart(aLip, aCX, aCY, 0.0f, theColor);
    };
    aDraw(thePlant->mIsAsleep ? Color(150, 150, 170) : thePlant->mSandboxHypno ? Color(235, 120, 255) :
        aZilla && thePlant->mPlantHealth > thePlant->mPlantMaxHealth ? Color(175, 195, 235) : Color::White, Graphics::DRAWMODE_NORMAL);
    int aFlash = thePlant->mHighlighted ? 196 : std::clamp(thePlant->mEatenFlashCountdown * 3, 0, 255);
    if (aFlash > 0)
        aDraw(Color(255, 255, 255, aFlash), Graphics::DRAWMODE_ADDITIVE);
    if (aZilla)
        DrawHeal(thePlant, g, theX, theY);
    return true;
}
