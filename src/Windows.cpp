#if defined(_WIN32)
    #include "tm.hpp"

#ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
    #define NOMINMAX
#endif
#include <windows.h>

namespace TM{
    void sleep(Nanoseconds<> ns) noexcept{
        if(ns.count <= 0) return ;
        ::Sleep(static_cast<DWORD>(Milliseconds<>(ns).count));
    }
}

namespace TM::HighPrecisionTimer{
    TM::Nanoseconds<> now() noexcept{
        static LARGE_INTEGER frequency;
        LARGE_INTEGER ticks;
        QueryPerformanceCounter(&ticks);
        QueryPerformanceFrequency(&frequency);
        return TM::Nanoseconds<>(ticks.QuadPart * 1000000000 / frequency.QuadPart);
    }
}

#endif