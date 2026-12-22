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
    constexpr float ENERGY_MAX = 500.0f;
    constexpr float ENERGY_COST = 250.0f;     // Bubba: "for 250 you can click a tile"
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
    int                 gPlayTimer = 0;
    int                 gPlantsEatenAt = 0;

    bool Playing(Board* theBoard)
    {
        return Cheats_IsZombieLab() && theBoard && theBoard->mApp->mGameScene == GameScenes::SCENE_PLAYING;
    }

    void AddEnergy(float theAmount)
    {
        gEnergy = std::clamp(gEnergy + theAmount, 0.0f, ENERGY_MAX);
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
    if (!Cheats_IsZombieLab() || theWave < 2)
        return;
    // the ambush: 1-2 portals a wave (3 on a flag wave), on free land tiles in columns 4-8
    bool aFlag = theBoard->IsFlagWave(theWave);
    int aCount = aFlag ? 3 : 1 + Sexy::Rand(2);
    static const ZombieType kTypes[] = { ZombieType::ZOMBIE_NORMAL, ZombieType::ZOMBIE_TRAFFIC_CONE, ZombieType::ZOMBIE_PAIL, ZombieType::ZOMBIE_DOOR };
    for (int n = 0; n < aCount; n++)
    {
        for (int aTry = 0; aTry < 20; aTry++)
        {
            int aCol = 3 + Sexy::Rand(5);
            int aRow = Sexy::Rand(theBoard->StageHas6Rows() ? 6 : 5);
            if (theBoard->mPlantRow[aRow] == PlantRowType::PLANTROW_DIRT || theBoard->mPlantRow[aRow] == PlantRowType::PLANTROW_POOL ||
                PortalAt(aCol, aRow) || theBoard->GetTopPlantAt(aCol, aRow, PlantPriority::TOPPLANT_ANY))
                continue;
            OpenPortal(theBoard, aCol, aRow, kTypes[Sexy::Rand(4)]);
            break;
        }
    }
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
        if (gEnergy < ENERGY_COST)
        {
            theBoard->mApp->PlaySample(Sexy::SOUND_BUZZER);
            return true;
        }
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
    gEnergy -= ENERGY_COST;
    if (Sexy::Rand(2) == 0)   // Bubba: "make this a 50 50"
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

void ZombieLab_DrawGround(Board* theBoard, Graphics* g)
{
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
        int aBottom = theBoard->GridToPixelY(s.mCol, theBoard->StageHas6Rows() ? 5 : 4) + 100;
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
    bool aReady = gEnergy >= ENERGY_COST;
    aG.SetColor(Color(10, 20, 40, 220));
    aG.FillRect(kBar);
    int aFill = static_cast<int>((kBar.mWidth - 4) * gEnergy / ENERGY_MAX);
    int aGlow = aReady ? static_cast<int>(40.0f * std::sin(theBoard->mMainCounter * 0.2f)) : 0;
    aG.SetColor(gArmed ? Color(255, 220, 90) : Color(40, 160 + aGlow, 255));
    aG.FillRect(kBar.mX + 2, kBar.mY + 2, aFill, kBar.mHeight - 4);
    aG.SetColor(Color(255, 255, 255));
    int aMark = kBar.mX + 2 + (kBar.mWidth - 4) / 2;   // the 250 mark
    aG.FillRect(aMark, kBar.mY, 2, kBar.mHeight);
    aG.DrawRect(kBar.mX, kBar.mY, kBar.mWidth - 1, kBar.mHeight - 1);
    std::string aText = gArmed ? "CLICK A TILE! (right click: cancel)" :
        aReady ? std::format("ENERGY {} - CLICK TO USE 250", static_cast<int>(gEnergy)) : std::format("ENERGY {} / 250", static_cast<int>(gEnergy));
    PvzpDrawString(&aG, aText, kBar.mX + kBar.mWidth / 2, kBar.mY + 17, Sexy::FONT_BRIANNETOD12, Color(255, 255, 255), DS_ALIGN_CENTER);
}
