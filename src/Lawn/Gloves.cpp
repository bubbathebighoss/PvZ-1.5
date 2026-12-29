// PvZ 1.5 (v5.86, Bubba): the Separate, Exchange, Take and Heal gloves. See Gloves.h.
#include "Gloves.h"
#include "ShovelTools.h"
#include "ArmorPumpkin.h"
#include "ArmorTitans.h"
#include "Board.h"
#include "ChardGuard.h"
#include "Coin.h"
#include "FusionLab.h"
#include "GatlingTurret.h"
#include "Gods.h"
#include "JuggerNut.h"
#include "LightningReed.h"
#include "Paintbrush.h"
#include "Plant.h"
#include "Primal.h"
#include "PuffPack.h"
#include "SeedPacket.h"
#include "../LawnApp.h"
#include "../GameConstants.h"
#include "../Resources.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpParticle.h"
#include <algorithm>
#include <format>

using namespace Sexy;

namespace
{
    using ST = SeedType;

    // what comes out of mWhole: mStays stands where he stood, mGiven come as seed packets
    struct Split
    {
        SeedType mWhole, mStays;
        SeedType mGiven[2] = { ST::SEED_NONE, ST::SEED_NONE };
    };
    const Split kSplits[] = {
        // upgrades: the plant they went on stays, the upgrade is given back
        { ST::SEED_GATLINGPEA,       ST::SEED_REPEATER,       { ST::SEED_GATLINGPEA, ST::SEED_NONE } },
        { ST::SEED_WINTERMELON,      ST::SEED_MELONPULT,      { ST::SEED_WINTERMELON, ST::SEED_NONE } },
        { ST::SEED_TWINSUNFLOWER,    ST::SEED_SUNFLOWER,      { ST::SEED_TWINSUNFLOWER, ST::SEED_NONE } },
        { ST::SEED_SPIKEROCK,        ST::SEED_SPIKEWEED,      { ST::SEED_SPIKEROCK, ST::SEED_NONE } },
        { ST::SEED_GOLD_MAGNET,      ST::SEED_MAGNETSHROOM,   { ST::SEED_GOLD_MAGNET, ST::SEED_NONE } },
        { ST::SEED_GLOOMSHROOM,      ST::SEED_FUMESHROOM,     { ST::SEED_GLOOMSHROOM, ST::SEED_NONE } },
        { ST::SEED_CATTAIL,          ST::SEED_LILYPAD,        { ST::SEED_CATTAIL, ST::SEED_NONE } },
        { ST::SEED_ELECTRIC_CATTAIL, ST::SEED_LILYPAD,        { ST::SEED_ELECTRIC_CATTAIL, ST::SEED_NONE } },
        { ST::SEED_GIGA_CATTAIL,     ST::SEED_LILYPAD,        { ST::SEED_GIGA_CATTAIL, ST::SEED_NONE } },
        { ST::SEED_SCYLLA,           ST::SEED_LILYPAD,        { ST::SEED_SCYLLA, ST::SEED_NONE } },
        { ST::SEED_COLDSLAW_PULT,    ST::SEED_CABBAGEPULT,    { ST::SEED_COLDSLAW_PULT, ST::SEED_NONE } },
        { ST::SEED_MACADAMIA,        ST::SEED_PUFFSHROOM,     { ST::SEED_MACADAMIA, ST::SEED_NONE } },
        { ST::SEED_COBCANNON,        ST::SEED_KERNELPULT,     { ST::SEED_COBCANNON, ST::SEED_NONE } },   // one on each of his tiles
        { ST::SEED_CHRONO_PEA,       ST::SEED_PEASHOOTER,     { ST::SEED_CHRONO_ORB, ST::SEED_NONE } },
        { ST::SEED_LUMOS_PEA,        ST::SEED_CHRONO_PEA,     { ST::SEED_LUMOS_PEA, ST::SEED_NONE } },
        { ST::SEED_JACK_UMBRELLA,    ST::SEED_UMBRELLA,       { ST::SEED_JACK_BOX, ST::SEED_NONE } },
        // Cob Cannons with something in them
        { ST::SEED_CRYO_CANNON,      ST::SEED_COBCANNON,      { ST::SEED_ICESHROOM, ST::SEED_NONE } },
        { ST::SEED_PYRO_CANNON,      ST::SEED_COBCANNON,      { ST::SEED_JALAPENO, ST::SEED_NONE } },
        { ST::SEED_KERNEL_PEA,       ST::SEED_COBCANNON,      { ST::SEED_GATLING_TURRET, ST::SEED_NONE } },   // v5.85
        { ST::SEED_KERNEL_NUT,       ST::SEED_COBCANNON,      { ST::SEED_JUGGER_NUT, ST::SEED_NONE } },   // v5.94
        { ST::SEED_KERNEL_MAW,       ST::SEED_COBCANNON,      { ST::SEED_TITAN_CHOMPER, ST::SEED_NONE } },
        { ST::SEED_BRUTTER_SHROOM,   ST::SEED_COBCANNON,      { ST::SEED_BROOD_SHROOM, ST::SEED_NONE } },   // v5.97
        { ST::SEED_CABBAGE_KERNEL,   ST::SEED_COBCANNON,      { ST::SEED_CABBAGE_CANNON, ST::SEED_NONE } },
        { ST::SEED_KERNEL_CANNON,    ST::SEED_COBCANNON,      { ST::SEED_MELON_CANNON, ST::SEED_NONE } },
        // titans made of two
        { ST::SEED_TANK_MAW,         ST::SEED_TITAN_CHOMPER,  { ST::SEED_GATLING_TURRET, ST::SEED_NONE } },
        { ST::SEED_PEANUT_TITAN,     ST::SEED_JUGGER_NUT,     { ST::SEED_GATLING_TURRET, ST::SEED_NONE } },
        { ST::SEED_CHOMPIZILLA,      ST::SEED_JUGGER_NUT,     { ST::SEED_TITAN_CHOMPER, ST::SEED_NONE } },
        { ST::SEED_JUGGERBOARD,      ST::SEED_JUGGER_NUT,     { ST::SEED_BROOD_SHROOM, ST::SEED_NONE } },
        { ST::SEED_FORCE_SHROOM,     ST::SEED_BROOD_SHROOM,   { ST::SEED_GATLING_TURRET, ST::SEED_NONE } },
        { ST::SEED_ANGLER_SHROOM,    ST::SEED_BROOD_SHROOM,   { ST::SEED_TITAN_CHOMPER, ST::SEED_NONE } },
        { ST::SEED_MELON_TANK,       ST::SEED_JUGGER_NUT,     { ST::SEED_MELON_CANNON, ST::SEED_NONE } },
        { ST::SEED_GATLING_CANNON,   ST::SEED_MELON_CANNON,   { ST::SEED_GATLING_TURRET, ST::SEED_NONE } },
        { ST::SEED_CHOMPOMELON,      ST::SEED_MELON_CANNON,   { ST::SEED_TITAN_CHOMPER, ST::SEED_NONE } },
        { ST::SEED_BROAD_CANNON,     ST::SEED_BROOD_SHROOM,   { ST::SEED_MELON_CANNON, ST::SEED_NONE } },
        { ST::SEED_CABBAGE_BARRAGE,  ST::SEED_CABBAGE_CANNON, { ST::SEED_GATLING_TURRET, ST::SEED_NONE } },
        { ST::SEED_CABBAGE_TANK,     ST::SEED_JUGGER_NUT,     { ST::SEED_CABBAGE_CANNON, ST::SEED_NONE } },
        { ST::SEED_BROOD_CANNON,     ST::SEED_BROOD_SHROOM,   { ST::SEED_CABBAGE_CANNON, ST::SEED_NONE } },
        { ST::SEED_SALAD_CANNON,     ST::SEED_MELON_CANNON,   { ST::SEED_CABBAGE_CANNON, ST::SEED_NONE } },
        { ST::SEED_CABBAGE_MAW,      ST::SEED_TITAN_CHOMPER,  { ST::SEED_CABBAGE_CANNON, ST::SEED_NONE } },
        { ST::SEED_CROWN_PUMPKIN,    ST::SEED_ARMOR_PUMPKIN,  { ST::SEED_ARMOR_PUMPKIN, ST::SEED_NONE } },   // v5.96
        // pumpkin titans: the Armor Pumpkin stays around whoever is in him
        { ST::SEED_GATLING_PUMPKIN,  ST::SEED_ARMOR_PUMPKIN,  { ST::SEED_GATLING_TURRET, ST::SEED_NONE } },
        { ST::SEED_CHOMP_O_LANTERN,  ST::SEED_ARMOR_PUMPKIN,  { ST::SEED_TITAN_CHOMPER, ST::SEED_NONE } },
        { ST::SEED_JUGGER_PUMPKIN,   ST::SEED_ARMOR_PUMPKIN,  { ST::SEED_JUGGER_NUT, ST::SEED_NONE } },
        { ST::SEED_BROODKIN,         ST::SEED_ARMOR_PUMPKIN,  { ST::SEED_BROOD_SHROOM, ST::SEED_NONE } },
        { ST::SEED_PUMPKIN_CANNON,   ST::SEED_ARMOR_PUMPKIN,  { ST::SEED_MELON_CANNON, ST::SEED_NONE } },
        { ST::SEED_CABBAGE_PUMPKIN,  ST::SEED_ARMOR_PUMPKIN,  { ST::SEED_CABBAGE_CANNON, ST::SEED_NONE } },
        { ST::SEED_BUTTER_PUMPKIN,   ST::SEED_COBCANNON,      { ST::SEED_ARMOR_PUMPKIN, ST::SEED_NONE } },
    };

    constexpr int PACKET_APART = 62;   // px between two seed packets

    bool gRearranging = false;

    // the seed this plant is: a titan and everything else built on another plant is itself, not what's underneath
    SeedType FormOf(const Plant* thePlant)
    {
        if (thePlant->mMegaGatling)
            return ST::SEED_MEGA_GATLING;
        if (thePlant->mSkyPot)
            return ST::SEED_SKY_POT;
        if (thePlant->mMegaFusion != ST::SEED_NONE && Primal_BaseSeed(thePlant->mMegaFusion) == thePlant->mSeedType)
            return thePlant->mMegaFusion;
        return thePlant->mSeedType;
    }

    // a plant fused into her that Separate and Take give back
    SeedType FusedIn(const Plant* thePlant)
    {
        if (thePlant->mMegaGatling)
            return thePlant->mMegaFusion;
        switch (thePlant->mScyllaFuse)
        {
        case SCYLLA_FUSE_ICE:    return thePlant->mKraken ? ST::SEED_NONE : ST::SEED_ICESHROOM;
        case SCYLLA_FUSE_FIRE:   return thePlant->mKraken ? ST::SEED_NONE : ST::SEED_JALAPENO;
        case SCYLLA_FUSE_DOOM:   return thePlant->mKraken ? ST::SEED_NONE : ST::SEED_DOOMSHROOM;
        case SCYLLA_FUSE_KELP:   return thePlant->mKraken ? ST::SEED_NONE : ST::SEED_TANGLEKELP;
        case SCYLLA_FUSE_PIERCE: return thePlant->mKraken ? ST::SEED_NONE : ST::SEED_CATTAIL;
        default:                 return ST::SEED_NONE;
        }
    }

    const Split* SplitOf(SeedType theSeed)
    {
        for (const Split& aSplit : kSplits)
            if (aSplit.mWhole == theSeed)
                return &aSplit;
        return nullptr;
    }

    // a level that hands out plants instead of selling them
    bool PlantsAreFree(Board* theBoard)
    {
        return theBoard->HasConveyorBeltSeedBank() || theBoard->mApp->IsScaryPotterLevel();
    }

    // v5.87 (Bubba): the seed packets of everything that went into it are ready again; true = one was still recharging
    bool ReadyPackets(Board* theBoard, const std::vector<SeedType>& theSeeds, bool theCopy)
    {
        if (theBoard->mApp->IsSlotMachineLevel())
            return false;   // those packets wait for the next spin
        bool aAny = false;
        for (int i = 0; i < theBoard->mSeedBank->mNumPackets; i++)
        {
            SeedPacket& aPacket = theBoard->mSeedBank->mSeedPackets[i];
            bool aImitater = aPacket.mPacketType == ST::SEED_IMITATER;
            SeedType aSeed = aImitater ? aPacket.mImitaterType : aPacket.mPacketType;
            if (aSeed == ST::SEED_NONE || aImitater != theCopy || aPacket.mActive || !aPacket.mRefreshing ||
                std::find(theSeeds.begin(), theSeeds.end(), aSeed) == theSeeds.end())
                continue;
            aPacket.mRefreshCounter = 0;
            aPacket.mRefreshing = false;
            aPacket.Activate();
            aPacket.FlashIfReady();
            aAny = true;
        }
        return aAny;
    }

    void GivePackets(Board* theBoard, int theX, int theY, const std::vector<SeedType>& theSeeds)
    {
        int aFirst = theX - static_cast<int>(theSeeds.size() - 1) * PACKET_APART / 2;
        aFirst = std::clamp(aFirst, 20, std::max(20, LawnRight() - 60 - static_cast<int>(theSeeds.size() - 1) * PACKET_APART));
        for (size_t i = 0; i < theSeeds.size(); i++)
            if (Coin* aCoin = theBoard->AddCoin(aFirst + static_cast<int>(i) * PACKET_APART, theY, CoinType::COIN_USABLE_SEED_PACKET, CoinMotion::COIN_MOTION_FROM_PLANT))
            {
                aCoin->mUsableSeedType = theSeeds[i];
                aCoin->mFromGlove = true;
                aCoin->mVelX = 0.0f;   // so two of them never land on top of each other
            }
    }

    // puts a plant that was part of theOld on the lawn: it is as hurt as he was, on his side, and awake if he was
    struct Old
    {
        float mHealth;
        bool mHypno, mBackward, mCardboard, mAwake;
        explicit Old(const Plant* thePlant) :
            mHealth(std::clamp(static_cast<float>(thePlant->mPlantHealth) / std::max(1, thePlant->mPlantMaxHealth), 0.01f, 1.0f)),
            mHypno(thePlant->mSandboxHypno), mBackward(thePlant->mSandboxBackward), mCardboard(thePlant->mSandboxCardboard), mAwake(!thePlant->mIsAsleep) {}
    };

    Plant* PutBack(Board* theBoard, int theCol, int theRow, SeedType theSeed, const Old& theOld)
    {
        gRearranging = true;
        Plant* aPlant = theBoard->AddPlant(theCol, theRow, theSeed, ST::SEED_NONE);
        gRearranging = false;
        if (aPlant == nullptr)
            return nullptr;
        aPlant->mPlantHealth = std::max(1, static_cast<int>(aPlant->mPlantMaxHealth * theOld.mHealth));
        if (JuggerNut_IsTough(aPlant))
            JuggerNut_SyncHealth(aPlant);
        aPlant->mSandboxHypno = theOld.mHypno;
        aPlant->mSandboxBackward = theOld.mBackward;
        aPlant->mSandboxCardboard = theOld.mCardboard;
        if (theOld.mAwake && aPlant->StartsAsleep())
        {
            aPlant->mCoffeeAwake = true;
            aPlant->SetSleeping(false);
        }
        return aPlant;
    }

    void Poof(const Plant* thePlant, bool theWide)
    {
        thePlant->mApp->PlayFoley(FoleyType::FOLEY_POLEVAULT);
        thePlant->mApp->AddPvzpParticle(thePlant->mX + (theWide ? 80.0f : 40.0f), thePlant->mY + 40.0f, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_IMITATER_MORPH);
    }

    bool Wide(const Plant* thePlant) { return thePlant->mSeedType == ST::SEED_COBCANNON || ArmorPumpkin_Armored(thePlant); }

    // why no glove can take that one right now; nullptr = it can
    const char* Busy(Plant* thePlant)
    {
        if (thePlant->mSandboxHypno)
            return "That one isn't on your side";
        if (thePlant->NotOnGround() || thePlant->mJicamaTicks > 0 || thePlant->mState == PlantState::STATE_DOINGSPECIAL || thePlant->mLumeTicks > 0 ||
            (thePlant->mSeedType == ST::SEED_SQUASH && thePlant->mState != PlantState::STATE_NOTREADY))
            return "Too late, that one is busy";
        return nullptr;
    }

    bool HoldsSomebody(Board* theBoard, const Plant* thePlant)   // a pot or pad with something on it
    {
        PlantsOnLawn aOn;
        theBoard->GetPlantsOnLawn(thePlant->mPlantCol, thePlant->mRow, &aOn);
        return (thePlant == aOn.mUnderPlant || thePlant == aOn.mUnderPlant2) && (aOn.mNormalPlant || aOn.mPumpkinPlant || aOn.mFlyingPlant);
    }

    bool ArmorHoldsSomebody(Board* theBoard, const Plant* thePlant, bool theOnlyWide)
    {
        for (int aCol = thePlant->mPlantCol; aCol <= thePlant->mPlantCol + 1; aCol++)
        {
            PlantsOnLawn aOn;
            theBoard->GetPlantsOnLawn(aCol, thePlant->mRow, &aOn);
            if (aOn.mNormalPlant && aOn.mNormalPlant != thePlant && (!theOnlyWide || aOn.mNormalPlant->mSeedType == ST::SEED_COBCANNON))
                return true;
        }
        return false;
    }

    // everything that went into this one, as seed packets (theAll) or without the plants under an upgrade
    void Parts(SeedType theSeed, std::vector<SeedType>& theParts)
    {
        SeedType aMiddle, aSides;
        if (const Split* aSplit = SplitOf(theSeed))
        {
            Parts(aSplit->mStays, theParts);
            if (theSeed == ST::SEED_COBCANNON)
                Parts(aSplit->mStays, theParts);   // two Kernel-pults
            for (SeedType aGiven : aSplit->mGiven)
                if (aGiven == theSeed)
                    theParts.push_back(aGiven);    // the upgrade itself
                else if (aGiven != ST::SEED_NONE)
                    Parts(aGiven, theParts);
        }
        else if (Titan_Recipe(theSeed, aMiddle, aSides))
        {
            Parts(aSides, theParts);
            Parts(aMiddle, theParts);
            Parts(aSides, theParts);
            theParts.push_back(ST::SEED_JICAMAGICKER);
        }
        else
            theParts.push_back(theSeed);
    }

    bool SeparatePlant(Board* theBoard, Plant* thePlant)   // false = there is nothing to separate
    {
        LawnApp* aApp = theBoard->mApp;
        SeedType aForm = FormOf(thePlant);
        SeedType aFused = FusedIn(thePlant);
        int aX = thePlant->mX + (Wide(thePlant) ? 55 : 15), aY = thePlant->mY;
        int aCol = thePlant->mPlantCol, aRow = thePlant->mRow;
        if (aFused != ST::SEED_NONE)
        {
            Poof(thePlant, false);   // a fusion in a Mega Gatling Pea or in Scylla comes out first
            if (thePlant->mMegaGatling)
                thePlant->mMegaFusion = ST::SEED_NONE;
            else
                thePlant->mScyllaFuse = 0;
            GivePackets(theBoard, aX, aY, { aFused });
            ShovelTools_Used(theBoard, SHOVEL_TOOL_SEPARATE);
            return true;
        }
        if (thePlant->mKraken)
            return false;

        SeedType aMiddle, aSides;
        const Split* aSplit = SplitOf(aForm);
        bool aTrick = aSplit == nullptr && Titan_Recipe(aForm, aMiddle, aSides);
        if (aSplit == nullptr && !aTrick)
            return false;
        if (aForm == ST::SEED_BUTTER_PUMPKIN && ArmorHoldsSomebody(theBoard, thePlant, false))
        {
            ShovelTools_Hint(theBoard, "Move the plants out of him first");
            return true;
        }
        if (aForm == ST::SEED_ARMOR_PUMPKIN && ArmorHoldsSomebody(theBoard, thePlant, true))
        {
            ShovelTools_Hint(theBoard, "Move the titan out of him first");   // two Pumpkins can't go around one
            return true;
        }
        Old aOld(thePlant);
        Poof(thePlant, Wide(thePlant));
        thePlant->Die();
        std::vector<SeedType> aPackets;
        if (aTrick)
        {
            // Jicamagicker's trick backwards: there is only room for two of the three
            bool anArmor = aForm == ST::SEED_ARMOR_PUMPKIN;
            PutBack(theBoard, aCol, aRow, aSides, aOld);
            PutBack(theBoard, aCol + 1, aRow, anArmor ? aSides : aMiddle, aOld);
            aPackets = { anArmor ? aMiddle : aSides, ST::SEED_JICAMAGICKER };
        }
        else
        {
            PutBack(theBoard, aCol, aRow, aSplit->mStays, aOld);
            if (aForm == ST::SEED_COBCANNON)
                PutBack(theBoard, aCol + 1, aRow, aSplit->mStays, aOld);
            for (SeedType aGiven : aSplit->mGiven)
                if (aGiven != ST::SEED_NONE)
                    aPackets.push_back(aGiven);
        }
        GivePackets(theBoard, aX, aY, aPackets);
        aApp->PlayFoley(FoleyType::FOLEY_PLANT);
        ShovelTools_Used(theBoard, SHOVEL_TOOL_SEPARATE);
        return true;
    }
}

bool Gloves_Rearranging() { return gRearranging; }

int Gloves_SunCost(SeedType theSeed)
{
    std::vector<SeedType> aParts;
    Parts(theSeed, aParts);
    int aCost = 0;
    for (SeedType aPart : aParts)
        aCost += Plant::GetCost(aPart, ST::SEED_NONE);
    return aCost;
}

bool Gloves_SeparateMouseDown(Board* theBoard, int x, int y)
{
    Plant* aPlant = theBoard->ToolHitTest(x, y);
    if (aPlant == nullptr)
        return ShovelTools_Drop(theBoard);
    PlantsOnLawn aOn;
    theBoard->GetPlantsOnLawn(aPlant->mPlantCol, aPlant->mRow, &aOn);
    // the one under the mouse, or else the shell around it, or the plant in it
    const char* aWhy = nullptr;
    for (Plant* aTry : { aPlant, aOn.mPumpkinPlant, aOn.mNormalPlant })
    {
        if (aTry == nullptr || aTry->mDead)
            continue;
        const char* aBusy = Busy(aTry);
        if (aBusy == nullptr && aTry->mEndangered)
            aBusy = "That one is endangered!";
        if (aBusy)
        {
            if (aTry == aPlant)
                aWhy = aBusy;
            continue;
        }
        if (SeparatePlant(theBoard, aTry))
            return true;
    }
    ShovelTools_Hint(theBoard, aWhy ? aWhy : "Separate only works on titans and upgraded plants");
    return true;
}

// ---- Exchange ------------------------------------------------------------------------------------------
namespace
{
    enum Layer { LAYER_NORMAL, LAYER_PUMPKIN, LAYER_FLYING, LAYER_UNDER };

    Plant* InLayer(const PlantsOnLawn& theOn, Layer theLayer)
    {
        switch (theLayer)
        {
        case LAYER_PUMPKIN: return theOn.mPumpkinPlant;
        case LAYER_FLYING:  return theOn.mFlyingPlant;
        case LAYER_UNDER:   return theOn.mNormalPlant || theOn.mPumpkinPlant || theOn.mFlyingPlant ? nullptr : theOn.mUnderPlant;
        default:            return theOn.mNormalPlant;
        }
    }

    Layer LayerOf(Board* theBoard, Plant* thePlant)
    {
        PlantsOnLawn aOn;
        theBoard->GetPlantsOnLawn(thePlant->mPlantCol, thePlant->mRow, &aOn);
        return thePlant == aOn.mPumpkinPlant ? LAYER_PUMPKIN : thePlant == aOn.mFlyingPlant ? LAYER_FLYING :
            thePlant == aOn.mUnderPlant || thePlant == aOn.mUnderPlant2 ? LAYER_UNDER : LAYER_NORMAL;
    }

    const char* CantSwap(Plant* thePlant)
    {
        if (thePlant->mSeedType == ST::SEED_COBCANNON && !Titan_IsSeed(thePlant->mMegaFusion))
            return "A Cob Cannon is too heavy to swap";   // the Glove can't move him either
        if (Titan_IsGolden(thePlant->mMegaFusion))
            return "Only the Deluxe Glove can move that one";   // v5.96 (Bubba)
        return Busy(thePlant);
    }

    struct Move
    {
        Plant* mPlant;
        int mOldCol, mOldRow, mCol, mRow;
    };

    // everybody of that layer on theWidth tiles from theCol on; false = somebody sticks out of them, or can't be moved
    bool Collect(Board* theBoard, Layer theLayer, int theCol, int theRow, int theWidth, int theToCol, int theToRow, std::vector<Move>& theMoves)
    {
        if (theCol < 0 || theCol + theWidth > LawnCols())
            return false;
        for (int aCol = theCol; aCol < theCol + theWidth; aCol++)
        {
            PlantsOnLawn aOn;
            theBoard->GetPlantsOnLawn(aCol, theRow, &aOn);
            Plant* aPlant = InLayer(aOn, theLayer);
            if (aPlant == nullptr)
                continue;
            if (aPlant->mPlantCol < theCol || (Wide(aPlant) && aPlant->mPlantCol + 1 >= theCol + theWidth) || CantSwap(aPlant))
                return false;
            if (aPlant->mPlantCol != aCol)
                continue;   // the right half of one that is in the list already
            std::vector<Plant*> aPack = theLayer == LAYER_NORMAL && PuffPack_IsMember(aPlant) ? PuffPack_Members(theBoard, aCol, theRow) : std::vector<Plant*>{ aPlant };
            for (Plant* aMember : aPack)
                theMoves.push_back({ aMember, aCol, theRow, aCol - theCol + theToCol, theToRow });
        }
        return true;
    }

    bool CanAllMove(Board* theBoard, const std::vector<Move>& theMoves)
    {
        for (const Move& aMove : theMoves)
            aMove.mPlant->mPlantCol = -10;   // nobody is in the way of the others
        bool aOk = true;
        for (const Move& aMove : theMoves)
        {
            SeedType aSeed = ShovelTools_PlantedAs(aMove.mPlant);
            bool aCattails = aMove.mPlant->mSeedType == ST::SEED_CATTAIL && std::any_of(theMoves.begin(), theMoves.end(), [&](const Move& m)
                { return m.mOldCol == aMove.mCol && m.mOldRow == aMove.mRow && m.mPlant->mSeedType == ST::SEED_CATTAIL; });   // they used their Lily Pads up
            if (ArmorPumpkin_Armored(aMove.mPlant) ? ArmorPumpkin_Col(theBoard, aMove.mCol, aMove.mRow) != aMove.mCol :
                Wide(aMove.mPlant) && ArmorPumpkin_TitanCol(theBoard, aMove.mCol, aMove.mRow) != aMove.mCol)
                aOk = false;   // half of him would stick out of an Armor Pumpkin, or of a titan
            ArmorTitans_SetMoving(aMove.mPlant);
            if (aOk && !aCattails && theBoard->CanPlantAt(aMove.mCol, aMove.mRow, aSeed) != PlantingReason::PLANTING_OK)
                aOk = false;
            ArmorTitans_SetMoving(nullptr);
            if (!aOk)
                break;
        }
        for (const Move& aMove : theMoves)
            aMove.mPlant->mPlantCol = aMove.mOldCol;
        return aOk;
    }
}

bool Gloves_ExchangeMouseDown(Board* theBoard, int x, int y)
{
    LawnApp* aApp = theBoard->mApp;
    Plant* aHeld = ShovelTools_Held(theBoard);
    if (aHeld == nullptr)
    {
        Plant* aPlant = theBoard->ToolHitTest(x, y);
        if (aPlant == nullptr)
            return ShovelTools_Drop(theBoard);
        const char* aWhy = HoldsSomebody(theBoard, aPlant) ? "Move the plant on top of it first" : CantSwap(aPlant);
        if (aWhy)
        {
            ShovelTools_Hint(theBoard, aWhy);
            return true;
        }
        ShovelTools_Hold(theBoard, aPlant);
        aApp->PlayFoley(FoleyType::FOLEY_FLOOP);
        return true;
    }
    int aCol = theBoard->PlantingPixelToGridX(x, y, ST::SEED_PEASHOOTER);
    int aRow = theBoard->PlantingPixelToGridY(x, y, ST::SEED_PEASHOOTER);
    if (aCol < 0 || aRow < 0 || (aRow == aHeld->mRow && (aCol == aHeld->mPlantCol || (Wide(aHeld) && aCol == aHeld->mPlantCol + 1))))
        return ShovelTools_Drop(theBoard);   // back where it was
    if (const char* aWhy = CantSwap(aHeld))
    {
        ShovelTools_Hint(theBoard, aWhy);
        return true;
    }
    Layer aLayer = LayerOf(theBoard, aHeld);
    PlantsOnLawn aOn;
    theBoard->GetPlantsOnLawn(aCol, aRow, &aOn);
    Plant* aOther = InLayer(aOn, aLayer);
    if (aOther == nullptr)
    {
        ShovelTools_Hint(theBoard, aLayer == LAYER_PUMPKIN && aOn.mNormalPlant ? "A Pumpkin only swaps with another Pumpkin" :
            aLayer == LAYER_UNDER && aOn.mUnderPlant ? "A plant is on top of that one" : "Click another plant to swap with");
        return true;
    }
    if (const char* aWhy = CantSwap(aOther))
    {
        ShovelTools_Hint(theBoard, aWhy);
        return true;
    }

    // Two tiles swap with two tiles if one of them is a titan. The small one can be on either end of its two tiles
    int aWidth = Wide(aHeld) || Wide(aOther) ? 2 : 1;
    std::vector<Move> aMoves;
    bool aFound = false;
    for (int aShift = 0; aShift < aWidth && !aFound; aShift++)
    {
        int aFrom = aHeld->mPlantCol - (Wide(aHeld) ? 0 : aShift), aTo = Wide(aOther) ? aOther->mPlantCol : aCol - aShift;
        if (aShift > 0 && Wide(aHeld) && Wide(aOther))
            break;
        if (aHeld->mRow == aRow && std::abs(aFrom - aTo) < aWidth)
            continue;
        aMoves.clear();
        aFound = Collect(theBoard, aLayer, aFrom, aHeld->mRow, aWidth, aTo, aRow, aMoves) &&
            Collect(theBoard, aLayer, aTo, aRow, aWidth, aFrom, aHeld->mRow, aMoves) && CanAllMove(theBoard, aMoves);
    }
    if (!aFound)
    {
        ShovelTools_Hint(theBoard, aWidth == 2 ? "He needs 2 tiles he can go on, side by side" : "They can't swap: one of them can't go there");
        return true;
    }
    int aRecharge = ShovelTools_RechargeTicks(SHOVEL_TOOL_EXCHANGE);
    for (const Move& aMove : aMoves)
        aRecharge = std::max(aRecharge, Gods_GloveRecharge(aMove.mPlant, ShovelTools_RechargeTicks(SHOVEL_TOOL_EXCHANGE)));
    for (const Move& aMove : aMoves)
        theBoard->DoPlantingEffects(aMove.mCol, aMove.mRow, ShovelTools_MovePlant(theBoard, aMove.mPlant, aMove.mCol, aMove.mRow));
    ShovelTools_Used(theBoard, SHOVEL_TOOL_EXCHANGE, aRecharge);
    return true;
}

// ---- Take ------------------------------------------------------------------------------------------------
bool Gloves_TakeMouseDown(Board* theBoard, int x, int y)
{
    LawnApp* aApp = theBoard->mApp;
    Plant* aPlant = theBoard->ToolHitTest(x, y);
    if (aPlant == nullptr)
        return ShovelTools_Drop(theBoard);
    const char* aWhy = Busy(aPlant);
    if (aWhy == nullptr && aPlant->mEndangered)
        aWhy = "That one is endangered!";
    if (aWhy == nullptr && HoldsSomebody(theBoard, aPlant))
        aWhy = "Take the plant on top of it first";
    if (aWhy)
    {
        ShovelTools_Hint(theBoard, aWhy);
        return true;
    }
    SeedType aForm = aPlant->mCocoon ? ST::SEED_COCOON_SHROOM : FormOf(aPlant);
    SeedType aFused = FusedIn(aPlant);
    int aCount = Zaptail_Is(aPlant) ? aPlant->mZaptails : 1;
    int aX = aPlant->mX + (Wide(aPlant) ? 55 : 15), aY = aPlant->mY;
    if (PlantsAreFree(theBoard))
    {
        std::vector<SeedType> aPackets;
        if (Titan_IsSeed(aForm))
            aPackets.push_back(aForm);   // one packet for the whole titan
        else
            Parts(aForm, aPackets);
        for (int i = 1; i < aCount; i++)
            aPackets.push_back(aForm);
        if (aFused != ST::SEED_NONE)
            aPackets.push_back(aFused);
        if (!aPlant->mKraken)
            GivePackets(theBoard, aX, aY, aPackets);
    }
    else
    {
        int aSun = aPlant->mKraken ? 0 : FusionLab_Active() ? FusionLab_SunSpent(aForm) :
            Gloves_SunCost(aForm) * aCount + (aFused != ST::SEED_NONE ? Gloves_SunCost(aFused) : 0) + aPlant->mGigaLily * Plant::GetCost(ST::SEED_LILYPAD, ST::SEED_NONE);
        if (Paintbrush_Active())
            aSun = std::min(aSun, 25);   // that's what painting one costs
        theBoard->mSunMoney = std::min(theBoard->mSunMoney + aSun, 9990);   // not AddSunMoney: a refund is no energy in the Zombie Lab
        std::vector<SeedType> aSpent;
        if (!aPlant->mKraken)
        {
            if (FusionLab_Active())
                FusionLab_SeedsSpent(aForm, aSpent);
            else
                Parts(aForm, aSpent);
            if (aFused != ST::SEED_NONE)
                aSpent.push_back(aFused);
        }
        bool aReady = ReadyPackets(theBoard, aSpent, aPlant->mImitaterType == ST::SEED_IMITATER);   // after the sun, so the packet flashes
        theBoard->DisplayAdvice(std::format("+{} sun{}", aSun, aReady ? ", and it's ready to plant again" : ""), MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        aApp->PlayFoley(FoleyType::FOLEY_SUN);
    }
    aApp->PlayFoley(FoleyType::FOLEY_USE_SHOVEL);
    aPlant->Die();
    ShovelTools_Used(theBoard, SHOVEL_TOOL_TAKE);
    return true;
}

// ---- Heal ------------------------------------------------------------------------------------------------
bool Gloves_HealMouseDown(Board* theBoard, int x, int y)
{
    Plant* aClicked = theBoard->ToolHitTest(x, y);
    if (aClicked == nullptr)
        return ShovelTools_Drop(theBoard);
    if (aClicked->mSandboxHypno)
    {
        ShovelTools_Hint(theBoard, "That one isn't on your side");
        return true;
    }
    bool aHealed = false;
    int aLast = aClicked->mPlantCol + (Wide(aClicked) ? 1 : 0);
    for (Plant* aPlant : theBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->mRow != aClicked->mRow || aPlant->mSandboxHypno || aPlant->NotOnGround() ||
            aPlant->mPlantCol > aLast || aPlant->mPlantCol + (Wide(aPlant) ? 1 : 0) < aClicked->mPlantCol)
            continue;
        bool aLeaves = ChardGuard_Is(aPlant) && aPlant->mChardLeaves < CHARD_LEAVES;
        if (aPlant->mPlantHealth >= aPlant->mPlantMaxHealth && !aLeaves)
            continue;
        if (aLeaves)
            aPlant->mChardLeaves = CHARD_LEAVES;
        aPlant->mPlantHealth = std::max(aPlant->mPlantHealth, aPlant->mPlantMaxHealth);
        if (JuggerNut_IsTough(aPlant))
            JuggerNut_SyncHealth(aPlant);
        aPlant->mEatenFlashCountdown = std::max(aPlant->mEatenFlashCountdown, 60);
        theBoard->mApp->AddPvzpParticle(aPlant->mX + (Wide(aPlant) ? 80.0f : 40.0f), aPlant->mY + 40.0f, static_cast<int>(RenderLayer::RENDER_LAYER_TOP), ParticleEffect::PARTICLE_STARBURST);
        aHealed = true;
    }
    if (!aHealed)
    {
        ShovelTools_Hint(theBoard, "Nobody is hurt there");
        return true;
    }
    theBoard->mApp->PlaySample(SOUND_PLANTGROW);
    ShovelTools_Used(theBoard, SHOVEL_TOOL_HEAL);
    return true;
}
