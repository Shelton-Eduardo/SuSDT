# SuSDT
**System-level utilities for Steady & Deterministic Timing**

SuSDT is a lightweight, zero-dependency, low-level C++ library built from scratch for high-resolution monotonic timing, performance measurement, and deterministic duration arithmetic. Designed without templates or `<chrono>` abstraction bloat, SuSDT gives developers direct access to user-space OS hardware counters (`QueryPerformanceCounter` on Windows, `clock_gettime` via vDSO on Linux) with nanosecond-scale precision and minimal call overhead across **Windows** and **Linux**.

---

## Versioning Scheme (`proud.core_feature.shame_bugs`)

SuSDT follows a custom three-part versioning convention:
* **`proud` (Major):** Major architectural milestones (`1` marks full cross-platform monotonic clock and duration parity between Windows and Linux).
* **`core_feature` (Minor):** Completed timing subsystems and API capabilities.
* **`shame_bugs` (Patch):** Known rough edges, bug fixes, and calibration polish items.

---

## Roadmap

* **v1.0.0 (Current):** Cross-platform monotonic steady clock (`tm::mono`), raw hardware tick capture (`tm::Tick`), deterministic duration types (`tm::Duration`), overflow-safe unit conversions (`ns`, `us`, `ms`, `sec`), and benchmark loop/scope helpers across Windows and Linux.
* **v2.0.0 (Planned):** System wall-clock time (`tm::wall`) via `GetSystemTimePreciseAsFileTime` / `CLOCK_REALTIME`, plus UTC/epoch timestamp formatting and calendar breakdown structs.
* **v3.0.0 (Planned):** Direct CPU cycle-level hardware counters (`tm::tsc`) using serialized `__rdtscp` (x86_64) and `cntvct_el0` (ARM64) instructions for sub-nanosecond micro-benchmarking.

---

## Platform Architecture & OS Parity (`v1.0.0`)

SuSDT unifies Windows and Linux under a single `tm::` interface backed by low-overhead user-space OS timing primitives:

| Feature | Windows (`src/Windows.cpp`) | Linux (`src/Linux.cpp`) | Notes |
| :--- | :--- | :--- | :--- |
| **Monotonic Clock Source** | `QueryPerformanceCounter` | `clock_gettime(CLOCK_MONOTONIC_RAW)` | Strictly monotonic; immune to NTP wall-clock jumps |
| **Execution Path** | User-mode `KUSER_SHARED_DATA` + CPU TSC | User-mode **vDSO** mapped page | Zero kernel context-switch overhead (~15–20 ns per call) |
| **Frequency Calibration** | `QueryPerformanceFrequency` (cached once) | Native nanosecond kernel scaling | Thread-safe lazy initialization on Windows; direct `timespec` on Linux |
| **Underlying Tick Unit** | Hardware QPC ticks (typically 100 ns / 10 MHz) | Direct nanoseconds (1 ns resolution) | Stored internally as raw 64-bit unsigned integers (`uint64_t`) |
| **Overflow-Safe Math** | Split whole-second + remainder conversion | Direct 64-bit nanosecond delta | Prevents 64-bit integer overflow on long-running timers |
| **Shared Core Utilities** | `src/General.cpp` | `src/General.cpp` | Cross-platform `Duration` arithmetic, comparisons, and unit conversions |

---

## Key Features

### 1. Zero-Overhead Monotonic Tick Capture (`tm::mono` & `tm::Tick`)
* **Fast Hot-Path Sampling:** Calling `tm::mono::now()` performs no division or floating-point math during measurement—it records raw 64-bit hardware ticks directly so benchmark boundaries introduce minimal distortion.
* **Strictly Monotonic Guarantees:** Uses hardware counters that never step backward during NTP syncs or system clock adjustments (`t2 >= t1` is guaranteed across cores).
* **Strong Value Types:** `tm::Tick` represents an opaque point in monotonic time; subtracting two `tm::Tick` instances (`end - start`) yields a `tm::Duration`.

### 2. Deterministic Duration Arithmetic (`tm::Duration`)
* **Deferred Unit Conversion:** Frequency scaling and division happen only when converting a `tm::Duration` into human-readable units (`as_ns()`, `as_us()`, `as_ms()`, `as_sec()`).
* **Overflow-Proof Scaling:** Splits elapsed ticks into whole seconds and remainder ticks prior to nanosecond multiplication (`* 1,000,000,000`), avoiding 64-bit intermediate overflow even on multi-hour measurements.
* **Full Arithmetic & Comparison Operators:** Supports `+`, `-`, `*`, `/`, `+=`, `-=`, and relational operators (`==`, `!=`, `<`, `<=`, `>`, `>=`) without template instantiation overhead.

### 3. Predictable Error & Exception Model
* **`noexcept` Hot-Path Sampling:** `tm::mono::now()`, tick subtraction, and all `tm::Duration` conversions are strictly `noexcept` and allocation-free.
* **Zero Runtime Dependencies:** Built directly on `<windows.h>` and `<time.h>` with no `<chrono>` or STL container overhead.

---

## Build & Compilation

SuSDT has **zero external dependencies** and no template instantiation overhead. It is tested with **C++20** and compatible with **C++17 and above**.

### Project Layout
```text
SuSDT/
├── include/
│   └── tm.hpp          # Public header (tm:: namespace, Tick, Duration, mono)
├── src/
│   ├── General.cpp     # Cross-platform Duration math & unit conversions
│   ├── Windows.cpp     # Win32 QueryPerformanceCounter / Frequency implementation
│   └── Linux.cpp       # POSIX clock_gettime(CLOCK_MONOTONIC_RAW) implementation
└── LICENSE
```

### Building from Source

**Linux (GCC / Clang):**
```bash
g++ -std=c++20 -O2 -Iinclude src/General.cpp src/Linux.cpp main.cpp -o app
```

**Windows (MinGW / Clang / MSVC):**
```bash
g++ -std=c++20 -O2 -Iinclude src/General.cpp src/Windows.cpp main.cpp -o app.exe
```
