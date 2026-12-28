// PvZ 1.5 (v3.92, Bubba): the Zombie Lab. See ZombieLab.h.
#include "ZombieLab.h"
#include "Gods.h"   // v4.01
#include "Purgatory.h"   // PvZ 1.5 (v4.17)
#include "widget/WidgetManager.h"   // v4.27: the aim highlight
#include "Board.h"
#include "Zombie.h"
#include "Cheats.h"
#include "Chrono.h"
#include "JackBalloon.h"
#include "Zombotany3.h"
#include "ZombotanyDeluxe.h"
#include "ZombieMaker.h"
#include "SandboxTiles.h"
#include "Challenge.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/Reanimator.h"
#include "../PvzpLib/PvzpFoley.h"
#include "Plant.h"
#include "../Resources.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include <algorithm>
#include <cmath>
#include <format>
#include <string>
#include <vector>

using namespace Sexy;

namespace
{
    struct Pick { ZombieType mType; int mWeight; int mFromWave; };
    // Weights are guesses. Basic Zombies are rolled again as they come: some stay plain, some are Chrono Zombies,
    // the rest are Zombotany Deluxe plant zombies. Peashooter / Jack-in-the-Box / Imp bodies become plant zombies too,
    // and every Catapult Zombie is a Jack in the Ball-oon.
    const Pick kPicks[] = {
        { ZombieType::ZOMBIE_NORMAL,          30, 0 },
        { ZombieType::ZOMBIE_TRAFFIC_CONE,     8, 0 },
        { ZombieType::ZOMBIE_PAIL,             5, 2 },
        { ZombieType::ZOMBIE_DOOR,             5, 2 },
        { ZombieType::ZOMBIE_PEA_HEAD,        14, 0 },
        { ZombieType::ZOMBIE_WALLNUT_HEAD,     7, 0 },
        { ZombieType::ZOMBIE_SQUASH_HEAD,      5, 2 },
        { ZombieType::ZOMBIE_JACK_IN_THE_BOX,  4, 3 },   // Cherry Bomb Zombies
        { ZombieType::ZOMBIE_IMP,              4, 2 },   // Puff-shroom Zombies
        { ZombieType::ZOMBIE_JALAPENO_HEAD,    3, 4 },
        { ZombieType::ZOMBIE_GATLING_HEAD,     4, 4 },
        { ZombieType::ZOMBIE_TALLNUT_HEAD,     3, 5 },
        { ZombieType::ZOMBIE_CATAPULT,         3, 4 },   // Jack in the Ball-oon Zombies
    };
    constexpr int CHRONO_CHANCE = 18;   // % of the wave Basic Zombies (a guess)
    constexpr int PLAIN_CHANCE = 30;    // % that stay Basic Zombies
}

void ZombieLab_OverrideWaves(Board* theBoard)
{
    if (!Cheats_IsZombieLab())
        return;
    int aRoundWaves = 0;   // v3.94: in Zombie Lab Endless the later rounds get the harder zombies from the start
    if (ZombieLab_Endless() && theBoard->mChallenge)
        aRoundWaves = std::max(0, static_cast<int>(theBoard->mChallenge->mSurvivalStage)) * theBoard->mNumWaves;
    for (int aW = 0; aW < theBoard->mNumWaves && aW < MAX_ZOMBIE_WAVES; aW++)
    {
        int w = Gods_HarderWaves(theBoard, aW + aRoundWaves);   // v4.01: The Gods gets the harder zombies sooner
        int aTotal = 0;
        for (const Pick& aPick : kPicks)
            if (w >= aPick.mFromWave)
                aTotal += aPick.mWeight;
        for (int i = 0; i < MAX_ZOMBIES_IN_WAVE && theBoard->mZombiesInWave[aW][i] != ZombieType::ZOMBIE_INVALID; i++)
        {
            ZombieType& aType = theBoard->mZombiesInWave[aW][i];
            if (aType == ZombieType::ZOMBIE_FLAG)
                continue;   // the flag still marks the huge waves
            int aRoll = Sexy::Rand(aTotal);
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
            theBoard->mZombieAllowed[aType] = true;
        }
    }
}

void ZombieLab_OnZombieInit(Zombie* theZombie)
{
    if (!Cheats_IsZombieLab() || theZombie->mBoard == nullptr ||
        (theZombie->mFromWave < 0 && theZombie->mFromWave != Zombie::ZOMBIE_WAVE_CUTSCENE))
        return;   // the zombies out of a Chrono Zombie's portal (and the Sunflower Zombies' children) stay plain
    if (theZombie->mZTDeluxe != ZTD_NONE || theZombie->mZombotany3 != 0 || theZombie->mChrono || theZombie->mJackBalloon)
        return;
    switch (theZombie->mZombieType)
    {
    case ZombieType::ZOMBIE_CATAPULT:
        JackBalloon_Make(theZombie);
        break;
    case ZombieType::ZOMBIE_NORMAL:
    {
        int aRoll = Sexy::Rand(100);
        if (aRoll < CHRONO_CHANCE && theZombie->mFromWave >= 2)
            Chrono_Make(theZombie);
        else if (aRoll >= 100 - PLAIN_CHANCE)
            break;   // some normal zombies (Bubba)
        else
            ZombotanyDeluxe_MakeRandom(theZombie);
        break;
    }
    case ZombieType::ZOMBIE_PEA_HEAD:
        ZombotanyDeluxe_MakeRandom(theZombie);
        break;
    case ZombieType::ZOMBIE_JACK_IN_THE_BOX:
    case ZombieType::ZOMBIE_IMP:
        ZombotanyDeluxe_MakeRandom(theZombie);
        break;
    default:
        break;
    }
}

// ---- v3.93 (Bubba): ambush portals, the energy bar, shields and lasers ----------------------------------------------
namespace
{
    constexpr int   PORTAL_JUMP_AT = 90;      // ticks after it opens that the zombie jumps out
    constexpr int   PORTAL_CLOSE_AT = 150;    // then it closes
    constexpr int   JUMP_TICKS = 30;
    // v4.17: Zombie Purgatory saves energy up for its upgrades (a higher cap) and can make a click cheaper
    float EnergyMax() { return Purgatory_Active() ? PURGATORY_ENERGY_MAX : 500.0f; }
    float EnergyCost() { return Purgatory_CheapPower() ? 150.0f : 250.0f; }   // Bubba: "for 250 you can click a tile"
    constexpr int   PLAY_WINDOW = 600;        // every 6 s with no plant lost and no zombie far in: a bonus
    constexpr float PLAY_BONUS = 5.0f;
    constexpr int   SHIELD_TICKS = 1500;      // 15 s (a guess)
    constexpr int   LASER_TICKS = 50;         // how long the beam is drawn
    constexpr int   LASER_DAMAGE = 1800;      // like a Spikeweed popping a Zomboni (a guess)
    const Sexy::Rect kBar(20, 566, 260, 24);  // bottom-left (a guess)

    struct Portal
    {
        int           mCol, mRow, mTimer;
        ReanimationID mReanim;
        ZombieType    mType;
        ZombieID      mZombie;
        bool          mClosing;
    };
    struct Shield { int mCol, mTimer; };
    struct Laser  { int mRow, mTimer; };

    Board*              gLabBoard = nullptr;
    std::vector<Portal> gPortals;
    std::vector<Shield> gShields;
    std::vector<Laser>  gLasers;
    float               gEnergy = 0.0f;
    bool                gArmed = false;
    int                 gAim = 0;   // v4.27: with Zombie Purgatory's Selected Energy, 0 = COLUMN (shield), 1 = ROW (laser)
    int                 gPlayTimer = 0;
    int                 gPlantsEatenAt = 0;

    bool Playing(Board* theBoard)
    {
        return Cheats_IsZombieLab() && theBoard && theBoard->mApp->mGameScene == GameScenes::SCENE_PLAYING;
    }

    void AddEnergy(float theAmount)
    {
        gEnergy = std::clamp(gEnergy + theAmount, 0.0f, EnergyMax());
    }

    float PortalX(Board* theBoard, int theCol) { return theBoard->GridToPixelX(theCol, 0) - LAWN_XMIN - 6.0f; }
    float PortalY(Board* theBoard, int theCol, int theRow) { return theBoard->GridToPixelY(theCol, theRow) - 65.0f; }

    void OpenPortal(Board* theBoard, int theCol, int theRow, ZombieType theType)
    {
        ReanimatorEnsureDefinitionLoaded(ReanimationType::REANIM_PORTAL_CIRCLE, true);
        Reanimation* aReanim = theBoard->mApp->AddReanimation(PortalX(theBoard, theCol), PortalY(theBoard, theCol, theRow), 0, ReanimationType::REANIM_PORTAL_CIRCLE);
        Portal p{ theCol, theRow, 0, ReanimationID::REANIMATIONID_NULL, theType, ZombieID::ZOMBIEID_NULL, false };
        if (aReanim)
        {
            aReanim->mIsAttachment = true;   // updated and drawn here
            aReanim->PlayReanim("anim_appear", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 0, 12.0f);
            p.mReanim = theBoard->mApp->ReanimationGetID(aReanim);
        }
        theBoard->mApp->PlayFoley(FoleyType::FOLEY_PORTAL);
        gPortals.push_back(p);
    }

    void FirePortalZombie(Board* theBoard, Portal& p)
    {
        Zombie* aZombie = theBoard->AddZombieInRow(p.mType, p.mRow, Zombie::ZOMBIE_WAVE_DEBUG);   // stays a plain zombie
        if (aZombie == nullptr)
            return;
        aZombie->mPosX = theBoard->GridToPixelX(p.mCol, p.mRow) - 15.0f;
        aZombie->mX = static_cast<int>(aZombie->mPosX);
        aZombie->mAltitude = 0.0f;
        p.mZombie = static_cast<ZombieID>(theBoard->mZombies.DataArrayGetID(aZombie));
        theBoard->mApp->PlayFoley(FoleyType::FOLEY_GRAVESTONE_RUMBLE);
    }

    void UpdatePortals(Board* theBoard)
    {
        for (auto it = gPortals.begin(); it != gPortals.end();)
        {
            Portal& p = *it;
            p.mTimer++;
            Reanimation* aReanim = theBoard->mApp->ReanimationTryToGet(p.mReanim);
            if (aReanim)
            {
                if (!p.mClosing && aReanim->mLoopType == ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD && aReanim->mLoopCount > 0)
                    aReanim->PlayReanim("anim_pulse", ReanimLoopType::REANIM_LOOP, 0, 12.0f);
                aReanim->Update();
            }
            if (p.mTimer == PORTAL_JUMP_AT)
                FirePortalZombie(theBoard, p);
            if (p.mTimer > PORTAL_JUMP_AT && p.mTimer <= PORTAL_JUMP_AT + JUMP_TICKS)
            {
                // "a zombie jumps out": a hop up and forward out of the portal
                if (Zombie* aZombie = theBoard->mZombies.DataArrayTryToGet(p.mZombie))
                {
                    float t = (p.mTimer - PORTAL_JUMP_AT) / static_cast<float>(JUMP_TICKS);
                    aZombie->mAltitude = std::sin(t * 3.14159f) * 45.0f;
                    aZombie->mPosX -= 1.2f;
                    aZombie->mX = static_cast<int>(aZombie->mPosX);
                }
            }
            if (p.mTimer == PORTAL_CLOSE_AT)
            {
                p.mClosing = true;
                if (aReanim)
                    aReanim->PlayReanim("anim_dissapear", ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 0, 12.0f);
            }
            bool aGone = p.mClosing && (aReanim == nullptr || aReanim->mLoopCount > 0 || p.mTimer > PORTAL_CLOSE_AT + 120);
            if (aGone)
            {
                if (aReanim)
                    aReanim->ReanimationDie();
                it = gPortals.erase(it);
            }
            else
                ++it;
        }
    }

    bool PortalAt(int theCol, int theRow)
    {
        for (const Portal& p : gPortals)
            if (p.mCol == theCol && p.mRow == theRow)
                return true;
        return false;
    }

    bool ShieldOn(int theCol)
    {
        for (const Shield& s : gShields)
            if (s.mCol == theCol)
                return true;
        return false;
    }

    void FireLaser(Board* theBoard, int theRow)
    {
        for (Zombie* aZombie : theBoard->mZombies)
        {
            if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mMindControlled || aZombie->mRow != theRow ||
                aZombie->mZombieType == ZombieType::ZOMBIE_BOSS)
                continue;
            aZombie->TakeDamage(LASER_DAMAGE, 0U);
        }
        gLasers.push_back({ theRow, LASER_TICKS });
        theBoard->mApp->PlayFoley(FoleyType::FOLEY_THUNDER);
        theBoard->ShakeBoard(3, -4);
    }

    void UpdateShields(Board* theBoard)
    {
        for (auto it = gShields.begin(); it != gShields.end();)
        {
            int aCol = it->mCol;
            // the plants in the column can't be hurt while it's up
            for (Plant* aPlant : theBoard->mPlants)
                if (!aPlant->mDead && aPlant->mPlantCol == aCol && aPlant->mPlantHealth < aPlant->mPlantMaxHealth)
                    aPlant->mPlantHealth = aPlant->mPlantMaxHealth;
            // and zombies can't walk through it (its wall is the column's right edge; where a zombie's front is, a guess)
            float aWall = static_cast<float>(theBoard->GridToPixelX(aCol + 1, 0));
            for (Zombie* aZombie : theBoard->mZombies)
            {
                if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mMindControlled || aZombie->mZombieType == ZombieType::ZOMBIE_BOSS)
                    continue;
                float aFront = aZombie->mPosX + 36.0f;
                if (aFront < aWall && aFront > aWall - 30.0f)
                {
                    aZombie->mPosX = aWall - 36.0f;
                    aZombie->mX = static_cast<int>(aZombie->mPosX);
                }
            }
            if (--it->mTimer <= 0)
                it = gShields.erase(it);
            else
                ++it;
        }
        for (auto it = gLasers.begin(); it != gLasers.end();)
        {
            if (--it->mTimer <= 0)
                it = gLasers.erase(it);
            else
                ++it;
        }
    }
}


// ---- v3.94 (Bubba): Zombie Lab Endless, Dr. Zomboss and the events every 3 waves ------------------------------------
static bool gLabEndless = false;

bool ZombieLab_Endless()
{
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    return gLabEndless && aApp && aApp->mGameMode == GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_1;
}

void ZombieLab_StartEndless(LawnApp* theApp, bool theGods, bool thePurgatory)
{
    Cheats_ClearModeVariants();
    gLabEndless = true;
    Gods_SetMode(theGods);
    Purgatory_SetMode(thePurgatory);   // v4.17   // v4.01: The Gods is Zombie Lab Endless without Zomboss and events
    theApp->KillGameSelector();
    theApp->PreNewGame(GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_1, true);   // its own save file, see GetSavedGameName
}

void ZombieLab_ClearEndless()
{
    gLabEndless = false;
    Gods_SetMode(false);   // v4.01
    Purgatory_SetMode(false);   // v4.17
}

bool ZombieLab_KeepMusic()
{
    return ZombieLab_Endless();
}

namespace
{
    constexpr int EVENT_EVERY = 3;   // Bubba: "every 3 waves zomboss will come, and a random event will happen" (v3.95: huge waves)

    int  gEventId = -1;      // index in kEvents, -1 none
    int  gEventEndsAt = 0;   // the huge wave (counted over every round, from 1) that ends it: "they last for 1 wave" (v3.95: until the next huge wave)
    int  gFogRow = -1;       // the fog machine's lane
    int  gLastTotalWave = 0;

    void TideStart(Board* theBoard)
    {
        SandboxTiles_TideIn(theBoard, LawnCols() - 5, LawnCols() - 3);   // "tide coming in to collum 3-5", counted from the zombie side (Bubba)
        theBoard->mApp->PlayFoley(FoleyType::FOLEY_PLANT_WATER);
        theBoard->mApp->PlayFoley(FoleyType::FOLEY_ZOMBIESPLASH);
    }
    void TideEnd(Board* theBoard)
    {
        SandboxTiles_TideOut(theBoard);
    }
    void FogStart(Board* theBoard)
    {
        gFogRow = 2;   // "the middle tile 1st collum" (the 3rd of 5 lanes; the 1st column from the zombie side)
        SandboxTiles_FogMachineIn(theBoard, gFogRow);
        theBoard->mApp->PlayFoley(FoleyType::FOLEY_THUNDER);
    }
    void FogEnd(Board* theBoard)
    {
        SandboxTiles_FogMachineOut(theBoard);
        gFogRow = -1;
    }

    struct LabEvent
    {
        const char* mName;
        const char* mMessage;
        void      (*mStart)(Board*);
        void      (*mEnd)(Board*);
    };
    // To add an event: a row here (its name, its message, what it does when it starts and when its wave is over)
    const LabEvent kEvents[] = {
        { "TIDE",        "Dr. Zomboss is here, and the tide is coming in! Only a Tall-nut can stand in it.", TideStart, TideEnd },
        { "FOG MACHINE", "Dr. Zomboss is here, with a fog machine! Only a Plantern can see through it.",    FogStart,  FogEnd  },
    };
    constexpr int NUM_EVENTS = sizeof(kEvents) / sizeof(kEvents[0]);

    void EndEvent(Board* theBoard)
    {
        if (gEventId >= 0 && gEventId < NUM_EVENTS && theBoard)
            kEvents[gEventId].mEnd(theBoard);
        gEventId = -1;
    }

    bool BossAlive(Board* theBoard)
    {
        for (Zombie* aZombie : theBoard->mZombies)
            if (!aZombie->mDead && aZombie->mZombieType == ZombieType::ZOMBIE_BOSS)
                return true;
        return false;
    }

    void EndlessWave(Board* theBoard, int theWave)
    {
        // v3.95 (Bubba: "i meant 3 huge waves"): counted in huge (flag) waves over every round
        if (!theBoard->IsFlagWave(theWave))
            return;
        int aRound = theBoard->mChallenge ? std::max(0, static_cast<int>(theBoard->mChallenge->mSurvivalStage)) : 0;
        int aPerFlag = std::max(1, theBoard->GetNumWavesPerFlag());
        int aTotal = aRound * (theBoard->mNumWaves / aPerFlag) + (theWave + 1) / aPerFlag;
        gLastTotalWave = aTotal;
        if (Purgatory_Active())
            return;                        // v4.17: Zombie Purgatory has upgrades instead (no Zomboss, events or Lab plants)
        Gods_HugeWave(theBoard, aTotal);   // v4.01: every 3 huge waves a new god (The Gods) or Lab plant (Endless)
        if (Gods_Active())
            return;                        // v4.01: The Gods has no Zomboss and no events
        if (gEventId >= 0 && aTotal >= gEventEndsAt)
            EndEvent(theBoard);
        if (aTotal % EVENT_EVERY != 0)
            return;
        if (!BossAlive(theBoard))
            theBoard->AddZombieInRow(ZombieType::ZOMBIE_BOSS, 0, Zombie::ZOMBIE_WAVE_DEBUG);   // one at a time
        EndEvent(theBoard);
        gEventId = Sexy::Rand(NUM_EVENTS);
        gEventEndsAt = aTotal + 1;
        kEvents[gEventId].mStart(theBoard);
        theBoard->DisplayAdvice(kEvents[gEventId].mMessage, MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
    }

    void EndlessUpdate(Board* theBoard)
    {
        if (theBoard->mMainCounter % 50 != 0 || theBoard->StageHasPool())
            return;
        // after a reload the tide is gone (it isn't in the save), but its squares were saved as water: dry them
        if (gEventId < 0 || std::string(kEvents[gEventId].mName) != "TIDE")
        {
            for (int x = 0; x < MAX_GRID_SIZE_X; x++)
                for (int y = 0; y < MAX_GRID_SIZE_Y; y++)
                    if (theBoard->mGridSquareType[x][y] == GridSquareType::GRIDSQUARE_POOL && !SandboxTiles_IsTide(theBoard, x, y))
                        theBoard->mGridSquareType[x][y] = GridSquareType::GRIDSQUARE_GRASS;
        }
    }

    void DrawFogMachine(Board* theBoard, Graphics* g)
    {
        if (gFogRow < 0)
            return;
        // drawn shapes, no art: a steel box with a vent pointing at the zombies, a blinking light and puffs
        int aX = theBoard->GridToPixelX(LawnCols() - 1, gFogRow) + 14;   // the last column (zombie side), nozzle pointing at the house
        int aY = theBoard->GridToPixelY(LawnCols() - 1, gFogRow) + 30;
        Graphics aG(*g);
        aG.SetColorizeImages(false);
        aG.SetColor(Color(0, 0, 0, 70));
        aG.FillRect(aX + 2, aY + 58, 60, 8);
        aG.SetColor(Color(95, 100, 110));
        aG.FillRect(aX, aY + 10, 56, 50);
        aG.SetColor(Color(140, 146, 158));
        aG.FillRect(aX + 3, aY + 13, 50, 6);
        aG.SetColor(Color(60, 64, 72));
        aG.FillRect(aX - 10, aY + 22, 16, 20);   // the nozzle
        aG.SetColor(Color(35, 38, 45));
        for (int i = 0; i < 4; i++)
            aG.FillRect(aX + 18, aY + 26 + i * 8, 30, 3);   // vents
        bool aBlink = (theBoard->mMainCounter / 25) % 2 == 0;
        aG.SetColor(aBlink ? Color(255, 60, 50) : Color(110, 30, 30));
        aG.FillRect(aX + 6, aY + 2, 8, 8);
        for (int p = 0; p < 3; p++)
        {
            int t = (theBoard->mMainCounter + p * 30) % 90;
            int aAlpha = 180 - t * 2;
            int aSize = 8 + t / 4;
            aG.SetColor(Color(220, 225, 235, std::max(0, aAlpha)));
            aG.FillRect(aX - 12 - t - aSize, aY + 30 - aSize / 2 - (p - 1) * t / 6, aSize, aSize);
        }
    }
}

float ZombieLab_GetEnergy() { return gEnergy; }
void  ZombieLab_SetEnergy(float theEnergy) { gEnergy = std::clamp(theEnergy, 0.0f, EnergyMax()); }
void  ZombieLab_AddEnergy(float theEnergy) { AddEnergy(theEnergy); }

void ZombieLab_Reset()
{
    for (Portal& p : gPortals)   // (the old board may be gone, so through the app)
        if (gLawnApp)
            if (Reanimation* aReanim = gLawnApp->ReanimationTryToGet(p.mReanim))
                aReanim->ReanimationDie();
    gPortals.clear();
    gShields.clear();
    gLasers.clear();
    gEnergy = 0.0f;
    gArmed = false;
    gPlayTimer = 0;
    gPlantsEatenAt = 0;
    gLabBoard = nullptr;
    if (Cheats_IsZombieLab() || Cheats_IsLabMap())
        SandboxTiles_Reset();   // v3.94: no tide or fog left from another lawn
    gEventId = -1;      // v3.94 (the tiles go with the old board)
    gFogRow = -1;
    gLastTotalWave = 0;
}

void ZombieLab_Update(Board* theBoard)
{
    if (!Playing(theBoard))
        return;
    if (gLabBoard != theBoard)
    {
        gLabBoard = theBoard;
        gPlantsEatenAt = theBoard->mPlantsEaten;
    }
    UpdatePortals(theBoard);
    UpdateShields(theBoard);
    if (ZombieLab_Endless())
        EndlessUpdate(theBoard);   // v3.94
    // "overall how good you play": every 6 s with no plant lost and no zombie past the middle of the lawn
    if (++gPlayTimer >= PLAY_WINDOW)
    {
        gPlayTimer = 0;
        bool aFarIn = false;
        for (Zombie* aZombie : theBoard->mZombies)
            if (!aZombie->mDead && !aZombie->IsDeadOrDying() && !aZombie->mMindControlled && aZombie->mPosX < 300.0f)
                aFarIn = true;
        if (theBoard->mPlantsEaten == gPlantsEatenAt && !aFarIn && theBoard->mCurrentWave > 0)
            AddEnergy(PLAY_BONUS);
        gPlantsEatenAt = theBoard->mPlantsEaten;
    }
}

void ZombieLab_OnWave(Board* theBoard, int theWave)
{
    if (!Cheats_IsZombieLab())
        return;
    if (ZombieLab_Endless())
        EndlessWave(theBoard, theWave);   // v3.94: Dr. Zomboss and the events
    // v4.11 (Bubba: "the portals in zombie lab are unfair, make them like ambushes in the final wave"):
    // like the graves / pool rising in the game's own final waves, the portals only open in the
    // final wave (of each round in Endless and The Gods), all at once, on the zombie side (columns 6-9)
    bool aFlag = theBoard->IsFlagWave(theWave);
    if (theWave == theBoard->mNumWaves - 1)
    {
        int aCount = LawnLanes(theBoard->StageHas6Rows()) - 1;   // a guess
        static const ZombieType kTypes[] = { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_TRAFFIC_CONE, ZombieType::ZOMBIE_PAIL, ZombieType::ZOMBIE_DOOR };
        for (int n = 0; n < aCount; n++)
        {
            for (int aTry = 0; aTry < 30; aTry++)
            {
                int aCol = 5 + Sexy::Rand(4);
                int aRow = Sexy::Rand(LawnLanes(theBoard->StageHas6Rows()));
                if (theBoard->mPlantRow[aRow] == PlantRowType::PLANTROW_DIRT || theBoard->mPlantRow[aRow] == PlantRowType::PLANTROW_POOL ||
                    PortalAt(aCol, aRow) || theBoard->GetTopPlantAt(aCol, aRow, PlantPriority::TOPPLANT_ANY))
                    continue;
                OpenPortal(theBoard, aCol, aRow, kTypes[Sexy::Rand(4)]);
                break;
            }
        }
    }
    // v3.98: the Zombie Maker's saved zombies join the waves (all waves counted over the Endless rounds)
    int aAllWaves = theWave + (ZombieLab_Endless() && theBoard->mChallenge ? theBoard->mChallenge->mSurvivalStage * 30 : 0);
    ZombieMaker_LabWave(theBoard, aAllWaves, aFlag);
}

void ZombieLab_ZombieKilled(Zombie* theZombie)
{
    if (!Cheats_IsZombieLab() || theZombie->mMindControlled)
        return;
    AddEnergy(4.0f + 3.0f * GetZombieDefinition(theZombie->mZombieType).mZombieValue);   // bigger zombies give more (a guess)
}

void ZombieLab_SunGained(Board* theBoard, int theAmount)
{
    if (Playing(theBoard) && theAmount > 0)
        AddEnergy(theAmount / 5.0f);   // 25 sun = 5 energy (a guess)
}

bool ZombieLab_MouseDown(Board* theBoard, int x, int y, int theClickCount)
{
    if (!Playing(theBoard))
        return false;
    if (gArmed && theClickCount < 0)
    {
        gArmed = false;   // right click: never mind
        theBoard->mApp->PlaySample(Sexy::SOUND_TAP);
        return true;
    }
    if (kBar.Contains(x, y))
    {
        if (gEnergy < EnergyCost())
        {
            theBoard->mApp->PlaySample(Sexy::SOUND_BUZZER);
            return true;
        }
        if (Purgatory_SelectedEnergy())
        {
            // v4.27 (Bubba: "it lets you decide on column or row"): click the bar for COLUMN, again for ROW, again to cancel
            if (!gArmed) { gArmed = true; gAim = 0; }
            else if (gAim == 0) gAim = 1;
            else gArmed = false;
        }
        else
            gArmed = !gArmed;
        theBoard->ClearCursor();
        theBoard->mApp->PlaySample(Sexy::SOUND_TAP);
        return true;
    }
    if (!gArmed)
        return false;
    int aCol = theBoard->PixelToGridX(x, y);
    int aRow = theBoard->PixelToGridY(x, y);
    if (aCol < 0 || aRow < 0)
        return true;   // armed: a click off the lawn does nothing
    gArmed = false;
    gEnergy -= EnergyCost();
    bool aShield = Purgatory_SelectedEnergy() ? gAim == 0 : Sexy::Rand(2) == 0;   // Bubba: "make this a 50 50" (v4.27: or picked)
    if (aShield)
    {
        for (Shield& s : gShields)
            if (s.mCol == aCol)
                s.mTimer = 0;   // a new one on the same column starts over
        gShields.push_back({ aCol, SHIELD_TICKS });
        theBoard->mApp->PlayFoley(FoleyType::FOLEY_PLANT);
        theBoard->mApp->PlaySample(Sexy::SOUND_BUTTONCLICK);
    }
    else
        FireLaser(theBoard, aRow);
    return true;
}

// v3.95 (Bubba: "add random events to zombie lab sandbox"): the Hazards tab's FOG MACHINE and EVENT
void ZombieLab_ToggleFogMachine(Board* theBoard, int theRow)
{
    if (theRow < 0 || theRow >= MAX_GRID_SIZE_Y)
        return;
    bool aSame = gFogRow == theRow;
    if (gFogRow >= 0)
        FogEnd(theBoard);
    if (gEventId >= 0 && std::string(kEvents[gEventId].mName) == "FOG MACHINE")
        gEventId = -1;
    if (aSame)
        return;   // clicking its lane again takes it away
    gFogRow = theRow;
    SandboxTiles_FogMachineIn(theBoard, gFogRow);
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_THUNDER);
}

void ZombieLab_SandboxEvent(Board* theBoard)
{
    // no event on: a random one starts (no Dr. Zomboss); one on: it stops
    if (gEventId >= 0)
    {
        EndEvent(theBoard);
        theBoard->DisplayAdvice("The event is over.", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        return;
    }
    if (gFogRow >= 0)
        FogEnd(theBoard);   // a fog machine put down by hand goes, so the event starts clean
    gEventId = Sexy::Rand(NUM_EVENTS);
    kEvents[gEventId].mStart(theBoard);
    theBoard->DisplayAdvice(std::format("Random event: {}! Click with EVENT again to stop it.", kEvents[gEventId].mName),
        MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
}

void ZombieLab_DrawGround(Board* theBoard, Graphics* g)
{
    DrawFogMachine(theBoard, g);   // v3.94 (v3.95: also one put down in the Sandbox)
    if (!Cheats_IsZombieLab())
        return;
    for (Portal& p : gPortals)
        if (Reanimation* aReanim = theBoard->mApp->ReanimationTryToGet(p.mReanim))
        {
            aReanim->SetPosition(PortalX(theBoard, p.mCol), PortalY(theBoard, p.mCol, p.mRow));
            aReanim->Draw(g);
        }
}

void ZombieLab_Draw(Board* theBoard, Graphics* g)
{
    if (!Cheats_IsZombieLab() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    // shields: a glowing blue wall over the column
    for (const Shield& s : gShields)
    {
        int aX = theBoard->GridToPixelX(s.mCol, 0);
        int aTop = theBoard->GridToPixelY(s.mCol, 0) - 10;
        int aBottom = theBoard->GridToPixelY(s.mCol, LawnLanes(theBoard->StageHas6Rows()) - 1) + 100;
        int aAlpha = std::min(255, s.mTimer * 2);
        int aPulse = static_cast<int>(20.0f * std::sin(theBoard->mMainCounter * 0.15f));
        aG.SetColor(Color(80, 180, 255, std::min(aAlpha, 70 + aPulse)));
        aG.FillRect(aX, aTop, 80, aBottom - aTop);
        aG.SetColor(Color(170, 235, 255, std::min(aAlpha, 220)));
        aG.FillRect(aX + 74, aTop, 6, aBottom - aTop);
        aG.DrawRect(aX, aTop, 79, aBottom - aTop - 1);
    }
    // lasers: a red-white beam down the row, fading
    for (const Laser& l : gLasers)
    {
        int aY = theBoard->GridToPixelY(0, l.mRow) + 55;
        int aAlpha = 255 * l.mTimer / LASER_TICKS;
        aG.SetColor(Color(255, 40, 40, aAlpha * 2 / 3));
        aG.FillRect(-BOARD_OFFSET, aY - 10, 1000 + BOARD_OFFSET, 20);
        aG.SetColor(Color(255, 230, 230, aAlpha));
        aG.FillRect(-BOARD_OFFSET, aY - 3, 1000 + BOARD_OFFSET, 6);
    }
    // the energy bar
    bool aReady = gEnergy >= EnergyCost();
    aG.SetColor(Color(10, 20, 40, 220));
    aG.FillRect(kBar);
    int aFill = static_cast<int>((kBar.mWidth - 4) * gEnergy / EnergyMax());
    int aGlow = aReady ? static_cast<int>(40.0f * std::sin(theBoard->mMainCounter * 0.2f)) : 0;
    aG.SetColor(gArmed ? Color(255, 220, 90) : Color(40, 160 + aGlow, 255));
    aG.FillRect(kBar.mX + 2, kBar.mY + 2, aFill, kBar.mHeight - 4);
    aG.SetColor(Color(255, 255, 255));
    int aMark = kBar.mX + 2 + static_cast<int>((kBar.mWidth - 4) * EnergyCost() / EnergyMax());   // the 250 mark (v4.17: wherever the cost is)
    aG.FillRect(aMark, kBar.mY, 2, kBar.mHeight);
    aG.DrawRect(kBar.mX, kBar.mY, kBar.mWidth - 1, kBar.mHeight - 1);
    if (gArmed && Purgatory_SelectedEnergy())
    {
        // v4.27: light up the column or row under the mouse
        int aMX = theBoard->mApp->mWidgetManager->mLastMouseX - theBoard->mX;
        int aMY = theBoard->mApp->mWidgetManager->mLastMouseY - theBoard->mY;
        int aCol = theBoard->PixelToGridX(aMX, aMY), aRow = theBoard->PixelToGridY(aMX, aMY);
        if (aCol >= 0 && aRow >= 0)
        {
            aG.SetColor(gAim == 0 ? Color(80, 170, 255, 70) : Color(255, 60, 60, 70));
            if (gAim == 0)
                aG.FillRect(theBoard->GridToPixelX(aCol, 0), 80, 80, 500);
            else
                aG.FillRect(-BOARD_OFFSET, theBoard->GridToPixelY(0, aRow) + 5, 1000 + BOARD_OFFSET, 95);
        }
    }
    std::string aText = gArmed && Purgatory_SelectedEnergy() ? (gAim == 0 ? "COLUMN: shield (bar: ROW)" : "ROW: laser (bar: cancel)") :
        gArmed ? "CLICK A TILE! (right click: cancel)" :
        aReady ? std::format("ENERGY {} - CLICK TO USE {}", static_cast<int>(gEnergy), static_cast<int>(EnergyCost())) : std::format("ENERGY {} / {}", static_cast<int>(gEnergy), static_cast<int>(EnergyCost()));
    PvzpDrawString(&aG, aText, kBar.mX + kBar.mWidth / 2, kBar.mY + 17, Sexy::FONT_BRIANNETOD12, Color(255, 255, 255), DS_ALIGN_CENTER);
    if (Purgatory_Active())
    {
        PvzpDrawString(&aG, Purgatory_Status(theBoard), kBar.mX + 4, kBar.mY - 6, Sexy::FONT_BRIANNETOD12, Color(255, 170, 120), DS_ALIGN_LEFT);   // v4.17
    }
    else if (Gods_Active())
    {
        PvzpDrawString(&aG, Gods_Status(theBoard), kBar.mX + 4, kBar.mY - 6, Sexy::FONT_BRIANNETOD12, Color(255, 220, 120), DS_ALIGN_LEFT);   // v4.01
    }
    else if (ZombieLab_Endless())
    {
        if (*Gods_Status(theBoard))
            PvzpDrawString(&aG, Gods_Status(theBoard), kBar.mX + 4, kBar.mY - 22, Sexy::FONT_BRIANNETOD12, Color(160, 255, 160), DS_ALIGN_LEFT);   // v4.01
        // v3.94: what's on now, and when Dr. Zomboss and the next event come
        int aLeft = EVENT_EVERY - gLastTotalWave % EVENT_EVERY;
        std::string aLine = gEventId >= 0 ? std::format("EVENT: {} (until the next huge wave)", kEvents[gEventId].mName) :
            std::format("ZOMBOSS + EVENT IN {} HUGE WAVE{}", aLeft, aLeft == 1 ? "" : "S");
        PvzpDrawString(&aG, aLine, kBar.mX + 4, kBar.mY - 6, Sexy::FONT_BRIANNETOD12, gEventId >= 0 ? Color(255, 220, 120) : Color(200, 220, 255), DS_ALIGN_LEFT);
    }
}
