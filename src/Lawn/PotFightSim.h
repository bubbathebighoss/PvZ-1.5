// PvZ 1.5 (v5.00, Bubba): the rules of Pot Fight, with no game code in here so it can be tried without the game
// (tools/pvz15/potfight_test.cpp plays it). PotFight.cpp draws it. One Update is one game tick (100 a second).
// The attacks and powerups are Bubba's list, the numbers are Claude's picks.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace PotFight
{
const float BOSS_X = 625.0f;          // where the middle of the Zombot's head hovers
const float BOSS_AWAY_X = 1150.0f;    // gone: nothing of him on screen
const int   BOSS_HEALTH = 10000;
const int   PEA_DAMAGE = 20;
const int   JALAPENO_DAMAGE = 700;
const int   DRONE_LIVES = 4;
const int   PUMPKIN_HITS = 2;         // Bubba
const int   THREEPEATER_TICKS = 1500;
const int   SAFE_TICKS = 160;         // blinking after a hit
const int   LASER_TICKS = 200;        // Bubba: about 2 seconds
const float LASER_HALF = 36.0f;
const float DRONE_R = 19.0f;
const float DRONE_SPEED = 5.5f;
const float DRONE_MIN_X = 45.0f, DRONE_MAX_X = 440.0f, DRONE_MIN_Y = 85.0f, DRONE_MAX_Y = 545.0f;
const int   AWAY_TICKS = 1000;
const int   DEATH_TICKS = 520;
const float ICEBALL_R = 52.0f, BALL_R = 48.0f;
const int   ICEBALL_HP = 260, ELECTRIC_HP = 60;
const int   RING_TICKS = 480, RING_HEADS = 7;
const float RING_R = 125.0f;

enum Attack { ATT_NONE, ATT_WRENCH, ATT_HEADS, ATT_ELECTRIC, ATT_RING, ATT_LASER, ATT_BALL, ATT_ICE, NUM_ATTACKS };
enum BossState { BOSS_ENTER, BOSS_HOVER, BOSS_WINDUP, BOSS_LASER, BOSS_THROWING, BOSS_LEAVING, BOSS_AWAY, BOSS_BACK, BOSS_DYING, BOSS_GONE };
enum FoeKind { FOE_WRENCH, FOE_ELECTRIC, FOE_HEAD, FOE_RING, FOE_BALL, FOE_PIECE, FOE_ICEBALL };
enum PowerKind { POWER_THREEPEATER, POWER_JALAPENO, POWER_PUMPKIN, NUM_POWERS };
enum EventKind { EV_SHOOT, EV_HIT_BOSS, EV_HIT_ICE, EV_ICE_BREAK, EV_THROW, EV_THROW_ELECTRIC, EV_RING, EV_WINDUP, EV_LASER, EV_BALL, EV_BALL_BURST, EV_ICE,
    EV_POWER, EV_JALAPENO, EV_PUMPKIN_HIT, EV_DRONE_HIT, EV_DRONE_DEAD, EV_LEAVE, EV_RETURN, EV_HURT, EV_BOSS_DEAD, EV_BOSS_BOOM, EV_ELECTRIC_BREAK, EV_WON };

struct Shot  { float x, y, vx, vy; bool dead = false; };
struct Foe   { FoeKind kind; float x, y, vx, vy; float rot = 0, spin = 0; int age = 0, hp = 0, look = 0; bool power = false, dead = false; };
struct Power { PowerKind kind; float x, y; int age = 0; bool dead = false; };
struct Event { EventKind kind; float x, y; };

class Game
{
public:
    // the drone
    float mX = 150, mY = 300;
    int   mLives = DRONE_LIVES, mPumpkin = 0, mThree = 0, mSafe = 0;
    int   mReload = 60, mBurst = 0;
    bool  mDead = false;
    int   mDeadTicks = 0;
    // Dr. Zomboss
    float mBossX = BOSS_AWAY_X, mBossY = 270;
    int   mHealth = BOSS_HEALTH;
    BossState mState = BOSS_ENTER;
    int   mTimer = 0;                 // counts down in the state
    int   mStateAge = 0;
    Attack mAttack = ATT_NONE, mLastAttack = ATT_NONE;
    int   mThrows = 0;
    int   mSinceIce = 0, mIces = 0, mRetreats = 0;
    int   mLastPower = -1;
    int   mTicks = 0;
    float mMouthDX = -70, mMouthDY = 45;   // PotFight.cpp measures these from the Zombot's animation
    // the head ring
    float mRingX = 0, mRingY = 0, mRingAngle = 0;
    int   mRingAge = -1;
    std::vector<Shot> mShots;
    std::vector<Foe> mFoes;
    std::vector<Power> mPowers;
    std::vector<Event> mEvents;       // what happened this tick (sounds and sparkles)

    explicit Game(uint32_t theSeed) : mRand(theSeed ? theSeed : 1) {}

    int  Phase() const { return mHealth > BOSS_HEALTH * 2 / 3 ? 0 : mHealth > BOSS_HEALTH / 3 ? 1 : 2; }
    bool Won() const { return mState == BOSS_GONE; }
    bool BossHere() const { return mState != BOSS_AWAY && mState != BOSS_DYING && mState != BOSS_GONE; }
    float MouthX() const { return mBossX + mMouthDX; }
    float MouthY() const { return mBossY + mMouthDY; }
    static int WindupTicks(Attack a) { return a == ATT_LASER ? 130 : a == ATT_BALL || a == ATT_ICE ? 110 : a == ATT_ELECTRIC || a == ATT_RING ? 60 : 35; }

    // theWantX / theWantY: where the drone is heading (the mouse, or a bit ahead with the keys)
    void Update(float theWantX, float theWantY)
    {
        mEvents.clear();
        mTicks++;
        if (!mDead)
            MoveDrone(theWantX, theWantY);
        else
            mDeadTicks++;
        UpdateBoss();
        UpdateRing();
        UpdateShots();
        UpdateFoes();
        UpdatePowers();
        if (mSafe > 0)
            mSafe--;
        if (mThree > 0)
            mThree--;
    }

private:
    uint32_t mRand;
    float Rnd()   // 0..1
    {
        mRand ^= mRand << 13; mRand ^= mRand >> 17; mRand ^= mRand << 5;
        return static_cast<float>(mRand % 100000u) / 100000.0f;
    }
    int RndInt(int n) { return std::min(n - 1, static_cast<int>(Rnd() * n)); }
    void Say(EventKind k, float x, float y) { mEvents.push_back({ k, x, y }); }
    static float Toward(float a, float b, float s) { return a < b ? std::min(b, a + s) : std::max(b, a - s); }
    static float Dist(float ax, float ay, float bx, float by) { return std::sqrt((ax - bx) * (ax - bx) + (ay - by) * (ay - by)); }

    void MoveDrone(float wx, float wy)
    {
        wx = std::clamp(wx, DRONE_MIN_X, DRONE_MAX_X);
        wy = std::clamp(wy, DRONE_MIN_Y, DRONE_MAX_Y);
        float d = Dist(mX, mY, wx, wy);
        if (d <= DRONE_SPEED) { mX = wx; mY = wy; }
        else { mX += (wx - mX) / d * DRONE_SPEED; mY += (wy - mY) / d * DRONE_SPEED; }
        // he shoots on his own: bursts of 4 like a Gatling Pea, or bursts of 3 three ways
        if (mState == BOSS_DYING || mState == BOSS_GONE)
            return;
        if (--mReload <= 0)
        {
            if (mBurst <= 0)
                mBurst = mThree > 0 ? 3 : 4;
            mBurst--;
            mReload = mBurst > 0 ? 10 : 75;
            const float kSpeed = 6.5f;
            mShots.push_back({ mX + 24, mY - 14, kSpeed, 0 });
            if (mThree > 0)
                for (float a : { -0.17f, 0.17f })
                    mShots.push_back({ mX + 24, mY - 14, kSpeed * std::cos(a), kSpeed * std::sin(a) });
            Say(EV_SHOOT, mX, mY);
        }
    }

    void HurtDrone()
    {
        if (mSafe > 0 || mDead || mState == BOSS_DYING || mState == BOSS_GONE)
            return;
        mSafe = SAFE_TICKS;
        if (mPumpkin > 0)
        {
            mPumpkin--;
            Say(EV_PUMPKIN_HIT, mX, mY);
            return;
        }
        if (--mLives <= 0)
        {
            mDead = true;
            Say(EV_DRONE_DEAD, mX, mY);
        }
        else
            Say(EV_DRONE_HIT, mX, mY);
    }

    void HurtBoss(int theDamage, float x, float y)
    {
        int aPhase = Phase();
        mHealth = std::max(0, mHealth - theDamage);
        if (mHealth == 0)
        {
            mState = BOSS_DYING;
            mStateAge = 0;
            mFoes.clear();
            mPowers.clear();
            mRingAge = -1;
            Say(EV_BOSS_DEAD, mBossX, mBossY);
            return;
        }
        Say(EV_HIT_BOSS, x, y);
        if (Phase() != aPhase)
            Say(EV_HURT, mBossX, mBossY);
    }

    void SetState(BossState s, int theTimer) { mState = s; mTimer = theTimer; mStateAge = 0; }

    Attack PickAttack(bool theAway)
    {
        if (mSinceIce >= 4)
            return ATT_ICE;
        bool aRing = mRingAge >= 0;
        bool aBig = false;
        for (const Foe& f : mFoes)
            aBig |= f.kind == FOE_BALL || f.kind == FOE_ICEBALL;
        for (int i = 0; i < 40; i++)
        {
            Attack a = static_cast<Attack>(1 + RndInt(NUM_ATTACKS - 1));
            if (a == mLastAttack || (aBig && a == ATT_ICE))
                continue;
            if (theAway && (a == ATT_LASER || a == ATT_BALL || a == ATT_RING))   // Bubba: only these four while he's gone
                continue;
            if (aRing && (a == ATT_LASER || a == ATT_BALL || a == ATT_RING || a == ATT_ICE))
                continue;
            if (Phase() == 0 && (a == ATT_RING || a == ATT_ELECTRIC) && mTicks < 2500)
                continue;   // the easier ones first
            return a;
        }
        return ATT_WRENCH;
    }

    void Throw(FoeKind k, float x, float y, float theSpeed, float theSpread)
    {
        float a = std::atan2(mY - y, mX - x) + theSpread;
        Foe f{ k, x, y, std::cos(a) * theSpeed, std::sin(a) * theSpeed };
        f.spin = k == FOE_HEAD ? 0.07f : 0.16f;
        f.look = RndInt(100);
        f.hp = k == FOE_ELECTRIC ? ELECTRIC_HP : 0;
        mFoes.push_back(f);
        Say(k == FOE_ELECTRIC ? EV_THROW_ELECTRIC : EV_THROW, x, y);
    }

    void StartAttack(bool theAway)
    {
        mAttack = PickAttack(theAway);
        mLastAttack = mAttack;
        mSinceIce = mAttack == ATT_ICE ? 0 : mSinceIce + 1;
        SetState(theAway ? BOSS_AWAY : BOSS_WINDUP, mTimer);
        mTimer = WindupTicks(mAttack);
        if (!theAway && (mAttack == ATT_LASER || mAttack == ATT_BALL || mAttack == ATT_ICE))
            Say(EV_WINDUP, mBossX, mBossY);
    }

    int NumThrows() const
    {
        int p = Phase();
        return mAttack == ATT_ELECTRIC ? 1 + (p > 0) : mAttack == ATT_HEADS ? 3 + p : 3 + p;
    }

    void ThrowNext(float x, float y)
    {
        int p = Phase();
        if (mAttack == ATT_ELECTRIC)
            Throw(FOE_ELECTRIC, x, y, 2.4f + 0.2f * p, 0);
        else
            Throw(mAttack == ATT_HEADS ? FOE_HEAD : FOE_WRENCH, x, y, 3.3f + 0.35f * p, (Rnd() - 0.5f) * 0.16f);
    }

    void SpitIce(float x, float y)
    {
        Foe f{ FOE_ICEBALL, x, y, -0.95f, 0 };
        f.hp = ICEBALL_HP;
        f.power = mIces == 0 || Rnd() < 0.7f;   // Bubba: a chance to hold a powerup (the first always does)
        mIces++;
        mFoes.push_back(f);
        Say(EV_ICE, x, y);
    }

    int Rest() const { return Phase() == 0 ? 130 : Phase() == 1 ? 100 : 70; }

    void Hover(float theSpeed)
    {
        mBossX = Toward(mBossX, BOSS_X + 12.0f * std::sin(mTicks * 0.011f), 5.0f);
        mBossY = Toward(mBossY, 275.0f + 105.0f * std::sin(mTicks * 0.0062f), theSpeed);
    }

    void UpdateBoss()
    {
        mStateAge++;
        switch (mState)
        {
        case BOSS_ENTER:
        case BOSS_BACK:
            mBossX = Toward(mBossX, BOSS_X, 4.5f);
            if (mBossX <= BOSS_X)
                SetState(BOSS_HOVER, Rest());
            break;
        case BOSS_HOVER:
            Hover(1.1f);
            if (mRetreats < Phase() && mRingAge < 0)   // the retreat, at two thirds and at one third health
            {
                mRetreats++;
                SetState(BOSS_LEAVING, 0);
                Say(EV_LEAVE, mBossX, mBossY);
            }
            else if (--mTimer <= 0)
                StartAttack(false);
            break;
        case BOSS_WINDUP:
            if (mAttack == ATT_LASER)   // he lines his mouth up with you, then stops for the last moment
            {
                if (mTimer > 35)
                    mBossY = Toward(mBossY, std::clamp(mY - mMouthDY, 130.0f, 400.0f), 1.6f);
            }
            else
                Hover(0.7f);
            if (--mTimer > 0)
                break;
            if (mAttack == ATT_LASER)
            {
                SetState(BOSS_LASER, LASER_TICKS);
                Say(EV_LASER, MouthX(), MouthY());
            }
            else if (mAttack == ATT_BALL)
            {
                Throw(FOE_BALL, MouthX(), MouthY(), 2.7f, 0);
                mEvents.back().kind = EV_BALL;
                mFoes.back().spin = -0.03f;
                SetState(BOSS_HOVER, Rest() + 60);
            }
            else if (mAttack == ATT_ICE)
            {
                SpitIce(MouthX(), std::clamp(MouthY(), 110.0f, 500.0f));
                SetState(BOSS_HOVER, Rest() + 60);
            }
            else if (mAttack == ATT_RING)
            {
                mRingAge = 0;
                mRingX = mX;
                mRingY = mY;
                mRingAngle = Rnd() * 6.283f;
                for (int i = 0; i < RING_HEADS; i++)
                {
                    Foe f{ FOE_RING, -500, -500, 0, 0 };
                    f.look = RndInt(100);
                    f.hp = i;
                    mFoes.push_back(f);
                }
                Say(EV_RING, mX, mY);
                SetState(BOSS_HOVER, Rest() + 60);
            }
            else
            {
                mThrows = NumThrows();
                SetState(BOSS_THROWING, 1);
            }
            break;
        case BOSS_THROWING:
            Hover(0.7f);
            if (--mTimer > 0)
                break;
            ThrowNext(mBossX - 40, mBossY - 30);
            mTimer = mAttack == ATT_ELECTRIC ? 90 : 38 - Phase() * 4;
            if (--mThrows <= 0)
                SetState(BOSS_HOVER, Rest());
            break;
        case BOSS_LASER:
            mBossY = Toward(mBossY, std::clamp(mY - mMouthDY, 130.0f, 400.0f), 0.35f + 0.15f * Phase());
            if (!mDead && mX < MouthX() && std::fabs(mY - MouthY()) < LASER_HALF + DRONE_R * 0.7f && mStateAge > 8)
                HurtDrone();
            if (--mTimer <= 0)
                SetState(BOSS_HOVER, Rest());
            break;
        case BOSS_LEAVING:
            mBossX += std::min(7.0f, mStateAge * 0.08f);
            mBossY = Toward(mBossY, 230.0f, 1.0f);
            if (mBossX >= BOSS_AWAY_X)
            {
                mBossX = BOSS_AWAY_X;
                mThrows = 0;
                mAttack = ATT_NONE;
                SetState(BOSS_AWAY, 60);
                mAwayLeft = AWAY_TICKS;
            }
            break;
        case BOSS_AWAY:
            mAwayLeft--;
            if (--mTimer > 0)
                break;
            if (mAttack == ATT_NONE)
            {
                if (mAwayLeft <= 0)
                {
                    SetState(BOSS_BACK, 0);
                    Say(EV_RETURN, 800, mBossY);
                    break;
                }
                StartAttack(true);
                mThrows = mAttack == ATT_ICE ? 1 : NumThrows();
                break;
            }
            if (mAttack == ATT_ICE)
                SpitIce(860, 130.0f + 330.0f * Rnd());
            else
                ThrowNext(830, 90.0f + 420.0f * Rnd());
            if (--mThrows > 0)
                mTimer = mAttack == ATT_ELECTRIC ? 90 : 34;
            else
            {
                mAttack = ATT_NONE;
                mTimer = 90;
            }
            break;
        case BOSS_DYING:
            if (mStateAge % 28 == 1 && mStateAge < DEATH_TICKS - 160)
                Say(EV_BOSS_BOOM, mBossX - 90 + 230 * Rnd(), mBossY - 110 + 260 * Rnd());
            if (mStateAge >= DEATH_TICKS)
            {
                mState = BOSS_GONE;
                Say(EV_WON, 400, 300);
            }
            break;
        case BOSS_GONE:
            break;
        }
    }

    void UpdateRing()
    {
        if (mRingAge < 0)
            return;
        mRingAge++;
        float d = Dist(mRingX, mRingY, mX, mY);
        if (d > 1.3f)   // it follows you, but slower than you can fly
        {
            mRingX += (mX - mRingX) / d * 1.3f;
            mRingY += (mY - mRingY) / d * 1.3f;
        }
        mRingAngle += 0.021f;
        float r = RING_R + std::max(0, 90 - mRingAge) * 4.0f;   // closes in from far away
        for (Foe& f : mFoes)
            if (f.kind == FOE_RING)
            {
                float a = mRingAngle + f.hp * 6.2832f / RING_HEADS;
                f.x = mRingX + r * std::cos(a);
                f.y = mRingY + r * std::sin(a);
                f.rot = 0.12f * std::sin(mTicks * 0.1f + f.hp);
                if (mRingAge >= RING_TICKS)   // then they fly off outward
                {
                    f.kind = FOE_HEAD;
                    f.vx = 3.5f * std::cos(a);
                    f.vy = 3.5f * std::sin(a);
                    f.spin = 0.07f;
                }
            }
        if (mRingAge >= RING_TICKS)
            mRingAge = -1;
    }

    bool HitsBoss(float x, float y) const
    {
        if (!BossHere())
            return false;
        float hx = (x - mBossX) / 82.0f, hy = (y - mBossY) / 88.0f;
        if (hx * hx + hy * hy < 1.0f)
            return true;                                                       // his head
        return x > mBossX + 55 && y > mBossY - 135 && y < mBossY + 190;        // the rest of the Zombot, behind it
    }

    void UpdateShots()
    {
        for (Shot& s : mShots)
        {
            s.x += s.vx;
            s.y += s.vy;
            if (s.x > 815 || s.y < -15 || s.y > 615)
            {
                s.dead = true;
                continue;
            }
            for (Foe& f : mFoes)
            {
                if (f.dead || (f.kind != FOE_ICEBALL && f.kind != FOE_ELECTRIC))
                    continue;
                if (Dist(s.x, s.y, f.x, f.y) > (f.kind == FOE_ICEBALL ? ICEBALL_R : 24.0f))
                    continue;
                s.dead = true;
                f.hp -= PEA_DAMAGE;
                if (f.hp > 0)
                    Say(EV_HIT_ICE, s.x, s.y);
                else
                    Break(f);
                break;
            }
            if (!s.dead && HitsBoss(s.x, s.y))
            {
                s.dead = true;
                HurtBoss(PEA_DAMAGE, s.x, s.y);
                if (mState == BOSS_DYING)
                {
                    mShots.clear();
                    return;
                }
            }
        }
        std::erase_if(mShots, [](const Shot& s) { return s.dead; });
    }

    void Break(Foe& f)
    {
        f.dead = true;
        if (f.kind == FOE_ELECTRIC)
        {
            Say(EV_ELECTRIC_BREAK, f.x, f.y);
            return;
        }
        Say(EV_ICE_BREAK, f.x, f.y);
        if (!f.power)
            return;
        int k = RndInt(NUM_POWERS);
        for (int i = 0; i < 10 && (k == mLastPower || (k == POWER_PUMPKIN && mPumpkin == PUMPKIN_HITS)); i++)
            k = RndInt(NUM_POWERS);
        mLastPower = k;
        mPowers.push_back({ static_cast<PowerKind>(k), f.x, f.y });
    }

    void UpdateFoes()
    {
        std::vector<Foe> aNew;
        for (Foe& f : mFoes)
        {
            f.age++;
            if (f.kind == FOE_ELECTRIC && f.age < 420 && !mDead)   // homes in on you
            {
                float aSpeed = std::sqrt(f.vx * f.vx + f.vy * f.vy);
                float a = std::atan2(f.vy, f.vx), w = std::atan2(mY - f.y, mX - f.x);
                float d = std::remainder(w - a, 6.2831853f);
                a += std::clamp(d, -0.021f, 0.021f);
                f.vx = std::cos(a) * aSpeed;
                f.vy = std::sin(a) * aSpeed;
            }
            f.x += f.vx;
            f.y += f.vy;
            f.rot += f.spin;
            if (f.kind == FOE_BALL && (f.age > 170 || f.x < std::max(mX + 150.0f, 230.0f)))
            {
                f.dead = true;
                Say(EV_BALL_BURST, f.x, f.y);
                int n = 11 + Phase();
                float a0 = Rnd() * 6.283f;
                for (int i = 0; i < n; i++)
                {
                    float a = a0 + i * 6.2832f / n;
                    Foe p{ FOE_PIECE, f.x, f.y, 3.0f * std::cos(a), 3.0f * std::sin(a) };
                    p.spin = 0.09f;
                    p.look = i;
                    aNew.push_back(p);
                }
                continue;
            }
            if (f.kind != FOE_RING && f.age > 60 && (f.x < -70 || f.x > 900 || f.y < -70 || f.y > 670))
                f.dead = true;
            if (mDead || f.dead)
                continue;
            float r = f.kind == FOE_ICEBALL ? ICEBALL_R - 6 : f.kind == FOE_BALL ? BALL_R - 4 : f.kind == FOE_ELECTRIC ? 18.0f : 15.0f;
            if (Dist(f.x, f.y, mX, mY) < r + DRONE_R && mSafe == 0)
            {
                HurtDrone();
                if (f.kind == FOE_ICEBALL || f.kind == FOE_ELECTRIC)
                    Break(f);
                else if (f.kind != FOE_RING && f.kind != FOE_BALL)
                    f.dead = true;
            }
        }
        std::erase_if(mFoes, [](const Foe& f) { return f.dead; });
        mFoes.insert(mFoes.end(), aNew.begin(), aNew.end());
    }

    void UpdatePowers()
    {
        bool aJalapeno = false;
        for (Power& p : mPowers)
        {
            p.age++;
            p.x -= 0.45f;
            if (p.x > DRONE_MAX_X)   // out of reach: it drifts over to you faster
                p.x -= 1.6f;
            if (p.x < -30)
                p.dead = true;
            if (mDead || p.dead || Dist(p.x, p.y, mX, mY) > DRONE_R + 28)
                continue;
            p.dead = true;
            Say(EV_POWER, p.x, p.y);
            if (p.kind == POWER_THREEPEATER)
                mThree = THREEPEATER_TICKS;
            else if (p.kind == POWER_PUMPKIN)
                mPumpkin = PUMPKIN_HITS;
            else
                aJalapeno = true;
        }
        std::erase_if(mPowers, [](const Power& p) { return p.dead; });
        if (aJalapeno)   // it burns up everything he has thrown too
        {
            Say(EV_JALAPENO, mX, mY);
            mFoes.clear();
            mRingAge = -1;
            if (BossHere())
                HurtBoss(JALAPENO_DAMAGE, mBossX, mBossY);
            else if (mState == BOSS_AWAY)   // it reaches him off the screen too, but can't finish him there
                mHealth = std::max(1, mHealth - JALAPENO_DAMAGE);
        }
    }

    int mAwayLeft = 0;
};
}   // namespace PotFight
