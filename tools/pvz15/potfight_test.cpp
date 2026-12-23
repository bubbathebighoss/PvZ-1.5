// Plays Pot Fight (src/Lawn/PotFightSim.h) without the game, to check it can be won and to tune the numbers.
//   g++ -std=c++20 -O2 -fsanitize=address,undefined -Isrc tools/pvz15/potfight_test.cpp -o /tmp/pf && /tmp/pf
#include "Lawn/PotFightSim.h"
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
using namespace PotFight;

// How dangerous is (x, y) within the next theLook ticks?
static float Danger(const Game& g, float x, float y, int theLook)
{
    float d = 0;
    for (const Foe& f : g.mFoes)
        for (int t = 0; t <= theLook; t += 5)
        {
            float r = (f.kind == FOE_ICEBALL ? 50 : f.kind == FOE_BALL ? 48 : 18) + DRONE_R + 9;
            float dx = f.x + f.vx * t - x, dy = f.y + f.vy * t - y;
            if (dx * dx + dy * dy < r * r)
                d += 100.0f - t;
        }
    bool aLaser = g.mState == BOSS_LASER || (g.mState == BOSS_WINDUP && g.mAttack == ATT_LASER && g.mTimer < 60);
    if (aLaser && std::fabs(y - g.MouthY()) < LASER_HALF + DRONE_R + 14)
        d += 300;
    if (g.mRingAge >= 0)
        d += std::max(0.0f, std::hypot(x - g.mRingX, y - g.mRingY) - 45) * 4;
    return d;
}

int main(int argc, char** argv)
{
    int aGames = argc > 1 ? atoi(argv[1]) : 300;
    for (int aReact : { 5, 20, 35, 50 })   // how often the player changes their mind, in ticks
    {
        int aWins = 0, aHits = 0;
        double aTime = 0, aLost = 0;
        std::map<int, int> aAttacks;
        int aPowers = 0, aIces = 0;
        for (int s = 1; s <= aGames; s++)
        {
            Game g(s * 7919u);
            float wx = 150, wy = 300;
            BossState aOld = g.mState;
            while (!g.Won() && !(g.mDead && g.mDeadTicks > 200) && g.mTicks < 100 * 900)
            {
                if (g.mTicks % aReact == 0)
                {
                    float aBest = 1e9f;
                    float tx = 170, ty = g.mState == BOSS_AWAY ? 300 : g.mBossY;
                    for (const Foe& f : g.mFoes)
                        if (f.kind == FOE_ICEBALL && f.x > g.mX + 60) ty = f.y;
                    if (!g.mPowers.empty()) { tx = g.mPowers[0].x; ty = g.mPowers[0].y; }
                    for (int i = 0; i < 90; i++)
                    {
                        float x = 45 + (i % 9) * 48, y = 90 + (i / 9) * 50;
                        float c = Danger(g, x, y, 90) + 0.4f * Danger(g, (x + g.mX) / 2, (y + g.mY) / 2, 25) + 0.15f * std::fabs(y - ty) + 0.07f * std::fabs(x - tx) + 0.03f * std::hypot(x - g.mX, y - g.mY);
                        if (c < aBest) { aBest = c; wx = x; wy = y; }
                    }
                }
                g.Update(wx, wy);
                if (g.mState != aOld) { if (g.mState == BOSS_WINDUP) aAttacks[g.mAttack]++; aOld = g.mState; }
                for (const Event& e : g.mEvents)
                {
                    aHits += e.kind == EV_DRONE_HIT || e.kind == EV_DRONE_DEAD || e.kind == EV_PUMPKIN_HIT;
                    aPowers += e.kind == EV_POWER;
                    aIces += e.kind == EV_ICE;
                }
                if (!std::isfinite(g.mX) || !std::isfinite(g.mBossY) || g.mFoes.size() > 200) { printf("BAD STATE seed %d\n", s); return 1; }
            }
            if (g.mTicks >= 100 * 900) { printf("TOO LONG seed %d health %d\n", s, g.mHealth); return 1; }
            if (g.Won()) { aWins++; aTime += g.mTicks / 100.0; }
            else aLost += 100.0 * g.mHealth / BOSS_HEALTH;
        }
        printf("reaction %d: won %d of %d, %.0f s a win, %.1f hits, %.1f iceballs, %.1f powerups a game, %.0f%% left when lost |", aReact, aWins, aGames,
            aWins ? aTime / aWins : 0.0, 1.0 * aHits / aGames, 1.0 * aIces / aGames, 1.0 * aPowers / aGames, aGames - aWins ? aLost / (aGames - aWins) : 0.0);
        for (auto& [a, n] : aAttacks) printf(" %d:%d", a, n);
        printf("\n");
    }
}
