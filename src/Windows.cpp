#if defined(_WIN32)
    #include "tm.hpp"

#ifndef WIN32_LEAN_AND_MEAN
    #define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
    #define NOMINMAX
#endif
#include <windows.h>

static const LARGE_INTEGER frequency = [](){
            LARGE_INTEGER f;
            QueryPerformanceFrequency(&f);
            return f;}();

auto measure_lambda = [](std::uint64_t ticks){
    std::uint64_t whole     = (ticks / frequency.QuadPart) * 1000000000LL;
    std::uint64_t remainder = (ticks % frequency.QuadPart) * 1000000000LL / frequency.QuadPart;
    return whole+remainder; 
};

auto to_ticks = [](const FILETIME& ft) noexcept -> uint64_t {
            return (static_cast<uint64_t>(ft.dwHighDateTime) << 32) | ft.dwLowDateTime;
        };

namespace TM{ // Structs
    PERF_ALL::PERF_ALL(std::uint64_t i, std::uint64_t k, std::uint64_t u) noexcept : 
        idle(measure_lambda(i)), kernel_mode(measure_lambda(k)), user_mode(measure_lambda(u)){}
    
    PERF_ALL::PERF_ALL() noexcept : idle(0), kernel_mode(0), user_mode(0){}
}

namespace TM{
    void sleep(Nanoseconds<> ns) noexcept{
        if(ns.count <= 0) return ;
        ::Sleep(static_cast<DWORD>(Milliseconds<>(ns).count));
    }

    Nanoseconds<> uptime() noexcept{
        return Milliseconds<>(GetTickCount64());
    }

    PERF_ALL system_profile() noexcept{
        FILETIME idle{}, kernel{}, user{};
        
        if(GetSystemTimes(
            &idle,
            &kernel,
            &user
            ) != 0
        ) return PERF_ALL(to_ticks(idle), to_ticks(kernel), to_ticks(user));
        return PERF_ALL{};
    }
}

namespace TM::HighPrecisionTimer{
    TM::Nanoseconds<> now() noexcept{
        LARGE_INTEGER ticks;
        QueryPerformanceCounter(&ticks);
        const LONGLONG whole = (ticks.QuadPart / frequency.QuadPart) * 1000000000LL;
        const LONGLONG part  = (ticks.QuadPart % frequency.QuadPart) * 1000000000LL / frequency.QuadPart;
        return TM::Nanoseconds<>(whole + part);
    }
}

TM_PRIVATE_DETAILS::DATETIME TM::SystemTime::getcurrenttime(bool UTC){
    SYSTEMTIME win_data;
    if(!UTC) ::GetLocalTime(&win_data);
    else    ::GetSystemTime(&win_data);
    return TM_PRIVATE_DETAILS::DATETIME(
        win_data.wYear, win_data.wMonth, win_data.wDayOfWeek, win_data.wDay,
        win_data.wHour, win_data.wMinute, win_data.wSecond
    );
}
#endif

