#if defined(__linux__)

#include "tm.hpp"
#include <time.h>

namespace TM {

namespace {
    [[nodiscard]] Nanoseconds<> read_posix_clock(clockid_t clk_id) noexcept {
        struct timespec ts;
        clock_gettime(clk_id, &ts);
        return Nanoseconds<>(static_cast<std::int64_t>(ts.tv_sec) * 1'000'000'000LL + ts.tv_nsec);
    }
}

// 1. High-resolution raw monotonic clock (unaffected by NTP frequency slew)
[[nodiscard]] Nanoseconds<> monotonic_now() noexcept {
    return read_posix_clock(CLOCK_MONOTONIC_RAW);
}

// 2. Thread CPU execution time (1ns resolution, excludes sleep/preemption)
[[nodiscard]] Nanoseconds<> thread_cpu_now() noexcept {
    return read_posix_clock(CLOCK_THREAD_CPUTIME_ID);
}

// 3. Process CPU execution time across all threads (1ns resolution)
[[nodiscard]] Nanoseconds<> process_cpu_now() noexcept {
    return read_posix_clock(CLOCK_PROCESS_CPUTIME_ID);
}

// 4. Fast coarse monotonic clock (~1-4ms resolution, ~3ns vDSO read)
[[nodiscard]] Nanoseconds<> fast_coarse_now() noexcept {
    return read_posix_clock(CLOCK_MONOTONIC_COARSE);
}

// 5. Wall-clock UTC time since Unix epoch (1970-01-01)
[[nodiscard]] Nanoseconds<> wall_now() noexcept {
    return read_posix_clock(CLOCK_REALTIME);
}

} // namespace TM

#endif // __linux__
