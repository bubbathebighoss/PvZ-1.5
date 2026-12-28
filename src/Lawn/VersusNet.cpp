// PvZ 1.5 (v4.33, Bubba): Versus on Two Computers. See VersusNet.h.
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET Sock;
#else
#include <arpa/inet.h>
#include <fcntl.h>
#include <netdb.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
typedef int Sock;
#define INVALID_SOCKET (-1)
#endif
#include "VersusNet.h"
#include <algorithm>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <csetjmp>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <mutex>
#include <random>
#include <thread>
#include <jpeglib.h>

namespace VersusNet
{
namespace
{
    const uint16_t PORT_FIND = 47815, PORT_PLAY = 47816;
    const char kAsk[] = "PVZ15VS?", kAnswer[] = "PVZ15VS!", kHello[] = "PVZ15VS1";
    const int HELLO_SIZE = 28;              // kHello (8) + code (4) + version (16)
    const uint32_t MAX_FRAME = 2000000;     // a bigger picture than this isn't ours
    const int MAX_WRONG_CODES = 5;
    const int FRAME_MS = 45;
    const int SILENCE_MS = 8000;            // nothing at all for this long: the other computer is gone
    const size_t MAX_INPUTS = 64;

    using Clock = std::chrono::steady_clock;

    std::atomic<State>  gState{ NET_OFF };
    std::atomic<bool>   gStop{ false };
    std::thread         gThread;
    std::mutex          gLock;              // everything below
    std::condition_variable gWake;
    Sock                gPeer = INVALID_SOCKET;
    std::string         gVersion, gCode;
    std::vector<HostInfo> gHosts;
    std::vector<uint8_t> gRaw;              // host: the newest picture, not sent yet
    int                 gRawW = 0, gRawH = 0;
    Clock::time_point   gLastPush;
    std::deque<Input>   gInputs;
    std::vector<uint8_t> gPicture;          // joiner: the newest picture
    bool                gNewPicture = false;

    void CloseSock(Sock s)
    {
        if (s == INVALID_SOCKET)
            return;
#ifdef _WIN32
        closesocket(s);
#else
        close(s);
#endif
    }

    void ShutdownSock(Sock s)
    {
        if (s == INVALID_SOCKET)
            return;
#ifdef _WIN32
        shutdown(s, SD_BOTH);
#else
        shutdown(s, SHUT_RDWR);
#endif
    }

    bool NetInit()
    {
#ifdef _WIN32
        static bool sReady = [] { WSADATA aData; return WSAStartup(MAKEWORD(2, 2), &aData) == 0; }();
        return sReady;
#else
        return true;
#endif
    }

    void SetBlocking(Sock s, bool theBlocking)
    {
#ifdef _WIN32
        u_long aMode = theBlocking ? 0 : 1;
        ioctlsocket(s, FIONBIO, &aMode);
#else
        int aFlags = fcntl(s, F_GETFL, 0);
        fcntl(s, F_SETFL, theBlocking ? (aFlags & ~O_NONBLOCK) : (aFlags | O_NONBLOCK));
#endif
    }

    void SetTimeouts(Sock s, int theMs)
    {
#ifdef _WIN32
        DWORD aTime = theMs;
#else
        timeval aTime{ theMs / 1000, (theMs % 1000) * 1000 };
#endif
        setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, reinterpret_cast<const char*>(&aTime), sizeof(aTime));
        setsockopt(s, SOL_SOCKET, SO_SNDTIMEO, reinterpret_cast<const char*>(&aTime), sizeof(aTime));
    }

    void SetupPeer(Sock s)
    {
        int aOn = 1, aBuffer = 128 * 1024;   // a small buffer, so old pictures don't pile up
        setsockopt(s, IPPROTO_TCP, TCP_NODELAY, reinterpret_cast<const char*>(&aOn), sizeof(aOn));
        setsockopt(s, SOL_SOCKET, SO_SNDBUF, reinterpret_cast<const char*>(&aBuffer), sizeof(aBuffer));
        SetTimeouts(s, SILENCE_MS);
    }

#ifdef MSG_NOSIGNAL
    const int kSendFlags = MSG_NOSIGNAL;
#else
    const int kSendFlags = 0;
#endif

    bool SendAll(Sock s, const void* theData, size_t theSize)
    {
        const char* p = static_cast<const char*>(theData);
        while (theSize > 0)
        {
            int n = static_cast<int>(send(s, p, static_cast<int>(theSize), kSendFlags));
            if (n <= 0)
                return false;
            p += n;
            theSize -= n;
        }
        return true;
    }

    bool RecvAll(Sock s, void* theData, size_t theSize)
    {
        char* p = static_cast<char*>(theData);
        while (theSize > 0)
        {
            int n = static_cast<int>(recv(s, p, static_cast<int>(theSize), 0));
            if (n <= 0)
                return false;
            p += n;
            theSize -= n;
        }
        return true;
    }

    // home network addresses only: 10.x, 172.16-31.x, 192.168.x, 169.254.x and this computer itself
    bool IsPrivate(const sockaddr_in& theAddress)
    {
        uint32_t a = ntohl(theAddress.sin_addr.s_addr);
        return (a >> 24) == 10 || (a >> 24) == 127 || (a >> 20) == 0xAC1 || (a >> 16) == 0xC0A8 || (a >> 16) == 0xA9FE;
    }

    sockaddr_in MakeAddress(uint32_t theHostOrder, uint16_t thePort)
    {
        sockaddr_in a{};
        a.sin_family = AF_INET;
        a.sin_addr.s_addr = htonl(theHostOrder);
        a.sin_port = htons(thePort);
        return a;
    }

    bool CanRead(Sock a, Sock b, int theMs, bool& theA, bool& theB)
    {
        fd_set aSet;
        FD_ZERO(&aSet);
        FD_SET(a, &aSet);
        if (b != INVALID_SOCKET)
            FD_SET(b, &aSet);
        timeval aTime{ theMs / 1000, (theMs % 1000) * 1000 };
        int aMax = b != INVALID_SOCKET ? static_cast<int>(std::max(a, b)) : static_cast<int>(a);
        int n = select(aMax + 1, &aSet, nullptr, nullptr, &aTime);
        theA = n > 0 && FD_ISSET(a, &aSet);
        theB = n > 0 && b != INVALID_SOCKET && FD_ISSET(b, &aSet);
        return n > 0;
    }

    std::string ComputerName()
    {
        char aName[128] = {};
        gethostname(aName, sizeof(aName) - 1);
        return aName[0] ? aName : "Computer";
    }

    // printable, short text out of something another computer sent
    std::string CleanText(const std::string& theText, size_t theMax)
    {
        std::string s;
        for (char c : theText)
            if (c >= 32 && c < 127 && c != '[' && c != ']' && c != '{' && c != '}' && s.size() < theMax)   // [ ] { } mean something to the game's text drawing
                s += c;
        return s;
    }

    // ---- JPEG ---------------------------------------------------------------------------------------------------
    struct JpegError { jpeg_error_mgr mPub; jmp_buf mJump; };
    void JpegFail(j_common_ptr theInfo) { longjmp(reinterpret_cast<JpegError*>(theInfo->err)->mJump, 1); }
    void JpegQuiet(j_common_ptr) {}

    // the caller frees theOut
    bool Encode(const uint8_t* theRGB, unsigned char** theOut, unsigned long* theSize)
    {
        jpeg_compress_struct c{};
        JpegError e{};
        c.err = jpeg_std_error(&e.mPub);
        e.mPub.error_exit = JpegFail;
        e.mPub.output_message = JpegQuiet;
        if (setjmp(e.mJump))
        {
            jpeg_destroy_compress(&c);
            return false;
        }
        jpeg_create_compress(&c);
        jpeg_mem_dest(&c, theOut, theSize);
        c.image_width = FRAME_W;
        c.image_height = FRAME_H;
        c.input_components = 3;
        c.in_color_space = JCS_RGB;
        jpeg_set_defaults(&c);
        jpeg_set_quality(&c, 78, TRUE);
        c.dct_method = JDCT_FASTEST;
        jpeg_start_compress(&c, TRUE);
        while (c.next_scanline < c.image_height)
        {
            JSAMPROW aRow = const_cast<JSAMPROW>(theRGB + c.next_scanline * FRAME_W * 3);
            jpeg_write_scanlines(&c, &aRow, 1);
        }
        jpeg_finish_compress(&c);
        jpeg_destroy_compress(&c);
        return true;
    }

    // theRGB holds FRAME_W x FRAME_H x 3; any other picture size is refused
    bool Decode(const uint8_t* theData, size_t theSize, uint8_t* theRGB)
    {
        jpeg_decompress_struct c{};
        JpegError e{};
        c.err = jpeg_std_error(&e.mPub);
        e.mPub.error_exit = JpegFail;
        e.mPub.output_message = JpegQuiet;
        if (setjmp(e.mJump))
        {
            jpeg_destroy_decompress(&c);
            return false;
        }
        jpeg_create_decompress(&c);
        jpeg_mem_src(&c, const_cast<unsigned char*>(theData), static_cast<unsigned long>(theSize));
        jpeg_read_header(&c, TRUE);
        if (c.image_width != FRAME_W || c.image_height != FRAME_H || c.num_components != 3)
        {
            jpeg_destroy_decompress(&c);
            return false;
        }
        c.out_color_space = JCS_RGB;
        c.dct_method = JDCT_FASTEST;
        jpeg_start_decompress(&c);
        while (c.output_scanline < c.output_height)
        {
            JSAMPROW aRow = theRGB + c.output_scanline * FRAME_W * 3;
            jpeg_read_scanlines(&c, &aRow, 1);
        }
        jpeg_finish_decompress(&c);
        jpeg_destroy_decompress(&c);
        return true;
    }

    // the window's pixels (any size, bottom row first) to 800x600, averaging 4 spots a pixel when it's shrunk
    void Shrink(const std::vector<uint8_t>& theRGBA, int w, int h, std::vector<uint8_t>& theRGB)
    {
        theRGB.resize(FRAME_W * FRAME_H * 3);
        static int sX[FRAME_W * 2];
        for (int x = 0; x < FRAME_W * 2; x++)
            sX[x] = std::min(w - 1, static_cast<int>((x + 0.5) * w / (FRAME_W * 2))) * 4;
        for (int y = 0; y < FRAME_H; y++)
        {
            const uint8_t* aRows[2];
            for (int i = 0; i < 2; i++)
                aRows[i] = &theRGBA[static_cast<size_t>(h - 1 - std::min(h - 1, static_cast<int>((y * 2 + i + 0.5) * h / (FRAME_H * 2)))) * w * 4];
            uint8_t* aOut = &theRGB[static_cast<size_t>(y) * FRAME_W * 3];
            for (int x = 0; x < FRAME_W; x++)
                for (int c = 0; c < 3; c++)
                    *aOut++ = static_cast<uint8_t>((aRows[0][sX[x * 2] + c] + aRows[0][sX[x * 2 + 1] + c] + aRows[1][sX[x * 2] + c] + aRows[1][sX[x * 2 + 1] + c]) / 4);
        }
    }

    // ---- the host -----------------------------------------------------------------------------------------------
    void SetPeer(Sock s)
    {
        std::scoped_lock aLock(gLock);
        gPeer = s;
        if (gStop)
            ShutdownSock(s);   // Stop() came just before
    }

    void HostReceive(Sock s)
    {
        uint8_t m[5];
        while (!gStop && RecvAll(s, m, sizeof(m)))
        {
            Input v;
            v.mType = m[0];
            v.mX = static_cast<int16_t>(m[1] | (m[2] << 8));
            v.mY = static_cast<int16_t>(m[3] | (m[4] << 8));
            if (v.mType == INPUT_PING || v.mType > INPUT_KEY)
                continue;
            std::scoped_lock aLock(gLock);
            if (v.mType == INPUT_MOVE && !gInputs.empty() && gInputs.back().mType == INPUT_MOVE)
                gInputs.back() = v;
            else if (gInputs.size() < MAX_INPUTS)
                gInputs.push_back(v);
        }
        ShutdownSock(s);
        if (!gStop)
            gState = NET_LOST;
        gWake.notify_all();
    }

    void HostPlay(Sock s)
    {
        std::thread aReceiver(HostReceive, s);
        std::vector<uint8_t> aRaw, aRGB;
        while (!gStop && gState == NET_HOST_CONNECTED)
        {
            int w = 0, h = 0;
            {
                std::unique_lock aLock(gLock);
                gWake.wait_for(aLock, std::chrono::milliseconds(1000), [] { return gStop || gState != NET_HOST_CONNECTED || !gRaw.empty(); });
                aRaw.clear();
                std::swap(aRaw, gRaw);
                w = gRawW;
                h = gRawH;
            }
            unsigned char* aJpeg = nullptr;
            unsigned long aSize = 0;
            if (!aRaw.empty())
            {
                Shrink(aRaw, w, h, aRGB);
                if (!Encode(aRGB.data(), &aJpeg, &aSize))
                    aSize = 0;
            }
            uint32_t n = static_cast<uint32_t>(aSize);   // 0: nothing new, just still here
            uint8_t aHead[4] = { static_cast<uint8_t>(n), static_cast<uint8_t>(n >> 8), static_cast<uint8_t>(n >> 16), static_cast<uint8_t>(n >> 24) };
            bool aSent = SendAll(s, aHead, 4) && (n == 0 || SendAll(s, aJpeg, n));
            free(aJpeg);
            if (!aSent)
            {
                if (!gStop)
                    gState = NET_LOST;
                break;
            }
        }
        ShutdownSock(s);
        aReceiver.join();
    }

    void HostThread(Sock theFind, Sock theListen)
    {
        int aWrong = 0;
        std::string aAnswer = std::string(kAnswer) + gVersion + "|" + CleanText(ComputerName(), 24);
        Sock aPlayer = INVALID_SOCKET;
        while (!gStop && aPlayer == INVALID_SOCKET)
        {
            bool aAsked, aCame;
            if (!CanRead(theListen, theFind, 200, aCame, aAsked))
                continue;
            sockaddr_in aFrom{};
            socklen_t aLen = sizeof(aFrom);
            if (aAsked)
            {
                char aText[64];
                int n = static_cast<int>(recvfrom(theFind, aText, sizeof(aText), 0, reinterpret_cast<sockaddr*>(&aFrom), &aLen));
                if (n == 8 && memcmp(aText, kAsk, 8) == 0 && IsPrivate(aFrom))
                    sendto(theFind, aAnswer.data(), static_cast<int>(aAnswer.size()), 0, reinterpret_cast<sockaddr*>(&aFrom), aLen);
            }
            if (!aCame)
                continue;
            aLen = sizeof(aFrom);
            Sock s = accept(theListen, reinterpret_cast<sockaddr*>(&aFrom), &aLen);
            if (s == INVALID_SOCKET)
                continue;
            char aHello[HELLO_SIZE];
            SetBlocking(s, true);
            SetTimeouts(s, 2000);
            if (!IsPrivate(aFrom) || !RecvAll(s, aHello, HELLO_SIZE) || memcmp(aHello, kHello, 8) != 0)
            {
                CloseSock(s);
                continue;
            }
            char aVersion[17] = {};
            memcpy(aVersion, aHello + 12, 16);
            char aReply = gVersion != aVersion ? 3 : memcmp(aHello + 8, gCode.data(), 4) != 0 ? 2 : 1;
            if (!SendAll(s, &aReply, 1) || aReply != 1)
            {
                CloseSock(s);
                if (aReply == 2 && ++aWrong >= MAX_WRONG_CODES)
                {
                    gState = NET_LOCKED;
                    break;
                }
                continue;
            }
            aPlayer = s;
        }
        // nobody else can come in from here on
        CloseSock(theFind);
        CloseSock(theListen);
        if (aPlayer == INVALID_SOCKET)
            return;
        SetupPeer(aPlayer);
        SetPeer(aPlayer);
        if (!gStop)
        {
            gState = NET_HOST_CONNECTED;
            HostPlay(aPlayer);
        }
        SetPeer(INVALID_SOCKET);
        CloseSock(aPlayer);
    }

    // ---- the joiner ---------------------------------------------------------------------------------------------
    void SearchThread()
    {
        Sock s = socket(AF_INET, SOCK_DGRAM, 0);
        if (s == INVALID_SOCKET)
        {
            gState = NET_FAILED;
            return;
        }
        int aOn = 1;
        setsockopt(s, SOL_SOCKET, SO_BROADCAST, reinterpret_cast<const char*>(&aOn), sizeof(aOn));
        // everyone on the network, and each network card's own (Windows only sends the first one out of one card)
        std::vector<sockaddr_in> aTargets = { MakeAddress(INADDR_BROADCAST, PORT_FIND), MakeAddress(INADDR_LOOPBACK, PORT_FIND) };
        addrinfo aHints{}, *aList = nullptr;
        aHints.ai_family = AF_INET;
        if (getaddrinfo(ComputerName().c_str(), nullptr, &aHints, &aList) == 0)
        {
            for (addrinfo* p = aList; p; p = p->ai_next)
            {
                sockaddr_in a = *reinterpret_cast<sockaddr_in*>(p->ai_addr);
                if (IsPrivate(a) && aTargets.size() < 10)
                    aTargets.push_back(MakeAddress(ntohl(a.sin_addr.s_addr) | 0xFF, PORT_FIND));
            }
            freeaddrinfo(aList);
        }
        Clock::time_point aNext = Clock::now();
        while (!gStop)
        {
            if (Clock::now() >= aNext)
            {
                for (const sockaddr_in& a : aTargets)
                    sendto(s, kAsk, 8, 0, reinterpret_cast<const sockaddr*>(&a), sizeof(a));
                aNext = Clock::now() + std::chrono::milliseconds(1000);
            }
            bool aGot, aNone;
            if (!CanRead(s, INVALID_SOCKET, 100, aGot, aNone))
                continue;
            char aText[128];
            sockaddr_in aFrom{};
            socklen_t aLen = sizeof(aFrom);
            int n = static_cast<int>(recvfrom(s, aText, sizeof(aText), 0, reinterpret_cast<sockaddr*>(&aFrom), &aLen));
            if (n <= 8 || memcmp(aText, kAnswer, 8) != 0 || !IsPrivate(aFrom))
                continue;
            std::string aAnswer(aText + 8, n - 8);
            size_t aBar = aAnswer.find('|');
            if (aBar == std::string::npos)
                continue;
            char aAddress[INET_ADDRSTRLEN] = {};
            inet_ntop(AF_INET, &aFrom.sin_addr, aAddress, sizeof(aAddress));
            HostInfo aHost{ aAddress, CleanText(aAnswer.substr(aBar + 1), 24), CleanText(aAnswer.substr(0, aBar), 16) };
            std::scoped_lock aLock(gLock);
            auto it = std::find_if(gHosts.begin(), gHosts.end(), [&](const HostInfo& h) { return h.mAddress == aHost.mAddress || h.mName == aHost.mName; });
            if (it == gHosts.end() && gHosts.size() < 5)
                gHosts.push_back(aHost);
        }
        CloseSock(s);
    }

    void JoinThread(std::string theAddress, std::string theCode)
    {
        sockaddr_in a = MakeAddress(0, PORT_PLAY);
        Sock s = socket(AF_INET, SOCK_STREAM, 0);
        if (s == INVALID_SOCKET || inet_pton(AF_INET, theAddress.c_str(), &a.sin_addr) != 1 || !IsPrivate(a))
        {
            CloseSock(s);
            gState = NET_FAILED;
            return;
        }
        // connect, but don't wait longer than 5 seconds for it
        SetBlocking(s, false);
        connect(s, reinterpret_cast<sockaddr*>(&a), sizeof(a));
        bool aOk = false;
        for (int i = 0; i < 25 && !gStop && !aOk; i++)
        {
            fd_set aSet;
            FD_ZERO(&aSet);
            FD_SET(s, &aSet);
            timeval aTime{ 0, 200000 };
            if (select(static_cast<int>(s) + 1, nullptr, &aSet, nullptr, &aTime) > 0)
            {
                int aError = 0;
                socklen_t aLen = sizeof(aError);
                getsockopt(s, SOL_SOCKET, SO_ERROR, reinterpret_cast<char*>(&aError), &aLen);
                if (aError != 0)
                    break;
                aOk = true;
            }
        }
        SetBlocking(s, true);
        SetupPeer(s);
        SetPeer(s);
        char aHello[HELLO_SIZE] = {};
        memcpy(aHello, kHello, 8);
        memcpy(aHello + 8, theCode.data(), std::min<size_t>(4, theCode.size()));
        memcpy(aHello + 12, gVersion.data(), std::min<size_t>(16, gVersion.size()));
        char aReply = 0;
        State aEnd = NET_FAILED;
        if (aOk && SendAll(s, aHello, HELLO_SIZE) && RecvAll(s, &aReply, 1))
        {
            aEnd = aReply == 2 ? NET_BAD_CODE : aReply == 3 ? NET_BAD_VERSION : NET_FAILED;
            if (aReply == 1)
            {
                aEnd = NET_LOST;
                gState = NET_JOINED;
                std::vector<uint8_t> aData, aRGB(FRAME_W * FRAME_H * 3);
                uint8_t aHead[4];
                Clock::time_point aPing = Clock::now();
                while (!gStop && RecvAll(s, aHead, 4))
                {
                    // "still here" once a second, from this thread so it goes on while the window is minimized
                    if (Clock::now() >= aPing)
                    {
                        SendInput(INPUT_PING, 0, 0);
                        aPing = Clock::now() + std::chrono::milliseconds(1000);
                    }
                    uint32_t n = aHead[0] | (aHead[1] << 8) | (aHead[2] << 16) | (static_cast<uint32_t>(aHead[3]) << 24);
                    if (n == 0)
                        continue;
                    if (n > MAX_FRAME)
                        break;
                    aData.resize(n);
                    if (!RecvAll(s, aData.data(), n))
                        break;
                    if (!Decode(aData.data(), n, aRGB.data()))
                        continue;
                    std::scoped_lock aLock(gLock);
                    gPicture = aRGB;
                    gNewPicture = true;
                }
            }
        }
        SetPeer(INVALID_SOCKET);
        CloseSock(s);
        if (!gStop)
            gState = aEnd;
    }
}

State GetState() { return gState; }

std::string Code()
{
    std::scoped_lock aLock(gLock);
    return gCode;
}

std::vector<HostInfo> Hosts()
{
    std::scoped_lock aLock(gLock);
    return gHosts;
}

void Stop()
{
    {
        std::scoped_lock aLock(gLock);
        gStop = true;
        ShutdownSock(gPeer);
    }
    gWake.notify_all();
    if (gThread.joinable())
        gThread.join();
    gState = NET_OFF;
    gStop = false;
    std::scoped_lock aLock(gLock);
    gPeer = INVALID_SOCKET;
    gHosts.clear();
    gInputs.clear();
    gRaw.clear();
    gPicture.clear();
    gNewPicture = false;
}

bool StartHost(const std::string& theVersion)
{
    Stop();
    if (!NetInit())
        return false;
    Sock aFind = socket(AF_INET, SOCK_DGRAM, 0), aListen = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a = MakeAddress(INADDR_ANY, PORT_FIND), b = MakeAddress(INADDR_ANY, PORT_PLAY);
    int aOn = 1;
#ifdef _WIN32
    if (aListen != INVALID_SOCKET)   // on Windows SO_REUSEADDR would let another program share the port
        setsockopt(aListen, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, reinterpret_cast<const char*>(&aOn), sizeof(aOn));
#else
    if (aListen != INVALID_SOCKET)
        setsockopt(aListen, SOL_SOCKET, SO_REUSEADDR, &aOn, sizeof(aOn));
#endif
    if (aFind == INVALID_SOCKET || aListen == INVALID_SOCKET || bind(aFind, reinterpret_cast<sockaddr*>(&a), sizeof(a)) != 0 ||
        bind(aListen, reinterpret_cast<sockaddr*>(&b), sizeof(b)) != 0 || listen(aListen, 2) != 0)
    {
        CloseSock(aFind);
        CloseSock(aListen);
        gState = NET_FAILED;
        return false;
    }
    SetBlocking(aFind, false);
    SetBlocking(aListen, false);
    std::random_device aRandom;
    char aCode[8];
    snprintf(aCode, sizeof(aCode), "%04u", static_cast<unsigned>(aRandom() % 10000));
    gCode = aCode;
    gVersion = theVersion.substr(0, 16);
    gState = NET_HOSTING;
    gThread = std::thread(HostThread, aFind, aListen);
    return true;
}

bool StartSearch(const std::string& theVersion)
{
    Stop();
    if (!NetInit())
        return false;
    gVersion = theVersion.substr(0, 16);
    gState = NET_SEARCHING;
    gThread = std::thread(SearchThread);
    return true;
}

void Join(const std::string& theAddress, const std::string& theCode)
{
    Stop();
    if (!NetInit())
        return;
    gState = NET_JOINING;
    gThread = std::thread(JoinThread, theAddress, theCode);
}

bool WantsFrame()
{
    if (gState != NET_HOST_CONNECTED)
        return false;
    std::scoped_lock aLock(gLock);
    return gRaw.empty() && Clock::now() - gLastPush >= std::chrono::milliseconds(FRAME_MS);
}

void PushFrame(std::vector<uint8_t>&& theRGBA, int theWidth, int theHeight)
{
    if (theWidth <= 0 || theHeight <= 0 || theRGBA.size() < static_cast<size_t>(theWidth) * theHeight * 4)
        return;
    {
        std::scoped_lock aLock(gLock);
        gRaw = std::move(theRGBA);
        gRawW = theWidth;
        gRawH = theHeight;
        gLastPush = Clock::now();
    }
    gWake.notify_all();
}

bool PopInput(Input& theInput)
{
    std::scoped_lock aLock(gLock);
    if (gInputs.empty())
        return false;
    theInput = gInputs.front();
    gInputs.pop_front();
    return true;
}

void SendInput(int theType, int theX, int theY)
{
    if (gState != NET_JOINED)
        return;
    uint8_t m[5] = { static_cast<uint8_t>(theType), static_cast<uint8_t>(theX), static_cast<uint8_t>(theX >> 8), static_cast<uint8_t>(theY), static_cast<uint8_t>(theY >> 8) };
    std::scoped_lock aLock(gLock);
    if (gPeer != INVALID_SOCKET && !SendAll(gPeer, m, sizeof(m)))
        ShutdownSock(gPeer);   // the receiving thread notices
}

bool TakeFrame(std::vector<uint8_t>& theRGB)
{
    std::scoped_lock aLock(gLock);
    if (!gNewPicture)
        return false;
    std::swap(theRGB, gPicture);
    gNewPicture = false;
    return true;
}

// closing the game in the middle of a match: end the thread first
struct AtExit { ~AtExit() { Stop(); } };
static AtExit gAtExit;
}
