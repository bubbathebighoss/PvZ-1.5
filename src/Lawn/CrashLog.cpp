// PvZ 1.5 (v4.28): when the game crashes on Windows, write crash_log.txt next to the save files, with where it
// happened (addresses in the exe, which Claude can turn into function names with the build's unstripped copy).
#include "CrashLog.h"

#ifdef _WIN32
#include "../LawnApp.h"
#include "PlantFood.h"   // PLANTFOOD_MOD_VERSION
#include "FileSystem.h"
#include <windows.h>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <exception>
#include <string>

namespace
{
    wchar_t gCrashPath[MAX_PATH * 2] = {};
    volatile LONG gWriting = 0;

    void WriteAddress(FILE* f, int theIndex, DWORD64 theAddress)
    {
        HMODULE aModule = nullptr;
        char aName[MAX_PATH] = "?";
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                reinterpret_cast<LPCSTR>(theAddress), &aModule) && aModule)
        {
            GetModuleFileNameA(aModule, aName, MAX_PATH);
            const char* aSlash = strrchr(aName, '\\');
            fprintf(f, "  #%02d %s+0x%llx\n", theIndex, aSlash ? aSlash + 1 : aName,
                static_cast<unsigned long long>(theAddress - reinterpret_cast<DWORD64>(aModule)));
        }
        else
            fprintf(f, "  #%02d 0x%llx\n", theIndex, static_cast<unsigned long long>(theAddress));
    }

    FILE* OpenLog(const char* theWhat)
    {
        if (InterlockedExchange(&gWriting, 1) != 0 || gCrashPath[0] == 0)
            return nullptr;   // only the first crash is written
        FILE* f = _wfopen(gCrashPath, L"a");
        if (f == nullptr)
            return nullptr;
        time_t aNow = time(nullptr);
        char aTime[64] = "";
        strftime(aTime, sizeof(aTime), "%Y-%m-%d %H:%M:%S", localtime(&aNow));
        fprintf(f, "==== PvZ 1.5 v%s crashed, %s ====\n%s\n", PLANTFOOD_MOD_VERSION, aTime, theWhat);
        if (gLawnApp)
            fprintf(f, "game mode %d, scene %d\n", static_cast<int>(gLawnApp->mGameMode), static_cast<int>(gLawnApp->mGameScene));
        return f;
    }

    // walks the stack from theContext with the unwind tables every x64 exe carries (no dbghelp needed)
    void WriteStack(FILE* f, CONTEXT theContext)
    {
        fprintf(f, "stack:\n");
#if defined(_M_X64) || defined(__x86_64__)
        for (int i = 0; i < 48 && theContext.Rip != 0; i++)
        {
            WriteAddress(f, i, theContext.Rip);
            DWORD64 aBase = 0;
            PRUNTIME_FUNCTION aFunc = RtlLookupFunctionEntry(theContext.Rip, &aBase, nullptr);
            if (aFunc == nullptr)
            {
                // a leaf function: the return address is on top of the stack
                theContext.Rip = *reinterpret_cast<DWORD64*>(theContext.Rsp);
                theContext.Rsp += 8;
                continue;
            }
            PVOID aHandlerData = nullptr;
            DWORD64 aFrame = 0;
            RtlVirtualUnwind(UNW_FLAG_NHANDLER, aBase, theContext.Rip, aFunc, &theContext, &aHandlerData, &aFrame, nullptr);
        }
#else
        void* aFrames[48];
        USHORT aCount = RtlCaptureStackBackTrace(0, 48, aFrames, nullptr);
        for (USHORT i = 0; i < aCount; i++)
            WriteAddress(f, i, reinterpret_cast<DWORD64>(aFrames[i]));
#endif
    }

    void WriteHereAndQuit(const char* theWhat)
    {
        if (FILE* f = OpenLog(theWhat))
        {
            CONTEXT aContext;
            RtlCaptureContext(&aContext);
            WriteStack(f, aContext);
            fprintf(f, "\n");
            fclose(f);
        }
    }

    LONG WINAPI OnCrash(EXCEPTION_POINTERS* theInfo)
    {
        char aWhat[256];
        DWORD aCode = theInfo->ExceptionRecord->ExceptionCode;
        const char* aName = aCode == EXCEPTION_ACCESS_VIOLATION ? "access violation" :
            aCode == EXCEPTION_STACK_OVERFLOW ? "stack overflow" :
            aCode == EXCEPTION_INT_DIVIDE_BY_ZERO ? "divide by zero" :
            aCode == EXCEPTION_ILLEGAL_INSTRUCTION ? "illegal instruction" : "exception";
        if (aCode == EXCEPTION_ACCESS_VIOLATION && theInfo->ExceptionRecord->NumberParameters >= 2)
            snprintf(aWhat, sizeof(aWhat), "%s (0x%08lx), %s address 0x%llx", aName, aCode,
                theInfo->ExceptionRecord->ExceptionInformation[0] == 0 ? "reading" :
                theInfo->ExceptionRecord->ExceptionInformation[0] == 1 ? "writing" : "running",
                static_cast<unsigned long long>(theInfo->ExceptionRecord->ExceptionInformation[1]));
        else
            snprintf(aWhat, sizeof(aWhat), "%s (0x%08lx)", aName, aCode);
        if (FILE* f = OpenLog(aWhat))
        {
            WriteStack(f, *theInfo->ContextRecord);
            fprintf(f, "\n");
            fclose(f);
        }
        return EXCEPTION_CONTINUE_SEARCH;   // let Windows end the game as before
    }

    void OnTerminate()
    {
        std::string aWhat = "uncaught C++ exception";
        if (std::exception_ptr aEx = std::current_exception())
        {
            try { std::rethrow_exception(aEx); }
            catch (const std::exception& e) { aWhat += std::string(": ") + e.what(); }
            catch (...) {}
        }
        WriteHereAndQuit(aWhat.c_str());
        _exit(3);
    }

    void OnAbort(int)
    {
        WriteHereAndQuit("abort");
        _exit(3);
    }
}

void CrashLog_Install()
{
    std::string aPath = Sexy::GetAppDataPath("crash_log.txt");
    int aLen = MultiByteToWideChar(CP_UTF8, 0, aPath.c_str(), -1, gCrashPath, MAX_PATH * 2);
    if (aLen <= 0)
        gCrashPath[0] = 0;
    SetUnhandledExceptionFilter(OnCrash);
    std::set_terminate(OnTerminate);
    signal(SIGABRT, OnAbort);
}
#else
void CrashLog_Install() {}
#endif
