// PvZ 1.5 (v5.41): tries src/Lawn/TitanRig.h without the game. Prints one line for each piece of each frame, which
// titan_rig_test.py turns into pictures:
//   g++ -std=c++20 -Isrc/Lawn tools/pvz15/titan_rig_test.cpp -o /tmp/rigtest && /tmp/rigtest | python tools/pvz15/titan_rig_test.py /tmp
#include "TitanRigData.h"
#include <cstdio>
#include <functional>

using namespace TitanRig;

static void Print(const char* theClip, int theFrame, const char* thePicture, const std::vector<Quad>& theQuads)
{
    for (const Quad& q : theQuads)
        printf("%s %d %s %d %d %d %d %f %f %f %f %f %f\n", theClip, theFrame, thePicture, q.mPart->mX, q.mPart->mY, q.mPart->mWidth, q.mPart->mHeight,
            q.mAt.a, q.mAt.b, q.mAt.c, q.mAt.d, q.mAt.tx, q.mAt.ty);
}

int main()
{
    const int STEP = 4;   // 25 pictures a second
    for (int i = 0; i < 100; i++)
    {
        float t = static_cast<float>(i * STEP);
        std::vector<Quad> q;
        TurretState s{ .mTime = t + 200, .mRise = std::max(0.0f, 1.0f - t / 60.0f) };
        if (t >= 120)
        {
            int aWait = t < 280 ? 40 : 20, aSince = static_cast<int>(t - (t < 280 ? 120 : 280));
            s.mShooting = true;
            s.mRapid = aWait == 20;
            s.mShots = 1 + aSince / aWait + (s.mRapid ? 4 : 0);
            s.mSinceShot = static_cast<float>(aSince % aWait);
        }
        Turret(TURRET, s, q);
        Print("turret", i, TURRET_PICTURE, q);

        q.clear();
        MawState m{ .mTime = t };
        m.mJaw = 1.5f + 1.5f * std::sin(t * 0.045f);
        if (t >= 100 && t < 200)   // the same steps as TitanChomper_Draw
        {
            float o = std::min(1.0f, (t - 100) / 40.0f);
            m.mBiting = true;
            m.mJaw = -9.0f * o;
            m.mLean = -5.0f * o;
        }
        else if (t >= 200)
        {
            float l = std::max(0.0f, 6.0f - (t - 200));
            m.mJaw = l > 0 ? -9.0f + 35.0f * (6.0f - l) / 6.0f : 21.0f + 5.0f * std::cos(t * 0.13f);
            m.mLean = 2.0f * l;
        }
        Maw(MAW, m, q);
        Print("maw", i, MAW_PICTURE, q);

        q.clear();
        BroodState b{ .mTime = t + 400 };
        if (t >= 120 && t < 232)
            b.mBurst = std::fmod(t - 120, 28.0f) / 28.0f;
        b.mAsleep = t >= 300;
        Brood(BROOD, b, q);
        Print("brood", i, BROOD_PICTURE, q);

        q.clear();
        JicamaState j{ .mTime = t };
        j.mSize = std::clamp(t / 20.0f, 0.05f, 1.0f);
        j.mHat = Smooth((t - 90) / 40.0f);
        Jicama(JICAMA, j, q);
        Print("jicama", i, JICAMA_PICTURE, q);
    }
    for (int i = 0; i < 125; i++)   // v5.58: the Armor Pumpkin by himself, then with a Titan Chomper Maw in him
    {
        float t = static_cast<float>(i * STEP);
        std::vector<Quad> q;
        ArmorState a{ .mTime = t + 380 };
        a.mStage = t < 200 ? 1 : t < 300 ? 2 : 3;
        a.mSpark = std::clamp(1.0f - std::fabs(t - 160) / 40.0f, 0.0f, 1.0f);
        a.mBitten = t >= 220 && t < 300;
        a.mAsleep = t >= 400;
        Armor(ARMOR_BACK, a, q);
        Print("armor", i, ARMOR_BACK_PICTURE, q);
        q.clear();
        Armor(ARMOR_FRONT, a, q);
        Print("armor", i, ARMOR_FRONT_PICTURE, q);

        a = { .mTime = t + 100 };
        MawState m{ .mTime = t };
        m.mJaw = 1.5f + 1.5f * std::sin(t * 0.045f);
        if (t >= 100 && t < 200)
        {
            float o = std::min(1.0f, (t - 100) / 40.0f);
            m.mBiting = true;
            m.mJaw = -9.0f * o;
            m.mLean = -5.0f * o;
            a.mOpen = 7.0f * o;
        }
        else if (t >= 200)
        {
            float l = std::max(0.0f, 6.0f - (t - 200));
            m.mJaw = l > 0 ? -9.0f + 35.0f * (6.0f - l) / 6.0f : 21.0f + 5.0f * std::cos(t * 0.13f);
            m.mLean = 2.0f * l;
            a.mOpen = 1.2f * l;
        }
        q.clear();
        Armor(ARMOR_BACK, a, q);
        Print("armor_maw", i, ARMOR_BACK_PICTURE, q);
        q.clear();
        Maw(MAW, m, q);
        for (Quad& aQuad : q)
            aQuad.mAt = Move(0, -14) * aQuad.mAt;
        Print("armor_maw", i, "rig_titan_chomper_magnet", q);
        q.clear();
        Armor(ARMOR_FRONT, a, q);
        Print("armor_maw", i, ARMOR_FRONT_PICTURE, q);
    }
}
