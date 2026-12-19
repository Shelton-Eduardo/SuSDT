# SuSDT

**System-level utilities for Steady & Deterministic Timing**

SuSDT is a lightweight, zero-dependency, low-level C++20 library built from scratch for monotonic high-precision timing, typed duration arithmetic, callable benchmarking, wall-clock calendar queries, sleep control, uptime tracking, and system CPU profiling across Windows and Linux.

All platform headers (`<windows.h>`, POSIX/Linux headers) are isolated inside the platform source files, keeping `include/tm.hpp` clean and portable.

---

## Versioning Scheme (`proud.core_feature.shame_bugs`)

SuSDT follows a custom three-part versioning convention:

- **`proud` (Major):** Major architectural milestones (`1` marks cross-platform parity between Windows and Linux).
- **`core_feature` (Minor):** Completed timing subsystems and public API additions.
- **`shame_bugs` (Patch):** Known rough edges, bug fixes, and polish updates.

**Current Release:** `v1.0.0`

---

## Key Features

- **Zero External Dependencies:** Requires only standard C++20 headers in the public interface and native OS APIs in the platform backends.
- **No User-Overridable Macros:** Works out of the box with no compile-time `#define` configuration flags required.
- **Strongly Typed Time Units (`TM::Nanoseconds` – `TM::Decades`):** Concept-constrained (`TIME_UNIT`) duration templates built on a 1-nanosecond base tick (`std::uint64_t` by default, or any arithmetic type `T`).
- **Safe Conversion Rules:** Converting to a floating-point unit or from a coarser unit to a finer unit is implicit; narrowing integer conversions (finer or equal unit to an integer target) require explicit conversion.
- **High-Precision Timing & Benchmarking (`TM::HighPrecisionTimer`):** Monotonic `now()` sampling and a variadic `perf_time()` wrapper returning elapsed duration alongside callable return values (`TM::PERF<RETURN>` / `TM::PERF<>` for `void`).
- **Wall-Clock & System Utilities (`TM::SystemTime` & `TM::`):** UTC or local calendar time (`getcurrenttime`), nanosecond sleep (`sleep`), system uptime (`uptime`), and idle/kernel/user CPU time profiling (`system_profile`).
- **Minimal Exception Surface (`TM::Exceptions::SystemFailure`):** Hot-path timing (`now()`), `sleep()`, `uptime()`, and `system_profile()` are `noexcept`. System errors inherit publicly from `std::exception`.

---

## Platform Architecture & OS Parity (`v1.0.0`)

| Feature | Windows (`src/Windows.cpp`) | Linux (`src/Linux.cpp`) | Notes |
| --- | --- | --- | --- |
| `TM::HighPrecisionTimer::now()` | `QueryPerformanceCounter` / `QueryPerformanceFrequency` | `clock_gettime(CLOCK_MONOTONIC_RAW)` | Strictly monotonic; immune to wall-clock adjustments (`noexcept`) |
| `TM::SystemTime::getcurrenttime(false)` | `GetLocalTime` | `localtime_r` | Returns local calendar date & time (`DATETIME`) |
| `TM::SystemTime::getcurrenttime(true)` | `GetSystemTime` | `gmtime_r` | Returns UTC calendar date & time (`DATETIME`) |
| `TM::uptime()` | OS uptime API (e.g. `GetTickCount64`) | OS boot/monotonic clock | Returns `TM::Nanoseconds<>` (`noexcept`) |
| `TM::system_profile()` | OS CPU times API (e.g. `GetSystemTimes`) | `/proc/stat` | Returns `TM::PERF_ALL` (`idle`, `kernel_mode`, `user_mode`) |
| `TM::sleep(ns)` | Win32 sleep primitive | POSIX sleep primitive | Suspends calling thread (`noexcept`) |
| Shared Core Utilities | `src/General.cpp` | `src/General.cpp` | Shared generic helpers and struct construction |

---

## API Overview

### 1. Time Unit Aliases (`namespace TM`)

All aliases wrap the internal `time_unit<T, ratio>` template, where `T` satisfies `std::is_arithmetic_v<T>` (defaults to `std::uint64_t`) and `ratio` is expressed relative to 1 nanosecond:

| Alias | Ratio (in ns) | Notes |
| --- | ---: | --- |
| `TM::Nanoseconds<T>` | `1` | Base tick unit |
| `TM::Microseconds<T>` | `1'000` | $10^3$ ns |
| `TM::Milliseconds<T>` | `1'000'000` | $10^6$ ns |
| `TM::Seconds<T>` | `1'000'000'000` | $10^9$ ns |
| `TM::Minutes<T>` | `60'000'000'000` | 60 seconds |
| `TM::Hours<T>` | `3'600'000'000'000` | 60 minutes |
| `TM::Days<T>` | `86'400'000'000'000` | 24 hours |
| `TM::Weeks<T>` | `604'800'000'000'000` | 7 days |
| `TM::Months<T>` | `2'629'746'000'000'000` | Mean Gregorian month (30.436875 days) |
| `TM::Years<T>` | `31'556'952'000'000'000` | Mean Gregorian year (365.2425 days) |
| `TM::Decades<T>` | `315'569'520'000'000'000` | 10 mean Gregorian years |

**Supported `time_unit` operations:**
- Public member `count` (of type `T`) and static constant `R` (`std::size_t` ratio).
- Default constructor (`count = 0`), `explicit time_unit(T c) noexcept`, copy/move constructors and assignment (move resets source `count` to `0`).
- Cross-unit converting constructors and assignment operators (`explicit` unless `std::is_floating_point_v<T>` or `source::R > target::R`).
- Pre/post increment and decrement (`++`, `--`).
- Cross-unit binary `+` and `-` (converts the right-hand operand into the left-hand unit and returns the left-hand type).
- Stream output `operator<<` (prints `count` directly, with no unit suffix).

> **Conversion Note:** Integer-to-integer conversions compute `(source.count * RR::R) / R`. When converting very large integer counts between units with large ratios (such as `Years` or `Decades`), consider using a floating-point unit type (e.g., `TM::Seconds<double>`) to avoid intermediate integer overflow.

### 2. Data Structures (`namespace TM` & `DATETIME`)

- **`TM::PERF<RETURN = void>`**
  - Non-`void` specialization: holds `RETURN return_value` and `TM::Nanoseconds<> performance`.
  - `void` specialization (`TM::PERF<>`): holds `TM::Nanoseconds<> performance`.
- **`TM::PERF_ALL`**
  - Holds `TM::Nanoseconds<> idle`, `kernel_mode`, and `user_mode`.
- **`DATETIME`** (returned by `TM::SystemTime::getcurrenttime`)
  - `unsigned short` fields: `Year`, `Month`, `DayOfWeek`, `DayOfMonth`, `Hour`, `Minute`, `Second`.
  - Supports `serialize(T& printer)` and `operator<<`, formatted as `Year-Month-DayOfMonth - Hour:Minute:Second`.

### 3. Functions

```cpp
// namespace TM
void sleep(Nanoseconds<> ns) noexcept;
TM::Nanoseconds<> uptime() noexcept;
PERF_ALL system_profile() noexcept;

// namespace TM::HighPrecisionTimer
TM::Nanoseconds<> now() noexcept;

template <typename FUNC, typename... ARGS>
[[nodiscard]] auto perf_time(FUNC function, ARGS&&... args)
    noexcept(noexcept(function(std::forward<ARGS>(args)...)));

// namespace TM::SystemTime
DATETIME getcurrenttime(bool UTC = false);
```

### 4. Exceptions (`namespace TM::Exceptions`)

- **`SystemFailure`** — inherits publicly from `std::exception`, overrides `what() const noexcept`, and defaults to `"Unknown System Failure"`.

---

## Project Layout

```text
SuSDT/
├── include/
│   ├── tm.hpp          # Public header (TM:: namespaces, units, structs, API declarations)
│   └── tm.inl          # Inline template implementations & PERF<> specialization
├── src/
│   ├── General.cpp     # Shared cross-platform implementation
│   ├── Windows.cpp     # Windows backend
│   └── Linux.cpp       # Linux backend
├── LICENSE
└── README.md
```

---

## Build & Compilation

SuSDT requires **C++20** or newer (due to concepts, `requires` clauses, `std::remove_cvref_t`, and conditional `explicit`). Compile `src/General.cpp` together with your target OS source file:

**Linux (GCC / Clang):**
```bash
g++ -std=c++20 -O2 -Iinclude src/General.cpp src/Linux.cpp main.cpp -o app
```

**Windows (MinGW / Clang):**
```bash
g++ -std=c++20 -O2 -Iinclude src/General.cpp src/Windows.cpp main.cpp -o app.exe
```

**Windows (MSVC):**
```bat
cl /std:c++20 /O2 /Iinclude src\General.cpp src\Windows.cpp main.cpp /Fe:app.exe
```

---

## Quick Example

```cpp
#include <cstdint>
#include <iostream>
#include "tm.hpp"

std::uint64_t compute_sum(std::uint64_t n) {
    std::uint64_t total = 0;
    for (std::uint64_t i = 0; i < n; ++i) {
        total += i;
    }
    return total;
}

int main() {
    try {
        // 1. High-precision monotonic delta
        auto start = TM::HighPrecisionTimer::now();
        TM::sleep(TM::Milliseconds<>(50)); // Implicit: coarser -> finer
        auto end = TM::HighPrecisionTimer::now();

        TM::Nanoseconds<> elapsed_ns = end - start;
        TM::Milliseconds<double> elapsed_ms = elapsed_ns; // Implicit: floating-point target
        TM::Seconds<> elapsed_sec(elapsed_ns);            // Explicit: narrowing integer target

        std::cout << "Sleep duration: " << elapsed_ns << " ns ("
                  << elapsed_ms << " ms, " << elapsed_sec << " s)\n";

        // 2. Benchmark a callable and capture its return value
        auto result = TM::HighPrecisionTimer::perf_time(compute_sum, 1'000'000ULL);
        std::cout << "Sum: " << result.return_value
                  << " | Elapsed: " << result.performance << " ns\n";

        // 3. Wall-clock time (local vs. UTC)
        auto local_now = TM::SystemTime::getcurrenttime(false);
        auto utc_now   = TM::SystemTime::getcurrenttime(true);
        std::cout << "Local: " << local_now << "\n";
        std::cout << "UTC:   " << utc_now   << "\n";

        // 4. Uptime & system CPU profile
        TM::Seconds<double> up_sec = TM::uptime();
        TM::PERF_ALL cpu = TM::system_profile();
        std::cout << "Uptime: " << up_sec << " s\n"
                  << "CPU (ns) — idle: " << cpu.idle
                  << ", kernel: " << cpu.kernel_mode
                  << ", user: " << cpu.user_mode << "\n";
    } catch (const std::exception& ex) {
        std::cerr << "SuSDT Error: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}
```

---

## Author

**Shelton Eduardo Pedro Mabelane**
