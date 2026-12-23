// PvZ 1.5 (v5.01): Pot Fight. See PotFight.h.
#include "PotFight.h"
#include "PotFightSim.h"
#include "../LawnApp.h"
#include "../Resources.h"
#include "../GameConstants.h"
#include "../PvzpLib/PvzpCommon.h"
#include "../PvzpLib/PvzpFoley.h"
#include "../PvzpLib/PvzpParticle.h"
#include "../PvzpLib/Reanimator.h"
#include "../PvzpLib/FilterEffect.h"
#include "ModArt.h"
#include "Plant.h"
#include "Zombie.h"
#include "System/Music.h"
#include "System/PlayerInfo.h"
#include "System/ReanimationLawn.h"
#include "Widget/ChallengeScreen.h"
#include "graphics/Graphics.h"
#include "graphics/Font.h"
#include "graphics/Image.h"
#include "widget/Widget.h"
#include "widget/WidgetManager.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <ctime>
#include <format>
#include <map>
#include <memory>
#include <string>
#include <vector>

using namespace Sexy;


bool PotFight_Beaten(LawnApp* theApp)
{
    return theApp && theApp->mPlayerInfo && (static_cast<uint32_t>(theApp->mPlayerInfo->mPurchases[79]) & POT_FIGHT_WON) != 0;
}

namespace
{
const float BOT_SCALE = 0.85f;      // the Zombot
const float DRONE_SCALE = 0.8f;     // the plant and the pot
const char* SPIT_ANIM = "anim_head_attack_3";
const float SPIT_AT = 0.4f;         // how far into that animation his mouth is open (0.37 to 0.42 in the real boss fight)
const int   BOT_BACK_LEG = 4, BOT_FRONT_LEG = 5, BOT_BACK_ARM = 6;   // RENDER_GROUP_BOSS_* in Zombie.cpp
const int   DEATH_PIECES = 100;     // render groups from here on: one a part once he falls apart

struct Piece    { float x = 0, y = 0, vx = 0, vy = 0, rot = 0, spin = 0; int wait = 0; bool isHead = false; };

// theImage's cel 0, centered, turned and scaled to fit in theSize pixels
void DrawSpun(Graphics* g, Image* theImage, float theX, float theY, float theSize, float theRot, const Color& theColor = Color(255, 255, 255),
    bool theActualScale = false, int theMode = Graphics::DRAWMODE_NORMAL)
{
    if (theImage == nullptr)
        return;
    int w = theImage->GetCelWidth(), h = theImage->GetCelHeight();
    if (w <= 0 || h <= 0)
        return;
    float s = theActualScale ? theSize : theSize / std::max(w, h);
    SexyTransform2D m;
    m.LoadIdentity();
    m.Scale(s, s);
    m.RotateRad(theRot);
    m.Translate(theX + g->mTransX, theY + g->mTransY);
    PvzpBltMatrix(g, theImage, m, g->mClipRect, theColor, theMode, Rect(0, 0, w, h));
}

Image* Junk(int i)   // what the zombie ball is made of (and what flies out of it)
{
    Image* kJunk[] = { IMAGE_ZOMBIEPOLEVAULTERHEAD, IMAGE_REANIM_ZOMBIE_CONE1, IMAGE_ZOMBIEFOOTBALLHEAD, IMAGE_REANIM_ZOMBIE_BUCKET1, IMAGE_ZOMBIEDANCERHEAD,
        IMAGE_REANIM_ZOMBIE_FOOTBALL_HELMET, IMAGE_ZOMBIELADDERHEAD, IMAGE_REANIM_ZOMBIE_DIGGER_HARDHAT, IMAGE_ZOMBIEBACKUPDANCERHEAD, IMAGE_REANIM_ZOMBIE_CONE1,
        IMAGE_ZOMBIEDIGGERHEAD, IMAGE_REANIM_ZOMBIE_BUCKET1 };
    return kJunk[i % std::size(kJunk)];
}

Image* Head(int i)
{
    Image* kHeads[] = { IMAGE_ZOMBIEPOLEVAULTERHEAD, IMAGE_ZOMBIEDANCERHEAD, IMAGE_ZOMBIELADDERHEAD, IMAGE_ZOMBIEBACKUPDANCERHEAD, IMAGE_ZOMBIEFOOTBALLHEAD };
    return kHeads[i % std::size(kHeads)];
}
}   // namespace

class PotFightWidget : public Widget
{
public:
    LawnApp*    mApp;
    std::unique_ptr<PotFight::Game> mGame;
    std::unique_ptr<Zombie> mBoss;              // off any board, like the Almanac's: only its animation is used
    std::array<std::unique_ptr<Plant>, 4> mPlants;   // Gatling Pea, Threepeater, Flower Pot, Pumpkin
    ReanimationID mIce = ReanimationID::REANIMATIONID_NULL;
    std::vector<ParticleSystemID> mParticles;
    ParticleSystemID mSmoke = ParticleSystemID::PARTICLESYSTEMID_NULL;
    std::map<int, Piece> mPieces;               // the Zombot's parts while he falls apart, by track
    float       mHeadX = 640, mHeadY = 270;     // the middle of his head in the animation's own pixels
    int         mMouseX = -1, mMouseY = -1;
    float       mWantX = 150, mWantY = 300;
    bool        mLeft = false, mRight = false, mUp = false, mDown = false;
    bool        mPaused = false, mSpitting = false, mKeysUsed = false;
    int         mCounter = 0, mFlash = 0, mShake = 0, mJalapeno = 0, mOver = 0;
    bool        mFirstWin = false;   // v5.09: this win gave the Acid-shroom
    Color       mEyes = Color(255, 255, 255);

    explicit PotFightWidget(LawnApp* theApp) : mApp(theApp)
    {
        mWantsFocus = true;
        const SeedType kSeeds[4] = { SeedType::SEED_GATLINGPEA, SeedType::SEED_THREEPEATER, SeedType::SEED_FLOWERPOT, SeedType::SEED_PUMPKINSHELL };
        for (int i = 0; i < 4; i++)
        {
            mPlants[i] = std::make_unique<Plant>();
            mPlants[i]->mBoard = nullptr;
            mPlants[i]->mIsOnBoard = false;
            mPlants[i]->PlantInitialize(0, 0, kSeeds[i], SeedType::SEED_NONE);
            mPlants[i]->mX = mPlants[i]->mY = 0;
            mPlants[i]->mStreetScale = DRONE_SCALE;
            mPlants[i]->Update();
        }
        if (Reanimation* aIce = mApp->AddReanimation(0, 0, 0, ReanimationType::REANIM_BOSS_ICEBALL))
        {
            aIce->PlayReanim("anim_role", ReanimLoopType::REANIM_LOOP, 0, 6.0f);
            aIce->AssignRenderGroupToTrack("ice_highlight", 1);
            mIce = mApp->ReanimationGetID(aIce);
        }
        NewGame();
    }

    void Clean()   // before the widget goes away
    {
        if (mBoss)
            mBoss->DieNoLoot();
        mBoss.reset();
        for (auto& aPlant : mPlants)
        {
            if (aPlant)
                aPlant->Die();
            aPlant.reset();
        }
        if (Reanimation* aIce = mApp->ReanimationTryToGet(mIce))
            aIce->ReanimationDie();
        KillParticles();
    }

    void KillParticles()
    {
        for (ParticleSystemID aID : mParticles)
            if (PvzpParticleSystem* aParticle = mApp->ParticleTryToGet(aID))
                aParticle->ParticleSystemDie();
        mParticles.clear();
    }

    void NewGame()
    {
        mGame = std::make_unique<PotFight::Game>(static_cast<uint32_t>(std::time(nullptr)) * 2654435761u + static_cast<uint32_t>(mCounter));
        KillParticles();
        mPieces.clear();
        mPaused = mSpitting = false;
        mFlash = mShake = mJalapeno = mOver = 0;
        MakeBoss();
        mApp->mMusic->MakeSureMusicIsPlaying(MusicTune::MUSIC_TUNE_FINAL_BOSS_BRAINIAC_MANIAC);
    }

    // ---- the Zombot

    Reanimation* Bot() const { return mBoss ? mApp->ReanimationTryToGet(mBoss->mBodyReanimID) : nullptr; }

    static bool TrackSpot(Reanimation* theReanim, const char* theTrack, float& theX, float& theY)
    {
        if (!theReanim->TrackExists(theTrack))
            return false;
        return TrackSpot(theReanim, theReanim->FindTrackIndex(theTrack), theX, theY);
    }

    static bool TrackSpot(Reanimation* theReanim, int theTrack, float& theX, float& theY)
    {
        ReanimatorTransform aNow;
        theReanim->GetCurrentTransform(theTrack, &aNow);
        if (aNow.mFrame < 0)
            return false;   // not in this part of the animation
        SexyTransform2D m;
        theReanim->GetTrackMatrix(theTrack, m);
        theX = m.m02;
        theY = m.m12;
        return true;
    }

    void MakeBoss()
    {
        if (mBoss)
            mBoss->DieNoLoot();
        mBoss = std::make_unique<Zombie>();
        mBoss->mBoard = nullptr;
        mBoss->ZombieInitialize(0, ZombieType::ZOMBIE_BOSS, false, nullptr, Zombie::ZOMBIE_WAVE_UI);
        Reanimation* aBot = Bot();
        if (aBot == nullptr)
            return;
        // find his head and his mouth in the animation, so peas, beams and glows line up with what's drawn
        aBot->mOverlayMatrix.LoadIdentity();
        aBot->mAnimTime = 0;
        float x, y;
        if (TrackSpot(aBot, "Boss_head", x, y) && x > 350 && x < 850 && y > 60 && y < 500)
        {
            mHeadX = x;
            mHeadY = y;
        }
        if (aBot->TrackExists(SPIT_ANIM))
        {
            aBot->PlayReanim(SPIT_ANIM, ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 0, 12.0f);
            aBot->mAnimTime = SPIT_AT;
            if (TrackSpot(aBot, "Boss_jaw", x, y))
            {
                mGame->mMouthDX = std::clamp((x - mHeadX) * BOT_SCALE - 25.0f, -130.0f, -30.0f);
                mGame->mMouthDY = std::clamp((y - mHeadY) * BOT_SCALE, 0.0f, 90.0f);
            }
        }
        Idle(aBot);
        PlaceBot(aBot);
        aBot->Update();
    }

    static void Idle(Reanimation* theBot)
    {
        theBot->PlayReanim("anim_head_idle", ReanimLoopType::REANIM_LOOP, 0, 12.0f);
        theBot->mAnimTime = 0;
    }

    void PlaceBot(Reanimation* theBot)
    {
        theBot->mOverlayMatrix.LoadIdentity();
        theBot->OverrideScale(BOT_SCALE, BOT_SCALE);
        theBot->SetPosition(mGame->mBossX - mHeadX * BOT_SCALE, mGame->mBossY - mHeadY * BOT_SCALE);
    }

    void Driver(const char* theAnim, float theRate)   // Dr. Zomboss in his cockpit
    {
        Reanimation* aHead = mBoss ? mApp->ReanimationTryToGet(mBoss->mSpecialHeadReanimID) : nullptr;
        if (aHead && aHead->TrackExists(theAnim))
            aHead->PlayReanim(theAnim, ReanimLoopType::REANIM_LOOP, 20, theRate);
    }

    void StartSpit()   // his eyes flash and his mouth opens in time with the attack
    {
        Reanimation* aBot = Bot();
        PotFight::Attack a = mGame->mAttack;
        mEyes = a == PotFight::ATT_LASER ? Color(255, 255, 255) : a == PotFight::ATT_BALL ? Color(255, 50, 30) : Color(70, 150, 255);
        if (aBot == nullptr || !aBot->TrackExists(SPIT_ANIM))
            return;
        aBot->PlayReanim(SPIT_ANIM, ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 20, 12.0f);
        aBot->mAnimTime = 0;
        aBot->mAnimRate = SPIT_AT * aBot->mFrameCount * 100.0f / PotFight::Game::WindupTicks(a);
        mSpitting = true;
        Image *aEye = nullptr, *aMouth = nullptr;   // red, the pictures' own color
        if (a != PotFight::ATT_BALL)
        {
            aEye = IMAGE_REANIM_ZOMBIE_BOSS_EYEGLOW_BLUE;
            aMouth = IMAGE_REANIM_ZOMBIE_BOSS_MOUTHGLOW_BLUE;
            if (a == PotFight::ATT_LASER && aEye && aMouth)
            {
                aEye = FilterEffectGetImage(aEye, FilterEffect::FILTER_EFFECT_WHITE);
                aMouth = FilterEffectGetImage(aMouth, FilterEffect::FILTER_EFFECT_WHITE);
            }
        }
        if (aBot->TrackExists("Boss_eyeglow_red"))
            aBot->SetImageOverride("Boss_eyeglow_red", aEye);
        if (aBot->TrackExists("Boss_mouthglow_red"))
            aBot->SetImageOverride("Boss_mouthglow_red", aMouth);
        Driver("anim_drive", 36.0f);
    }

    void DamageLook()   // the same broken parts as in his own level
    {
        Reanimation* aBot = Bot();
        if (aBot == nullptr)
            return;
        auto Set = [&](const char* theTrack, Image* theImage)
        {
            if (theImage && aBot->TrackExists(theTrack))
                aBot->SetImageOverride(theTrack, theImage);
        };
        bool aWorse = mGame->Phase() == 2;
        Set("Boss_head", aWorse ? IMAGE_REANIM_ZOMBIE_BOSS_HEAD_DAMAGE2 : IMAGE_REANIM_ZOMBIE_BOSS_HEAD_DAMAGE1);
        Set("Boss_jaw", aWorse ? IMAGE_REANIM_ZOMBIE_BOSS_JAW_DAMAGE2 : IMAGE_REANIM_ZOMBIE_BOSS_JAW_DAMAGE1);
        Set("Boss_outerarm_hand", aWorse ? IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_HAND_DAMAGE2 : IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_HAND_DAMAGE1);
        Set("Boss_outerarm_thumb2", aWorse ? IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_THUMB_DAMAGE2 : IMAGE_REANIM_ZOMBIE_BOSS_OUTERARM_THUMB_DAMAGE1);
        Set("Boss_innerleg_foot", IMAGE_REANIM_ZOMBIE_BOSS_FOOT_DAMAGE1);
        if (aWorse)
            Set("Boss_outerleg_foot", IMAGE_REANIM_ZOMBIE_BOSS_FOOT_DAMAGE2);
    }

    void FallApart()   // every part of him gets its own way down
    {
        Reanimation* aBot = Bot();
        if (aBot == nullptr)
            return;
        aBot->mAnimRate = 0;
        for (int i = 0; i < aBot->mDefinition->mTracks.count; i++)
        {
            const char* aName = aBot->mDefinition->mTracks.tracks[i].mName;
            if (aBot->mTrackInstances[i].mRenderGroup == RENDER_GROUP_HIDDEN)
                continue;
            Piece p;
            bool aHead = StrStartsWithIgnoreCase(aName, "Boss_head") || StrStartsWithIgnoreCase(aName, "Boss_jaw") || StrStartsWithIgnoreCase(aName, "Boss_eye") ||
                StrStartsWithIgnoreCase(aName, "Boss_mouth") || StrStartsWithIgnoreCase(aName, "Boss_innerjaw") || StrStartsWithIgnoreCase(aName, "Boss_antenna") || StrStartsWithIgnoreCase(aName, "Boss_neck");
            if (aHead)   // the head stays in one piece, with Dr. Zomboss in it, and goes last
            {
                p.vx = -0.5f;
                p.vy = -1.2f;
                p.wait = 270;
                p.isHead = true;
            }
            else
            {
                p.vx = RandRangeFloat(-1.6f, 1.6f);
                p.vy = RandRangeFloat(-2.2f, 0.0f);
                p.spin = RandRangeFloat(-0.03f, 0.03f);
                p.wait = 90 + Rand(170);
            }
            aBot->mTrackInstances[i].mRenderGroup = DEATH_PIECES + i;
            mPieces[i] = p;
        }
        Driver("anim_idle", 30.0f);
    }

    void UpdateBot()
    {
        Reanimation* aBot = Bot();
        if (aBot == nullptr)
            return;
        using namespace PotFight;
        if (mSpitting && mGame->mState != BOSS_DYING)
        {
            if (mGame->mState == BOSS_LASER)
                aBot->mAnimRate = 0;   // his mouth stays open as long as the beam lasts
            else if (mGame->mState != BOSS_WINDUP)
            {
                if (aBot->mAnimRate < 12.0f)
                    aBot->mAnimRate = 12.0f;
                if (aBot->mLoopCount > 0)
                {
                    mSpitting = false;
                    Idle(aBot);
                    Driver("anim_idle", 18.0f);
                }
            }
        }
        PlaceBot(aBot);
        aBot->Update();
        for (auto& [i, p] : mPieces)
        {
            if (p.wait > 0)
            {
                p.wait--;
                continue;
            }
            p.x += p.vx;
            p.y += p.vy;
            p.vy += 0.05f;
            p.rot += p.spin;
        }
    }

    // ---- sounds and sparkles

    void Boom(float x, float y, ParticleEffect theEffect)
    {
        if (PvzpParticleSystem* aParticle = mApp->AddPvzpParticle(x, y, 0, theEffect))
            mParticles.push_back(mApp->ParticleGetID(aParticle));
    }

    void Smoke()   // it never stops by itself, so there is one, which goes where he goes
    {
        PvzpParticleSystem* aSmoke = mApp->ParticleTryToGet(mSmoke);
        if (mGame->Phase() < 2 || mGame->Won())
        {
            if (aSmoke)
                aSmoke->ParticleSystemDie();
            mSmoke = ParticleSystemID::PARTICLESYSTEMID_NULL;
            return;
        }
        float x = mGame->mBossX + 45, y = mGame->mBossY - 50;
        for (auto& [i, p] : mPieces)   // his head falls last, and the smoke with it
            if (p.isHead)
            {
                x += p.x;
                y += p.y;
                break;
            }
        if (aSmoke)
            aSmoke->SystemMove(x, y);
        else
        {
            Boom(x, y, ParticleEffect::PARTICLE_ZAMBONI_SMOKE);
            mSmoke = mParticles.empty() ? ParticleSystemID::PARTICLESYSTEMID_NULL : mParticles.back();
        }
    }

    void OneEvent(const PotFight::Event& e)
    {
        using namespace PotFight;
        switch (e.kind)
        {
        case EV_SHOOT:
        {
            mApp->PlayFoley(FoleyType::FOLEY_THROW);
            bool aThree = mGame->mThree > 0;
            Plant* aPlant = mPlants[aThree ? 1 : 0].get();
            const ReanimationID kHeads[3] = { aPlant->mHeadReanimID, aPlant->mHeadReanimID2, aPlant->mHeadReanimID3 };
            const char* kAnims[3] = { "anim_shooting1", "anim_shooting2", "anim_shooting3" };
            for (int i = 0; i < (aThree ? 3 : 1); i++)
                if (Reanimation* aHead = mApp->ReanimationTryToGet(kHeads[i]))
                {
                    const char* aAnim = aThree ? kAnims[i] : "anim_shooting";
                    if (aHead->mLoopType == ReanimLoopType::REANIM_LOOP && aHead->TrackExists(aAnim))
                        aHead->PlayReanim(aAnim, ReanimLoopType::REANIM_PLAY_ONCE_AND_HOLD, 10, 38.0f);
                }
            break;
        }
        case EV_HIT_BOSS:
            mFlash = 12;
            mApp->PlayFoley(FoleyType::FOLEY_SHIELD_HIT);
            Boom(e.x, e.y, ParticleEffect::PARTICLE_PEA_SPLAT);
            break;
        case EV_HIT_ICE:
            mApp->PlayFoley(FoleyType::FOLEY_SPLAT);
            Boom(e.x, e.y, ParticleEffect::PARTICLE_PEA_SPLAT);
            break;
        case EV_ICE_BREAK:
            mApp->PlaySample(SOUND_FROZEN);
            Boom(e.x, e.y, ParticleEffect::PARTICLE_ICEBALL_DEATH);
            break;
        case EV_ELECTRIC_BREAK:
            mApp->PlaySample(SOUND_SHIELDHIT2);
            Boom(e.x, e.y, ParticleEffect::PARTICLE_SNOWPEA_SPLAT);
            break;
        case EV_THROW:          mApp->PlaySample(SOUND_SWING); break;
        case EV_THROW_ELECTRIC: mApp->PlaySample(SOUND_BUTTER); mApp->PlaySample(SOUND_SWING); break;
        case EV_RING:           mApp->PlaySample(SOUND_LOWGROAN); break;
        case EV_WINDUP:
            StartSpit();
            mApp->PlaySample(mGame->mAttack == ATT_LASER ? SOUND_REVERSE_EXPLOSION : SOUND_HYDRAULIC);
            break;
        case EV_LASER:
            mShake = LASER_TICKS;
            mApp->PlaySample(SOUND_DOOMSHROOM);
            break;
        case EV_BALL:
        case EV_ICE:            mApp->PlaySample(SOUND_BOSSBOULDERATTACK); break;
        case EV_BALL_BURST:
            mShake = 20;
            mApp->PlaySample(SOUND_EXPLOSION);
            mApp->PlaySample(SOUND_LIMBS_POP);
            Boom(e.x, e.y, ParticleEffect::PARTICLE_POWIE);
            break;
        case EV_POWER:          mApp->PlaySample(SOUND_PRIZE); break;
        case EV_JALAPENO:
            mJalapeno = 90;
            mShake = 50;
            mApp->PlaySample(SOUND_JALAPENO);
            break;
        case EV_PUMPKIN_HIT:    mApp->PlaySample(SOUND_BIGCHOMP); mShake = 12; break;
        case EV_DRONE_HIT:
            mShake = 20;
            mApp->PlaySample(SOUND_BOWLINGIMPACT);
            mApp->PlaySample(SOUND_CERAMIC);
            break;
        case EV_DRONE_DEAD:
            mShake = 40;
            mApp->PlaySample(SOUND_VASE_BREAKING);
            mApp->PlaySample(SOUND_EXPLOSION);
            Boom(e.x, e.y, ParticleEffect::PARTICLE_POWIE);
            break;
        case EV_LEAVE:          mApp->PlaySample(SOUND_EVILLAUGH); break;
        case EV_RETURN:         mApp->PlaySample(SOUND_HYDRAULIC); break;
        case EV_HURT:
            DamageLook();
            mShake = 30;
            mApp->PlaySample(SOUND_BOSSEXPLOSION);
            Boom(e.x, e.y, ParticleEffect::PARTICLE_POWIE);
            break;
        case EV_BOSS_DEAD:
            FallApart();
            mShake = 60;
            mApp->PlaySample(SOUND_GARGANTUDEATH);
            mApp->PlaySample(SOUND_BOSSEXPLOSION);
            Boom(e.x, e.y - 60, ParticleEffect::PARTICLE_BOSS_EXPLOSION);
            break;
        case EV_BOSS_BOOM:
            mShake = 14;
            mApp->PlaySample(SOUND_EXPLOSION);
            Boom(e.x, e.y, ParticleEffect::PARTICLE_POWIE);
            break;
        case EV_WON:
            mApp->mMusic->StopAllMusic();
            mApp->PlaySample(SOUND_WINMUSIC);
            mFirstWin = mApp->mPlayerInfo && !PotFight_Beaten(mApp);   // v5.09: it gives the Acid-shroom
            if (mFirstWin)
            {
                mApp->mPlayerInfo->mPurchases[79] |= POT_FIGHT_WON;
                mApp->WriteCurrentUserConfig();
            }
            break;
        }
    }

    bool Finished() const { return mGame->Won() || (mGame->mDead && mGame->mDeadTicks > 170); }

    void Update() override
    {
        Widget::Update();
        mCounter++;
        MarkDirty();
        if (mBoss == nullptr || mPaused)
            return;
        if (Finished())
        {
            if (++mOver == 1 && !mGame->Won())
            {
                mApp->mMusic->StopAllMusic();
                mApp->PlaySample(SOUND_LOSEMUSIC);
            }
        }
        // the arrows (or W A S D) push the drone around, else it flies to the mouse
        float kx = static_cast<float>(mRight) - static_cast<float>(mLeft), ky = static_cast<float>(mDown) - static_cast<float>(mUp);
        if (kx != 0 || ky != 0)
        {
            mWantX = mGame->mX + kx * 40;
            mWantY = mGame->mY + ky * 40;
            mKeysUsed = true;
        }
        else if (mKeysUsed)   // a key was let go: stop here
        {
            mWantX = mGame->mX;
            mWantY = mGame->mY;
            mKeysUsed = false;
        }
        mGame->Update(mWantX, mWantY);
        for (const PotFight::Event& e : std::vector<PotFight::Event>(mGame->mEvents))
            OneEvent(e);
        Smoke();
        UpdateBot();
        for (auto& aPlant : mPlants)
            aPlant->Update();
        for (int i = 0; i < 2; i++)   // back to looking around after a burst
        {
            const ReanimationID kHeads[3] = { mPlants[i]->mHeadReanimID, mPlants[i]->mHeadReanimID2, mPlants[i]->mHeadReanimID3 };
            const char* kIdle[3] = { "anim_head_idle1", "anim_head_idle2", "anim_head_idle3" };
            for (int k = 0; k < (i ? 3 : 1); k++)
                if (Reanimation* aHead = mApp->ReanimationTryToGet(kHeads[k]))
                    if (aHead->mLoopType != ReanimLoopType::REANIM_LOOP && aHead->mLoopCount > 0)
                        aHead->PlayReanim(i ? kIdle[k] : "anim_head_idle", ReanimLoopType::REANIM_LOOP, 10, 17.0f);
        }
        if (Reanimation* aIce = mApp->ReanimationTryToGet(mIce))
            aIce->Update();
        for (ParticleSystemID aID : mParticles)
            if (PvzpParticleSystem* aParticle = mApp->ParticleTryToGet(aID))
                if (!aParticle->mDead)
                    aParticle->Update();
        std::erase_if(mParticles, [this](ParticleSystemID aID) { PvzpParticleSystem* p = mApp->ParticleTryToGet(aID); return p == nullptr || p->mDead; });
        for (int* n : { &mFlash, &mShake, &mJalapeno })
            if (*n > 0)
                --*n;
    }

    // ---- drawing

    static void Glow(Graphics* g, float x, float y, float theSize, const Color& theColor)
    {
        DrawSpun(g, ModArt_Get("potfight_glow"), x, y, theSize, 0, theColor, false, Graphics::DRAWMODE_ADDITIVE);
    }

    void DrawSky(Graphics* g)
    {
        if (!ModArt_Draw(g, "potfight_sky", 0, 0))
        {
            g->SetColor(Color(20, 24, 66));
            g->FillRect(0, 0, BOARD_WIDTH, BOARD_HEIGHT);
        }
        for (int i = 0; i < 14; i++)   // a few stars that twinkle
        {
            float a = 0.5f + 0.5f * std::sin(mCounter * 0.025f + i * 2.1f);
            Glow(g, static_cast<float>((i * 173 + 60) % 790), static_cast<float>((i * 97 + 25) % 420), 13, Color(230, 235, 255, static_cast<int>(200 * a)));
        }
        const float kClouds[5][3] = { { 0, 300, 0.25f }, { 420, 205, 0.18f }, { 760, 395, 0.4f }, { 250, 470, 0.6f }, { 900, 520, 0.8f } };
        for (int i = 0; i < 5; i++)   // clouds go by, so you can tell you're flying
        {
            float x = static_cast<float>(std::fmod(kClouds[i][0] + 1100.0 - std::fmod(mCounter * static_cast<double>(kClouds[i][2]), 1100.0), 1100.0)) - 300.0f;
            ModArt_Draw(g, i % 2 ? "potfight_cloud_2" : "potfight_cloud_1", x, kClouds[i][1]);
        }
    }

    void DrawJets(Graphics* g, Reanimation* theBot)
    {
        for (const char* aFoot : { "Boss_innerleg_foot", "Boss_outerleg_foot" })
        {
            float x, y;
            if (!TrackSpot(theBot, aFoot, x, y))
                continue;
            Image* aFlame = ModArt_Get((mCounter / 5) % 2 ? "potfight_flame_0" : "potfight_flame_1");
            Glow(g, x, y + 45, 130, Color(255, 140, 40, 150));
            for (int dx : { -26, 26 })
                DrawSpun(g, aFlame, x + dx, y + 58, 1.3f, 0, Color(255, 255, 255), true);
        }
    }

    void DrawBot(Graphics* g)
    {
        Reanimation* aBot = Bot();
        if (aBot == nullptr || mGame->mState == PotFight::BOSS_AWAY || mGame->Won())
            return;
        // vanilla's draw order; those groups are set by Zombie::BossSetupReanim
        if (mPieces.empty())
        {
            DrawJets(g, aBot);
            aBot->mEnableExtraAdditiveDraw = mFlash > 0;
            aBot->mExtraAdditiveColor = Color(255, 255, 255, mFlash * 6);
            for (int aGroup : { BOT_BACK_LEG, BOT_FRONT_LEG, static_cast<int>(RENDER_GROUP_NORMAL), BOT_BACK_ARM })
                aBot->DrawRenderGroup(g, aGroup);
            return;
        }
        aBot->mEnableExtraAdditiveDraw = false;
        for (auto& [i, p] : mPieces)
        {
            if (mGame->mBossY + p.y > 1300)
                continue;
            Graphics aG(*g);
            float aRattle = p.wait > 0 ? std::sin(mCounter * 1.7f + i) * 2.0f : 0;
            float cx, cy;
            if (p.rot != 0 && TrackSpot(aBot, i, cx, cy))   // turn the part around its own middle
            {
                SexyTransform2D aOld = aBot->mOverlayMatrix;
                aBot->mOverlayMatrix.Translate(-cx, -cy);
                aBot->mOverlayMatrix.RotateRad(p.rot);
                aBot->mOverlayMatrix.Translate(cx + p.x, cy + p.y);
                aBot->DrawRenderGroup(&aG, DEATH_PIECES + i);
                aBot->mOverlayMatrix = aOld;
            }
            else
            {
                aG.TranslateF(p.x + aRattle, p.y);
                aBot->DrawRenderGroup(&aG, DEATH_PIECES + i);
            }
        }
    }

    void DrawEyesAndBeam(Graphics* g)
    {
        using namespace PotFight;
        if (mGame->mState == BOSS_WINDUP && (mGame->mAttack == ATT_LASER || mGame->mAttack == ATT_BALL || mGame->mAttack == ATT_ICE))
        {
            float x = mGame->mBossX - 30, y = mGame->mBossY - 20;
            if (Reanimation* aBot = Bot())
                TrackSpot(aBot, "Boss_eyeglow_red", x, y);
            float aNear = 1.0f - static_cast<float>(mGame->mTimer) / Game::WindupTicks(mGame->mAttack);
            float aPulse = 0.55f + 0.45f * std::sin(mCounter * (0.25f + 0.3f * aNear));
            Glow(g, x, y, 150 + 60 * aPulse, Color(mEyes.mRed, mEyes.mGreen, mEyes.mBlue, static_cast<int>(130 + 125 * aPulse)));
            Glow(g, mGame->MouthX(), mGame->MouthY(), 40 + 130 * aNear, Color(mEyes.mRed, mEyes.mGreen, mEyes.mBlue, static_cast<int>(220 * aNear)));
            if (mGame->mAttack == ATT_LASER && mGame->mTimer < 36)   // where it will go, once he has stopped moving
            {
                g->SetColor(Color(200, 240, 255, 60 + (mCounter / 4 % 2) * 60));
                g->FillRect(0, static_cast<int>(mGame->MouthY()) - 2, static_cast<int>(mGame->MouthX()), 4);
            }
        }
        if (mGame->mState != BOSS_LASER)
            return;
        float aOpen = std::min({ 1.0f, mGame->mStateAge / 10.0f, mGame->mTimer / 14.0f });
        float aHalf = (LASER_HALF * 1.45f + 3.0f * std::sin(mCounter * 0.9f)) * aOpen;   // its soft edge is outside the part that hurts
        int aTop = static_cast<int>(mGame->MouthY() - aHalf), aRight = static_cast<int>(mGame->MouthX());
        if (Image* aBeam = ModArt_Get("potfight_beam"))
            g->DrawImage(aBeam, Rect(0, aTop, aRight, static_cast<int>(aHalf * 2)), Rect(0, 0, aBeam->mWidth, aBeam->mHeight));
        for (int i = 0; i < 5; i++)   // bright bits racing along it
        {
            float x = aRight - static_cast<float>((mCounter * 17 + i * 137) % std::max(1, aRight));
            Glow(g, x, mGame->MouthY(), aHalf * 2.0f, Color(150, 225, 255, 120));
        }
        Glow(g, mGame->MouthX(), mGame->MouthY(), 200 * aOpen, Color(255, 255, 255));
    }

    void DrawFoe(Graphics* g, const PotFight::Foe& f)
    {
        using namespace PotFight;
        switch (f.kind)
        {
        case FOE_ELECTRIC:
            Glow(g, f.x, f.y, 95, Color(80, 170, 255, 200));
            DrawSpun(g, ModArt_Get("potfight_wrench"), f.x, f.y, 1.0f, f.rot, Color(190, 225, 255), true);
            DrawSpun(g, ModArt_Get(std::format("potfight_spark_{}", mCounter / 5 % 3).c_str()), f.x, f.y, 1.0f, f.rot * 0.4f, Color(255, 255, 255), true);
            break;
        case FOE_WRENCH:
            DrawSpun(g, ModArt_Get("potfight_wrench"), f.x, f.y, 0.95f, f.rot, Color(255, 255, 255), true);
            break;
        case FOE_HEAD:
        case FOE_RING:
            DrawSpun(g, Head(f.look), f.x, f.y, 46, f.rot);
            break;
        case FOE_PIECE:
            DrawSpun(g, Junk(f.look), f.x, f.y, 44, f.rot);
            break;
        case FOE_BALL:
        {
            Glow(g, f.x, f.y, 175, Color(255, 60, 40, 110));
            float s = std::min(1.0f, 0.35f + f.age / 30.0f);
            for (int i = 0; i < 12; i++)   // the outside, then the middle on top
            {
                float r = (i < 8 ? 29.0f : i < 11 ? 12.0f : 0.0f) * s, a = f.rot + i * (i < 8 ? 0.7854f : 2.0944f);
                DrawSpun(g, Junk(i), f.x + r * std::cos(a), f.y + r * std::sin(a), 48 * s, a + 1.0f);
            }
            break;
        }
        case FOE_ICEBALL:
        {
            float s = std::min(1.0f, 0.3f + f.age / 40.0f);
            if (f.power)   // a gold shine around it: something is in there
                for (int i = 0; i < 2; i++)
                    Glow(g, f.x, f.y, (250 + 24 * std::sin(mCounter * 0.09f)) * s, Color(255, 190, 40));
            if (Reanimation* aIce = mApp->ReanimationTryToGet(mIce))
            {
                float k = 0.7f * s;   // its middle is at 80, 80 (Zombie::BossDestroyIceballInRow)
                aIce->OverrideScale(k, k);
                aIce->SetPosition(f.x - 80 * k, f.y - 80 * k);
                aIce->DrawRenderGroup(g, 0);
                g->SetDrawMode(Graphics::DRAWMODE_ADDITIVE);
                aIce->DrawRenderGroup(g, 1);
                g->SetDrawMode(Graphics::DRAWMODE_NORMAL);
            }
            if (f.hp < ICEBALL_HP)
            {
                g->SetColor(Color(20, 30, 60, 200));
                g->FillRect(static_cast<int>(f.x) - 31, static_cast<int>(f.y) - 68, 62, 7);
                g->SetColor(Color(130, 215, 255));
                g->FillRect(static_cast<int>(f.x) - 30, static_cast<int>(f.y) - 67, 60 * std::max(0, f.hp) / ICEBALL_HP, 5);
            }
            break;
        }
        }
    }

    void DrawPower(Graphics* g, const PotFight::Power& p)
    {
        float y = p.y + 4 * std::sin(mCounter * 0.06f);
        Glow(g, p.x, y, 120 + 12 * std::sin(mCounter * 0.1f), Color(255, 235, 120, 200));
        const SeedType kSeeds[3] = { SeedType::SEED_THREEPEATER, SeedType::SEED_JALAPENO, SeedType::SEED_PUMPKINSHELL };
        const char* kNames[3] = { "THREEPEATER", "JALAPENO", "PUMPKIN" };
        if (mApp->mReanimatorCache)
        {
            Graphics aG(*g);
            aG.mScaleX = aG.mScaleY = 0.7f;
            mApp->mReanimatorCache->DrawCachedPlant(&aG, p.x - 28, y - 30, kSeeds[p.kind], DrawVariation::VARIATION_NORMAL);
        }
        PvzpDrawString(g, kNames[p.kind], static_cast<int>(p.x), static_cast<int>(y) + 44, FONT_BRIANNETOD12, Color(255, 240, 120), DS_ALIGN_CENTER);
    }

    void DrawDrone(Graphics* g)
    {
        const PotFight::Game& s = *mGame;
        if (s.mSafe > 0 && !s.mDead && mCounter / 6 % 2)
            return;   // blinking: nothing can hurt him
        Graphics aG(*g);
        float aFall = s.mDead ? 0.045f * s.mDeadTicks * s.mDeadTicks : 0;
        aG.TranslateF(s.mX, s.mY + aFall + (s.mDead ? 0 : 2.5f * std::sin(mCounter * 0.08f)));
        // the rotors, the pot on the frame, then the plant in it
        ModArt_Draw(&aG, "potfight_drone", -60, 18);
        if (!s.mDead)
            for (int x : { -46, 46 })
                DrawSpun(&aG, ModArt_Get(std::format("potfight_rotor_{}", (mCounter / 2 + (x > 0)) % 3).c_str()), static_cast<float>(x), 20, 1.0f, 0, Color(255, 255, 255), true);
        const float k = DRONE_SCALE;
        auto Draw = [&](int i, float theY)
        {
            Graphics aPG(aG);
            aPG.TranslateF(-40 * k, theY);
            if (mPlants[i]->BeginDraw(&aPG))
                mPlants[i]->Draw(&aPG);
        };
        const float aPotY = -32.0f;
        Reanimation* aPumpkin = s.mPumpkin > 0 ? mApp->ReanimationTryToGet(mPlants[3]->mBodyReanimID) : nullptr;
        Graphics aShell(aG);
        aShell.TranslateF(-40 * k, aPotY + 2);
        if (aPumpkin)
            aPumpkin->DrawRenderGroup(&aShell, 1);   // the back of the shell
        else
            Draw(2, aPotY);
        Draw(s.mThree > 0 ? 1 : 0, aPotY - 5 * k);
        if (aPumpkin)
        {
            aPumpkin->SetImageOverride("Pumpkin_front", s.mPumpkin < PotFight::PUMPKIN_HITS ? IMAGE_REANIM_PUMPKIN_DAMAGE1 : nullptr);
            aPumpkin->DrawRenderGroup(&aShell, 0);
        }
    }

    static Rect MenuRect()       { return Rect(706, 8, 84, 28); }
    static Rect PanelRect()      { return Rect(240, 170, 320, 240); }
    static Rect PanelButton(int i) { return Rect(280, 268 + i * 44, 240, 36); }

    void DrawButton(Graphics* g, const Rect& r, const std::string& theText)
    {
        bool aOver = r.Contains(mMouseX, mMouseY);
        g->SetColor(aOver ? Color(96, 88, 170) : Color(60, 54, 120));
        g->FillRect(r);
        g->SetColor(Color(190, 185, 240));
        g->DrawRect(r);
        PvzpDrawString(g, theText, r.mX + r.mWidth / 2, r.mY + r.mHeight / 2 + 6, FONT_BRIANNETOD16, aOver ? Color(255, 255, 140) : Color(255, 255, 255), DS_ALIGN_CENTER);
    }

    void DrawHud(Graphics* g)
    {
        const PotFight::Game& s = *mGame;
        for (int i = 0; i < s.mLives; i++)   // lives, as little pots
        {
            Graphics aG(*g);
            aG.mScaleX = aG.mScaleY = 0.42f;
            if (mApp->mReanimatorCache)
                mApp->mReanimatorCache->DrawCachedPlant(&aG, 8.0f + i * 32, 6.0f, SeedType::SEED_FLOWERPOT, DrawVariation::VARIATION_NORMAL);
        }
        if (s.mThree > 0)
        {
            PvzpDrawString(g, std::format("Threepeater: {}", (s.mThree + 99) / 100), 12, 62, FONT_BRIANNETOD12, Color(160, 255, 130), DS_ALIGN_LEFT);
        }
        if (s.mPumpkin > 0)
            PvzpDrawString(g, std::format("Pumpkin: {} {}", s.mPumpkin, s.mPumpkin == 1 ? "hit" : "hits"), 12, 78, FONT_BRIANNETOD12, Color(255, 190, 90), DS_ALIGN_LEFT);
        Rect aBar(230, 16, 340, 16);
        g->SetColor(Color(12, 12, 28, 220));
        g->FillRect(aBar.mX - 3, aBar.mY - 3, aBar.mWidth + 6, aBar.mHeight + 6);
        g->SetColor(s.Phase() == 0 ? Color(110, 210, 70) : s.Phase() == 1 ? Color(240, 190, 50) : Color(230, 60, 45));
        g->FillRect(aBar.mX, aBar.mY, static_cast<int>(static_cast<int64_t>(aBar.mWidth) * s.mHealth / PotFight::BOSS_HEALTH), aBar.mHeight);
        g->SetColor(Color(12, 12, 28));
        for (int i = 1; i < 3; i++)
            g->FillRect(aBar.mX + aBar.mWidth * i / 3, aBar.mY, 2, aBar.mHeight);
        PvzpDrawString(g, "DR. ZOMBOSS", 400, 52, FONT_BRIANNETOD12, Color(255, 255, 255), DS_ALIGN_CENTER);
        DrawButton(g, MenuRect(), "MENU");
        if (s.mTicks < 700)
        {
            PvzpDrawString(g, "Move with the mouse or the arrow keys. You shoot on your own!", 400, 566, FONT_BRIANNETOD16, Color(255, 255, 170), DS_ALIGN_CENTER);
            PvzpDrawString(g, "Break the iceballs that shine gold to get what's inside.", 400, 588, FONT_BRIANNETOD12, Color(200, 225, 255), DS_ALIGN_CENTER);
        }
        else if (s.mState == PotFight::BOSS_AWAY)
            PvzpDrawString(g, "He's hiding, but he can still throw things. Watch out!", 400, 578, FONT_BRIANNETOD16, Color(255, 200, 160), DS_ALIGN_CENTER);
    }

    bool PanelUp() const { return mPaused || Finished(); }

    void DrawPanel(Graphics* g)
    {
        if (!PanelUp())
            return;
        g->SetColor(Color(0, 0, 0, 110));
        g->FillRect(0, 0, BOARD_WIDTH, BOARD_HEIGHT);
        Rect r = PanelRect();
        g->SetColor(Color(32, 28, 70, 240));
        g->FillRect(r);
        g->SetColor(Color(190, 185, 240));
        g->DrawRect(r);
        bool aWon = mGame->Won();
        std::string aTitle = Finished() ? (aWon ? "YOU WON!" : "THE DRONE CRASHED!") : "PAUSED";
        PvzpDrawString(g, aTitle, 400, 212, FONT_HOUSEOFTERROR28, aWon ? Color(255, 235, 90) : Color(255, 255, 255), DS_ALIGN_CENTER);
        std::string aLine = aWon ? (mFirstWin ? "New plant: the ACID-SHROOM!" : "The Zombot fell out of the sky!") :
            Finished() ? std::format("Dr. Zomboss had {}% left.", std::max(1, mGame->mHealth * 100 / PotFight::BOSS_HEALTH)) : "Pot Fight";
        PvzpDrawString(g, aLine, 400, 246, FONT_BRIANNETOD16, Color(210, 215, 255), DS_ALIGN_CENTER);
        int i = 0;
        if (!Finished())
            DrawButton(g, PanelButton(i++), "KEEP GOING");
        DrawButton(g, PanelButton(i++), aWon ? "PLAY AGAIN" : Finished() ? "TRY AGAIN" : "START OVER");
        DrawButton(g, PanelButton(i++), "BACK TO MINI-GAMES");
    }

    void Draw(Graphics* g) override
    {
        if (mBoss == nullptr)
            return;
        DrawSky(g);
        {
            Graphics aG(*g);
            if (mShake > 0 && !mPaused)
            {
                int a = std::min(4, 1 + mShake / 8);
                aG.Translate(Rand(a * 2 + 1) - a, Rand(a * 2 + 1) - a);
            }
            DrawBot(&aG);
            for (const PotFight::Power& p : mGame->mPowers)
                DrawPower(&aG, p);
            for (const PotFight::Shot& s : mGame->mShots)
                if (IMAGE_PROJECTILEPEA)
                    aG.DrawImageF(IMAGE_PROJECTILEPEA, s.x - IMAGE_PROJECTILEPEA->mWidth / 2.0f, s.y - IMAGE_PROJECTILEPEA->mHeight / 2.0f);
            DrawEyesAndBeam(&aG);
            DrawDrone(&aG);
            for (const PotFight::Foe& f : mGame->mFoes)
                DrawFoe(&aG, f);
            for (ParticleSystemID aID : mParticles)
                if (PvzpParticleSystem* aParticle = mApp->ParticleTryToGet(aID))
                    if (!aParticle->mDead)
                        aParticle->Draw(&aG);
            if (mJalapeno > 0)   // a wave of fire from the drone to the Zombot
            {
                float t = 1.0f - mJalapeno / 90.0f;
                for (int i = 0; i < 26; i++)
                {
                    float x = mGame->mX + (820 - mGame->mX) * std::min(1.0f, t * 1.6f) * i / 25.0f;
                    float a = std::max(0.0f, 1.0f - t * t);
                    Glow(&aG, x, mGame->mY + 34 * std::sin(i * 1.7f + mCounter * 0.4f), 170, Color(255, 110 + (i * 37 + mCounter * 9) % 110, 30, static_cast<int>(230 * a)));
                }
            }
        }
        DrawHud(g);
        DrawPanel(g);
    }

    // ---- input

    void MouseMove(int x, int y) override
    {
        mMouseX = x;
        mMouseY = y;
        if (!PanelUp())
        {
            mWantX = static_cast<float>(x);
            mWantY = static_cast<float>(y);
        }
    }

    void MouseDrag(int x, int y) override { MouseMove(x, y); }

    void MouseDown(int x, int y, int theBtnNum, int theClickCount) override
    {
        (void)theBtnNum;
        (void)theClickCount;
        if (mBoss == nullptr)
            return;
        MouseMove(x, y);
        if (!PanelUp())
        {
            if (MenuRect().Contains(x, y))
            {
                mApp->PlaySample(SOUND_TAP);
                mPaused = true;
            }
            return;
        }
        for (int i = 0; i < (Finished() ? 2 : 3); i++)
        {
            if (!PanelButton(i).Contains(x, y))
                continue;
            mApp->PlaySample(SOUND_TAP);
            int aPick = Finished() ? i + 1 : i;
            if (aPick == 0)
                mPaused = false;
            else if (aPick == 1)
                NewGame();
            else
                PotFight_Close(mApp);
            return;
        }
    }

    bool* Held(KeyCode theKey)
    {
        switch (static_cast<int>(theKey))
        {
        case KEYCODE_LEFT:  case 'A': return &mLeft;
        case KEYCODE_RIGHT: case 'D': return &mRight;
        case KEYCODE_UP:    case 'W': return &mUp;
        case KEYCODE_DOWN:  case 'S': return &mDown;
        default: return nullptr;
        }
    }

    void KeyDown(KeyCode theKey) override
    {
        if (bool* aHeld = Held(theKey))
            *aHeld = true;
        else if (theKey == KeyCode::KEYCODE_ESCAPE)
        {
            if (Finished())
                PotFight_Close(mApp);
            else
                mPaused = !mPaused;
        }
    }

    void KeyUp(KeyCode theKey) override
    {
        if (bool* aHeld = Held(theKey))
            *aHeld = false;
    }

    void LostFocus() override   // another window is in front: wait
    {
        Widget::LostFocus();
        mLeft = mRight = mUp = mDown = false;
        if (mBoss && !Finished())
            mPaused = true;
    }
};

static PotFightWidget* gPotFight = nullptr;

void PotFight_Open(LawnApp* theApp)
{
    if (gPotFight)
        return;
    gPotFight = new PotFightWidget(theApp);
    gPotFight->Resize(0, 0, BOARD_WIDTH, BOARD_HEIGHT);
    theApp->mWidgetManager->AddWidget(gPotFight);
    theApp->mWidgetManager->BringToFront(gPotFight);
    theApp->mWidgetManager->SetFocus(gPotFight);
}

void PotFight_Close(LawnApp* theApp)
{
    if (gPotFight == nullptr)
        return;
    PotFightWidget* aFight = gPotFight;
    gPotFight = nullptr;
    aFight->Clean();
    theApp->mWidgetManager->RemoveWidget(aFight);
    theApp->SafeDeleteWidget(aFight);
    theApp->mMusic->MakeSureMusicIsPlaying(MusicTune::MUSIC_TUNE_CHOOSE_YOUR_SEEDS);
    if (theApp->mChallengeScreen)
        theApp->mWidgetManager->SetFocus(theApp->mChallengeScreen.get());
}
