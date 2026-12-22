// PvZ 1.5 (v3.92, Bubba): the Zombie Lab. See ZombieLab.h.
#include "ZombieLab.h"
#include "Board.h"
#include "Zombie.h"
#include "Cheats.h"
#include "Chrono.h"
#include "JackBalloon.h"
#include "Zombotany3.h"
#include "ZombotanyDeluxe.h"
#include "../GameConstants.h"
#include "../LawnApp.h"
#include "../PvzpLib/PvzpCommon.h"
#include <algorithm>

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
    bool gLegendarySent = false;
}

void ZombieLab_OverrideWaves(Board* theBoard)
{
    if (!Cheats_IsZombieLab())
        return;
    gLegendarySent = false;
    for (int w = 0; w < theBoard->mNumWaves && w < MAX_ZOMBIE_WAVES; w++)
    {
        int aTotal = 0;
        for (const Pick& aPick : kPicks)
            if (w >= aPick.mFromWave)
                aTotal += aPick.mWeight;
        for (int i = 0; i < MAX_ZOMBIES_IN_WAVE && theBoard->mZombiesInWave[w][i] != ZombieType::ZOMBIE_INVALID; i++)
        {
            ZombieType& aType = theBoard->mZombiesInWave[w][i];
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
    // one zombie of the last wave is a Peashooter Zombie, who becomes the Legendary Umbrella Puff-shroom Zombie
    int aLast = std::min(theBoard->mNumWaves, MAX_ZOMBIE_WAVES) - 1;
    if (aLast >= 0)
        for (int i = 0; i < MAX_ZOMBIES_IN_WAVE && theBoard->mZombiesInWave[aLast][i] != ZombieType::ZOMBIE_INVALID; i++)
            if (theBoard->mZombiesInWave[aLast][i] != ZombieType::ZOMBIE_FLAG)
            {
                theBoard->mZombiesInWave[aLast][i] = ZombieType::ZOMBIE_PEA_HEAD;
                break;
            }
}

void ZombieLab_OnZombieInit(Zombie* theZombie)
{
    if (!Cheats_IsZombieLab() || theZombie->mBoard == nullptr ||
        (theZombie->mFromWave < 0 && theZombie->mFromWave != Zombie::ZOMBIE_WAVE_CUTSCENE))
        return;   // the zombies out of a Chrono Zombie's portal (and the Sunflower Zombies' children) stay plain
    if (theZombie->mZTDeluxe != ZTD_NONE || theZombie->mZombotany3 != 0 || theZombie->mChrono || theZombie->mJackBalloon)
        return;
    Board* aBoard = theZombie->mBoard;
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
        if (!gLegendarySent && theZombie->mFromWave >= 0 && theZombie->mFromWave == aBoard->mNumWaves - 1)
        {
            gLegendarySent = true;
            Zombotany3_Make(theZombie, ZT3_LEGENDARY);
            break;
        }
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
