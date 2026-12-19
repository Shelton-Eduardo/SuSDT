SuSDT

System-level utilities for Steady & Deterministic Timing

SuSDT is a lightweight, zero-dependency, low-level C++20 library built from scratch for high-resolution monotonic timing, deterministic unit conversions, callable benchmarking, wall-clock calendar queries, thread sleep control, system uptime reporting, and CPU utilization profiling across Windows and Linux.

Designed without <chrono> abstraction bloat or exposed OS headers in user translation units, SuSDT unifies Windows and Linux under the TM:: namespace with predictable noexcept hot paths.

Versioning Scheme (proud.core_feature.shame_bugs)

SuSDT follows a custom three-part versioning convention:

proud (Major): Major architectural milestones (1 marks cross-platform Windows and Linux parity across timing, calendar, sleep, uptime, and profiling utilities).

core_feature (Minor): Completed timing subsystems and API capabilities.

shame_bugs (Patch): Known rough edges, bug fixes, and calibration polish items.

Current Release

v1.0.0 (Current): Full cross-platform parity under TM:: including strongly typed time_unit aliases (Nanoseconds through Decades), TM::HighPrecisionTimer (now(), perf_time()), TM::SystemTime::getcurrenttime(bool UTC), TM::sleep(), TM::uptime(), TM::system_profile(), and TM::Exceptions::SystemFailure.

Platform Architecture & OS Parity (v1.0.0)

OS headers (<windows.h> and POSIX/Linux headers) remain strictly isolated inside src/Windows.cpp and src/Linux.cpp.

Feature / Function

Windows (src/Windows.cpp)

Linux (src/Linux.cpp)

Notes

TM::HighPrecisionTimer::now()

QueryPerformanceCounter & QueryPerformanceFrequency

clock_gettime(CLOCK_MONOTONIC_RAW)

Strictly monotonic; nanosecond base resolution

TM::SystemTime::getcurrenttime(false)

GetLocalTime

localtime_r

Local wall-clock calendar breakdown

TM::SystemTime::getcurrenttime(true)

GetSystemTime

gmtime_r

UTC wall-clock calendar breakdown

TM::sleep(ns)

Win32 wait / sleep primitive

nanosleep

noexcept thread suspension

TM::uptime()

GetTickCount64

CLOCK_BOOTTIME / sysinfo

Elapsed time since OS boot

TM::system_profile()

GetSystemTimes

/proc/stat

Cumulative idle, kernel_mode, and user_mode time

Key Features

1. Strongly Typed Time Units (TM::)

All duration types are template aliases over TM_PRIVATE_DETAILS::time_unit<T, ratio> constrained by the C++20 TIME_UNIT concept (T defaults to std::uint64_t and must satisfy std::is_arithmetic_v<T>). The base resolution is 1 nanosecond = 1 tick.

Available units: Nanoseconds, Microseconds, Milliseconds, Seconds, Minutes, Hours, Days, Weeks, Months, Years, Decades.

Safe conversions: Coarser-to-finer conversions and conversions into floating-point types are implicit; narrowing conversions into coarser integer units are explicit.

Operators & streaming: Supports ++, --, cross-unit + and - (converting the right-hand operand to the left-hand unit), move semantics (resetting moved-from count to 0), and operator<<.

2. High-Precision Timing & Benchmarking (TM::HighPrecisionTimer)

now(): Returns TM::Nanoseconds<> and is strictly noexcept.

perf_time(function, args...): Invokes any callable, measures elapsed monotonic time, and returns TM::PERF<RETURN> (holding return_value and performance) or TM::PERF<> (holding only performance) for void callables. Conditionally noexcept based on the callable.

3. Wall-Clock Time, Sleep, Uptime & CPU Profiling

TM::SystemTime::getcurrenttime(bool UTC = false): Returns a DATETIME calendar breakdown (Year, Month, DayOfWeek, DayOfMonth, Hour, Minute, Second) with serialize() and operator<< formatting (YYYY-M-D - H:M:S). Throws TM::Exceptions::SystemFailure on OS failure.

TM::sleep(Nanoseconds<> ns): Suspends the calling thread (noexcept). Coarser units convert implicitly.

TM::uptime(): Returns elapsed time since system boot in TM::Nanoseconds<> (noexcept).

TM::system_profile(): Returns TM::PERF_ALL with idle, kernel_mode, and user_mode CPU times (noexcept).

4. Predictable Error Model

Hot-path timing, unit arithmetic, sleep, uptime, and CPU profiling functions are strictly noexcept.

Unrecoverable OS failures (such as wall-clock query errors) throw TM::Exceptions::SystemFailure (inheriting publicly from std::exception).

Build & Compilation

SuSDT has zero external dependencies and no user-overridable #define macros. It requires C++20 (for concepts, requires clauses, std::remove_cvref_t, and conditional explicit).

Project Layout

SuSDT/
├── include/
│   ├── tm.hpp          # Public header (TM:: namespace, units, timers, system structs)
│   └── tm.inl          # Inline template definitions & PERF<> specialization
├── src/
│   ├── General.cpp     # Cross-platform helpers & generic struct construction
│   ├── Windows.cpp     # Win32 timing, sleep, uptime & CPU profiling backend
│   └── Linux.cpp       # POSIX / Linux timing, sleep, uptime & CPU profiling backend
└── LICENSE

Building from Source

Linux (GCC / Clang):

g++ -std=c++20 -O2 -Iinclude src/General.cpp src/Linux.cpp main.cpp -o app

Windows (MinGW-w64 / Clang):

g++ -std=c++20 -O2 -Iinclude src/General.cpp src/Windows.cpp main.cpp -o app.exe

Windows (MSVC):

cl /std:c++20 /O2 /Iinclude src\General.cpp src\Windows.cpp main.cpp /Fe:app.exe

Quick Example

#include "tm.hpp"
#include <cstdint>
#include <iostream>

std::uint64_t sum_range(std::uint64_t n) noexcept {
    return (n * (n + 1)) / 2;
}

int main() {
    try {
        auto t0 = TM::HighPrecisionTimer::now();
        TM::sleep(TM::Milliseconds<>(50));
        auto t1 = TM::HighPrecisionTimer::now();

        TM::Nanoseconds<> elapsed_ns = t1 - t0;
        TM::Milliseconds<double> elapsed_ms = elapsed_ns;
        std::cout << "Slept: " << elapsed_ns << " ns (" << elapsed_ms << " ms)\n";

        auto result = TM::HighPrecisionTimer::perf_time(sum_range, 1'000'000ULL);
        std::cout << "sum_range = " << result.return_value
                  << " in " << result.performance << " ns\n";

        auto local_dt = TM::SystemTime::getcurrenttime(false);
        auto utc_dt   = TM::SystemTime::getcurrenttime(true);
        std::cout << "Local: " << local_dt << "\nUTC:   " << utc_dt << "\n";

        TM::Seconds<double> up_sec = TM::uptime();
        TM::PERF_ALL cpu = TM::system_profile();
        std::cout << "Uptime: " << up_sec << " s\n"
                  << "CPU (idle / kernel / user ns): "
                  << cpu.idle << " / " << cpu.kernel_mode << " / " << cpu.user_mode << "\n";
    } catch (const std::exception& ex) {
        std::cerr << "SuSDT Error: " << ex.what() << "\n";
        return 1;
    }
    return 0;
}

Author & Metadata

Library & Version: SuSDT v1.0.0

Author: Shelton Eduardo Pedro Mabelane

Standard: C++20 (zero external dependencies)
