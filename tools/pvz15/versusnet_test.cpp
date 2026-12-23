// Tries the Versus network code without the game: a host and a joiner in two processes on this computer.
//   g++ -std=c++20 -I src/Lawn tools/pvz15/versusnet_test.cpp src/Lawn/VersusNet.cpp -ljpeg -lpthread -o /tmp/vntest && /tmp/vntest
#include "VersusNet.h"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <sys/wait.h>
#include <thread>
#include <unistd.h>
using namespace VersusNet;

static void Nap(int ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }
static bool WaitFor(State s, int ms) { for (int i = 0; i < ms / 10 && GetState() != s; i++) Nap(10); return GetState() == s; }
#define CHECK(x) do { if (!(x)) { printf("FAILED %s:%d %s (state %d)\n", __FILE__, __LINE__, #x, GetState()); exit(1); } } while (0)

int main()
{
    setvbuf(stdout, nullptr, _IONBF, 0);
    int aPipe[2], aDone[2];
    if (pipe(aPipe) || pipe(aDone)) return 1;
    pid_t aHost = fork();
    if (aHost == 0)
    {
        CHECK(StartHost("4.31"));
        CHECK(write(aPipe[1], Code().data(), 4) == 4);
        CHECK(WaitFor(NET_HOST_CONNECTED, 15000));
        // a 1000x750 window: top half red, bottom half blue (OpenGL order: bottom row first)
        int aClicks = 0, aFrames = 0;
        bool aKey = false;
        while (GetState() == NET_HOST_CONNECTED)
        {
            if (WantsFrame())
            {
                std::vector<uint8_t> v(1000 * 750 * 4, 255);
                for (int y = 0; y < 750; y++)
                    for (int x = 0; x < 1000; x++) { uint8_t* p = &v[(y * 1000 + x) * 4]; p[0] = y >= 375 ? 250 : 0; p[1] = 0; p[2] = y >= 375 ? 0 : 250; }
                PushFrame(std::move(v), 1000, 750);
                aFrames++;
            }
            Input i;
            while (PopInput(i))
            {
                if (i.mType == INPUT_CLICK) { CHECK(i.mX == 799 && i.mY == -3); aClicks++; }
                if (i.mType == INPUT_KEY) { CHECK(i.mX == KEY_SEND); aKey = true; }
            }
            Nap(2);
        }
        CHECK(GetState() == NET_LOST && aClicks == 1 && aKey && aFrames > 15);
        printf("host ok: %d pictures sent\n", aFrames);
        Stop();
        // five wrong codes lock it
        CHECK(StartHost("4.31"));
        CHECK(write(aPipe[1], Code().data(), 4) == 4);
        CHECK(WaitFor(NET_LOCKED, 15000));
        Stop();
        printf("host ok: locked after wrong codes\n");
        exit(0);
    }
    char aCode[5] = {};
    CHECK(read(aPipe[0], aCode, 4) == 4);
    CHECK(StartSearch("4.31"));
    for (int i = 0; i < 300 && Hosts().empty(); i++) Nap(10);
    auto aHosts = Hosts();
    CHECK(aHosts.size() == 1 && aHosts[0].mVersion == "4.31");
    printf("found %s\n", aHosts[0].mName.empty() ? "(no name)" : "a host");
    std::string aWrong = std::string(aCode) == "1234" ? "4321" : "1234";
    Join(aHosts[0].mAddress, aWrong);
    CHECK(WaitFor(NET_BAD_CODE, 3000));
    CHECK(StartSearch("4.30"));
    Join(aHosts[0].mAddress, aCode);
    CHECK(WaitFor(NET_BAD_VERSION, 3000));
    CHECK(StartSearch("4.31"));
    Join(aHosts[0].mAddress, aCode);
    CHECK(WaitFor(NET_JOINED, 3000));
    SendInput(INPUT_CLICK, 799, -3);
    SendInput(INPUT_KEY, KEY_SEND, 0);
    std::vector<uint8_t> v;
    int aFrames = 0;
    for (int i = 0; i < 1500; i++)
    {
        if (TakeFrame(v))
        {
            CHECK(v.size() == FRAME_W * FRAME_H * 3);
            const uint8_t* t = &v[(100 * FRAME_W + 400) * 3], *b = &v[(500 * FRAME_W + 400) * 3];
            CHECK(t[0] > 230 && t[2] < 20 && b[0] < 20 && b[2] > 230);   // right way up
            aFrames++;
        }
        Nap(1);
    }
    printf("joiner ok: %d pictures in about 1.5 s\n", aFrames);
    CHECK(aFrames > 15);
    Stop();
    CHECK(GetState() == NET_OFF);
    CHECK(read(aPipe[0], aCode, 4) == 4);
    aWrong = std::string(aCode) == "1234" ? "4321" : "1234";
    for (int i = 0; i < 5; i++)
    {
        Join("127.0.0.1", aWrong);
        CHECK(WaitFor(NET_BAD_CODE, 3000));
    }
    Join("8.8.8.8", "0000");
    CHECK(WaitFor(NET_FAILED, 1000));   // never goes outside the home network
    Stop();
    int aStatus = 1;
    waitpid(aHost, &aStatus, 0);
    printf(aStatus == 0 ? "ALL OK\n" : "HOST FAILED\n");
    return aStatus != 0;
}
