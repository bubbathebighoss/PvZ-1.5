#pragma once
// PvZ 1.5 (v4.31, Bubba): the connection for Versus on Two Computers, on the home network only.
//   The host's computer plays the whole match. It sends pictures of its screen (JPEGs) to the joiner, and the joiner
//   sends back clicks and keys, so the two can never get out of step.
//   - Finding each other: the joiner calls out on the local network (UDP 47815) and hosts that are waiting answer.
//   - Playing: one TCP connection to the host (47816). The host shows a 4-digit code the joiner has to type; after 5
//     wrong codes it stops listening. Only private (home network) addresses are ever answered.
//   - It listens only while the host screen is waiting, and stops as soon as someone has joined.
// No game headers here, so it can be built and tried on its own (tools/pvz15/versusnet_test.cpp).
#include <cstdint>
#include <string>
#include <vector>

namespace VersusNet
{
    enum State { NET_OFF, NET_HOSTING, NET_HOST_CONNECTED, NET_SEARCHING, NET_JOINING, NET_JOINED,
        NET_LOST, NET_BAD_CODE, NET_BAD_VERSION, NET_FAILED, NET_LOCKED };
    enum InputType { INPUT_PING, INPUT_MOVE, INPUT_CLICK, INPUT_KEY };
    enum InputKey { KEY_UP, KEY_DOWN, KEY_LEFT, KEY_RIGHT, KEY_SEND };
    struct Input { int mType = INPUT_PING; int mX = 0; int mY = 0; };
    struct HostInfo { std::string mAddress, mName, mVersion; };
    constexpr int FRAME_W = 800, FRAME_H = 600;

    bool        StartHost(const std::string& theVersion);      // false: the ports couldn't be opened
    bool        StartSearch(const std::string& theVersion);
    void        Join(const std::string& theAddress, const std::string& theCode);
    void        Stop();
    State       GetState();
    std::string Code();                                        // host: the 4 digits to tell the other player
    std::vector<HostInfo> Hosts();                             // joiner: who answered

    bool        WantsFrame();                                  // host: time for another picture
    void        PushFrame(std::vector<uint8_t>&& theRGBA, int theWidth, int theHeight);   // rows from the bottom up, as OpenGL gives them
    bool        PopInput(Input& theInput);                     // host: the joiner's next click or key
    void        SendInput(int theType, int theX, int theY);    // joiner
    bool        TakeFrame(std::vector<uint8_t>& theRGB);       // joiner: a new FRAME_W x FRAME_H picture, if there is one
}
