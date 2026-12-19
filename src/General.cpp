#include "tm.hpp"

constexpr TM_PRIVATE_DETAILS::DATETIME::DATETIME() noexcept{}

TM_PRIVATE_DETAILS::DATETIME::DATETIME(unsigned short y, unsigned short m, unsigned short dw, unsigned short dm,
            unsigned short th, unsigned short tm, unsigned short ts) noexcept :
              Year(y), Month(m), DayOfWeek(dw), DayOfMonth(dm), Hour(th), Minute(tm), Second(ts){}

namespace TM::HighPrecisionTimer{
    template <typename FUNC, typename... ARGS>
    auto perf_time(FUNC function, ARGS&&... args) noexcept(noexcept(function(std::forward<ARGS>(args)...))) {
        using RETURNTYPE = decltype(function(std::forward<ARGS>(args)...));
        if constexpr (std::is_void_v<RETURNTYPE>) {
            TM::Nanoseconds<> start = now();
            function(std::forward<ARGS>(args)...);
            TM::Nanoseconds<> elapsed = now() - start;
            return TM::PERF<void>(elapsed);
        } else {
            TM::Nanoseconds<> start = now();
            RETURNTYPE ret = function(std::forward<ARGS>(args)...);
            TM::Nanoseconds<> elapsed = now() - start;
            return TM::PERF<RETURNTYPE>(std::move(ret), elapsed);
        }
    }
}

#include <iostream>
int main(){
    TM::Minutes<double> t{TM::uptime()};
    std::cout << t << std::endl;
    auto b = TM::system_profile();
    std::cout << "Kernel: " << TM::Minutes<double>(b.kernel_mode) << '\n' << "Idle: " <<
    TM::Minutes<double>(b.idle) << '\n' << "User: " << TM::Minutes<double>(b.user_mode);
    return 0;
}