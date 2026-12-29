// PvZ 1.5 (v5.47, Bubba): Not Very Zen Garden, your Zen Garden plants fight zombies and you watch. See NotZen.h.
#include "NotZen.h"
#include "NotZenTree.h"
#include "Badges.h"
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "Coin.h"
#include "GridItem.h"
#include "ZenGarden.h"
#include "ChardGuard.h"
#include "Blovepeater.h"
#include "PlantFood.h"
#include "Cheats.h"
#include "Widget/GameButton.h"
#include "System/PlayerInfo.h"
#include "System/ReanimationLawn.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/Reanimator.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include "widget/WidgetManager.h"
#include "FileSystem.h"
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <filesystem>
#include <format>
#include <string>
#include <vector>

using namespace Sexy;

namespace
{
    constexpr int ROWS = 4;               // the greenhouse picture has 4 rows of 8 spots
    constexpr int COLS = 8;
    constexpr int FIRST_WAVE = 700;       // ticks before the first zombies
    constexpr int WAVE_TIME = 2200;       // the longest wait between two waves
    constexpr int WAVE_MIN_TIME = 700;    // the next wave comes early once the lawn is empty, but not before this
    constexpr int HUGE_EVERY = 5;
    constexpr int GARDEN_GUARD_WAVES = 15;   // v5.88: for the Garden Guard achievement
    constexpr int SMALL_GARDEN = 40;      // percent of the zombies in the night and sea gardens
    constexpr int REGROW_WAVES = 3;       // a plant that is used once is back after this many waves

    // A spot of the greenhouse and the garden plant standing in it
    struct Spot
    {
        bool           mUsed = false;     // somebody lives here (alive, or growing back)
        SeedType       mSeed = SeedType::SEED_NONE;
        PottedPlantAge mAge = PottedPlantAge::PLANTAGE_FULL;
        DrawVariation  mVariation = DrawVariation::VARIATION_NORMAL;
        PlantID        mPlant = PlantID::PLANTID_NULL;
        int            mBackAtWave = 0;   // above 0: growing back
        int            mSetOff = 0;       // ticks since it was set off
    };

    Board*  gBoard = nullptr;
    Spot    gSpots[COLS][ROWS];
    GardenType gGarden = GardenType::GARDEN_MAIN;   // v5.80 (Bubba): the garden that was picked; stays for WATCH AGAIN
    bool    gTree = false;                // v5.93: the Tree of Wisdom instead of a garden
    int     gWave = 0;
    int     gNextWave = 0;                // ticks to the next wave
    int     gSinceWave = 0;
    int     gFoodSun = 0;
    bool    gOver = false;
    bool    gNewBest = false;
    int     gAction = 0;                  // 1 WATCH AGAIN, 2 MENU (done from the app update, not inside the board)
    int     gBest = 0;
    bool    gWaiting = false;             // see NotZen_Waiting

    // v5.80: the Mushroom Garden and the Aquarium have 8 spots each, all over the picture. Here they are sorted into the
    // 4 lanes (by the garden's own spot number). The Aquarium's first spot is moved up a bit, into its lane.
    struct GardenSpot { int mCol, mRow, mX, mY; };
    const GardenSpot kNightSpots[8] = {
        { 1, 3, 110, 441 }, { 2, 2, 237, 360 }, { 3, 3, 298, 458 }, { 3, 1, 355, 296 }, { 4, 0, 387, 203 }, { 5, 2, 460, 385 }, { 5, 3, 486, 478 }, { 6, 1, 552, 283 } };
    const GardenSpot kSeaSpots[8] = {
        { 1, 0, 113, 135 }, { 3, 0, 306, 120 }, { 4, 1, 356, 270 }, { 7, 0, 622, 120 }, { 7, 1, 669, 270 }, { 1, 2, 122, 355 }, { 4, 3, 365, 458 }, { 5, 3, 504, 430 } };
    const int kNightLanes[ROWS] = { 203, 290, 372, 458 };
    const int kSeaLanes[ROWS]   = { 125, 270, 355, 444 };

    bool IsMain() { return !gTree && gGarden == GardenType::GARDEN_MAIN; }
    const GardenSpot* Spots() { return gGarden == GardenType::GARDEN_AQUARIUM ? kSeaSpots : kNightSpots; }
    int LaneY(int theRow)
    {
        if (gTree)
            return NotZenTree_LaneY(theRow);
        const int* aLanes = gGarden == GardenType::GARDEN_AQUARIUM ? &kSeaLanes[0] : &kNightLanes[0];
        return theRow < ROWS ? aLanes[std::max(theRow, 0)] : aLanes[ROWS - 1] + (theRow - ROWS + 1) * 85;
    }

    // Where a plant of the picked garden stands
    bool SpotFor(const PottedPlant& thePot, int& theCol, int& theRow)
    {
        if (thePot.mWhichZenGarden != gGarden || thePot.mX < 0 || thePot.mX >= COLS)
            return false;
        theCol = IsMain() ? thePot.mX : Spots()[thePot.mX].mCol;
        theRow = IsMain() ? thePot.mY : Spots()[thePot.mX].mRow;
        return theRow >= 0 && theRow < ROWS && !gSpots[theCol][theRow].mUsed;
    }

    struct WaveZombie { ZombieType mType; int mCost; int mFrom; int mWeight; };
    const WaveZombie kZombies[] = {
        { ZombieType::ZOMBIE_NORMAL,           1,  1, 10 },
        { ZombieType::ZOMBIE_TRAFFIC_CONE,     2,  2,  9 },
        { ZombieType::ZOMBIE_NEWSPAPER,        2,  3,  5 },
        { ZombieType::ZOMBIE_POLEVAULTER,      2,  4,  5 },
        { ZombieType::ZOMBIE_PAIL,             4,  5,  8 },
        { ZombieType::ZOMBIE_DOOR,             4,  6,  5 },
        { ZombieType::ZOMBIE_DANCER,           5,  8,  3 },
        { ZombieType::ZOMBIE_FOOTBALL,         7,  9,  5 },
        { ZombieType::ZOMBIE_JACK_IN_THE_BOX,  3, 10,  3 },
        { ZombieType::ZOMBIE_GARGANTUAR,      10, 15,  4 },
        { ZombieType::ZOMBIE_REDEYE_GARGANTUAR, 15, 25, 3 },
    };

    // v5.93: the ones with a trick of their own (jumping, dancing, blowing up) don't come for the tree
    bool ComesFor(const WaveZombie& z)
    {
        return !gTree || (z.mType != ZombieType::ZOMBIE_POLEVAULTER && z.mType != ZombieType::ZOMBIE_DANCER && z.mType != ZombieType::ZOMBIE_JACK_IN_THE_BOX);
    }

    // ---- best wave, one small file per profile ----------------------------------------------------------------------
    std::filesystem::path ToPath(const std::string& theUtf8) { return std::filesystem::path(std::u8string(theUtf8.begin(), theUtf8.end())); }
    std::string Folder() { return GetAppDataPath("userdata/pvz15_notzen"); }
    std::string FileFor(LawnApp* theApp)
    {
        std::string aName;
        for (char c : theApp->mPlayerInfo->mName)
            aName += (isalnum(static_cast<unsigned char>(c)) || c == ' ') ? c : '_';
        return Folder() + "/" + (aName.empty() ? std::string("player") : aName) +
            (gTree ? "_tree" : IsMain() ? "" : gGarden == GardenType::GARDEN_AQUARIUM ? "_sea" : "_night") + ".txt";   // v5.80: each garden has its own best
    }

    int LoadBest(LawnApp* theApp)
    {
        int aBest = 0;
        if (theApp->mPlayerInfo == nullptr)
            return 0;
        if (FILE* aFP = OpenDiskFile(ToPath(FileFor(theApp)), "rb"))
        {
            if (fscanf(aFP, "BEST %d", &aBest) != 1)
                aBest = 0;
            fclose(aFP);
        }
        return std::max(aBest, 0);
    }

    void SaveBest(LawnApp* theApp)
    {
        if (theApp->mPlayerInfo == nullptr)
            return;
        MkDir(Folder());
        if (FILE* aFP = OpenDiskFile(ToPath(FileFor(theApp)), "wb"))
        {
            fprintf(aFP, "BEST %d\n", gBest);
            fclose(aFP);
        }
        InvalidateFileCache();
    }

    // ---- which plant is what ----------------------------------------------------------------------------------------
    // These wait in their pots and are set off by SetOff when somebody is worth it
    bool WaitsToGoOff(SeedType theSeed)
    {
        switch (theSeed)
        {
        case SeedType::SEED_CHERRYBOMB:
        case SeedType::SEED_JALAPENO:
        case SeedType::SEED_ICESHROOM:
        case SeedType::SEED_DOOMSHROOM:
        case SeedType::SEED_BLOVER:
        case SeedType::SEED_INSTANT_COFFEE:
        case SeedType::SEED_GRAVEBUSTER:
        case SeedType::SEED_TANGLEKELP:
            return true;
        default:
            return false;
        }
    }

    bool UsedOnce(SeedType theSeed)
    {
        return WaitsToGoOff(theSeed) || theSeed == SeedType::SEED_POTATOMINE || theSeed == SeedType::SEED_SQUASH || theSeed == SeedType::SEED_HYPNOSHROOM;
    }

    bool Alive(Zombie* z)
    {
        return !z->mDead && !z->IsDeadOrDying() && !z->mMindControlled;
    }

    int Middle(Zombie* z)
    {
        Rect aRect = z->GetZombieRect();
        return aRect.mX + aRect.mWidth / 2;
    }

    Plant* PlantOf(Board* theBoard, const Spot& theSpot)
    {
        return theSpot.mPlant == PlantID::PLANTID_NULL ? nullptr : theBoard->mPlants.DataArrayTryToGet(static_cast<unsigned int>(theSpot.mPlant));
    }

    Spot* SpotOf(Plant* thePlant)
    {
        if (gBoard == nullptr || thePlant->mBoard != gBoard || thePlant->mPlantCol < 0 || thePlant->mPlantCol >= COLS || thePlant->mRow < 0 || thePlant->mRow >= ROWS)
            return nullptr;
        return &gSpots[thePlant->mPlantCol][thePlant->mRow];
    }

    // ---- planting ---------------------------------------------------------------------------------------------------
    void PlacePot(Board* theBoard, int theCol, int theRow, bool theWater)
    {
        if (Plant* anOld = theBoard->GetFlowerPotAt(theCol, theRow))
            anOld->Die();
        Plant* aPot = theBoard->NewPlant(theCol, theRow, SeedType::SEED_FLOWERPOT, SeedType::SEED_NONE);
        aPot->mStateCountdown = 0;
        if (Reanimation* aReanim = theBoard->mApp->ReanimationTryToGet(aPot->mBodyReanimID))
            aReanim->SetFramesForLayer(theWater ? "anim_waterplants" : "anim_zengarden");
    }

    void PutPlant(Board* theBoard, int theCol, int theRow, bool theNewPot)
    {
        LawnApp* aApp = theBoard->mApp;
        Spot& aSpot = gSpots[theCol][theRow];
        bool aSprout = aSpot.mAge == PottedPlantAge::PLANTAGE_SPROUT;
        SeedType aSeed = aSprout ? SeedType::SEED_SPROUT : aSpot.mSeed;
        if ((IsMain() || (gGarden == GardenType::GARDEN_MUSHROOM && Plant::IsAquatic(aSeed))) && (theNewPot || theBoard->GetFlowerPotAt(theCol, theRow) == nullptr))   // v5.80: like in the real one, no pots in the other gardens
            PlacePot(theBoard, theCol, theRow, Plant::IsAquatic(aSeed));

        gWaiting = WaitsToGoOff(aSeed);
        Plant* aPlant = theBoard->NewPlant(theCol, theRow, aSeed, SeedType::SEED_NONE);
        gWaiting = false;
        if (WaitsToGoOff(aSeed))
            aPlant->mDoSpecialCountdown = 0;
        Reanimation* aReanim = aApp->ReanimationTryToGet(aPlant->mBodyReanimID);
        if (aReanim && aSprout)
        {
            if (aSpot.mSeed != SeedType::SEED_MARIGOLD)
                aReanim->SetFramesForLayer("anim_idle_noflower");
        }
        else if (aReanim && aSpot.mVariation != DrawVariation::VARIATION_NORMAL)
            aApp->mReanimatorCache->UpdateReanimationForVariation(aReanim, aSpot.mVariation);
        if (aSpot.mAge != PottedPlantAge::PLANTAGE_FULL)
        {
            int aPercent = aSprout ? 40 : aSpot.mAge == PottedPlantAge::PLANTAGE_SMALL ? 50 : 75;
            aPlant->mPlantHealth = std::max(1, aPlant->mPlantHealth * aPercent / 100);
            aPlant->mPlantMaxHealth = aPlant->mPlantHealth;
        }
        aSpot.mUsed = true;
        aSpot.mPlant = static_cast<PlantID>(theBoard->mPlants.DataArrayGetID(aPlant));
        aSpot.mBackAtWave = 0;
        aSpot.mSetOff = 0;
    }

    // ---- plants that are used once ----------------------------------------------------------------------------------
    // How much trouble the zombies near a point are (0 = nobody)
    int TroubleAt(Board* theBoard, int theX, int theY, int theRow, int theRows, int theRadius, bool& theClose)
    {
        int aTrouble = 0;
        theClose = false;
        for (Zombie* z : theBoard->mZombies)
        {
            if (!Alive(z) || abs(z->mRow - theRow) > theRows || !GetCircleRectOverlap(theX, theY, theRadius, z->GetZombieRect()))
                continue;
            aTrouble += 1 + (z->mBodyHealth + z->mHelmHealth + z->mShieldHealth) / 600;
            if (z->mRow == theRow && abs(Middle(z) - theX) < 85)
                theClose = true;
        }
        return aTrouble;
    }

    // Puts a freshly planted one in its place, which goes off like it always does
    void GoOff(Board* theBoard, int theCol, int theRow, Plant* thePlant)
    {
        Spot& aSpot = gSpots[theCol][theRow];
        thePlant->Die();
        Plant* aNew = theBoard->NewPlant(theCol, theRow, aSpot.mSeed, SeedType::SEED_NONE);
        aSpot.mPlant = static_cast<PlantID>(theBoard->mPlants.DataArrayGetID(aNew));
        aSpot.mSetOff = 1;
    }

    Plant* PickForPlantFood(Board* theBoard)
    {
        std::vector<Plant*> aList;
        for (Plant* p : theBoard->mPlants)
        {
            if (p->mDead || p->mSeedType == SeedType::SEED_FLOWERPOT || p->mSeedType == SeedType::SEED_SPROUT || WaitsToGoOff(p->mSeedType) || !PlantFood_CanApply(p))
                continue;
            // somebody in a lane with zombies goes first
            int aTimes = 1;
            for (Zombie* z : theBoard->mZombies)
                if (Alive(z) && z->mRow == p->mRow && z->mPosX < 780)
                    aTimes = 6;
            aList.insert(aList.end(), aTimes, p);
        }
        return aList.empty() ? nullptr : aList[Rand(static_cast<int>(aList.size()))];
    }

    void UpdateWaiting(Board* theBoard, int theCol, int theRow, Plant* thePlant)
    {
        LawnApp* aApp = theBoard->mApp;
        int aX = thePlant->mX + 40, aY = thePlant->mY + 40;
        int aOnLawn = 0, aLaneTrouble = 0, aClosest = 10000;
        bool aLaneClose = false;
        for (Zombie* z : theBoard->mZombies)
        {
            if (!Alive(z) || z->mPosX > 760)
                continue;
            int aValue = 1 + (z->mBodyHealth + z->mHelmHealth + z->mShieldHealth) / 600;
            aOnLawn += aValue;
            aClosest = std::min(aClosest, static_cast<int>(z->mPosX));
            if (z->mRow == theRow)
            {
                aLaneTrouble += aValue;
                aLaneClose |= z->mPosX < 260 || abs(Middle(z) - aX) < 60;
            }
        }
        bool aClose = false;
        switch (thePlant->mSeedType)
        {
        case SeedType::SEED_CHERRYBOMB:
            if (int aTrouble = TroubleAt(theBoard, aX, aY, theRow, 1, 100, aClose); aClose || aTrouble >= 4)
                GoOff(theBoard, theCol, theRow, thePlant);
            break;
        case SeedType::SEED_DOOMSHROOM:
            if (int aTrouble = TroubleAt(theBoard, aX, aY, theRow, 3, 230, aClose); aClose || aTrouble >= 9)
                GoOff(theBoard, theCol, theRow, thePlant);
            break;
        case SeedType::SEED_JALAPENO:
            if (aLaneClose || aLaneTrouble >= 5)
                GoOff(theBoard, theCol, theRow, thePlant);
            break;
        case SeedType::SEED_ICESHROOM:
            if (aOnLawn >= 9 || aClosest < 230 || aLaneClose)
                GoOff(theBoard, theCol, theRow, thePlant);
            break;
        case SeedType::SEED_BLOVER:
            // no balloons in here: he blows everybody back toward the door
            if (aClosest < 260 || aLaneClose)
            {
                int aRow = thePlant->mRow;
                for (Zombie* z : theBoard->mZombies)
                {
                    thePlant->mRow = z->mRow;   // ChardGuard_CanThrow only looks at the plant's own lane
                    if (Alive(z) && ChardGuard_CanThrow(thePlant, z, true))
                        z->mBlowPush = 60;
                }
                thePlant->mRow = aRow;
                GoOff(theBoard, theCol, theRow, thePlant);
            }
            break;
        case SeedType::SEED_INSTANT_COFFEE:
            // nobody sleeps in here, so he gives a plant that is fighting its Plant Food
            if (aOnLawn >= 3)
                if (Plant* aLucky = PickForPlantFood(theBoard); aLucky && PlantFood_Apply(aLucky, true))
                {
                    aApp->PlayFoley(FoleyType::FOLEY_WAKEUP);
                    aApp->AddPvzpParticle(aX, aY, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_PLANTING);
                    thePlant->Die();
                }
            break;
        case SeedType::SEED_GRAVEBUSTER:
        case SeedType::SEED_TANGLEKELP:
        {
            // the Grave Buster eats whoever comes near him, the Tangle Kelp pulls them into its pot
            Zombie* aBest = nullptr;
            for (Zombie* z : theBoard->mZombies)
                if (Alive(z) && z->mRow == theRow && abs(Middle(z) - aX) < 60 && z->mKelpPull == 0 &&
                    z->mZombieType != ZombieType::ZOMBIE_GARGANTUAR && z->mZombieType != ZombieType::ZOMBIE_REDEYE_GARGANTUAR &&
                    z->mZombieHeight == ZombieHeight::HEIGHT_ZOMBIE_NORMAL && (aBest == nullptr || z->mPosX < aBest->mPosX))
                    aBest = z;
            if (aBest == nullptr)
                break;
            if (thePlant->mSeedType == SeedType::SEED_TANGLEKELP)
            {
                aBest->mKelpPull = 60;   // Zombie::Update pulls him down
                aApp->PlayFoley(FoleyType::FOLEY_FLOOP);
            }
            else
            {
                aApp->PlayFoley(FoleyType::FOLEY_GRAVEBUSTERCHOMP);
                aApp->AddPvzpParticle(Middle(aBest), aBest->mPosY + 60, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_GRAVE_BUSTER_DIE);
                aBest->DieWithLoot();
            }
            thePlant->Die();
            break;
        }
        default:
            break;
        }
    }

    void UpdatePlants(Board* theBoard)
    {
        for (int c = 0; c < COLS; c++)
            for (int r = 0; r < ROWS; r++)
            {
                Spot& aSpot = gSpots[c][r];
                if (!aSpot.mUsed)
                    continue;
                if (aSpot.mBackAtWave > 0)
                {
                    if (gWave >= aSpot.mBackAtWave)
                    {
                        PutPlant(theBoard, c, r, false);
                        theBoard->DoPlantingEffects(c, r, PlantOf(theBoard, aSpot));
                    }
                    continue;
                }
                Plant* aPlant = PlantOf(theBoard, aSpot);
                if (aPlant == nullptr || aPlant->mDead)
                {
                    aSpot.mPlant = PlantID::PLANTID_NULL;
                    if (UsedOnce(aSpot.mSeed) && aSpot.mAge != PottedPlantAge::PLANTAGE_SPROUT)
                        aSpot.mBackAtWave = gWave + REGROW_WAVES;
                    else
                        aSpot.mUsed = false;   // gone for this game: a plant that is waiting can have the spot
                    continue;
                }
                if (aSpot.mSetOff == 0 && !aPlant->mSquished && WaitsToGoOff(aPlant->mSeedType) && theBoard->mMainCounter % 10 == 0)
                    UpdateWaiting(theBoard, c, r, aPlant);
            }
        // a Doom-shroom leaves no crater in a garden
        for (GridItem* anItem : theBoard->mGridItems)
            if (!anItem->mDead && anItem->mGridItemType == GridItemType::GRIDITEM_CRATER)
                anItem->GridItemDie();
    }

    // ---- waves --------------------------------------------------------------------------------------------------------
    int PickRow(Board* theBoard, ZombieType theType)
    {
        // Lanes with fighters; without any left, everywhere
        int aWeight[ROWS] = {}, aTotal = 0;
        for (int r = 0; r < ROWS; r++)
        {
            for (int c = 0; c < COLS; c++)
                if (gSpots[c][r].mUsed && gSpots[c][r].mAge != PottedPlantAge::PLANTAGE_SPROUT)
                    aWeight[r] = 10;
            if (aWeight[r] && theType == ZombieType::ZOMBIE_DANCER && (r == 0 || r == ROWS - 1))
                aWeight[r] = 1;   // his backup dancers need room
            for (Zombie* z : theBoard->mZombies)
                if (Alive(z) && z->mRow == r && aWeight[r] > 2)
                    aWeight[r]--;
            aTotal += aWeight[r];
        }
        if (aTotal == 0)
            return Rand(ROWS);
        int aPick = Rand(aTotal);
        for (int r = 0; r < ROWS; r++)
            if ((aPick -= aWeight[r]) < 0)
                return r;
        return 0;
    }

    void SendWave(Board* theBoard)
    {
        gWave++;
        gSinceWave = 0;
        gNextWave = WAVE_TIME;
        bool aHuge = gWave % HUGE_EVERY == 0;
        int aBudget = 1 + gWave * 3 / 4 + gWave * gWave / 40;
        if (!IsMain() && !gTree)
            aBudget = 1 + aBudget * SMALL_GARDEN / 100;   // v5.80: 8 plants, not 32
        if (aHuge)
        {
            aBudget = aBudget * 8 / 5 + 2;
            theBoard->mApp->PlaySample(SOUND_HUGE_WAVE);
            theBoard->DisplayAdviceAgain("Huge wave!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
            Zombie* aFlag = theBoard->AddZombieInRow(ZombieType::ZOMBIE_FLAG, PickRow(theBoard, ZombieType::ZOMBIE_FLAG), Zombie::ZOMBIE_WAVE_DEBUG);
            if (gTree && aFlag)
                NotZenTree_Send(aFlag, 1);
        }
        else if (gWave == 1)
            theBoard->mApp->PlaySample(SOUND_AWOOGA);
        for (int i = 0; aBudget > 0 && i < 40; i++)
        {
            int aTotal = 0;
            for (const WaveZombie& z : kZombies)
                aTotal += z.mFrom <= gWave && z.mCost <= aBudget && ComesFor(z) ? z.mWeight : 0;
            int aPick = Rand(aTotal);
            for (const WaveZombie& z : kZombies)
            {
                if (z.mFrom > gWave || z.mCost > aBudget || !ComesFor(z) || (aPick -= z.mWeight) >= 0)
                    continue;
                if (Zombie* aZombie = theBoard->AddZombieInRow(z.mType, PickRow(theBoard, z.mType), Zombie::ZOMBIE_WAVE_DEBUG))
                {
                    aZombie->mPosX += Rand(aHuge ? 160 : 90);
                    if (gTree)
                        NotZenTree_Send(aZombie, z.mCost);
                }
                aBudget -= z.mCost;
                break;
            }
        }
    }

    void UpdateWaves(Board* theBoard)
    {
        gSinceWave++;
        gNextWave--;
        if (gWave > 0 && gNextWave > 150 && gSinceWave > WAVE_MIN_TIME)
        {
            bool aAny = false;
            for (Zombie* z : theBoard->mZombies)
                aAny |= Alive(z);
            if (!aAny)
                gNextWave = 150;
        }
        if (gNextWave <= 0)
            SendWave(theBoard);
    }

    void EndGame(Board* theBoard)
    {
        gOver = true;
        int aDone = std::max(gWave - 1, 0);
        if (aDone >= GARDEN_GUARD_WAVES && !gTree)
            Badges_Give(theBoard->mApp, BADGE_GARDEN_GUARD);   // v5.88
        if (aDone > gBest)
        {
            gBest = aDone;
            gNewBest = true;
            SaveBest(theBoard->mApp);
        }
        theBoard->mApp->PlaySample(SOUND_LOSEMUSIC);
    }

    // ---- drawing --------------------------------------------------------------------------------------------------------
    Rect PanelRect()  { return Rect(190, 170, 420, 240); }
    Rect AgainRect()  { return Rect(215, 344, 175, 46); }
    Rect MenuRect()   { return Rect(410, 344, 175, 46); }

    void DrawBox(Graphics* g, const Rect& r, const char* theText, bool theOver)
    {
        g->SetColor(theOver ? Color(170, 115, 60) : Color(130, 85, 40));
        g->FillRect(r);
        g->SetColor(Color(60, 35, 15));
        g->DrawRect(r.mX, r.mY, r.mWidth - 1, r.mHeight - 1);
        g->DrawRect(r.mX + 1, r.mY + 1, r.mWidth - 3, r.mHeight - 3);
        PvzpDrawString(g, theText, r.mX + r.mWidth / 2, r.mY + r.mHeight / 2 + 8, FONT_HOUSEOFTERROR20, Color(255, 240, 200), DS_ALIGN_CENTER);
    }

    void DrawShadowed(Graphics* g, const std::string& theText, int x, int y, decltype(FONT_HOUSEOFTERROR16) theFont, const Color& theColor)
    {
        PvzpDrawString(g, theText, x + 1, y + 1, theFont, Color(0, 0, 0, 190), DS_ALIGN_CENTER);
        PvzpDrawString(g, theText, x, y, theFont, theColor, DS_ALIGN_CENTER);
    }
}

bool NotZen_Active()
{
    return Cheats_IsNotZen();
}

bool NotZen_Waiting()
{
    return gWaiting;
}

bool NotZen_Holds(Plant* thePlant)
{
    if (!NotZen_Active() || !WaitsToGoOff(thePlant->mSeedType))
        return false;
    Spot* aSpot = SpotOf(thePlant);
    return aSpot != nullptr && aSpot->mSetOff == 0;
}

bool NotZen_HasFighters(LawnApp* theApp, GardenType theGarden)
{
    if (theApp->mPlayerInfo == nullptr)
        return false;
    for (int i = 0; i < theApp->mPlayerInfo->mNumPottedPlants; i++)
    {
        const PottedPlant& aPot = theApp->mPlayerInfo->mPottedPlant[i];
        if (aPot.mWhichZenGarden == theGarden && aPot.mPlantAge != PottedPlantAge::PLANTAGE_SPROUT)
            return true;
    }
    return false;
}

void NotZen_PickGarden(GardenType theGarden)
{
    gGarden = theGarden;
    gTree = false;
}

void NotZen_PickTree()
{
    gTree = true;
}

bool NotZen_IsTree()
{
    return NotZen_Active() && gTree;
}

GardenType NotZen_Garden()
{
    return gGarden;
}

BackgroundType NotZen_Background()
{
    return gTree ? BackgroundType::BACKGROUND_TREEOFWISDOM : IsMain() ? BackgroundType::BACKGROUND_GREENHOUSE :
        gGarden == GardenType::GARDEN_AQUARIUM ? BackgroundType::BACKGROUND_ZOMBIQUARIUM : BackgroundType::BACKGROUND_MUSHROOM_GARDEN;
}

void NotZen_OnInitLevel(Board* theBoard)
{
    gBoard = nullptr;
    gAction = 0;
    if (!NotZen_Active() || theBoard->mApp->mPlayerInfo == nullptr)
        return;
    gBoard = theBoard;
    gWave = gSinceWave = gFoodSun = 0;
    gNextWave = FIRST_WAVE;
    gOver = gNewBest = false;
    gBest = LoadBest(theBoard->mApp);
    for (auto& aCol : gSpots)
        for (Spot& aSpot : aCol)
            aSpot = Spot();
    theBoard->mSunMoney = 0;
    if (gTree)
    {
        NotZenTree_Init(theBoard);
        return;
    }

    // Everybody from the picked garden stands where they stand in the real one
    PlayerInfo* aPlayer = theBoard->mApp->mPlayerInfo;
    int c, r;
    for (int i = 0; i < aPlayer->mNumPottedPlants; i++)
    {
        const PottedPlant& aPot = aPlayer->mPottedPlant[i];
        if (!SpotFor(aPot, c, r))
            continue;
        Spot& aSpot = gSpots[c][r];
        aSpot.mUsed = true;
        aSpot.mSeed = aPot.mSeedType;
        aSpot.mAge = aPot.mPlantAge;
        aSpot.mVariation = aPot.mDrawVariation;
    }
    for (c = 0; c < COLS; c++)
        for (r = 0; r < ROWS; r++)
            if (gSpots[c][r].mUsed)
                PutPlant(theBoard, c, r, true);
}

void NotZen_Update(Board* theBoard)
{
    if (!NotZen_Active() || theBoard != gBoard || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    for (Coin* aCoin : theBoard->mCoins)
        if (!aCoin->mDead && !aCoin->mIsBeingCollected && ((aCoin->IsSun() && !gTree) || aCoin->IsMoney()) && aCoin->mCoinAge > 80)   // (v5.95: the tree's sun waits a bit for a click)
            aCoin->Collect();
    if (gOver)
        return;
    theBoard->mShowShovel = false;
    if (gTree)
    {
        if (NotZenTree_Update(theBoard))
            EndGame(theBoard);
        else
            UpdateWaves(theBoard);
        return;
    }
    if (theBoard->mSunMoney > 0)
    {
        gFoodSun += theBoard->mSunMoney;   // the counter at the bottom is the sun
        theBoard->mSunMoney = 0;
    }
    if (gFoodSun >= NOTZEN_FOOD_SUN && theBoard->mMainCounter % 25 == 0)
    {
        bool aAny = false;
        for (Zombie* z : theBoard->mZombies)
            aAny |= Alive(z) && z->mPosX < 780;
        Plant* aLucky = aAny ? PickForPlantFood(theBoard) : nullptr;
        if (aLucky && PlantFood_Apply(aLucky, true))
            gFoodSun -= NOTZEN_FOOD_SUN;
    }
    gFoodSun = std::min(gFoodSun, NOTZEN_FOOD_SUN * 3);
    UpdatePlants(theBoard);
    UpdateWaves(theBoard);
}

bool NotZen_ZombiesWon(Board* theBoard, Zombie* theZombie)
{
    if (!NotZen_Active() || theBoard != gBoard)
        return false;
    if (theZombie == nullptr)
        return true;
    theZombie->DieNoLoot();
    if (theZombie->mMindControlled || gOver || gTree)   // (v5.93: a full zombie on his way home)
        return true;
    EndGame(theBoard);
    return true;
}

int NotZen_TakeAction()
{
    int aAction = gAction;
    gAction = 0;
    return aAction;
}

bool NotZen_MouseDown(Board* theBoard, int x, int y, int theClickCount)
{
    if (!NotZen_Active() || theBoard != gBoard)
        return false;
    if (theBoard->mMenuButton->IsMouseOver())
        return false;   // the game's Menu button still works
    if (theClickCount > 0 && Cheats_ClickSpeedButton(theBoard, x, y))
        return true;
    if (gTree && !gOver)
        NotZenTree_MouseDown(theBoard, x, y, theClickCount);   // v5.95
    if (gOver && theClickCount > 0)
    {
        if (AgainRect().Contains(x, y))
        {
            theBoard->mApp->PlaySample(SOUND_GRAVEBUTTON);
            gAction = 1;
        }
        else if (MenuRect().Contains(x, y))
        {
            theBoard->mApp->PlaySample(SOUND_TAP);
            gAction = 2;
        }
    }
    return true;   // you only watch
}

void NotZen_Draw(Board* theBoard, Graphics* g)
{
    if (!NotZen_Active() || theBoard != gBoard)
        return;
    LawnApp* aApp = theBoard->mApp;
    if (gTree)
        NotZenTree_DrawBar(theBoard, g);
    if (!gOver)
    {
        std::string aText = gTree ? (gWave == 0 ? std::string("Hungry zombies are coming for your Tree of Wisdom!") : std::format("Wave {}   Best {}", gWave, gBest)) :
            gWave == 0 ? std::string("Your garden is ready. Here come the zombies!") :
            std::format("Wave {}   Best {}   Plant Food {} / {} sun", gWave, gBest, std::min(gFoodSun, NOTZEN_FOOD_SUN), NOTZEN_FOOD_SUN);
        DrawShadowed(g, aText, 400, 588, FONT_HOUSEOFTERROR16, Color(255, 225, 120));
        return;
    }
    int aMouseX = aApp->mWidgetManager->mLastMouseX, aMouseY = aApp->mWidgetManager->mLastMouseY;
    Rect aPanel = PanelRect();
    g->SetColor(Color(0, 0, 0, 120));
    g->FillRect(0, 0, 800, 600);
    g->SetColor(Color(90, 60, 30));
    g->FillRect(aPanel);
    g->SetColor(Color(40, 25, 10));
    g->DrawRect(aPanel.mX, aPanel.mY, aPanel.mWidth - 1, aPanel.mHeight - 1);
    g->DrawRect(aPanel.mX + 2, aPanel.mY + 2, aPanel.mWidth - 5, aPanel.mHeight - 5);
    int aDone = std::max(gWave - 1, 0);
    DrawShadowed(g, "NOT VERY ZEN!", 400, aPanel.mY + 48, FONT_HOUSEOFTERROR28, Color(255, 120, 90));
    PvzpDrawString(g, std::format("Your {} for {} wave{}.", gTree ? "tree lasted" : "garden held", aDone, aDone == 1 ? "" : "s"), 400, aPanel.mY + 92, FONT_BRIANNETOD16, Color(255, 240, 200), DS_ALIGN_CENTER);
    PvzpDrawString(g, gNewBest ? std::string("That's your best ever!") : std::format("Your best is {}.", gBest), 400, aPanel.mY + 122, FONT_BRIANNETOD12, Color(255, 230, 180), DS_ALIGN_CENTER);
    PvzpDrawString(g, gTree ? "Your real tree is fine. Fertilizer makes it last longer!" : "Your real garden is fine. More plants hold longer!", 400, aPanel.mY + 150, FONT_BRIANNETOD12, Color(220, 200, 160), DS_ALIGN_CENTER);
    DrawBox(g, AgainRect(), "WATCH AGAIN", AgainRect().Contains(aMouseX, aMouseY));
    DrawBox(g, MenuRect(), "MENU", MenuRect().Contains(aMouseX, aMouseY));
}

// ---- how the plants are ----------------------------------------------------------------------------------------------

bool NotZen_PlantSkipsTick(Plant* thePlant)
{
    if (!NotZen_Active() || thePlant->mSeedType == SeedType::SEED_FLOWERPOT)
        return false;
    Spot* aSpot = SpotOf(thePlant);
    if (aSpot == nullptr || aSpot->mSetOff > 0)
        return false;
    int aTick = thePlant->mBoard->mMainCounter;
    return (aSpot->mAge == PottedPlantAge::PLANTAGE_SMALL && aTick % 2 == 0) || (aSpot->mAge == PottedPlantAge::PLANTAGE_MEDIUM && aTick % 4 == 0);
}

float NotZen_PlantScale(Plant* thePlant)
{
    if (!NotZen_Active() || thePlant->mSeedType == SeedType::SEED_FLOWERPOT)
        return 1.0f;
    Spot* aSpot = SpotOf(thePlant);
    if (aSpot == nullptr)
        return 1.0f;
    return aSpot->mAge == PottedPlantAge::PLANTAGE_SMALL ? 0.5f : aSpot->mAge == PottedPlantAge::PLANTAGE_MEDIUM ? 0.75f : 1.0f;
}

// ---- the gardens' spots --------------------------------------------------------------------------------------------

int NotZen_GridToPixelX(int theCol, int theRow)
{
    if (!IsMain())
    {
        for (int i = 0; i < 8; i++)
            if (Spots()[i].mCol == theCol && Spots()[i].mRow == theRow)
                return Spots()[i].mX;
        return 40 + theCol * 85;
    }
    int aX, aY;
    if (ZenGarden_GreenhouseSpot(theCol, theRow, aX, aY))
        return aX;
    // columns and rows without a spot: on in the same steps
    if (theCol >= COLS)
        return NotZen_GridToPixelX(COLS - 1, theRow) + (theCol - COLS + 1) * 85;
    return NotZen_GridToPixelX(std::clamp(theCol, 0, COLS - 1), ROWS - 1);
}

int NotZen_GridToPixelY(int theCol, int theRow)
{
    if (!IsMain())
    {
        for (int i = 0; i < 8; i++)
            if (Spots()[i].mCol == theCol && Spots()[i].mRow == theRow)
                return Spots()[i].mY;
        return LaneY(theRow);   // column 0 has no spots, so this is where the zombies walk
    }
    int aX, aY;
    if (ZenGarden_GreenhouseSpot(theCol, theRow, aX, aY))
        return aY;
    if (theRow >= ROWS)
        return NotZen_GridToPixelY(0, ROWS - 1) + (theRow - ROWS + 1) * 100;
    return NotZen_GridToPixelY(std::clamp(theCol, 0, COLS - 1), std::max(theRow, 0));
}

int NotZen_PixelToGridX(int theX, int theY)
{
    int aRow = NotZen_PixelToGridY(theX, theY);
    int aBest = 0;
    for (int c = 0; c <= COLS; c++)
        if (abs(NotZen_GridToPixelX(c, aRow) + 40 - theX) < abs(NotZen_GridToPixelX(aBest, aRow) + 40 - theX))
            aBest = c;
    return aBest;
}

int NotZen_PixelToGridY(int, int theY)
{
    if (!IsMain())
    {
        int aBest = 0;
        for (int r = 1; r < ROWS; r++)
            if (abs(LaneY(r) + 40 - theY) < abs(LaneY(aBest) + 40 - theY))
                aBest = r;
        return aBest;
    }
    return std::clamp((theY - 70) / 100, 0, ROWS - 1);
}
