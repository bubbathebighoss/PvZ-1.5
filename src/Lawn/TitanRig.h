// PvZ 1.5 (v5.41, Bubba: "Here for more optimized anims"): the Gatling Pea Turret, the Titan Chomper Maw, the Brood-shroom,
// Jicamagicker and (v5.58) the Armor Pumpkin move piece by piece, from Bubba's sprite sheets. No game code in here, so it can be tried without the
// game (tools/pvz15/titan_rig_test.cpp makes pictures of it). TitanRig.cpp draws it; TitanRigData.h has the pieces.
// Spots are in lawn pixels from the plant's own corner, facing right. Angles turn clockwise.
#pragma once
#include <algorithm>
#include <cmath>
#include <vector>

namespace TitanRig
{
enum Bone { BONE_ROOT, BONE_STEM, BONE_HEAD, BONE_JAW, BONE_LIP, BONE_TONGUE, BONE_CAP, BONE_FACE, BONE_HAT, BONE_LEFT, BONE_RIGHT, NUM_BONES };
enum Tag { TAG_NONE, TAG_PEA, TAG_BARREL, TAG_EYE_MAD, TAG_EYE_SHUT, TAG_SMALL, TAG_MOUTH, TAG_BROW, TAG_WHOLE, TAG_CRACKED, TAG_BROKEN, TAG_SPARK };

struct Part
{
    int   mX, mY, mWidth, mHeight;              // on the picture
    float mCX, mCY, mScale, mRot;               // its middle on the lawn
    Bone  mBone;
    Tag   mTag;
    float mPivotX, mPivotY, mSway, mPhase;      // swings this many degrees around the pivot
};

struct Affine   // x' = a x + b y + tx, y' = c x + d y + ty
{
    float a = 1, b = 0, c = 0, d = 1, tx = 0, ty = 0;
};

inline Affine operator*(const Affine& m, const Affine& n)
{
    return { m.a * n.a + m.b * n.c, m.a * n.b + m.b * n.d, m.c * n.a + m.d * n.c, m.c * n.b + m.d * n.d,
        m.a * n.tx + m.b * n.ty + m.tx, m.c * n.tx + m.d * n.ty + m.ty };
}

inline Affine Move(float x, float y) { return { 1, 0, 0, 1, x, y }; }

inline Affine Around(float x, float y, float theDegrees, float theScaleX = 1.0f, float theScaleY = 1.0f)   // turned and scaled around a spot
{
    float r = theDegrees * 3.14159265f / 180.0f, co = std::cos(r), si = std::sin(r);
    return Move(x, y) * Affine{ co * theScaleX, -si * theScaleY, si * theScaleX, co * theScaleY, 0, 0 } * Move(-x, -y);
}

struct Quad
{
    const Part* mPart;
    Affine      mAt;       // from the piece's middle, in its picture's pixels, to the lawn
};

struct Pose
{
    Affine mBones[NUM_BONES];
    float  mTime = 0.0f;       // ticks, for everything that sways
    float  mSwaySpeed = 0.045f, mSwaySize = 1.0f;
};

inline Affine PartAt(const Part& p, const Pose& thePose, float theSize = 1.0f, float theDX = 0.0f, float theDY = 0.0f)
{
    Affine m = thePose.mBones[p.mBone];
    if (p.mSway != 0.0f)
        m = m * Around(p.mPivotX, p.mPivotY, p.mSway * thePose.mSwaySize * std::sin(thePose.mTime * thePose.mSwaySpeed + p.mPhase));
    return m * Move(p.mCX + theDX, p.mCY + theDY) * Around(0, 0, p.mRot, p.mScale * theSize, p.mScale * theSize);
}

inline bool Blinks(float theTime, int theEvery, int theTicks) { return static_cast<int>(theTime) % theEvery < theTicks; }

inline float Smooth(float t)
{
    t = std::clamp(t, 0.0f, 1.0f);
    return t * t * (3.0f - 2.0f * t);
}

// ---- the Gatling Pea Turret ------------------------------------------------------------------------------------------
struct TurretState
{
    float mTime = 0;
    float mRise = 0;          // 1 = just planted, 0 = all the way up
    bool  mShooting = false, mRapid = false;
    int   mShots = 0;
    float mSinceShot = 1000;  // ticks
    bool  mAsleep = false;
};

template <size_t N>
void Turret(const Part (&theParts)[N], const TurretState& s, std::vector<Quad>& theOut)
{
    Pose aPose;
    aPose.mTime = s.mTime;
    // his head comes up on the stem, and rides on it while it leans back and forth
    float aRise = s.mRise * s.mRise;
    float aLean = 1.6f * std::sin(s.mTime * 0.03f);
    float aKick = s.mShooting && s.mSinceShot < 9.0f ? std::sin(s.mSinceShot / 9.0f * 3.14159265f) : 0.0f;
    aLean -= aKick * 1.5f;
    const float aBaseX = 68.0f, aBaseY = 64.0f, aNeckX = 45.0f, aNeckY = 19.0f;   // the stem's two ends
    aPose.mBones[BONE_STEM] = Around(aBaseX, aBaseY, aLean, 1.0f, 1.0f - 0.55f * aRise);
    const Affine& m = aPose.mBones[BONE_STEM];
    float aDX = m.a * aNeckX + m.b * aNeckY + m.tx - aNeckX, aDY = m.c * aNeckX + m.d * aNeckY + m.ty - aNeckY;
    if (s.mShooting && s.mRapid)
        aDY += static_cast<int>(s.mTime) % 4 < 2 ? 0.6f : -0.6f;   // Rapid Charge: he shakes
    aPose.mBones[BONE_HEAD] = Move(aDX - aKick * 1.5f, aDY + 0.8f * std::sin(s.mTime * 0.045f)) *
        Around(aNeckX, aNeckY, 0.9f * std::sin(s.mTime * 0.045f + 0.8f) - aKick * 1.2f + aRise * 10.0f);
    aPose.mSwaySize = s.mShooting ? 1.3f : 1.0f;
    aPose.mSwaySpeed = s.mShooting ? 0.12f : 0.045f;

    float aTurn = s.mShooting ? static_cast<float>(s.mShots) + Smooth(s.mSinceShot / 12.0f) - 1.0f : 0.0f;   // one barrel and one pea on for each shot

    // the six outer barrels turn around the seventh. The ones on the far side (right) first
    struct Spot { float x, y; };
    Spot aRing[7];
    for (int i = 0; i < 6; i++)
    {
        float a = (i + aTurn) * 3.14159265f / 3.0f + 0.05f;
        aRing[i] = { 5.6f * std::cos(a), 11.2f * std::sin(a) };
    }
    aRing[6] = { 0.6f, 0.0f };
    std::sort(aRing, aRing + 7, [](const Spot& l, const Spot& r) { return l.x > r.x; });

    int aBarrel = 0, aPea = 0;
    for (const Part& p : theParts)
    {
        switch (p.mTag)
        {
        case TAG_BARREL:
        {
            const Spot& r = aRing[aBarrel++];
            theOut.push_back({ &p, PartAt(p, aPose, 1.0f, r.x - aKick * 2.0f, r.y) });
            break;
        }
        case TAG_PEA:
        {
            // the belt: seven peas, each one moves on into the next one's place, the last one drops in the feeder
            float aStep = aTurn - std::floor(aTurn);
            float aDrop = aPea == 6 ? aStep * 11.0f : 0.0f;
            aPea++;
            theOut.push_back({ &p, PartAt(p, aPose, 1.0f, aStep * 9.3f, aDrop) });
            break;
        }
        case TAG_EYE_MAD:
            if (s.mShooting && !s.mAsleep)
                theOut.push_back({ &p, PartAt(p, aPose) });
            break;
        case TAG_EYE_SHUT:
            if (s.mAsleep || Blinks(s.mTime, 370, 9))
                theOut.push_back({ &p, PartAt(p, aPose) });
            break;
        default:
            theOut.push_back({ &p, PartAt(p, aPose) });
            break;
        }
    }
}

// ---- the Titan Chomper Maw -------------------------------------------------------------------------------------------
struct MawState
{
    float mTime = 0;
    float mJaw = 0;           // degrees: 0 as Bubba drew him, wide open below, shut at 26
    float mLean = 0;          // px forward
    bool  mBiting = false, mAsleep = false;
};

template <size_t N>
void Maw(const Part (&theParts)[N], const MawState& s, std::vector<Quad>& theOut)
{
    const float aHingeX = 61.7f, aHingeY = 22.5f;
    float aShut = std::clamp(s.mJaw / 26.0f, 0.0f, 1.0f);
    Pose aPose;
    aPose.mTime = s.mTime;
    aPose.mSwaySize = s.mBiting ? 1.6f : 1.0f;
    aPose.mSwaySpeed = s.mBiting ? 0.2f : 0.045f;
    float aBreath = 0.012f * std::sin(s.mTime * 0.045f);
    Affine aRoot = Move(s.mLean, 0) * Around(80, 88, s.mLean * 0.5f, 1.0f - aBreath, 1.0f + aBreath);
    for (Affine& m : aPose.mBones)
        m = aRoot;
    aPose.mBones[BONE_JAW] = aRoot * Around(aHingeX, aHingeY, s.mJaw);
    aPose.mBones[BONE_LIP] = aRoot * Around(aHingeX, aHingeY, -s.mJaw * 0.12f);
    // the tongue licks up and down, and lies flat behind the teeth when his mouth is shut
    float aLick = s.mBiting ? 7.0f * std::sin(s.mTime * 0.35f) : 3.5f * std::sin(s.mTime * 0.06f) + 2.0f * std::sin(s.mTime * 0.023f);
    aPose.mBones[BONE_TONGUE] = aRoot * Around(72, 27, aLick * (1.0f - aShut) + 14.0f * aShut, 1.0f - 0.25f * aShut + 0.02f * std::sin(s.mTime * 0.09f), 1.0f - 0.35f * aShut);
    for (const Part& p : theParts)
        theOut.push_back({ &p, PartAt(p, aPose) });
}

// ---- the Brood-shroom ------------------------------------------------------------------------------------------------
struct BroodState
{
    float mTime = 0;
    float mBurst = -1;        // 0 to 1 through a burst of fumes, or -1
    bool  mAsleep = false;
};

template <size_t N>
void Brood(const Part (&theParts)[N], const BroodState& s, std::vector<Quad>& theOut)
{
    Pose aPose;
    aPose.mTime = s.mTime;
    aPose.mSwaySpeed = s.mAsleep ? 0.022f : 0.045f;
    float aBreath = std::sin(s.mTime * (s.mAsleep ? 0.025f : 0.045f));
    float aPush = s.mBurst >= 0.0f ? std::sin(s.mBurst * 2.0f * 3.14159265f) : 0.0f;   // he squeezes together, then puffs up
    float aSquash = aBreath * 0.012f + aPush * 0.045f;
    Affine aRoot = Around(80, 86, 0, 1.0f + aSquash, 1.0f - aSquash);
    for (Affine& m : aPose.mBones)
        m = aRoot;
    aPose.mBones[BONE_FACE] = aRoot * Move(0, aBreath * 0.7f + aPush * 1.5f);
    aPose.mBones[BONE_CAP] = aRoot * Move(0, aBreath * 1.0f + aPush * 3.5f + (s.mAsleep ? 2.0f : 0.0f)) *
        Around(87, 30, 1.1f * std::sin(s.mTime * 0.031f), 1.0f + aPush * 0.02f + aBreath * 0.006f, 1.0f - aPush * 0.03f - aBreath * 0.008f);
    int aSmall = 0;
    for (const Part& p : theParts)
    {
        float aSize = 1.0f;
        if (s.mBurst >= 0.0f && (p.mTag == TAG_MOUTH || p.mTag == TAG_SMALL))   // the little ones puff one after the other
            aSize += (p.mTag == TAG_MOUTH ? 0.26f : 0.14f) * std::max(0.0f, std::sin((s.mBurst * 1.3f - 0.06f * (aSmall++ % 5)) * 3.14159265f));
        if (p.mTag == TAG_EYE_SHUT && !s.mAsleep && !Blinks(s.mTime, 430, 10))
            continue;
        theOut.push_back({ &p, PartAt(p, aPose, aSize, 0, p.mTag == TAG_BROW ? (s.mBurst >= 0.0f ? 1.5f : 0.6f * std::sin(s.mTime * 0.02f)) : 0.0f) });
    }
}

// ---- Jicamagicker ----------------------------------------------------------------------------------------------------
struct JicamaState
{
    float mTime = 0;
    float mSize = 1;          // he pops in
    float mHat = 0;           // 1 = his hat is all the way up
};

template <size_t N>
void Jicama(const Part (&theParts)[N], const JicamaState& s, std::vector<Quad>& theOut)
{
    Pose aPose;
    aPose.mTime = s.mTime;
    aPose.mSwaySpeed = s.mHat > 0.0f ? 0.16f : 0.09f;   // his roots wiggle
    Affine aRoot = Around(42, 90, 0, s.mSize, s.mSize) * Move(0, 1.5f * std::sin(s.mTime * 0.09f)) * Around(42, 55, 3.0f * std::sin(s.mTime * 0.06f));
    for (Affine& m : aPose.mBones)
        m = aRoot;
    aPose.mBones[BONE_HAT] = aRoot * Move(-6.0f * s.mHat, -26.0f * s.mHat) * Around(30, 26, -14.0f * s.mHat + (s.mHat >= 1.0f ? 5.0f * std::sin(s.mTime * 0.16f) : 0.0f));
    for (const Part& p : theParts)
        if (p.mTag != TAG_EYE_SHUT || Blinks(s.mTime + 60.0f, 130, 9))
            theOut.push_back({ &p, PartAt(p, aPose, 1.0f, 0, p.mTag == TAG_BROW ? -3.0f * s.mHat : 0.0f) });
}

// ---- the Armor Pumpkin (v5.58) ----------------------------------------------------------------------------------------
// His two halves are the poles of a magnet: they drift apart and pull together again, and every few seconds they clap shut.
// Back and front are two calls, whatever is inside him is drawn in between.
struct ArmorState
{
    float mTime = 0;
    float mOpen = 0;          // px each half is pushed out: he's pulling something, or whoever is inside him needs the room
    float mSpark = 0;         // 1 = sparks all over him, 0 = only the ones in the gap
    int   mStage = 1;         // 1 whole, 2 cracked, 3 broken
    bool  mBitten = false, mAsleep = false;
};

constexpr int ARMOR_CLAP_EVERY = 420, ARMOR_CLAP_TICKS = 46, ARMOR_SPARK_FRAMES = 4;

inline float ArmorGap(const ArmorState& s)   // px each half is out from where Bubba drew it, negative is closer together
{
    if (s.mAsleep)
        return s.mOpen + 0.5f * std::sin(s.mTime * 0.02f);
    float aGap = 1.2f * std::sin(s.mTime * 0.035f);
    float t = std::fmod(s.mTime, static_cast<float>(ARMOR_CLAP_EVERY));
    if (t < ARMOR_CLAP_TICKS && s.mOpen < 0.5f)
    {
        float aClap = t < 20 ? 4.5f * Smooth(t / 20.0f) :                              // out...
            t < 24 ? 4.5f - 11.0f * (t - 20) / 4.0f :                                  // ...clap...
            -6.5f * std::cos((t - 24) * 0.45f) * std::exp(-(t - 24) * 0.16f);          // ...and they bounce
        float aMix = Smooth(t / 6.0f) * Smooth((ARMOR_CLAP_TICKS - t) / 8.0f);
        aGap += (aClap - aGap) * aMix;
    }
    return aGap + s.mOpen;
}

template <size_t N>
void Armor(const Part (&theParts)[N], const ArmorState& s, std::vector<Quad>& theOut)
{
    const float aFloorY = 84.0f;
    float aGap = ArmorGap(s);
    float aShake = s.mBitten ? (static_cast<int>(s.mTime) % 8 < 4 ? 0.8f : -0.8f) : 0.0f;
    float aTilt = 0.45f * aGap + 0.5f * std::sin(s.mTime * 0.027f);
    float aLift = std::clamp(-aGap * 0.35f, 0.0f, 2.0f);   // shut, he hops a little
    float aBreath = (s.mAsleep ? 0.008f : 0.012f) * std::sin(s.mTime * (s.mAsleep ? 0.025f : 0.045f));
    Pose aPose;
    aPose.mTime = s.mTime;
    aPose.mSwaySpeed = s.mBitten ? 0.18f : s.mAsleep ? 0.022f : 0.05f;
    aPose.mSwaySize = s.mBitten ? 1.5f : 1.0f + std::min(std::fabs(aGap) * 0.15f, 1.0f);
    aPose.mBones[BONE_LEFT] = Move(-aGap + aShake, -aLift) * Around(30.0f, aFloorY, -aTilt, 1.0f - aBreath, 1.0f + aBreath);
    aPose.mBones[BONE_RIGHT] = Move(aGap + aShake, -aLift) * Around(130.0f, aFloorY, aTilt, 1.0f - aBreath, 1.0f + aBreath);

    float aSinceClap = std::fmod(s.mTime, static_cast<float>(ARMOR_CLAP_EVERY)) - 22.0f;
    float aBurst = s.mAsleep || s.mOpen >= 0.5f || aSinceClap < 0.0f || aSinceClap > 30.0f ? 0.0f : 1.0f - aSinceClap / 30.0f;
    int aSpark = 0;
    for (const Part& p : theParts)
    {
        if ((p.mTag == TAG_WHOLE && s.mStage != 1) || (p.mTag == TAG_CRACKED && s.mStage != 2) || (p.mTag == TAG_BROKEN && s.mStage != 3))
            continue;
        if (p.mTag != TAG_SPARK)
        {
            theOut.push_back({ &p, PartAt(p, aPose) });
            continue;
        }
        // a row of sparks between the poles: one of its four pictures at a time, as wide as the gap
        int aRow = aSpark / ARMOR_SPARK_FRAMES, aFrame = aSpark % ARMOR_SPARK_FRAMES;
        aSpark++;
        int aStep = static_cast<int>(s.mTime) / 5 + aRow * 3;
        if (aStep % ARMOR_SPARK_FRAMES != aFrame || (s.mAsleep && (aStep / 4 + aRow) % 3 != 0))
            continue;
        float aBig = 1.0f + 0.45f * std::max(s.mSpark, aBurst);
        float aWide = std::clamp((20.0f + 2.0f * aGap) / 20.0f, 0.55f, 2.2f) * aBig;
        float aMove = 1.5f * std::sin(s.mTime * 0.21f + aRow * 1.7f);
        theOut.push_back({ &p, Move(p.mCX, p.mCY + aMove - aLift) * Around(0, 0, 0, p.mScale * aWide, p.mScale * aBig) });
        if (s.mSpark > 0.0f)   // healed, or pulling: they run over the shell as well
            for (float aSide : { -1.0f, 1.0f })
            {
                float aFar = 22.0f + std::fmod(s.mTime * 0.9f + aRow * 13.0f, 45.0f);
                theOut.push_back({ &p, Move(p.mCX + aSide * aFar, p.mCY + aMove) * Around(0, 0, aSide * 12.0f * std::sin(s.mTime * 0.3f + aRow), p.mScale * aSide * s.mSpark, p.mScale * s.mSpark) });
            }
    }
}
}
