// PvZ 1.5 (v4.92): the Thunderstrike mini-game. See Thunderstrike.h. The rules are Bubba's, the numbers are Claude's picks.
#include "Thunderstrike.h"
#include "ArmorTitans.h"   // PvZ 1.5 (v5.67)
#include "ArmorPumpkin.h"   // PvZ 1.5 (v5.45)
#include "Board.h"
#include "Coin.h"
#include "Cheats.h"
#include "CopperReed.h"
#include "ElectricCurrant.h"
#include "CustomMaps.h"
#include "LightningReed.h"
#include "Plant.h"
#include "Primal.h"
#include "Zombie.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "graphics/Font.h"
#include "graphics/Graphics.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <format>
#include <utility>
#include <vector>

using namespace Sexy;

namespace
{
    constexpr int BOLT_DAMAGE = 1500;        // a Wall-nut has 4000: two bolts leave him standing, the third doesn't
    constexpr int START_SUN = 300;
    constexpr int WARN_TICKS = 120;          // the tile crackles before the bolt comes
    constexpr int CLICK_WARN_TICKS = 40;     // v5.02: one you placed yourself in Sandbox
    constexpr int FLICKER_TICKS = 24;        // how long the bolt flashes
    constexpr int POWERED_TICKS = 150;       // the word over a Lightning Reed
    constexpr int MESSAGE_WAIT = 350;        // after the game's own huge wave messages
    constexpr int MAX_TARGETS = 3;
    constexpr int NO_WAVES_STEP = 1, NO_WAVES_TARGETS = 2;   // v5.02: Sandbox and I, Zombie maps
    constexpr int SANDBOX_FIRST = 300;       // after you turn the weather on
    constexpr int DRY_WEIGHT = 4, WET_WEIGHT = 5;            // v5.02 (Bubba's easter egg): water is hit 25% more often
    constexpr int MAX_HELD = 3;              // v5.02: how many bolts a powered Lightning Reed can keep
    constexpr int SEND_WAIT = 50;            // between two bolts sent on
    constexpr float BALL_X = 38.0f, BALL_Y = -2.0f;   // the ball on his antenna
    // Between strikes, for waves 1-5, 6-10, 11-15, 16-19 and the final wave
    constexpr int kEvery[] = { 2400, 2000, 1650, 1350, 1100 };

    struct Strike { int mCol, mRow, mTicks; };          // mTicks > 0: still coming; then down to -FLICKER_TICKS: the flash
    struct Word { float mX, mY; int mTicks; const char* mText; };
    struct Sent { float mX1, mY1, mX2, mY2; int mTicks; };   // v5.02: a bolt from a Lightning Reed to a zombie, still flashing
    std::vector<Strike> gStrikes;
    std::vector<Word> gWords;
    std::vector<Sent> gSent;
    int gSendWait = 0;
    int gWait = 0;
    int gStep = 0;                           // how many times the storm got stronger
    int gMessageWait = 0;
    bool gToldThem = false;

    int Waves(Board* theBoard) { return theBoard->mCurrentWave; }   // how many have come
    bool StormIsOn() { return Cheats_SandboxWeather() == WEATHER_LIGHTNING; }   // the mini-game, or that weather
    bool NoWaves(Board* theBoard) { return Cheats_IsSandbox() || theBoard->mApp->IsIZombieLevel(); }   // the storm stays the same all along
    int Step(Board* theBoard) { return NoWaves(theBoard) ? NO_WAVES_STEP : std::clamp(Waves(theBoard) / 5, 0, static_cast<int>(std::size(kEvery)) - 1); }

    int MaxTargets(Board* theBoard)
    {
        if (NoWaves(theBoard))
            return NO_WAVES_TARGETS;
        int aFlags = 0;
        for (int w = 0; w < Waves(theBoard); w++)
            aFlags += theBoard->IsFlagWave(w) ? 1 : 0;
        return std::min(1 + aFlags, MAX_TARGETS);
    }

    bool CanBeHit(Plant* thePlant)
    {
        return !thePlant->mDead && !thePlant->NotOnGround() && !Plant::IsFlying(thePlant->mSeedType) &&
            thePlant->mDoSpecialCountdown <= 0;   // a Cherry Bomb that is already going off
    }

    // v5.02: a water tile of any kind, or a Water Pot. Bubba's secret: the game never says so
    bool IsWet(Board* theBoard, int theCol, int theRow)
    {
        if (theBoard->IsPoolSquare(theCol, theRow))
            return true;
        for (Plant* aPlant : theBoard->mPlants)
            if (!aPlant->mDead && aPlant->mPlantCol == theCol && aPlant->mRow == theRow && Primal_Is(aPlant, SeedType::SEED_WATER_POT))
                return true;
        return false;
    }

    void PickTargets(Board* theBoard)
    {
        std::vector<std::pair<int, int>> aTiles;
        for (Plant* aPlant : theBoard->mPlants)
        {
            std::pair<int, int> aTile(aPlant->mPlantCol, aPlant->mRow);
            if (CanBeHit(aPlant) && std::find(aTiles.begin(), aTiles.end(), aTile) == aTiles.end())
                aTiles.push_back(aTile);
        }
        // v5.11 (Bubba): with a Copper Reed on the lawn, all of it goes to him
        std::vector<std::pair<int, int>> aCopper;
        for (Plant* aPlant : theBoard->mPlants)
            if (CanBeHit(aPlant) && CopperReed_Is(aPlant))
                aCopper.emplace_back(aPlant->mPlantCol, aPlant->mRow);
        if (!aCopper.empty())
            aTiles = aCopper;
        for (int aCount = 1 + Rand(MaxTargets(theBoard)); aCount > 0 && !aTiles.empty(); aCount--)
        {
            std::vector<int> aWeights;
            int aTotal = 0;
            for (const auto& [aCol, aRow] : aTiles)
                aTotal += aWeights.emplace_back(IsWet(theBoard, aCol, aRow) ? WET_WEIGHT : DRY_WEIGHT);
            int aPick = 0;
            for (int aRoll = Rand(aTotal); aRoll >= aWeights[aPick]; aPick++)
                aRoll -= aWeights[aPick];
            gStrikes.push_back({ aTiles[aPick].first, aTiles[aPick].second, WARN_TICKS });
            aTiles.erase(aTiles.begin() + aPick);
        }
    }

    void AddBolts(Board* theBoard, const Strike& theStrike)
    {
        float aX = theBoard->GridToPixelX(theStrike.mCol, theStrike.mRow) + 40.0f;
        float aY = theBoard->GridToPixelY(theStrike.mCol, theStrike.mRow) + 60.0f;
        float aTop = aX + 30.0f - Rand(60);
        for (int i = -1; i <= 1; i++)   // three together make a thick one
            LightningReed_AddBolt(aTop + i * 5.0f, -10.0f, aX + i * 3.0f, aY, BOLT_BLUE);
    }

    // v4.95 (Bubba): a Kernel-pult goes off like a Cob Cannon's cob, for the looks only
    void Popcorn(Board* theBoard, Plant* thePlant)
    {
        LawnApp* aApp = theBoard->mApp;
        float aX = thePlant->mX + 40.0f, aY = thePlant->mY + 40.0f;
        aApp->AddPvzpParticle(aX, aY, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_GROUND, thePlant->mRow, 2), ParticleEffect::PARTICLE_BLASTMARK);
        aApp->AddPvzpParticle(aX, aY, Board::MakeRenderOrder(RenderLayer::RENDER_LAYER_PARTICLE, thePlant->mRow, 0), ParticleEffect::PARTICLE_POPCORNSPLASH);
        aApp->PlaySample(SOUND_DOOMSHROOM);
        theBoard->ShakeBoard(3, -4);
    }

    // v5.02: the zombie a powered Lightning Reed sends his lightning to: the one closest to the house, bushes or not
    Zombie* SendTarget(Board* theBoard)
    {
        Zombie* aBest = nullptr;
        for (Zombie* aZombie : theBoard->mZombies)
        {
            if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mMindControlled || !aZombie->EffectedByDamage(127U))
                continue;
            Rect aRect = aZombie->GetZombieRect();
            if (aRect.mX + aRect.mWidth / 2 < LawnRight() - 10 && (aBest == nullptr || aZombie->mPosX < aBest->mPosX))
                aBest = aZombie;
        }
        return aBest;
    }

    void UpdateHeldBolts(Board* theBoard)
    {
        for (Sent& aSent : gSent)
            if (--aSent.mTicks % 8 == 0)
                for (int i = -1; i <= 1; i++)
                    LightningReed_AddBolt(aSent.mX1 + i * 2.0f, aSent.mY1, aSent.mX2 + i * 4.0f, aSent.mY2, BOLT_BLUE);
        std::erase_if(gSent, [](const Sent& s) { return s.mTicks <= 0; });

        if (gSendWait > 0)
        {
            gSendWait--;
            return;
        }
        for (Plant* aReed : theBoard->mPlants)
        {
            if (aReed->mDead || aReed->mHeldBolts <= 0 || aReed->NotOnGround())
                continue;
            Zombie* aZombie = SendTarget(theBoard);
            if (aZombie == nullptr)
                return;   // he keeps it
            aReed->mHeldBolts--;
            aReed->mEatenFlashCountdown = std::max(aReed->mEatenFlashCountdown, 25);
            gSendWait = SEND_WAIT;
            Rect aRect = aZombie->GetZombieRect();
            gSent.push_back({ aReed->mX + BALL_X, aReed->mY + BALL_Y, aRect.mX + aRect.mWidth / 2.0f, aRect.mY + aRect.mHeight / 2.0f, FLICKER_TICKS + 1 });
            theBoard->mApp->PlayFoley(FoleyType::FOLEY_THUNDER);
            theBoard->ShakeBoard(2, 3);
            aZombie->TakeDamage(BOLT_DAMAGE, 1U << DAMAGE_BYPASSES_SHIELD);
            return;   // one at a time
        }
    }

    // v5.04 (Bubba): a Zaptail clones himself on his tile; when no more fit there, his seed packet pops out instead
    void CloneZaptail(Board* theBoard, Plant* theZaptail)
    {
        int aCol = theZaptail->mPlantCol, aRow = theZaptail->mRow;
        theZaptail->mEatenFlashCountdown = std::max(theZaptail->mEatenFlashCountdown, 25);
        if (Zaptail_StackTarget(theBoard, aCol, aRow, SeedType::SEED_ZAPTAIL) == theZaptail)
        {
            Zaptail_Join(theZaptail, 1);
            theBoard->DoPlantingEffects(aCol, aRow, theZaptail);
            gWords.push_back({ theZaptail->mX + 40.0f, theZaptail->mY - 14.0f, POWERED_TICKS, "CLONED!" });
            return;
        }
        if (theBoard->mApp->IsIZombieLevel())
            return;   // you are the zombies there
        if (Coin* aCoin = theBoard->AddCoin(theZaptail->mX + 20, theZaptail->mY, CoinType::COIN_USABLE_SEED_PACKET, CoinMotion::COIN_MOTION_FROM_PLANT))
            aCoin->mUsableSeedType = SeedType::SEED_ZAPTAIL;
    }

    void Hit(Board* theBoard, const Strike& theStrike)
    {
        std::vector<Plant*> aPlants;
        Plant* aReed = nullptr;
        Plant* aZaptail = nullptr;
        Plant* aPumpkin = nullptr;
        Plant* aCopper = nullptr;
        Plant* aElectric = nullptr;   // v5.60: any electric plant
        for (Plant* aPlant : theBoard->mPlants)
        {
            if (!CanBeHit(aPlant) || (aPlant->mPlantCol != theStrike.mCol && !ArmorPumpkin_Covers(aPlant, theStrike.mCol, theStrike.mRow)) || aPlant->mRow != theStrike.mRow)
                continue;
            aPlants.push_back(aPlant);
            if (LightningReed_Is(aPlant))
                aReed = aPlant;
            if (CopperReed_Is(aPlant))
                aCopper = aPlant;
            if (Zaptail_Is(aPlant))
                aZaptail = aPlant;
            if (Electric_Is(aPlant))
                aElectric = aPlant;
            if (aPlant->mSeedType == SeedType::SEED_PUMPKINSHELL || ArmorTitans_Holds(aPlant))   // (v5.67)
                aPumpkin = aPlant;
        }
        if (aCopper != nullptr)
        {
            // v5.11: it doesn't hurt him or his Pumpkin; the electric plants next to him stay powered up like ones that were hit
            for (Plant* aPlant : theBoard->mPlants)
                if (!aPlant->mDead && Electric_Is(aPlant) && (!aPlant->mPowered || aPlant->mPowerTicks > 0) &&
                    std::abs(aPlant->mPlantCol - aCopper->mPlantCol) <= 1 && std::abs(aPlant->mRow - aCopper->mRow) <= 1)
                    gWords.push_back({ aPlant->mX + 40.0f, aPlant->mY - 14.0f, POWERED_TICKS, "POWERED!" });
            CopperReed_Grab(aCopper, 0);
            Electric_PowerUp(aCopper, 0);   // v5.60: this one hurts as always, the next ones twice as much
        }
        else if (aReed != nullptr)
        {
            // he takes all of it, for a Pumpkin around him too
            bool aHolds = false;
            if (aReed->mPowered)   // v5.02 (Bubba): powered already, so he sends this one on
            {
                aReed->mHeldBolts = std::min(aReed->mHeldBolts + 1, MAX_HELD);
                aHolds = SendTarget(theBoard) == nullptr;
                gSendWait = std::max(gSendWait, FLICKER_TICKS / 2);   // see it come in first
            }
            const char* aWord = !aReed->mPowered ? "POWERED!" : aHolds ? "HOLDING!" : nullptr;
            Electric_PowerUp(aReed, 0);
            aReed->mEatenFlashCountdown = std::max(aReed->mEatenFlashCountdown, 25);
            if (aWord != nullptr)
                gWords.push_back({ aReed->mX + 40.0f, aReed->mY - 14.0f, POWERED_TICKS, aWord });
        }
        else if (aZaptail != nullptr)
        {
            CloneZaptail(theBoard, aZaptail);   // like the Lightning Reed he takes all of it, for the tiny shrooms beside him too
            Electric_PowerUp(aZaptail, 0);      // v5.60 (Bubba)
        }
        else if (aElectric != nullptr)
        {
            // v5.60 (Bubba): every electric plant is boosted by a strike. It doesn't hurt him or his Pumpkin either
            if (!aElectric->mPowered || aElectric->mPowerTicks > 0)
                gWords.push_back({ aElectric->mX + 40.0f, aElectric->mY - 14.0f, POWERED_TICKS, "POWERED!" });
            Electric_PowerUp(aElectric, 0);
            aElectric->mEatenFlashCountdown = std::max(aElectric->mEatenFlashCountdown, 25);
        }
        else
        {
            for (Plant* aPlant : aPlants)
            {
                if (aPumpkin != nullptr && aPlant != aPumpkin)
                    continue;   // safe inside the Pumpkin
                if (aPlant->mSeedType == SeedType::SEED_KERNELPULT)
                    Popcorn(theBoard, aPlant);
                aPlant->mPlantHealth -= BOLT_DAMAGE;
                aPlant->mEatenFlashCountdown = std::max(aPlant->mEatenFlashCountdown, 25);
                if (aPlant->mPlantHealth <= 0)
                    aPlant->Die();
            }
        }

        // every zombie on the tile, whichever side he's on; first the list, since a dying one can bring others along
        Rect aTile(theBoard->GridToPixelX(theStrike.mCol, theStrike.mRow), 0, 80, BOARD_HEIGHT);
        std::vector<Zombie*> aZombies;
        for (Zombie* aZombie : theBoard->mZombies)
        {
            if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mRow != theStrike.mRow || !aZombie->EffectedByDamage(127U))
                continue;
            Rect aRect = aZombie->GetZombieRect();
            if (std::min(aRect.mX + aRect.mWidth, aTile.mX + aTile.mWidth) - std::max(aRect.mX, aTile.mX) >= 12)
                aZombies.push_back(aZombie);
        }
        for (Zombie* aZombie : aZombies)
            if (!aZombie->mDead)
                aZombie->TakeDamage(BOLT_DAMAGE, 1U << DAMAGE_BYPASSES_SHIELD);
    }

    void UpdateStrikes(Board* theBoard)
    {
        bool aStruck = false;
        for (size_t i = 0; i < gStrikes.size(); i++)
        {
            Strike& aStrike = gStrikes[i];
            aStrike.mTicks--;
            if (aStrike.mTicks == 0)
            {
                Hit(theBoard, aStrike);
                aStruck = true;
            }
            if (aStrike.mTicks <= 0 && aStrike.mTicks % 8 == 0)
                AddBolts(theBoard, aStrike);
        }
        std::erase_if(gStrikes, [](const Strike& s) { return s.mTicks <= -FLICKER_TICKS; });
        if (aStruck)
        {
            theBoard->mApp->PlayFoley(FoleyType::FOLEY_THUNDER);
            theBoard->ShakeBoard(2, 3);
        }
    }
}

void Thunderstrike_StrikeTile(Board* theBoard, int theCol, int theRow)
{
    for (const Strike& aStrike : gStrikes)
        if (aStrike.mCol == theCol && aStrike.mRow == theRow && aStrike.mTicks > 0)
            return;   // one is on its way there
    gStrikes.push_back({ theCol, theRow, CLICK_WARN_TICKS });
    theBoard->mApp->PlaySample(SOUND_TAP);
}

void Thunderstrike_OnInitLevel(Board* theBoard)
{
    gStrikes.clear();
    gWords.clear();
    gSent.clear();
    gSendWait = 0;
    gWait = kEvery[0] / 2;   // the first one comes soon after the first zombies
    gStep = 0;
    gMessageWait = 0;
    gToldThem = false;
    if (Cheats_IsThunderstrike())
        theBoard->mSunMoney = std::max(theBoard->mSunMoney, START_SUN);
}

void Thunderstrike_Update(Board* theBoard)
{
    bool aStorm = StormIsOn() && !CustomMaps_LawnStill();   // nothing strikes in the Map Editor or on a frozen lawn
    if ((!aStorm && !Cheats_IsSandbox()) || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    if (!gToldThem && aStorm)
    {
        gToldThem = true;
        theBoard->DisplayAdvice("Watch out for lightning! It hits plants and zombies, but electric plants love it.",
            MessageStyle::MESSAGE_STYLE_HINT_LONG, AdviceType::ADVICE_NONE);
    }
    for (Word& aWord : gWords)
        aWord.mTicks--;
    std::erase_if(gWords, [](const Word& w) { return w.mTicks <= 0; });

    if (theBoard->HasLevelAwardDropped() || theBoard->mLevelComplete)
    {
        std::erase_if(gStrikes, [](const Strike& s) { return s.mTicks > 0; });   // you won: no more strikes
        UpdateStrikes(theBoard);
        UpdateHeldBolts(theBoard);
        return;
    }
    UpdateStrikes(theBoard);
    UpdateHeldBolts(theBoard);
    if (!aStorm)
    {
        gWait = SANDBOX_FIRST;
        return;   // Sandbox: only where you put it
    }

    if (Step(theBoard) != gStep)
    {
        gStep = Step(theBoard);
        gMessageWait = MESSAGE_WAIT;
    }
    if (gMessageWait > 0 && --gMessageWait == 0)
    {
        int aMax = MaxTargets(theBoard);
        theBoard->DisplayAdvice(gStep % 2 == 0 ? std::format("The storm is stronger! Lightning can hit {} plants at once!", aMax) :
            "The storm is getting stronger! Lightning strikes more often!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    }

    if (Waves(theBoard) == 0 && !NoWaves(theBoard))
        return;   // time to set up
    gWait = std::min(gWait, kEvery[gStep]);
    if (--gWait <= 0)
    {
        gWait = kEvery[gStep] - Rand(kEvery[gStep] / 5);
        PickTargets(theBoard);
    }
}

void Thunderstrike_Draw(Board* theBoard, Graphics* g)
{
    if ((!StormIsOn() && !Cheats_IsSandbox()) || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    Graphics aG(*g);
    for (const Strike& aStrike : gStrikes)
    {
        int aX = theBoard->GridToPixelX(aStrike.mCol, aStrike.mRow) + 40, aY = theBoard->GridToPixelY(aStrike.mCol, aStrike.mRow) + 74;
        if (aStrike.mTicks <= 0)
        {
            int aAlpha = 150 * (FLICKER_TICKS + aStrike.mTicks) / FLICKER_TICKS;   // the ground lights up
            aG.SetColor(Color(220, 240, 255, std::clamp(aAlpha, 0, 255)));
            aG.FillRect(aX - 38, aY - 6, 76, 14);
            aG.FillRect(aX - 28, aY - 11, 56, 24);
            continue;
        }
        // a ring of sparks that closes in and gets brighter
        int aAlpha = 255 - aStrike.mTicks * 150 / WARN_TICKS;
        float aWide = 22.0f + 20.0f * aStrike.mTicks / WARN_TICKS;
        for (int i = 0; i < 14; i++)
        {
            float aTurn = i * 6.2832f / 14.0f + aStrike.mTicks * 0.05f;
            int aSize = 3 + (i + aStrike.mTicks / 5) % 3;
            aG.SetColor((i + aStrike.mTicks / 5) % 2 ? Color(255, 240, 90, aAlpha) : Color(150, 220, 255, aAlpha));
            aG.FillRect(static_cast<int>(aX + std::cos(aTurn) * aWide) - aSize / 2, static_cast<int>(aY + std::sin(aTurn) * aWide * 0.4f) - aSize / 2, aSize, aSize);
        }
    }
    // v5.02: a spark going around a Lightning Reed's antenna for each bolt he keeps
    for (Plant* aReed : theBoard->mPlants)
    {
        for (int i = 0; !aReed->mDead && i < aReed->mHeldBolts; i++)
        {
            float aTurn = static_cast<float>(theBoard->mMainCounter % 6283) * 0.08f + i * 6.2832f / aReed->mHeldBolts;
            int aX = static_cast<int>(aReed->mX + BALL_X + std::cos(aTurn) * 24.0f), aY = static_cast<int>(aReed->mY + BALL_Y + 4.0f + std::sin(aTurn) * 11.0f);
            aG.SetColor(Color(130, 220, 255, 110));
            aG.FillRect(aX - 6, aY - 6, 12, 12);
            aG.SetColor(Color(255, 245, 120, 255));
            aG.FillRect(aX - 3, aY - 5, 6, 10);
            aG.FillRect(aX - 5, aY - 3, 10, 6);
        }
    }
    for (const Word& aWord : gWords)
    {
        int aAlpha = std::min(255, aWord.mTicks * 6);
        float aUp = (POWERED_TICKS - aWord.mTicks) * 0.12f;
        PvzpDrawString(&aG, aWord.mText, static_cast<int>(aWord.mX) + 1, static_cast<int>(aWord.mY - aUp) + 1, Sexy::FONT_BRIANNETOD16, Color(0, 20, 50, aAlpha), DS_ALIGN_CENTER);
        PvzpDrawString(&aG, aWord.mText, static_cast<int>(aWord.mX), static_cast<int>(aWord.mY - aUp), Sexy::FONT_BRIANNETOD16, Color(140, 250, 255, aAlpha), DS_ALIGN_CENTER);
    }
}
