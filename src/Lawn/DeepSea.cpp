// PvZ 1.5 (v3.09): the Deep Sea's lawn and rules. See DeepSea.h.
#include "DeepSea.h"
#include "GigaDancer.h"
#include "AbandonedDave.h"
#include "ZombotanyDeluxe.h"
#include "Gladiantuar.h"   // v4.50: the red glow
#include "Vampire.h"
#include "Skeleton.h"
#include "Board.h"
#include "Plant.h"
#include "Zombie.h"
#include "Coin.h"
#include "Cheats.h"
#include "ModArt.h"     // v3.22: Poseidon's picture
#include "SandboxTiles.h"   // v3.15: Sea tiles
#include "Challenge.h"      // v3.76: the survival round
#include "../LawnApp.h"
#include "../GameConstants.h"
#include "graphics/Graphics.h"
#include "../PvzpLib/Reanimator.h"   // v3.14: RENDER_GROUP_HIDDEN
#include "../Resources.h"            // v3.26: the boss bar font
#include "../PvzpLib/PvzpCommon.h"
#include "PlantFood.h"               // v3.26: Sea-shrooms help themselves at night
#include "PuffPack.h"                // v4.91
#include "Primal.h"                  // v3.62: Glue Lily, the seed a plant was planted as
#include "graphics/Font.h"
#include <cmath>
#include <algorithm>
#include <cstdlib>
#include <vector>

using namespace Sexy;

static int gCattailKills = 0;

bool DeepSea_Active()
{
    return Cheats_IsDeepSea() || Cheats_IsSeaMap() || AbandonedDave_Polluted() ||   // v5.10: Abandoned Dave 8
         // v3.14: the Sandbox / Map Editor Sea map too
        ZombotanyDeluxe_DeepSea() ||                     // v3.39: Zombotany Deluxe's Deep Sea map
        DeepSea_DarkEndless();                           // v3.76: Deep Dark Sea Endless
}

// ---- v3.76 (Bubba): Deep Dark Sea Endless -------------------------------------------------------------------------------
static bool gDarkEndless = false;

bool DeepSea_DarkEndless()
{
    LawnApp* aApp = static_cast<LawnApp*>(gSexyAppBase);
    return gDarkEndless && aApp && aApp->mGameMode == GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_4;
}

void DeepSea_StartDarkEndless(LawnApp* theApp)
{
    Cheats_ClearModeVariants();
    gDarkEndless = true;
    theApp->KillGameSelector();
    theApp->PreNewGame(GameMode::GAMEMODE_SURVIVAL_ENDLESS_STAGE_4, true);   // its own save file, see GetSavedGameName
}

void DeepSea_ClearDarkEndless()
{
    gDarkEndless = false;
}

static int DarkRound(Board* theBoard)
{
    return theBoard && theBoard->mChallenge ? std::max(0, static_cast<int>(theBoard->mChallenge->mSurvivalStage)) : 0;
}

void DeepSea_DarkEndlessPick(Board* theBoard)
{
    if (!DeepSea_DarkEndless() || theBoard == nullptr)
        return;
    // swimmers only, a few more kinds each round (the Football Zombie is the Volleyball Zombie here)
    int aRound = DarkRound(theBoard);
    std::fill(std::begin(theBoard->mZombieAllowed), std::end(theBoard->mZombieAllowed), false);
    std::vector<ZombieType> aList = { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_FLAG, ZombieType::ZOMBIE_TRAFFIC_CONE };
    if (aRound >= 1) { aList.push_back(ZombieType::ZOMBIE_PAIL); aList.push_back(ZombieType::ZOMBIE_SNORKEL); }
    if (aRound >= 2) aList.push_back(ZombieType::ZOMBIE_FOOTBALL);
    if (aRound >= 3) aList.push_back(ZombieType::ZOMBIE_DOLPHIN_RIDER);
    if (aRound >= 5) aList.push_back(ZombieType::ZOMBIE_BALLOON);
    for (ZombieType aType : aList)
        theBoard->mZombieAllowed[aType] = true;
}

// Which Deep Dark Sea zombie a wave's Basic Zombie becomes in the endless mode (chances are guesses): more of them
// each round, up to round 8.
static bool DarkEndlessZombie(Zombie* theZombie, int theRoll)
{
    int aRound = std::min(8, DarkRound(theZombie->mBoard));
    int aSwan = 8 + aRound * 2, aLife = aRound >= 1 ? 3 + aRound : 0, aFisher = aRound >= 2 ? 3 + aRound : 0;
    if (theRoll < aSwan)
    {
        DeepSea_MakeSwan(theZombie);
        return true;
    }
    theRoll -= aSwan;
    if (theRoll < aLife)
    {
        DeepSea_MakeLifeguard(theZombie);
        return true;
    }
    theRoll -= aLife;
    if (theRoll < aFisher)
    {
        DeepSea_MakeFisherman(theZombie);
        return true;
    }
    return false;
}

void DeepSea_OnInitLevel(Board* theBoard)
{
    if (!DeepSea_Active())
        return;
    gCattailKills = 0;
    DeepSea_ResetBoss();   // v3.26
    for (int y = 0; y < LawnRows(); y++)
        theBoard->mPlantRow[y] = PlantRowType::PLANTROW_POOL;
    for (int x = 0; x < LawnCols(); x++)
        for (int y = 0; y < LawnRows(); y++)
            theBoard->mGridSquareType[x][y] = GridSquareType::GRIDSQUARE_POOL;
}

void DeepSea_DrawWater(Board* theBoard, Graphics* g)
{
    if (!DeepSea_Active())
        return;
    // v3.10 (Bubba: "make it all blue", "dont make a house"): the whole picture is open sea, drawn shapes, no art.
    // Covers the pool lawn, the house and the street; plants, zombies and the pool cleaners draw on top.
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    int aTime = theBoard->mMainCounter;
    const int aLeft = -700, aWidth = LawnRight() + 1600, aTop = -100, aHeight = LawnBottom() + 200;

    // deep blue, lighter near the surface
    const int kBands = 24;
    for (int b = 0; b < kBands; b++)
    {
        int t = b * 255 / (kBands - 1);
        Color aColor(60 - 50 * t / 255, 165 - 110 * t / 255, 225 - 95 * t / 255);
        if (AbandonedDave_Polluted())
            aColor = Color(104 - 70 * t / 255, 122 - 72 * t / 255, 62 - 30 * t / 255);   // v5.10: murky green
        int aY0 = aTop + aHeight * b / kBands, aY1 = aTop + aHeight * (b + 1) / kBands;
        aG.SetColor(aColor);
        aG.FillRect(aLeft, aY0, aWidth, aY1 - aY0 + 1);
    }

    // sunlight shafts that sway a little
    for (int r = 0; r < 7 + LawnExtra() / 170; r++)
    {
        int aX = -150 + r * 170 + static_cast<int>(std::sin((aTime + r * 90) * 0.006f) * 25.0f);
        int aW = 30 + (r * 37) % 40;
        for (int k = 0; k < 6; k++)
        {
            aG.SetColor(Color(200, 235, 255, 10));
            aG.FillRect(aX + k * 6, aTop, aW - k * 6, 160 + k * 70);
        }
    }

    // the planting squares: a soft checker so the lanes are easy to read
    for (int y = 0; y < LawnRows(); y++)
    {
        if (theBoard->mPlantRow[y] == PlantRowType::PLANTROW_DIRT)
            continue;
        for (int x = 0; x < LawnCols(); x++)
        {
            int aX = theBoard->GridToPixelX(x, y), aY = theBoard->GridToPixelY(x, y);
            aG.SetColor((x + y) % 2 == 0 ? Color(255, 255, 255, 18) : Color(0, 30, 80, 22));
            aG.FillRect(aX, aY + 2, 80, 83);
        }
        // a light ripple along the top of each lane
        aG.SetColor(Color(150, 215, 255, 70));
        int aX0 = theBoard->GridToPixelX(0, y), aY0 = theBoard->GridToPixelY(0, y);
        for (int x = aX0; x < aX0 + 80 * LawnCols(); x += 8)
            aG.FillRect(x, aY0 + 2 + static_cast<int>(std::sin((x + aTime) * 0.05f + y) * 2.0f), 8, 2);
    }

    // moving wave lines
    aG.SetColor(Color(190, 230, 255, 90));
    const int aBig = LawnCols() * LawnRows() / 54;   // v4.80: as many on every part of a big lawn
    for (int w = 0; w < 26 * aBig; w++)
    {
        int aWaveX = aLeft + ((w * 331 + aTime / 2) % aWidth);
        int aWaveY = 30 + (w * 97) % (LawnBottom() - 40) + static_cast<int>(std::sin((aTime + w * 40) * 0.03f) * 3.0f);
        aG.FillRect(aWaveX, aWaveY, 40, 2);
        aG.FillRect(aWaveX + 8, aWaveY + 3, 24, 1);
    }
    if (theBoard->StageIsNight())
    {
        // v3.26: Deep Sea 5 is at night: the whole sea is darker, with a little moonlight on the top
        aG.SetColor(Color(0, 8, 30, 140));
        aG.FillRect(aLeft, aTop, aWidth, aHeight);
        aG.SetColor(Color(200, 215, 255, 14));
        aG.FillRect(aLeft, aTop, aWidth, 130);
    }

    // bubbles rising
    for (int n = 0; n < 40 * aBig; n++)
    {
        int aSpeed = 1 + n % 3;
        int aX = (n * 211) % (LawnRight() + 200) - 100 + static_cast<int>(std::sin((aTime + n * 50) * 0.04f) * 4.0f);
        int aY = LawnBottom() - ((aTime * aSpeed / 2 + n * 137) % (LawnBottom() + 40));
        int aSize = 3 + n % 4;
        aG.SetColor(Color(210, 240, 255, 110));
        aG.FillRect(aX, aY, aSize, aSize);
        aG.SetColor(Color(255, 255, 255, 170));
        aG.FillRect(aX, aY, std::max(1, aSize / 2), std::max(1, aSize / 2));
    }

    // the sea floor glow at the very bottom
    aG.SetColor(Color(0, 15, 45, 70));
    aG.FillRect(aLeft, LawnBottom() - 40, aWidth, 140);
}

// v3.15 (Bubba): a plant on a Sandbox / Map Editor Sea tile gets the Deep Sea's buffs and debuffs too
bool DeepSea_PlantInSea(Plant* thePlant)
{
    if (DeepSea_Active())
        return true;
    return thePlant && thePlant->mBoard && SandboxTiles_IsSea(thePlant->mBoard, thePlant->mPlantCol, thePlant->mRow);
}

bool DeepSea_SeaShroomAwake(Plant* thePlant)
{
    return DeepSea_PlantInSea(thePlant) && (thePlant->mSeedType == SeedType::SEED_SEASHROOM ||
        (thePlant->mSeedType == SeedType::SEED_SUNSHROOM && thePlant->mMegaFusion == SeedType::SEED_MOON_BATH_SHROOM));   // happy in the sea: never sleeps (v3.56: the Moon-bath-shroom too)
}

int DeepSea_LaunchTime(Plant* thePlant, int theTicks)
{
    if (AbandonedDave_Polluted())
        return theTicks * 3 / 2;                // v5.10 (Bubba): "its polluited so everything is nerfed", sea plants too
    if (!DeepSea_PlantInSea(thePlant))
        return theTicks;
    if (thePlant->mSeedType == SeedType::SEED_SEASHROOM)
        return std::max(1, theTicks * (thePlant->mBoard && thePlant->mBoard->StageIsNight() ? 2 : 3) / 5);   // shoots faster (v3.26: even faster at night)
    if (!Plant::IsAquatic(thePlant->mSeedType) && thePlant->mMegaFusion != SeedType::SEED_MOON_BATH_SHROOM && thePlant->mMegaFusion != SeedType::SEED_SEASHOOTER)   // v3.56: a sea plant (v3.57: the Seashooter too)
        return theTicks * 3 / 2;                // the catch: land plants are slower out here
    return theTicks;
}

bool DeepSea_ScaredyScared(Plant* thePlant)
{
    return DeepSea_PlantInSea(thePlant);
}

void DeepSea_CattailKill(Board* theBoard, Zombie* theZombie)
{
    if (theBoard == nullptr || theZombie == nullptr || (!DeepSea_Active() &&
        !SandboxTiles_IsSea(theBoard, theBoard->PixelToGridXKeepOnBoard(theZombie->mX + 75, theZombie->mY), theZombie->mRow)))
        return;   // v3.15: or a zombie finished off on a Sea tile
    gCattailKills++;
    if (gCattailKills % 5 != 0)
        return;
    // every 5 Cattail kills: a Lily Pad packet where the zombie went down
    int aX = std::clamp(static_cast<int>(theZombie->mPosX) + 30, 40, LawnRight() - 80);
    int aY = std::clamp(static_cast<int>(theZombie->mPosY) + 30, 80, LawnBottom() - 120);
    if (Coin* aCoin = theBoard->AddCoin(aX, aY, CoinType::COIN_USABLE_SEED_PACKET, CoinMotion::COIN_MOTION_FROM_PLANT))
        aCoin->mUsableSeedType = SeedType::SEED_LILYPAD;
}

bool DeepSea_KelpSecondGrab(Plant* theKelp)
{
    return DeepSea_PlantInSea(theKelp) && theKelp->mKelpGrabs < 2;
}

Zombie* DeepSea_KelpPartner(Plant* theKelp, Zombie* theFirst)
{
    if (!DeepSea_PlantInSea(theKelp) || theFirst == nullptr || theKelp->mKelpGrabs >= 2)
        return nullptr;
    Board* aBoard = theKelp->mBoard;
    Zombie* aBest = nullptr;
    float aBestDist = 70.0f;   // close enough to wrap up together
    for (Zombie* aZombie : aBoard->mZombies)
    {
        if (aZombie == theFirst || aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mMindControlled || aZombie->mRow != theKelp->mRow ||
            !aZombie->mInPool || aZombie->IsFlying() || aZombie->mZombieType == ZombieType::ZOMBIE_BOSS || aZombie->mPoseidon ||
            aZombie->mZombieHeight != ZombieHeight::HEIGHT_ZOMBIE_NORMAL)
            continue;
        float aDist = std::abs(aZombie->mPosX - theFirst->mPosX);
        if (aDist < aBestDist)
        {
            aBestDist = aDist;
            aBest = aZombie;
        }
    }
    return aBest;
}

// ---- v3.11: the Surfboard Zombie ---------------------------------------------------------------------------------
static constexpr int   SURF_JUMP_TIME = 45;      // ticks in the air over a plant
static constexpr float SURF_JUMP_DIST = 110.0f;  // how far one surf carries him
static constexpr float SURF_EXTRA_SPEED = 0.45f; // on top of his swimming speed: he's quick
static constexpr int   LIFEGUARD_CHANCE = 10;    // v3.60: percent of Basic Zombies in Deep Dark Sea 3 (from wave 4) that are Lifeguards (a guess)
static constexpr int   FISHER_CHANCE = 15;       // v3.62: percent of Basic Zombies in Deep Dark Sea 4 (from wave 3) that are Fishermen (a guess)
static constexpr int   SWAN_CHANCE = 30;         // v3.58: percent of Basic Zombies in Deep Dark Sea 2 that are Swan Tube Zombies (a guess)
static constexpr int   SURF_CHANCE = 12;         // percent of Basic Zombies in the Deep Sea (v3.13, Bubba: was 35, "spawn too much")

void DeepSea_MakeSurfer(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mSurfer = 1;
    theZombie->mSurfs = 2;
    theZombie->mSurfJump = 0;
}

static bool gSummoning = false;   // v3.14: a Kelp Zombie being made (no surfboard / seaweed rolls for him)

void DeepSea_OnZombieInit(Zombie* theZombie)
{
    if (!DeepSea_Active() || gSummoning || theZombie == nullptr || theZombie->mBoard == nullptr || theZombie->mFromWave < 2)
        return;   // v3.14 (Bubba): never the first zombies of a level (waves 1 and 2 have none)
    if (theZombie->mZombieType != ZombieType::ZOMBIE_NORMAL)
        return;
    int aRoll = Sexy::Rand(100);
    int aLevel = Cheats_DeepSeaLevel() > 0 ? Cheats_DeepSeaLevel() : 3;   // the challenge (and the Sea map) count as level 3
    if (DeepSea_DarkEndless() && DarkEndlessZombie(theZombie, aRoll))
        return;   // v3.76
    if (Cheats_DeepDarkSea() && aLevel == 2 && aRoll < SWAN_CHANCE)
    {
        DeepSea_MakeSwan(theZombie);   // v3.58 (Bubba): "he comes in deep dark sea 2"
        return;
    }
    if (Cheats_DeepDarkSea() && aLevel == 3)
    {
        // v3.60 (Bubba): the Lifeguard Zombie comes in Deep Dark Sea 3, with some Swan Tube Zombies for him to give swans to
        if (theZombie->mFromWave >= 3 && aRoll < LIFEGUARD_CHANCE)
        {
            DeepSea_MakeLifeguard(theZombie);
            return;
        }
        if (aRoll < LIFEGUARD_CHANCE + 15)
        {
            DeepSea_MakeSwan(theZombie);
            return;
        }
    }
    if (Cheats_DeepDarkSea() && aLevel == 4 && aRoll < FISHER_CHANCE)
    {
        DeepSea_MakeFisherman(theZombie);   // v3.62 (Bubba): "level 4 includes fisherman zombie"
        return;
    }
    aRoll = Sexy::Rand(100);
    if (aRoll < SURF_CHANCE)
        DeepSea_MakeSurfer(theZombie);
    else if (aLevel >= 2 && theZombie->mFromWave >= 4 && aRoll < SURF_CHANCE + 7)
        DeepSea_MakeSeaweed(theZombie);   // v3.14: now and then (v3.15, Bubba: from Deep Sea 2)
    else if (aLevel >= 3 && theZombie->mFromWave >= 3 && aRoll < SURF_CHANCE + 15)
        DeepSea_MakeJelly(theZombie);     // v3.15: from Deep Sea 3
}

static void BreakBoard(Zombie* theZombie)
{
    // Bubba: the Tall-nut breaks his surfboard, and under it he can't swim (v3.13: on land he just walks on without it)
    theZombie->mSurfer = 0;
    theZombie->mSurfJump = 0;
    theZombie->mAltitude = 0.0f;
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_THUMP);
    if (!theZombie->mInPool)
        return;
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_ZOMBIESPLASH);
    theZombie->DieWithLoot();
}

void DeepSea_SurferUpdate(Zombie* theZombie)
{
    if (theZombie->mSurfer == 0 || theZombie->mDead || theZombie->IsDeadOrDying() || theZombie->mBoard == nullptr ||
        theZombie->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    theZombie->ReanimShowPrefix("Zombie_duckytube", RENDER_GROUP_HIDDEN);   // v3.14 (Bubba): he's on his board, no ducky tube
    float aDir = theZombie->mMindControlled ? -1.0f : 1.0f;   // a hypnotized one goes right
    if (theZombie->mSurfJump > 0)
    {
        theZombie->mSurfJump--;
        theZombie->mPosX -= aDir * SURF_JUMP_DIST / SURF_JUMP_TIME;
        float aT = 1.0f - static_cast<float>(theZombie->mSurfJump) / SURF_JUMP_TIME;
        theZombie->mAltitude = theZombie->mSurfJump > 0 ? std::sin(aT * 3.14159f) * 40.0f : 0.0f;
        if (theZombie->mIsEating)
            theZombie->StopEating();
        return;
    }
    if (theZombie->mZombiePhase != ZombiePhase::PHASE_ZOMBIE_NORMAL || theZombie->IsImmobilizied())
        return;   // v3.13: he surfs on land too (Sandbox, Map Editor, I, Zombie Endless Deluxe)
    if (!theZombie->mIsEating)
        theZombie->mPosX -= aDir * SURF_EXTRA_SPEED;
    Plant* aPlant = theZombie->FindPlantTarget(ZombieAttackType::ATTACKTYPE_CHEW);
    if (aPlant == nullptr)
        return;
    if (aPlant->mSeedType == SeedType::SEED_TALLNUT)
    {
        BreakBoard(theZombie);
        return;
    }
    if (theZombie->mSurfs > 0)
    {
        theZombie->mSurfs--;
        theZombie->mSurfJump = SURF_JUMP_TIME;
        if (theZombie->mIsEating)
            theZombie->StopEating();
        theZombie->mApp->PlayFoley(FoleyType::FOLEY_ZOMBIESPLASH);
    }
}

bool DeepSea_SurferSkipsEating(Zombie* theZombie, Plant* thePlant)
{
    if (theZombie == nullptr || theZombie->mSurfer == 0)
        return false;
    return theZombie->mSurfJump > 0 || theZombie->mSurfs > 0 || (thePlant && thePlant->mSeedType == SeedType::SEED_TALLNUT);
}

void DeepSea_DrawSurfboard(Zombie* theZombie, Graphics* g, float theX, float theY)
{
    if (theZombie->mSurfer == 0 || theZombie->IsDeadOrDying())
        return;
    // drawn shapes, no art: a yellow board with a red stripe at the waterline, under his feet
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    int aX = static_cast<int>(theX) + 2, aY = static_cast<int>(theY) + (theZombie->mInPool ? 112 : 128);   // the waterline, or his feet
    aG.SetColor(Color(120, 70, 20));
    aG.FillRect(aX + 4, aY - 1, 86, 12);
    aG.FillRect(aX, aY + 2, 4, 6);
    aG.SetColor(Color(255, 210, 60));
    aG.FillRect(aX + 5, aY, 84, 10);
    aG.FillRect(aX + 1, aY + 3, 4, 4);
    aG.SetColor(Color(230, 50, 40));
    aG.FillRect(aX + 8, aY + 4, 78, 2);
}

// ---- v3.14: the Seaweed Zombie and his Kelp Zombies ------------------------------------------------------------
static constexpr int SEAWEED_HEALTH = 500;        // like a Dancing Zombie
static constexpr int SEAWEED_CALL_TIME = 600;     // ticks between dance calls (he only calls the missing ones)
static constexpr int SEAWEED_FIRST_CALL = 150;    // after he comes on screen

void DeepSea_MakeSeaweed(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mSeaweed = 1;
    theZombie->mSeaweedTimer = SEAWEED_FIRST_CALL;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = SEAWEED_HEALTH;
}

Zombie* DeepSea_SpawnKelp(Board* theBoard, int theRow, float thePosX, Zombie* theLeader)
{
    if (theBoard == nullptr || !theBoard->RowCanHaveZombies(theRow))
        return nullptr;
    gSummoning = true;
    Zombie* aKelp = theBoard->AddZombieInRow(ZombieType::ZOMBIE_NORMAL, theRow, theLeader ? theLeader->mFromWave : Zombie::ZOMBIE_WAVE_DEBUG);
    gSummoning = false;
    if (aKelp == nullptr)
        return nullptr;
    aKelp->mSeaweed = 2;
    aKelp->mPosX = thePosX;
    aKelp->mX = static_cast<int>(thePosX);
    if (theLeader)
    {
        aKelp->mSeaweedLeaderID = theBoard->ZombieGetID(theLeader);
        aKelp->mMindControlled = theLeader->mMindControlled;
        // he comes up out of the water (or the ground) like a backup dancer
        theBoard->mApp->AddPvzpParticle(static_cast<int>(thePosX) + 60, static_cast<int>(aKelp->mPosY) + 110, aKelp->mRenderOrder + 1,
            theBoard->IsPoolSquare(theBoard->PixelToGridXKeepOnBoard(static_cast<int>(thePosX) + 60, static_cast<int>(aKelp->mPosY)), theRow) ?
            ParticleEffect::PARTICLE_PLANTING_POOL : ParticleEffect::PARTICLE_DANCER_RISE);
    }
    return aKelp;
}

void DeepSea_SeaweedUpdate(Zombie* theZombie)
{
    if (theZombie->mSeaweed != 1 || theZombie->mDead || theZombie->IsDeadOrDying() || theZombie->mBoard == nullptr ||
        theZombie->mApp->mGameScene != GameScenes::SCENE_PLAYING || theZombie->mZombiePhase != ZombiePhase::PHASE_ZOMBIE_NORMAL ||
        theZombie->IsImmobilizied() || theZombie->mPosX > 720.0f + LawnExtra())
        return;
    if (--theZombie->mSeaweedTimer > 0)
        return;
    theZombie->mSeaweedTimer = SEAWEED_CALL_TIME;
    Board* aBoard = theZombie->mBoard;
    ZombieID aMyID = aBoard->ZombieGetID(theZombie);
    // where each backup dancer stands: above, below, in front, behind (like the Dancing Zombie's)
    struct Spot { int mRow; float mX; };
    const Spot kSpots[4] = { { theZombie->mRow - 1, theZombie->mPosX }, { theZombie->mRow + 1, theZombie->mPosX },
                             { theZombie->mRow, theZombie->mPosX - 90.0f }, { theZombie->mRow, theZombie->mPosX + 90.0f } };
    bool aTaken[4] = { false, false, false, false };
    for (Zombie* aKelp : aBoard->mZombies)
    {
        if (aKelp->mDead || aKelp->IsDeadOrDying() || aKelp->mSeaweed != 2 || aKelp->mSeaweedLeaderID != aMyID)
            continue;
        // count each living Kelp Zombie once, for the spot nearest him
        int aBest = -1;
        float aBestDist = 1e9f;
        for (int i = 0; i < 4; i++)
        {
            if (aTaken[i])
                continue;
            float aDist = std::abs(aKelp->mPosX - kSpots[i].mX) + std::abs(aKelp->mRow - kSpots[i].mRow) * 200.0f;
            if (aDist < aBestDist)
                aBestDist = aDist, aBest = i;
        }
        if (aBest >= 0)
            aTaken[aBest] = true;
    }
    bool aCalled = false;
    for (int i = 0; i < 4; i++)
    {
        if (aTaken[i] || kSpots[i].mRow < 0 || kSpots[i].mRow >= LawnRows() || kSpots[i].mX < -40.0f || kSpots[i].mX > 760.0f + LawnExtra())
            continue;
        if (DeepSea_SpawnKelp(aBoard, kSpots[i].mRow, kSpots[i].mX, theZombie))
            aCalled = true;
    }
    if (aCalled)
        theZombie->mApp->PlayFoley(FoleyType::FOLEY_ZOMBIESPLASH);
}

void DeepSea_Shock(Zombie* theZombie, int theTicks)
{
    if (theZombie == nullptr || theZombie->IsDeadOrDying() || theZombie->mZombieType == ZombieType::ZOMBIE_BOSS || theZombie->mSkyDragon ||
        theZombie->mGladiantuar != 0 || theZombie->IsFlying())
        return;   // not the bosses, the Gladiantuars, or anything in the air
    theZombie->mShock = std::max(theZombie->mShock, theTicks);
    theZombie->UpdateAnimSpeed();   // v3.29: he stops moving at once (and starts again when it wears off)
}

static bool gAlmanacVolleyball = false;   // v3.63
void DeepSea_SetAlmanacVolleyball(bool theOn) { gAlmanacVolleyball = theOn; }

void DeepSea_DrawTint(Zombie* theZombie, Color& theColorOverride)
{
    if (theZombie->mShock > 0 && (theZombie->mShock / 6) % 2 == 0)
    {
        theColorOverride = Color(255, 245, 110, theColorOverride.mAlpha);   // v3.24: flickers yellow while paralyzed
        return;
    }
    if (theZombie->mSickTicks > 0)
    {
        theColorOverride = Color(150, 225, 90, theColorOverride.mAlpha);   // v5.11: sick from a Copper Reed's rust
        return;
    }
    if (theZombie->mPossessed && theColorOverride.mRed == 255 && theColorOverride.mGreen == 255 && theColorOverride.mBlue == 255)
    {
        theColorOverride = Color(150, 245, 225, theColorOverride.mAlpha);   // v4.63: a Phantom Knight's ghost is in him
        return;
    }
    if (DeepSea_Boosted(theZombie) && theColorOverride.mRed == 255 && theColorOverride.mGreen == 255 && theColorOverride.mBlue == 255)
    {
        theColorOverride = Color(255, 205, 150, theColorOverride.mAlpha);   // v3.60: boosted by a Lifeguard's whistle
        return;
    }
    if (theZombie->mFisher && theColorOverride.mRed == 255 && theColorOverride.mGreen == 255 && theColorOverride.mBlue == 255)
    {
        theColorOverride = Color(200, 215, 150, theColorOverride.mAlpha);   // v3.62: a khaki fisherman (no art)
        return;
    }
    if (theZombie->mJelly && theColorOverride.mRed == 255 && theColorOverride.mGreen == 255 && theColorOverride.mBlue == 255)
    {
        theColorOverride = Color(235, 150, 255, theColorOverride.mAlpha);   // v3.15: jellyfish pink-purple
        return;
    }
    if ((theZombie->mPoseidon == 1 || theZombie->mPoseidon == 3) && theColorOverride.mRed == 255 && theColorOverride.mGreen == 255 && theColorOverride.mBlue == 255)
    {
        theColorOverride = Color(130, 210, 255, theColorOverride.mAlpha);   // v3.22: sea blue
        return;
    }
    if (theZombie->mZombieType == ZombieType::ZOMBIE_FOOTBALL && theZombie->mFootball == 0 && (DeepSea_Active() || (gAlmanacVolleyball && theZombie->mBoard == nullptr)) &&
        theColorOverride.mRed == 255 && theColorOverride.mGreen == 255 && theColorOverride.mBlue == 255)
    {
        theColorOverride = Color(255, 225, 150, theColorOverride.mAlpha);   // v3.55: the Volleyball Zombie, beach colors
        return;
    }
    if (theZombie->mSeaweed == 0)
        return;
    if (theColorOverride.mRed != 255 || theColorOverride.mGreen != 255 || theColorOverride.mBlue != 255)
        return;   // frozen, Plant Food glow, etc. win
    theColorOverride = theZombie->mSeaweed == 1 ? Color(140, 235, 120, theColorOverride.mAlpha) : Color(70, 140, 80, theColorOverride.mAlpha);
}

// ---- v3.15: the Jellyfish Zombie -----------------------------------------------------------------------------------
static constexpr int   JELLY_RANGE = 240;        // 3 tiles
static constexpr int   JELLY_ZAP_TIME = 1000;    // 10 seconds between zaps
static constexpr int   JELLY_DAMAGE = 150;
static constexpr int   JELLY_FREEZE = 300;       // 3 seconds

void DeepSea_MakeJelly(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mJelly = 1;
    theZombie->mJellyTimer = 0;   // he zaps as soon as a plant is in range
}

void DeepSea_JellyUpdate(Zombie* theZombie)
{
    if (theZombie->mJellyZap > 0)
        theZombie->mJellyZap--;
    if (theZombie->mJelly == 0 || theZombie->mDead || theZombie->IsDeadOrDying() || theZombie->mBoard == nullptr ||
        theZombie->mApp->mGameScene != GameScenes::SCENE_PLAYING || theZombie->mZombiePhase != ZombiePhase::PHASE_ZOMBIE_NORMAL ||
        theZombie->IsImmobilizied() || theZombie->mMindControlled)
        return;
    if (theZombie->mJellyTimer > 0)
    {
        theZombie->mJellyTimer--;
        return;
    }
    // the nearest plant in his lane, up to 3 tiles in front of him
    Plant* aTarget = nullptr;
    int aBest = JELLY_RANGE + 1;
    for (Plant* aPlant : theZombie->mBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->mRow != theZombie->mRow || aPlant->NotOnGround() || aPlant->mSandboxHypno)
            continue;
        int aDist = (theZombie->mX + 40) - (aPlant->mX + 40);
        if (aDist < -20 || aDist > aBest)
            continue;
        // the top plant of a square first (not the pot or pad under it)
        if (aTarget && aTarget->mPlantCol == aPlant->mPlantCol && aDist == aBest && Plant::IsAquatic(aPlant->mSeedType))
            continue;
        aBest = aDist;
        aTarget = aPlant;
    }
    if (aTarget == nullptr)
    {
        theZombie->mJellyTimer = 20;   // look again soon
        return;
    }
    theZombie->mJellyTimer = JELLY_ZAP_TIME;
    theZombie->mJellyZap = 25;
    theZombie->mJellyZapX = aTarget->mX + 40;
    theZombie->mJellyZapY = aTarget->mY + 40;
    aTarget->mPlantHealth -= JELLY_DAMAGE;
    aTarget->mJellyFreeze = JELLY_FREEZE;
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_FROZEN);
    if (aTarget->mPlantHealth <= 0)
        aTarget->Die();
}

void DeepSea_DrawJellyZap(Zombie* theZombie, Graphics* g)
{
    if (theZombie->mJelly == 0 || theZombie->mJellyZap <= 0)
        return;
    // a jagged yellow bolt from him to the plant (drawn lines, the Graphics is at his position)
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    int aX0 = 45, aY0 = 60;
    int aX1 = theZombie->mJellyZapX - theZombie->mX, aY1 = theZombie->mJellyZapY - theZombie->mY;
    const int kSegs = 6;
    int aPX = aX0, aPY = aY0;
    for (int i = 1; i <= kSegs; i++)
    {
        int aNX = aX0 + (aX1 - aX0) * i / kSegs;
        int aNY = aY0 + (aY1 - aY0) * i / kSegs + (i < kSegs ? ((i * 37 + theZombie->mJellyZap * 13) % 21) - 10 : 0);
        aG.SetColor(Color(255, 250, 120, 230));
        aG.DrawLine(aPX, aPY, aNX, aNY);
        aG.DrawLine(aPX, aPY + 1, aNX, aNY + 1);
        aG.SetColor(Color(255, 255, 255, 200));
        aG.DrawLine(aPX, aPY - 1, aNX, aNY - 1);
        aPX = aNX;
        aPY = aNY;
    }
}

// ---- v3.22: Poseidon, the sea Gargantuar ---------------------------------------------------------------------------
static constexpr int   TRIDENT_DAMAGE = 450;     // Bubba
static constexpr int   TRIDENT_SPEED = 9;        // px a tick down his lane
static constexpr int   POSEIDON_LEVEL = 4;       // Deep Sea 4, The Trench

void DeepSea_MakePoseidon(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mPoseidon = 1;
    theZombie->mTridentOn = 0;
    theZombie->mHasObject = true;   // the trident (it takes the Imp's place: thrown at half health)
    theZombie->ReanimShowPrefix("Zombie_imp", RENDER_GROUP_HIDDEN);
    theZombie->ReanimShowTrack("Zombie_gargantuar_whiterope", RENDER_GROUP_HIDDEN);
}

// ---- v3.26 (Bubba): Giga Poseidon, Deep Sea 5 -----------------------------------------------------------------------
// "his attack is tridents at your tankiest plant, 2 if it can survive it" and "make him spawn zombies too".
// A Giga-gargantuar (6000 health) with mPoseidon = 3. No Imp and no half-health throw: every GIGA_THROW_TICKS he lobs a
// trident over everything at the plant with the most health anywhere on the lawn (450); if it lives through that,
// a second one follows at once. Every GIGA_SPAWN_TICKS he raises 2 zombies (3 below half health) out of the water
// in front of him. Walks and smashes like a Giga-gargantuar.
static constexpr int   GIGA_POSEIDON_LEVEL = 5;   // Deep Sea 5, The Abyss
static constexpr int   GIGA_FIRST_THROW = 400;
static constexpr int   GIGA_THROW_TICKS = 2000;   // v3.81 (Bubba: "too op, make him do it less"): was 1000
static constexpr int   GIGA_FIRST_SPAWN = 700;
static constexpr int   GIGA_SPAWN_TICKS = 1500;   // a guess
static constexpr int   GIGA_FLY_TICKS = 45;
// v3.26 (Bubba: "he should be the boss, no regular zombies should spawn, also its night"): Deep Sea 5 has no waves.
// After GIGA_ARRIVE_TICKS one Giga Poseidon wades in with GIGA_BOSS_HP, stops at GIGA_BOSS_STOP_X and fights from there
// (faster throws and calls); beating him wins. The level is played at night (4-9's lawn, fog off).
static constexpr int   GIGA_ARRIVE_TICKS = 600;
// v3.39 (Bubba: "way too hard and he shouldn't move"): 7000 health (was 12000), calls 1 zombie (2 below half health) every 2000 (was 2-3 every 1200), and stands still at
// GIGA_BOSS_STOP_X from the moment he rises, in his idle pose.
static constexpr int   GIGA_BOSS_HP = 10000;      // v3.82 (Bubba: "make him have more hp"): was 7000; a guess
static constexpr float GIGA_BOSS_STOP_X = 680.0f;
static constexpr int   GIGA_BOSS_THROW_TICKS = 1600;   // v3.81 (Bubba: "too op, make him do it less"): was 800; damage unchanged
static constexpr int   GIGA_BOSS_SPAWN_TICKS = 2000;
static constexpr int   SEASHROOM_NIGHT_FOOD = 3000;   // 1 in this many ticks, a Deep Sea Sea-shroom at night uses Plant Food
static int  gGigaClock = 0;
static bool gGigaCame = false;
static bool gGigaDown = false;

static bool GigaBossLevel()
{
    return Cheats_IsDeepSea() && Cheats_DeepSeaLevel() == GIGA_POSEIDON_LEVEL && !Cheats_DeepDarkSea();   // v3.66: not the dark one
}

// v3.66 (Bubba): "make dark sea level 5 have this squid and he can spawn zombies and stun your plants, hes a boss level".
// Deep Dark Sea 5 is the Squid Mech's boss fight, built on Giga Poseidon's: a Giga-gargantuar body with mPoseidon = 4,
// drawn as Bubba's picture (mod-art/squid_mech.png), hovering at GIGA_BOSS_STOP_X in the middle lane. No tridents:
// every SQUID_STUN_TICKS his tentacles stun SQUID_STUN_PLANTS random plants (3 below half health) for SQUID_STUN_TIME
// (Plant::mJellyFreeze, they do nothing), and every GIGA_BOSS_SPAWN_TICKS he raises zombies like Giga Poseidon.
// All the numbers are guesses (meant to be fair).
static constexpr int   SQUID_BOSS_HP = 7000;
static constexpr int   SQUID_FIRST_STUN = 500;
static constexpr int   SQUID_STUN_TICKS = 900;
static constexpr int   SQUID_STUN_PLANTS = 2;
static constexpr int   SQUID_STUN_TIME = 300;     // 3 s
static constexpr int   SQUID_ZAP_SHOW = 40;       // ticks the tentacle lines are drawn
static constexpr int   SQUID_MAX_ZAPS = 3;
static int  gSquidZapX[SQUID_MAX_ZAPS], gSquidZapY[SQUID_MAX_ZAPS], gSquidZaps = 0, gSquidZapShow = 0;

static bool SquidBossLevel()
{
    return Cheats_DeepDarkSea() && Cheats_DeepSeaLevel() == GIGA_POSEIDON_LEVEL;
}

static bool AnyBossLevel()
{
    return GigaBossLevel() || SquidBossLevel();
}

static uint32_t gLifeguardBoostUntil = 0;   // v3.60: board tick the Lifeguard boost ends on

void DeepSea_ResetBoss()
{
    gLifeguardBoostUntil = 0;
    gGigaClock = 0;
    gGigaCame = false;
    gGigaDown = false;
    gSquidZaps = 0;
    gSquidZapShow = 0;
}

bool DeepSea_BlocksWaves()
{
    return AnyBossLevel();
}

bool DeepSea_NoFog()
{
    return GigaBossLevel() || Cheats_DeepDarkSea() || DeepSea_DarkEndless();   // v3.54: the Deep Dark Sea is on the night fog lawn, fog off (v3.76: its endless too)
}

static Zombie* FindGiga(Board* theBoard)
{
    for (Zombie* aZombie : theBoard->mZombies)
        if (!aZombie->mDead && (aZombie->mPoseidon == 3 || aZombie->mPoseidon == 4) && !aZombie->mMindControlled)
            return aZombie;
    return nullptr;
}

void DeepSea_MakeGigaPoseidon(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    DeepSea_MakePoseidon(theZombie);
    theZombie->mPoseidon = 3;
    theZombie->mHasObject = false;   // no Imp, and no half-health throw: his tridents come on a timer
    theZombie->mGigaTimer = GIGA_FIRST_THROW;
    theZombie->mGigaSpawn = GIGA_FIRST_SPAWN;
}

static Plant* GigaPickTarget(Board* theBoard)
{
    Plant* aBest = nullptr;
    for (Plant* aPlant : theBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->NotOnGround() || aPlant->mSandboxHypno)
            continue;
        if (aBest == nullptr || aPlant->mPlantHealth > aBest->mPlantHealth)
            aBest = aPlant;
    }
    return aBest;
}

static void GigaThrow(Zombie* theZombie, Plant* theTarget, int theWhich)
{
    theZombie->mTridentOn = theWhich;   // 1 = the first trident, 2 = the second
    theZombie->mGigaFly = 0;
    theZombie->mTridentX = (int)theZombie->mPosX + 30;
    theZombie->mGigaFromY = (int)theZombie->mPosY - 20;
    theZombie->mGigaTarget = static_cast<PlantID>(theZombie->mBoard->mPlants.DataArrayGetID(theTarget));
    theZombie->mGigaToX = theTarget->mX + 40;
    theZombie->mGigaToY = theTarget->mY + 40;
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_SWING);
}

static void GigaSpawn(Zombie* theZombie)
{
    Board* aBoard = theZombie->mBoard;
    int aRows = LawnLanes(aBoard->StageHas6Rows());
    int aCount = theZombie->mBodyHealth < theZombie->mBodyMaxHealth / 2 ? 3 : 2;
    if (AnyBossLevel() && !theZombie->mMindControlled)
        aCount -= 1;   // v3.39: the boss calls fewer (v3.66: the Squid Mech too)
    int aCol = std::clamp(aBoard->PixelToGridXKeepOnBoard((int)theZombie->mPosX, (int)theZombie->mPosY) - 1, 3, 8);
    static const ZombieType kTypes[] = { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_TRAFFIC_CONE, ZombieType::ZOMBIE_TRAFFIC_CONE, ZombieType::ZOMBIE_PAIL };
    for (int i = 0; i < aCount; i++)
    {
        int aRow = std::clamp(theZombie->mRow + Sexy::Rand(3) - 1, 0, aRows - 1);
        int aSpawnCol = std::clamp(aCol - Sexy::Rand(2), 3, 8);
        Zombie* aNew = aBoard->AddZombieInRow(kTypes[Sexy::Rand(4)], aRow, Zombie::ZOMBIE_WAVE_DEBUG);
        if (aNew)
            aNew->RiseFromGrave(aSpawnCol, aRow);   // out of the water on a pool lawn
    }
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_ZOMBIESPLASH);
}

static void GigaPoseidonUpdate(Zombie* theZombie)
{
    if (theZombie->IsDeadOrDying())
    {
        theZombie->mTridentOn = 0;
        return;
    }
    if (theZombie->mTridentOn)
    {
        if (++theZombie->mGigaFly < GIGA_FLY_TICKS)
            return;
        int aWhich = theZombie->mTridentOn;
        theZombie->mTridentOn = 0;
        Plant* aPlant = theZombie->mBoard->mPlants.DataArrayTryToGet(static_cast<unsigned int>(theZombie->mGigaTarget));
        if (aPlant == nullptr || aPlant->mDead)
            return;   // it was gone before the trident landed
        aPlant->mPlantHealth -= TRIDENT_DAMAGE;
        aPlant->mEatenFlashCountdown = std::max(aPlant->mEatenFlashCountdown, 25);
        theZombie->mApp->PlayFoley(FoleyType::FOLEY_THUMP);
        if (aPlant->mPlantHealth <= 0)
            aPlant->Die();
        else if (aWhich == 1)
            GigaThrow(theZombie, aPlant, 2);   // it survived: a second trident
        return;
    }
    bool aBoss = AnyBossLevel() && !theZombie->mMindControlled;
    if (aBoss)
    {
        theZombie->mPosX = GIGA_BOSS_STOP_X;   // v3.26: the boss stands his ground out in the sea (v3.39: never moves)
        theZombie->mX = (int)theZombie->mPosX;
        Reanimation* aBody = theZombie->mApp->ReanimationTryToGet(theZombie->mBodyReanimID);
        if (aBody && !theZombie->mIsEating && theZombie->mZombiePhase != ZombiePhase::PHASE_GARGANTUAR_SMASHING &&
            aBody->TrackExists("anim_idle") && (aBody->IsAnimPlaying("anim_walk") || aBody->IsAnimPlaying("anim_walk2")))
            theZombie->PlayZombieReanim("anim_idle", ReanimLoopType::REANIM_LOOP, 10, 12.0f);   // stands, no walking in place
    }
    if (theZombie->mMindControlled || theZombie->IsImmobilizied() || !theZombie->IsOnBoard() || theZombie->mPosX > 760.0f + LawnExtra())
        return;   // waits until he's on the lawn
    if (--theZombie->mGigaSpawn <= 0)
    {
        theZombie->mGigaSpawn = aBoss ? GIGA_BOSS_SPAWN_TICKS : GIGA_SPAWN_TICKS;
        GigaSpawn(theZombie);
    }
    if (theZombie->mPoseidon == 4)
    {
        // v3.66: the Squid Mech stuns plants instead of throwing tridents
        if (--theZombie->mGigaTimer <= 0)
        {
            theZombie->mGigaTimer = SQUID_STUN_TICKS;
            std::vector<Plant*> aPick;
            for (Plant* aPlant : theZombie->mBoard->mPlants)
                if (!aPlant->mDead && !aPlant->NotOnGround() && !aPlant->mSandboxHypno && aPlant->mJellyFreeze <= 0)
                    aPick.push_back(aPlant);
            int aCount = theZombie->mBodyHealth < theZombie->mBodyMaxHealth / 2 ? SQUID_STUN_PLANTS + 1 : SQUID_STUN_PLANTS;
            gSquidZaps = 0;
            for (int i = 0; i < aCount && !aPick.empty() && gSquidZaps < SQUID_MAX_ZAPS; i++)
            {
                int k = Sexy::Rand((int)aPick.size());
                Plant* aPlant = aPick[k];
                aPick.erase(aPick.begin() + k);
                aPlant->mJellyFreeze = SQUID_STUN_TIME;
                gSquidZapX[gSquidZaps] = aPlant->mX + 40;
                gSquidZapY[gSquidZaps] = aPlant->mY + 40;
                gSquidZaps++;
            }
            if (gSquidZaps > 0)
            {
                gSquidZapShow = SQUID_ZAP_SHOW;
                theZombie->mApp->PlayFoley(FoleyType::FOLEY_FROZEN);
            }
        }
        return;
    }
    if (--theZombie->mGigaTimer <= 0)
    {
        theZombie->mGigaTimer = aBoss ? GIGA_BOSS_THROW_TICKS : GIGA_THROW_TICKS;
        if (Plant* aTarget = GigaPickTarget(theZombie->mBoard))
            GigaThrow(theZombie, aTarget, 1);
    }
}

void DeepSea_OnWave(Board* theBoard, int theWave)
{
    if (theBoard == nullptr || !Cheats_IsDeepSea())
        return;
    if (AnyBossLevel())
        return;   // v3.26: no waves there, only the boss (DeepSea_UpdateBoard)
    if (Cheats_DeepSeaLevel() != POSEIDON_LEVEL)
        return;
    if (!theBoard->IsFlagWave(theWave))
        return;   // one Poseidon with every flag wave (the last wave is one)
    Zombie* aZombie = theBoard->AddZombieInRow(ZombieType::ZOMBIE_GARGANTUAR, Sexy::Rand(LawnLanes(theBoard->StageHas6Rows())), theWave);
    if (aZombie == nullptr)
        return;
    DeepSea_MakePoseidon(aZombie);
    theBoard->DisplayAdvice("Poseidon rises from the deep!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
}

void DeepSea_PoseidonThrow(Zombie* theZombie)
{
    // called when the throw animation lets go (where a Gargantuar lets go of his Imp)
    theZombie->mHasObject = false;
    if (theZombie->mMindControlled)
        return;
    theZombie->mTridentOn = 1;
    theZombie->mTridentX = (int)theZombie->mPosX - 20;
}

void DeepSea_PoseidonUpdate(Zombie* theZombie)
{
    if ((theZombie->mPoseidon == 3 || theZombie->mPoseidon == 4) && theZombie->mBoard && theZombie->mApp->mGameScene == GameScenes::SCENE_PLAYING)
    {
        if (theZombie->mPoseidon == 4 && gSquidZapShow > 0)
            gSquidZapShow--;
        GigaPoseidonUpdate(theZombie);   // v3.26 (v3.66: the Squid Mech too)
        return;
    }
    if (theZombie->mPoseidon != 1 || theZombie->mTridentOn == 0 || theZombie->mBoard == nullptr)
        return;
    if (theZombie->mApp->mGameScene != GameScenes::SCENE_PLAYING)
        return;
    theZombie->mTridentX -= TRIDENT_SPEED;
    if (theZombie->mTridentX < -60)
    {
        theZombie->mTridentOn = 0;   // off the lawn, it missed
        return;
    }
    // the first plant its tip reaches in his lane (the top plant of a square, not the pad or pot under it)
    Plant* aHit = nullptr;
    for (Plant* aPlant : theZombie->mBoard->mPlants)
    {
        if (aPlant->mDead || aPlant->mRow != theZombie->mRow || aPlant->NotOnGround() || aPlant->mSandboxHypno)
            continue;
        if (theZombie->mTridentX > aPlant->mX + 70 || theZombie->mTridentX < aPlant->mX + 10)
            continue;
        if (aHit && Plant::IsAquatic(aPlant->mSeedType) && !Plant::IsAquatic(aHit->mSeedType))
            continue;
        aHit = aPlant;
    }
    if (aHit == nullptr)
        return;
    theZombie->mTridentOn = 0;
    aHit->mPlantHealth -= TRIDENT_DAMAGE;
    aHit->mEatenFlashCountdown = std::max(aHit->mEatenFlashCountdown, 25);
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_THUMP);
    if (aHit->mPlantHealth <= 0)
        aHit->Die();
}

void DeepSea_MakeTridentCart(Zombie* theZombie)
{
    if (theZombie == nullptr || theZombie->mZombieType != ZombieType::ZOMBIE_CATAPULT)
        return;
    theZombie->mPoseidon = 2;
}

int DeepSea_TridentDamage()
{
    return TRIDENT_DAMAGE;
}

static void DrawTridentShape(Graphics* g, int theX, int theY, bool theFlying);

void DeepSea_DrawProjectileTrident(Graphics* g)
{
    // the projectile is drawn around (14, 14): a trident lying down, prongs to the left
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    DrawTridentShape(&aG, -30, 14, true);
}

static void DrawTridentShape(Graphics* g, int theX, int theY, bool theFlying)
{
    // drawn shapes: a gold trident. Flying: lying down, prongs to the left (the tip at theX). Held: standing up, prongs on top.
    Color aGold(250, 205, 60), aDark(170, 120, 20);
    if (theFlying)
    {
        g->SetColor(aDark);
        g->FillRect(theX + 14, theY - 1, 80, 4);
        g->SetColor(aGold);
        g->FillRect(theX + 14, theY - 2, 80, 2);
        g->FillRect(theX + 12, theY - 12, 4, 26);            // the cross bar
        for (int i = -1; i <= 1; i++)
        {
            int aY = theY + i * 10;
            g->FillRect(theX + 2, aY - 1, 12, 3);            // the prongs
            g->FillRect(theX, aY - 3 + (i + 1) * 2 / 2, 4, 3);
        }
    }
    else
    {
        g->SetColor(aDark);
        g->FillRect(theX - 1, theY + 14, 4, 110);
        g->SetColor(aGold);
        g->FillRect(theX - 2, theY + 14, 2, 110);
        g->FillRect(theX - 12, theY + 12, 26, 4);
        for (int i = -1; i <= 1; i++)
        {
            int aX = theX + i * 10;
            g->FillRect(aX - 1, theY + 2, 3, 12);
            g->FillRect(aX - 2, theY, 5, 4);
        }
    }
}

void DeepSea_DrawTrident(Zombie* theZombie, Graphics* g)
{
    if (theZombie->mPoseidon == 3)
    {
        // v3.26: Giga Poseidon's trident flies in a high arc from him to its plant, tip first
        if (!theZombie->mTridentOn || theZombie->IsDeadOrDying())
            return;
        Graphics aG(*g);
        aG.SetColorizeImages(false);
        float t = std::clamp(theZombie->mGigaFly / (float)GIGA_FLY_TICKS, 0.0f, 1.0f);
        float aX = theZombie->mTridentX + (theZombie->mGigaToX - theZombie->mTridentX) * t;
        float aY = theZombie->mGigaFromY + (theZombie->mGigaToY - theZombie->mGigaFromY) * t - std::sin(t * 3.14159f) * 160.0f;
        DrawTridentShape(&aG, (int)(aX - theZombie->mX) - 10, (int)(aY - theZombie->mY), true);
        return;
    }
    if (theZombie->mPoseidon != 1)
        return;
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    if (theZombie->mTridentOn)
        DrawTridentShape(&aG, theZombie->mTridentX - (int)theZombie->mX, 70, true);
    else if (theZombie->mHasObject && !theZombie->IsDeadOrDying() && ModArt_Get("poseidon") == nullptr)
        DrawTridentShape(&aG, 0, -50 + (int)(-theZombie->mAltitude), false);   // in his hand: a guess until a screenshot
}

// v3.66: the Squid Mech, Bubba's picture hovering over the water with a slow bob (size and spot are guesses)
static bool DrawSquidMech(Zombie* theZombie, Graphics* g)
{
    Image* aImage = ModArt_Get("squid_mech");
    if (aImage == nullptr)
        return false;
    float aScale = 1.3f;
    float aW = (float)aImage->GetWidth() * aScale, aH = (float)aImage->GetHeight() * aScale;
    float x = 45.0f - aW / 2.0f;
    float y = 125.0f - aH + std::sin(theZombie->mZombieAge * 0.04f) * 6.0f;
    int aAlpha = 255;
    Reanimation* aBody = theZombie->mApp->ReanimationTryToGet(theZombie->mBodyReanimID);
    if (theZombie->IsDeadOrDying())
    {
        float aDone = aBody ? std::clamp(aBody->mAnimTime, 0.0f, 1.0f) : 1.0f;
        y += aDone * 60.0f;   // sinks into the dark
        aAlpha = (int)(255 * (1.0f - aDone));
    }
    Graphics aG(*g);
    Color aColor(255, 255, 255, aAlpha);
    bool aTint = aAlpha < 255;
    if (theZombie->mChilledCounter > 0 || theZombie->mIceTrapCounter > 0)
    {
        aColor = Color(120, 120, 255, aAlpha);
        aTint = true;
    }
    if (theZombie->mJustGotShotCounter > 0)
    {
        aColor = Color(255, 210, 210, aAlpha);
        aTint = true;
    }
    if (theZombie->mMindControlled)
    {
        aColor = Color(196, 0, 255, aAlpha);
        aTint = true;
    }
    aG.SetColorizeImages(aTint);
    aG.SetColor(aColor);
    aG.DrawImage(aImage, Rect((int)x, (int)y, (int)aW, (int)aH), Rect(0, 0, aImage->GetWidth(), aImage->GetHeight()));
    return true;
}

bool DeepSea_DrawPoseidon(Zombie* theZombie, Graphics* g)
{
    // Bubba's picture instead of the Gargantuar, sunk in the water up to his knees (the spot and the waterline are guesses)
    if (theZombie->mPoseidon == 4)
        return DrawSquidMech(theZombie, g);   // v3.66
    bool aCart = theZombie->mPoseidon == 2;
    Image* aImage = ModArt_Get(aCart ? "trident_cart" : "poseidon");
    if (aImage == nullptr)
        return false;   // falls back to the sea-blue Gargantuar / Catapult Zombie
    float aScale = theZombie->mPoseidon == 3 ? 1.3f : 1.0f;   // v3.26: Giga Poseidon is bigger (a guess)
    float aW = (float)aImage->GetWidth() * aScale, aH = (float)aImage->GetHeight() * aScale;
    float x = (aCart ? 75.0f : 45.0f) - aW / 2.0f;   // the cart: a guess, over the Catapult Zombie's spot
    float y = (aCart ? 118.0f : 122.0f) - aH - theZombie->mAltitude;
    int aAlpha = 255;
    Reanimation* aBody = theZombie->mApp->ReanimationTryToGet(theZombie->mBodyReanimID);
    if (theZombie->IsDeadOrDying())
    {
        float aDone = aBody ? std::clamp(aBody->mAnimTime, 0.0f, 1.0f) : 1.0f;
        x += aDone * 30.0f;
        y += aDone * 40.0f;   // sinks
        aAlpha = (int)(255 * (1.0f - aDone));
    }
    else if (theZombie->mZombiePhase == ZombiePhase::PHASE_GARGANTUAR_SMASHING && aBody)
    {
        float t = aBody->mAnimTime;
        float aLift = t < 0.55f ? t / 0.55f : std::max(0.0f, 1.0f - (t - 0.55f) / 0.1f);
        x += aLift * 8.0f;
        y -= aLift * 14.0f;
    }
    else if (theZombie->mZombiePhase == ZombiePhase::PHASE_CATAPULT_LAUNCHING && aBody)
        x += std::sin(std::clamp(aBody->mAnimTime, 0.0f, 1.0f) * 3.14159f) * 6.0f;   // the cart rocks as it throws
    else if (theZombie->mZombiePhase == ZombiePhase::PHASE_GARGANTUAR_THROWING && aBody)
        x += std::sin(std::clamp(aBody->mAnimTime, 0.0f, 1.0f) * 3.14159f) * 12.0f;   // leans back to throw
    else if (!theZombie->IsImmobilizied() && !aCart)
        y += std::abs(std::sin(theZombie->mZombieAge * 0.06f)) * -3.0f;   // a heavy wade
    Graphics aG(*g);
    if (theZombie->mInPool)
        aG.ClipRect((int)x - 40, (int)y - 200, (int)aW + 80, (int)(122.0f - 12.0f - (y - 200.0f)));   // under the water: hidden
    bool aTint = aAlpha < 255 || theZombie->mChilledCounter > 0 || theZombie->mIceTrapCounter > 0;
    aG.SetColorizeImages(aTint);
    Color aColor(255, 255, 255, aAlpha);
    if (theZombie->mPoseidon == 3)
    {
        aG.SetColorizeImages(true);
        aColor = Color(150, 175, 255, aAlpha);   // v3.26: Giga Poseidon, a deeper sea blue
    }
    if (theZombie->mChilledCounter > 0 || theZombie->mIceTrapCounter > 0)
        aColor = Color(75, 75, 255, aAlpha);
    if (theZombie->mMindControlled)
    {
        aG.SetColorizeImages(true);
        aColor = Color(196, 0, 255, aAlpha);   // hypnotized (Sandbox)
    }
    aG.SetColor(aColor);
    Rect aDest((int)x, (int)y, (int)aW, (int)aH);
    Rect aSrc(0, 0, aImage->GetWidth(), aImage->GetHeight());
    aG.DrawImage(aImage, aDest, aSrc);
    if (theZombie->mPoseidon == 3 && aAlpha == 255 && !theZombie->mMindControlled)
    {
        // v3.26: glowing red eyes like a Giga-gargantuar (the spot is a guess)
        Graphics aEyes(*g);
        aEyes.SetColor(Color(255, 30, 30, 200));
        int aEX = (int)(x + aW * 0.5f), aEY = (int)(y + aH * 0.14f);
        aEyes.FillRect(aEX - 9, aEY, 6, 4);
        aEyes.FillRect(aEX + 3, aEY, 6, 4);
    }
    DeepSea_DrawTrident(theZombie, g);   // a thrown trident still flying
    return true;
}

// ---- v3.26: the Deep Sea 5 boss fight, and Sea-shrooms at night -------------------------------------------------------
void DeepSea_UpdateBoard(Board* theBoard)
{
    if (theBoard == nullptr || !AnyBossLevel() || theBoard->mApp->mGameScene != GameScenes::SCENE_PLAYING || gGigaDown)
        return;
    bool aSquid = SquidBossLevel();
    Zombie* aGiga = FindGiga(theBoard);
    if (!gGigaCame)
    {
        if (aGiga)
        {
            gGigaCame = true;   // already here (a saved game)
            return;
        }
        if (++gGigaClock < GIGA_ARRIVE_TICKS)
            return;
        gGigaCame = true;
        int aRows = LawnLanes(theBoard->StageHas6Rows());
        aGiga = theBoard->AddZombieInRow(ZombieType::ZOMBIE_REDEYE_GARGANTUAR, aRows / 2, Zombie::ZOMBIE_WAVE_DEBUG);
        if (aGiga == nullptr)
            return;
        DeepSea_MakeGigaPoseidon(aGiga);
        aGiga->mBodyHealth = aGiga->mBodyMaxHealth = aSquid ? SQUID_BOSS_HP : GIGA_BOSS_HP;
        if (aSquid)
        {
            aGiga->mPoseidon = 4;   // v3.66: the Squid Mech
            aGiga->mGigaTimer = SQUID_FIRST_STUN;
        }
        aGiga->mPosX = GIGA_BOSS_STOP_X;   // v3.39: rises where he will stand
        aGiga->mX = (int)aGiga->mPosX;
        theBoard->DisplayAdvice(aSquid ? "The Squid Mech rises from the dark!" : "Giga Poseidon rises from the abyss!", MessageStyle::MESSAGE_STYLE_HINT_FAST, AdviceType::ADVICE_NONE);
        theBoard->mApp->PlaySample(Sexy::SOUND_HUGE_WAVE);
        return;
    }
    if (aGiga && !aGiga->IsDeadOrDying())
        return;
    // he's down: every other zombie goes, and the level ends with him (like Great Wall 5)
    gGigaDown = true;
    Cheats_SetDragonDefeated();
    theBoard->mCurrentWave = theBoard->mNumWaves;
    for (Zombie* aZombie : theBoard->mZombies)
        if (aZombie != aGiga && !aZombie->mDead && !aZombie->IsDeadOrDying() && !aZombie->mMindControlled)
            aZombie->DieNoLoot();
    theBoard->mApp->PlayFoley(FoleyType::FOLEY_GARGANTUDEATH);
    Cheats_BossFightAward(theBoard, aGiga);   // v3.82: his own loot drop came before the waves were filled, so the level never ended
}

void DeepSea_DrawOverlay(Board* theBoard, Graphics* g)
{
    if (theBoard == nullptr || !AnyBossLevel())
        return;
    Zombie* aBoss = FindGiga(theBoard);
    if (aBoss == nullptr || aBoss->IsDeadOrDying())
        return;
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    aG.mTransX += LawnCam();   // v4.80: the bar stays at the top of the screen
    aG.mTransY += LawnCamY();
    int aBarX = 250, aBarY = 8, aBarW = 300;
    aG.SetColor(Color(0, 0, 0, 200));
    aG.FillRect(aBarX - 2, aBarY - 2, aBarW + 4, 18);
    aG.SetColor(Color(15, 30, 70));
    aG.FillRect(aBarX, aBarY, aBarW, 14);
    aG.SetColor(Color(60, 150, 255));
    aG.FillRect(aBarX, aBarY, aBarW * std::max(0, aBoss->mBodyHealth) / std::max(1, aBoss->mBodyMaxHealth), 14);
    aG.SetColor(Color(255, 255, 255, 160));
    aG.FillRect(aBarX + aBarW / 2, aBarY, 1, 14);   // the half-way mark: 3 zombies a call after it
    if (aBoss->mPoseidon == 4 && gSquidZapShow > 0)
    {
        // v3.66: the Squid Mech's tentacles reach out to the plants he stunned (drawn lines, a guess)
        int aFromX = aBoss->mX + 45 - LawnCam(), aFromY = aBoss->mY + 70 - LawnCamY();
        aG.SetColor(Color(180, 120, 255, 60 + 180 * gSquidZapShow / SQUID_ZAP_SHOW));
        for (int i = 0; i < gSquidZaps; i++)
            for (int w = -1; w <= 1; w++)
                aG.DrawLine(aFromX + w, aFromY, gSquidZapX[i] + w - LawnCam(), gSquidZapY[i] - LawnCamY());
    }
    PvzpDrawString(&aG, aBoss->mPoseidon == 4 ? "SQUID MECH" : "GIGA POSEIDON", 400, aBarY + 30, FONT_BRIANNETOD16, Color(200, 235, 255), DS_ALIGN_CENTER);
}

void DeepSea_PlantUpdate(Plant* thePlant)
{
    // v3.26 (Bubba): at night a Deep Sea Sea-shroom now and then uses its Plant Food by itself
    if (thePlant->mSeedType != SeedType::SEED_SEASHROOM || thePlant->mBoard == nullptr || thePlant->mDead ||
        thePlant->mApp->mGameScene != GameScenes::SCENE_PLAYING || !thePlant->mBoard->StageIsNight() || !DeepSea_PlantInSea(thePlant))
        return;
    if (Sexy::Rand(SEASHROOM_NIGHT_FOOD) == 0 && PlantFood_CanApply(thePlant))
        PlantFood_Apply(thePlant, true);
}

// ---- v3.58 (Bubba): the Swan Tube Zombie --------------------------------------------------------------------------
// "when you break his swan tube he runs at you": the tube soaks up hits first; once it pops he swims much faster
static constexpr int   SWAN_HP = 600;             // the tube's health (a guess)
static constexpr float SWAN_RUN_SPEED = 0.7f;     // on top of his swimming speed once the tube is broken (a guess)

void DeepSea_MakeSwan(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mSwan = 1;
    theZombie->mSwanHP = SWAN_HP;
}

bool DeepSea_SwanTakeDamage(Zombie* theZombie, int& theDamage)
{
    if (theZombie->mSwan != 1 || theZombie->IsDeadOrDying() || theDamage <= 0)
        return false;
    int aTaken = std::min(theDamage, theZombie->mSwanHP);
    theZombie->mSwanHP -= aTaken;
    theDamage -= aTaken;
    if (theZombie->mSwanHP <= 0)
    {
        theZombie->mSwanHP = 0;
        theZombie->mSwan = 2;   // popped: now he runs
        theZombie->mApp->PlayFoley(FoleyType::FOLEY_TIRE_POP);
        theZombie->mApp->PlayFoley(FoleyType::FOLEY_ZOMBIESPLASH);
        theZombie->mApp->AddPvzpParticle(theZombie->mX + 40, theZombie->mY + 100, theZombie->mRenderOrder + 1, ParticleEffect::PARTICLE_PLANTING_POOL);
    }
    return theDamage <= 0;
}

void DeepSea_SwanUpdate(Zombie* theZombie)
{
    if (theZombie->mSwan != 2 || theZombie->mDead || theZombie->IsDeadOrDying() || theZombie->mBoard == nullptr ||
        theZombie->mApp->mGameScene != GameScenes::SCENE_PLAYING || theZombie->mZombiePhase != ZombiePhase::PHASE_ZOMBIE_NORMAL ||
        theZombie->IsImmobilizied() || theZombie->mIsEating)
        return;
    float aSlow = theZombie->mChilledCounter > 0 ? 0.5f : 1.0f;
    theZombie->mPosX -= (theZombie->mMindControlled ? -1.0f : 1.0f) * SWAN_RUN_SPEED * aSlow;
}

void DeepSea_DrawSwan(Zombie* theZombie, Graphics* g, float theX, float theY)
{
    if (theZombie->mSwan != 1 || theZombie->IsDeadOrDying() || ModArt_Get("swan_tube_zombie") != nullptr)
        return;   // v3.59: the picture has the swan in it
    // drawn shapes, no art: a white swan ring at the waterline with its neck and head at the front (spots are guesses)
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    int aX = static_cast<int>(theX) + 6, aY = static_cast<int>(theY) + (theZombie->mInPool ? 104 : 120);
    bool aHurt = theZombie->mSwanHP < SWAN_HP / 2;
    Color aWhite = aHurt ? Color(215, 215, 220) : Color(250, 250, 255);
    aG.SetColor(Color(150, 150, 165));
    aG.FillRect(aX - 1, aY - 1, 82, 16);
    aG.SetColor(aWhite);
    aG.FillRect(aX, aY, 80, 14);
    aG.SetColor(Color(255, 255, 255));
    aG.FillRect(aX + 4, aY + 2, 70, 3);   // shine
    // tail feathers at the back (right)
    aG.SetColor(aWhite);
    aG.FillRect(aX + 76, aY - 8, 8, 10);
    aG.FillRect(aX + 82, aY - 14, 5, 8);
    // the neck curves up at the front (left), then the head looks ahead
    aG.SetColor(Color(150, 150, 165));
    aG.FillRect(aX + 3, aY - 42, 12, 44);
    aG.FillRect(aX - 11, aY - 50, 24, 13);
    aG.SetColor(aWhite);
    aG.FillRect(aX + 4, aY - 41, 10, 42);
    aG.FillRect(aX - 10, aY - 49, 22, 11);
    aG.SetColor(Color(255, 150, 30));      // beak
    aG.FillRect(aX - 20, aY - 45, 11, 5);
    aG.SetColor(Color(30, 30, 30));
    aG.FillRect(aX - 9, aY - 45, 4, 4);    // where the beak meets the head
    aG.FillRect(aX - 2, aY - 47, 3, 3);    // eye
    if (aHurt)
    {
        aG.SetColor(Color(90, 90, 100));   // cracks
        aG.DrawLine(aX + 20, aY + 1, aX + 28, aY + 12);
        aG.DrawLine(aX + 28, aY + 12, aX + 34, aY + 4);
        aG.DrawLine(aX + 52, aY + 2, aX + 58, aY + 13);
        aG.DrawLine(aX + 6, aY - 30, aX + 12, aY - 22);
    }
}

// v3.59-3.60: one of Bubba's zombie pictures instead of the zombie's own body. On land his feet are on the ground;
// in the water the picture is moved down so that theWaterAt (a fraction of its height) is on the waterline, and
// everything below theClipAt is hidden. Spots, sizes and waterlines are guesses.
static bool DrawPictureZombie(Zombie* theZombie, Graphics* g, const char* theName, float theScale, float theWaterAt, float theClipAt)
{
    Image* aImage = ModArt_Get(theName);
    if (aImage == nullptr)
        return false;
    float aW = (float)aImage->GetWidth() * theScale, aH = (float)aImage->GetHeight() * theScale;
    float x = 48.0f - aW / 2.0f;
    float y = theZombie->mInPool ? 112.0f - theWaterAt * aH : 124.0f - aH;
    y -= theZombie->mAltitude;
    int aAlpha = 255;
    if (theZombie->IsDeadOrDying())
    {
        Reanimation* aBody = theZombie->mApp->ReanimationTryToGet(theZombie->mBodyReanimID);
        float aDone = aBody ? std::clamp(aBody->mAnimTime, 0.0f, 1.0f) : 1.0f;
        y += aDone * 30.0f;   // sinks
        aAlpha = (int)(255 * (1.0f - aDone));
    }
    else if (!theZombie->IsImmobilizied() && !Skeleton_Down(theZombie))
        y += std::sin(theZombie->mZombieAge * 0.08f) * (theZombie->mInPool ? 2.0f : 1.0f);   // bobs
    Graphics aG(*g);
    if (theZombie->mInPool)
        aG.ClipRect((int)x - 40, (int)y - 200, (int)aW + 80, (int)(200.0f + theClipAt * aH));   // below that: in the water
    Color aColor(255, 255, 255, aAlpha);
    bool aTint = aAlpha < 255;
    if (theZombie->mChilledCounter > 0 || theZombie->mIceTrapCounter > 0)
    {
        aColor = Color(75, 75, 255, aAlpha);
        aTint = true;
    }
    else if (theZombie->mPossessed)
    {
        aColor = Color(150, 245, 225, aAlpha);   // v4.63: a ghost is in him
        aTint = true;
    }
    else if (DeepSea_Boosted(theZombie))
    {
        aColor = Color(255, 205, 150, aAlpha);   // v3.60: boosted by a Lifeguard
        aTint = true;
    }
    else if (Vampire_Burning(theZombie))
    {
        aColor = theZombie->mZombieAge / 5 % 2 ? Color(255, 160, 80, aAlpha) : Color(255, 205, 140, aAlpha);   // v4.50: on fire, flickering
        aTint = true;
    }
    bool aRoared = aAlpha == 255 && Gladiantuar_SpeedScale(theZombie) > 1.0f;   // v4.50: the roar's (and the blood moon's) red glow
    if (aRoared && !aTint)
    {
        aColor = Color(255, 150, 150, aAlpha);
        aTint = true;
    }
    if (theZombie->mShock > 0 && (theZombie->mShock / 6) % 2 == 0)
    {
        aColor = Color(255, 245, 110, aAlpha);
        aTint = true;
    }
    if (theZombie->mMindControlled)
    {
        aColor = Color(196, 0, 255, aAlpha);
        aTint = true;
    }
    aG.SetColorizeImages(aTint);
    aG.SetColor(aColor);
    Rect aDest((int)x, (int)y, (int)aW, (int)aH);
    Rect aSrc(0, 0, aImage->GetWidth(), aImage->GetHeight());
    bool aMirror = (theZombie->mBigfoot && theZombie->IsWalkingBackwards()) || GigaDancer_Mirrored(theZombie);   // v4.45: he turns around to run away; the Giga Dancer moonwalks in
    aG.DrawImageMirror(aImage, aDest, aSrc, aMirror);
    if (aRoared)
    {
        Graphics aGlow(*g);
        if (theZombie->mInPool)
            aGlow.ClipRect((int)x - 40, (int)y - 200, (int)aW + 80, (int)(200.0f + theClipAt * aH));
        aGlow.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
        aGlow.SetColorizeImages(true);
        aGlow.SetColor(Color(255, 30, 20, 70 + std::abs(theZombie->mZombieAge % 60 - 30) * 3));   // like Gladiantuar_Tint
        aGlow.DrawImageMirror(aImage, aDest, aSrc, aMirror);
    }
    if (theZombie->mJustGotShotCounter > 0 && aAlpha == 255)
    {
        // a white flash when hit, like the game's zombies
        Graphics aFlash(*g);
        if (theZombie->mInPool)
            aFlash.ClipRect((int)x - 40, (int)y - 200, (int)aW + 80, (int)(200.0f + theClipAt * aH));
        aFlash.SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
        aFlash.SetColorizeImages(true);
        aFlash.SetColor(Color(255, 255, 255, std::min(255, theZombie->mJustGotShotCounter * 10)));
        aFlash.DrawImageMirror(aImage, aDest, aSrc, aMirror);
    }
    return true;
}

bool DeepSea_DrawPictureZombie(Zombie* theZombie, Graphics* g, const char* theName, float theScale)
{
    return DrawPictureZombie(theZombie, g, theName, theScale, 0.7f, 0.74f);   // v3.89: for the Jack in the Ball-oon Zombie
}

bool DeepSea_DrawSwanZombie(Zombie* theZombie, Graphics* g)
{
    // v3.59: Bubba's picture (mod-art/swan_tube_zombie.png: the zombie in a suit and sunglasses in his swan tube) while
    // the tube is whole: the tube's middle on the waterline, his legs hidden
    return DrawPictureZombie(theZombie, g, "swan_tube_zombie", 1.05f, 0.72f, 0.86f);
}

// ---- v3.60 (Bubba): the Lifeguard Zombie --------------------------------------------------------------------------
static constexpr int   LIFEGUARD_HEALTH = 1000;    // a guess
static constexpr int   LIFEGUARD_EVERY = 1500;     // Bubba: every 15 seconds
static constexpr int   LIFEGUARD_FIRST = 300;      // first whistle 3 s after he's on screen (a guess)
static constexpr int   LIFEGUARD_BOOST = 500;      // Bubba: for 5 seconds
static constexpr float LIFEGUARD_SPEED = 0.4f;     // extra px a tick while boosted (a guess)

void DeepSea_MakeLifeguard(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mLifeguard = 1;
    theZombie->mLifeguardTimer = LIFEGUARD_FIRST;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = LIFEGUARD_HEALTH;
}

static bool CanBeBoosted(Zombie* theZombie)
{
    return !theZombie->mDead && !theZombie->IsDeadOrDying() && !theZombie->mMindControlled && theZombie->mZombieType != ZombieType::ZOMBIE_BOSS &&
        !theZombie->mSkyDragon && theZombie->mGladiantuar == 0 && theZombie->mPoseidon != 3 && theZombie->mFootball != 20;   // not the bosses
}

bool DeepSea_Boosted(Zombie* theZombie)
{
    return theZombie && theZombie->mBoard && !theZombie->mLumeLit &&   // v4.46: no whistle in a Lume-shroom's light
        gLifeguardBoostUntil != 0 && theZombie->mBoard->mMainCounter < gLifeguardBoostUntil &&
        gLifeguardBoostUntil - theZombie->mBoard->mMainCounter <= (uint32_t)LIFEGUARD_BOOST &&   // left over from another board: ignored
        theZombie->mX < LawnRight() && CanBeBoosted(theZombie);
}

void DeepSea_LifeguardUpdate(Zombie* theZombie)
{
    if (theZombie->mLifeguard == 0 || theZombie->mDead || theZombie->IsDeadOrDying() || theZombie->mBoard == nullptr ||
        theZombie->mApp->mGameScene != GameScenes::SCENE_PLAYING || theZombie->mMindControlled || theZombie->IsImmobilizied() ||
        theZombie->mX >= LawnRight() - 40)
        return;   // only once he's on screen
    if (--theZombie->mLifeguardTimer > 0)
        return;
    theZombie->mLifeguardTimer = LIFEGUARD_EVERY;
    Board* aBoard = theZombie->mBoard;
    gLifeguardBoostUntil = aBoard->mMainCounter + LIFEGUARD_BOOST;   // every zombie on screen, for 5 seconds
    int aSwans = 0;
    for (Zombie* aZombie : aBoard->mZombies)
    {
        if (aZombie->mDead || aZombie->IsDeadOrDying() || aZombie->mMindControlled || aZombie->mSwan == 0 || aZombie->mX >= LawnRight())
            continue;
        // Bubba: "he can also give swan tube zombies swans, wether this is good or bad": a new tube, but no more running
        if (aZombie->mSwan == 2 || aZombie->mSwanHP < SWAN_HP)
            aSwans++;
        aZombie->mSwan = 1;
        aZombie->mSwanHP = SWAN_HP;
    }
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_BLEEP);   // his whistle (the game has no whistle sound)
    theZombie->mApp->PlayFoley(FoleyType::FOLEY_GROAN);
    if (aSwans > 0)
        theZombie->mApp->PlayFoley(FoleyType::FOLEY_BALLOONINFLATE);
}

void DeepSea_BoostUpdate(Zombie* theZombie)
{
    if (gLifeguardBoostUntil == 0 || !DeepSea_Boosted(theZombie) || theZombie->mApp->mGameScene != GameScenes::SCENE_PLAYING ||
        theZombie->mZombiePhase != ZombiePhase::PHASE_ZOMBIE_NORMAL || theZombie->IsImmobilizied() || theZombie->mIsEating)
        return;
    float aSlow = theZombie->mChilledCounter > 0 ? 0.5f : 1.0f;
    theZombie->mPosX -= LIFEGUARD_SPEED * aSlow;
}

bool DeepSea_DrawLifeguard(Zombie* theZombie, Graphics* g)
{
    // Bubba's picture (mod-art/lifeguard_zombie.png), 1.5x since it's a small icon; in the water up to his shorts
    if (!DrawPictureZombie(theZombie, g, "lifeguard_zombie", 1.5f, 0.70f, 0.74f))
        return false;
    if (DeepSea_Boosted(theZombie) && !theZombie->IsDeadOrDying() && gLifeguardBoostUntil - theZombie->mBoard->mMainCounter > LIFEGUARD_BOOST - 80)
    {
        // a few lines out of his whistle just after he blows it (drawn shapes, a guess where his mouth is)
        Graphics aG(*g);
        aG.SetColorizeImages(false);
        aG.SetColor(Color(255, 255, 255, 220));
        int aX = 20, aY = theZombie->mInPool ? 50 : 40;
        aG.DrawLine(aX, aY, aX - 14, aY - 10);
        aG.DrawLine(aX, aY + 4, aX - 18, aY + 4);
        aG.DrawLine(aX, aY + 8, aX - 14, aY + 18);
    }
    return true;
}

// ---- v3.62 (Bubba): the Fisherman Zombie ---------------------------------------------------------------------------
// "fisherman zombie who can pull plants foward without their lilly pad ... glue lilly who can block fisherman, also
// fisherman are blocked by tallnut"
static constexpr int   FISHER_HEALTH = 500;      // a guess
static constexpr int   FISHER_EVERY = 900;       // a cast every 9 s (a guess)
static constexpr int   FISHER_FIRST = 300;       // first cast 3 s after he's on screen (a guess)
static constexpr int   FISHER_RANGE = 400;       // how far his line reaches (a guess)
static constexpr int   FISHER_LINE_TICKS = 45;   // how long the line shows

void DeepSea_MakeFisherman(Zombie* theZombie)
{
    if (theZombie == nullptr)
        return;
    theZombie->mFisher = 1;
    theZombie->mFisherTimer = FISHER_FIRST;
    theZombie->mFisherCast = 0;
    theZombie->mBodyHealth = theZombie->mBodyMaxHealth = FISHER_HEALTH;
}

// the seed a plant was planted as, for checking it can stand on the tile it's pulled to
static SeedType PlantedAs(Plant* thePlant)
{
    if (thePlant->mMegaGatling)
        return SeedType::SEED_MEGA_GATLING;
    if (thePlant->mMegaFusion != SeedType::SEED_NONE && Primal_BaseSeed(thePlant->mMegaFusion) == thePlant->mSeedType)
        return thePlant->mMegaFusion;
    return thePlant->mSeedType;
}

void DeepSea_FishermanUpdate(Zombie* theZombie)
{
    if (theZombie->mFisherCast > 0)
        theZombie->mFisherCast--;
    if (theZombie->mFisher == 0 || theZombie->mDead || theZombie->IsDeadOrDying() || theZombie->mBoard == nullptr ||
        theZombie->mApp->mGameScene != GameScenes::SCENE_PLAYING || theZombie->mMindControlled || theZombie->IsImmobilizied() ||
        theZombie->mIsEating || theZombie->mX >= LawnRight() - 40)
        return;   // only once he's on screen, and not while he's eating
    if (--theZombie->mFisherTimer > 0)
        return;
    theZombie->mFisherTimer = FISHER_EVERY;
    Board* aBoard = theZombie->mBoard;
    int aRow = theZombie->mRow;
    int aMyX = theZombie->mX + 40;   // about his middle
    int aMyCol = aBoard->PixelToGridXKeepOnBoard(aMyX, theZombie->mY);
    for (int aCol = aMyCol; aCol >= 0; aCol--)
    {
        int aTileX = aBoard->GridToPixelX(aCol, aRow);
        if (aTileX + 80 > aMyX)
            continue;   // his own tile and anything behind his middle
        if (aMyX - (aTileX + 40) > FISHER_RANGE)
            return;     // nothing in reach
        PlantsOnLawn aOn;
        aBoard->GetPlantsOnLawn(aCol, aRow, &aOn);
        Plant* aPlant = aOn.mNormalPlant;
        if (aPlant == nullptr || aPlant->mDead || aPlant->NotOnGround() || aPlant->mSeedType == SeedType::SEED_COBCANNON)
            continue;
        theZombie->mFisherCast = FISHER_LINE_TICKS;
        theZombie->mFisherToX = aPlant->mX + 40;
        theZombie->mFisherToY = aPlant->mY + 40;
        if (aPlant->mSeedType == SeedType::SEED_TALLNUT)
        {
            theZombie->mApp->PlayFoley(FoleyType::FOLEY_BONK);   // the hook bounces off: a Tall-nut is too heavy
            return;
        }
        Plant* aUnder = aOn.mUnderPlant;
        if ((aUnder && Primal_Is(aUnder, SeedType::SEED_GLUE_LILY)) || (aOn.mUnderPlant2 && Primal_Is(aOn.mUnderPlant2, SeedType::SEED_GLUE_LILY)))
        {
            theZombie->mApp->PlayFoley(FoleyType::FOLEY_SPLAT);   // stuck to the Glue Lily
            return;
        }
        int aTo = aCol + 1;
        bool aFits = aTo < LawnCols() && aBoard->CanPlantAt(aTo, aRow, PlantedAs(aPlant)) == PlantingReason::PLANTING_OK &&
            PuffPack_ZaptailsFit(aBoard, aPlant, aTo, aRow);   // v4.91
        if (aFits)
        {
            // reeled one tile toward him; its Lily Pad (or pot) stays behind
            aPlant->mPlantCol = aTo;
            aPlant->mX += 80;
            aPlant->mRenderOrder = aPlant->CalcRenderOrder();
            theZombie->mFisherToX += 80;
            theZombie->mApp->PlayFoley(FoleyType::FOLEY_PLANT);
        }
        else
        {
            // nothing to stand on there: it falls in and sinks
            aBoard->mApp->AddPvzpParticle(aPlant->mX + 40, aPlant->mY + 60, static_cast<int>(RenderLayer::RENDER_LAYER_TOP),
                aBoard->IsPoolSquare(aCol, aRow) ? ParticleEffect::PARTICLE_PLANTING_POOL : ParticleEffect::PARTICLE_PLANTING);
            theZombie->mApp->PlayFoley(FoleyType::FOLEY_ZOMBIESPLASH);
            aPlant->Die();
        }
        return;
    }
}

void DeepSea_DrawFisherman(Zombie* theZombie, Graphics* g)
{
    if (theZombie->mFisher == 0 || theZombie->IsDeadOrDying())
        return;
    // a fishing rod out of his hand (drawn lines; the Graphics is at his position, a guess where his hand is)
    Graphics aG(*g);
    aG.SetColorizeImages(false);
    int aHandX = 30, aHandY = theZombie->mInPool ? 70 : 62;
    int aTipX = aHandX - 38, aTipY = aHandY - 52;
    aG.SetColor(Color(110, 70, 30, 255));
    aG.DrawLine(aHandX, aHandY, aTipX, aTipY);
    aG.DrawLine(aHandX + 1, aHandY, aTipX + 1, aTipY);
    aG.SetColor(Color(230, 230, 230, 200));
    if (theZombie->mFisherCast > 0)
        aG.DrawLine(aTipX, aTipY, theZombie->mFisherToX - theZombie->mX, theZombie->mFisherToY - theZombie->mY);
    else
        aG.DrawLine(aTipX, aTipY, aTipX - 4, aTipY + 40);   // the line hanging down
}
