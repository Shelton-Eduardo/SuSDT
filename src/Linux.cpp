#if defined(__linux__)
    #include "tm.hpp"

#include <time.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <fstream>
#include <sstream>
#include <string>
#include <cstdint>

static const long clk_tck = []() noexcept {
    long t = ::sysconf(_SC_CLK_TCK);
    return (t > 0) ? t : 100;
}();

auto ticks_to_ns = [](std::uint64_t ticks) noexcept -> std::uint64_t {
    std::uint64_t whole     = (ticks / clk_tck) * 1000000000ULL;
    std::uint64_t remainder = (ticks % clk_tck) * 1000000000ULL / clk_tck;
    return whole + remainder;
};

namespace TM { // Structs
    PERF_ALL::PERF_ALL(std::uint64_t i, std::uint64_t k, std::uint64_t u) noexcept :
        idle(ticks_to_ns(i)), kernel_mode(ticks_to_ns(k)), user_mode(ticks_to_ns(u)) {}

    PERF_ALL::PERF_ALL() noexcept : idle(0), kernel_mode(0), user_mode(0) {}
}

namespace TM {
    void sleep(Nanoseconds<> ns) noexcept {
        if (ns.count <= 0) return;

        struct timespec req{};
        req.tv_sec  = static_cast<time_t>(ns.count / 1000000000LL);
        req.tv_nsec = static_cast<long>(ns.count % 1000000000LL);

        while (::nanosleep(&req, &req) == -1 && errno == EINTR) {
            // Resume sleeping if interrupted by a signal
        }
    }

    Nanoseconds<> uptime() noexcept {
        struct timespec ts{};
        if (::clock_gettime(CLOCK_BOOTTIME, &ts) == 0) {
            return Nanoseconds<>(
                static_cast<std::int64_t>(ts.tv_sec) * 1000000000LL + ts.tv_nsec
            );
        }
        return Nanoseconds<>(0);
    }

    PERF_ALL system_profile() noexcept {
        std::ifstream proc_stat("/proc/stat");
        if (!proc_stat.is_open()) return PERF_ALL{};

        std::string cpu_label;
        std::uint64_t user = 0, nice = 0, system = 0, idle = 0;
        std::uint64_t iowait = 0, irq = 0, softirq = 0, steal = 0;

        if (proc_stat >> cpu_label >> user >> nice >> system >> idle >> iowait >> irq >> softirq >> steal) {
            if (cpu_label == "cpu") {
                // Match Windows GetSystemTimes semantics:
                // user_mode   = user + nice
                // kernel_mode = system + irq + softirq
                // idle        = idle + iowait
                std::uint64_t total_user   = user + nice;
                std::uint64_t total_kernel = system + irq + softirq;
                std::uint64_t total_idle   = idle + iowait;
                return PERF_ALL(total_idle, total_kernel, total_user);
            }
        }
        return PERF_ALL{};
    }
}

namespace TM::HighPrecisionTimer {
    TM::Nanoseconds<> now() noexcept {
        struct timespec ts{};
        ::clock_gettime(CLOCK_MONOTONIC_RAW, &ts);
        return TM::Nanoseconds<>(
            static_cast<std::int64_t>(ts.tv_sec) * 1000000000LL + ts.tv_nsec
        );
    }
}

TM_PRIVATE_DETAILS::DATETIME TM::SystemTime::getcurrenttime(bool UTC) {
    struct timespec ts{};
    ::clock_gettime(CLOCK_REALTIME, &ts);

    struct tm tm_data{};
    if (!UTC) ::localtime_r(&ts.tv_sec, &tm_data);
    else      ::gmtime_r(&ts.tv_sec, &tm_data);

    return TM_PRIVATE_DETAILS::DATETIME(
        tm_data.tm_year + 1900, // tm_year is years since 1900
        tm_data.tm_mon + 1,     
        tm_data.tm_wday,        
        tm_data.tm_mday,        
        tm_data.tm_hour,        
        tm_data.tm_min,         
        tm_data.tm_sec          
    );
}
#endif
