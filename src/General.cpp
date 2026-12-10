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
    return 0;
}