#include "tm.hpp"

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
    auto start = TM::HighPrecisionTimer::now();
    std::cout << "Hello Word" << std::endl;
    auto query = TM::HighPrecisionTimer::perf_time([](){TM::sleep(TM::Seconds(5));});
    TM::sleep(TM::Seconds(2));
    std::cout << "Bie Word" << std::endl;
    auto elapsed = TM::HighPrecisionTimer::now() - start;
    std::cout << "STATS:" << std::endl << "REAL_ELAPSED (s): " << TM::Seconds(elapsed) <<
    std::endl << "PERFM(s): " << TM::Seconds(query.perfomance);
    return 0;
}