#if !defined(TS_IMPLEMENTATION_HPP)
#define TS_IMPLEMENTATION_HPP

#include <type_traits>
#include <exception>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <ostream>
#include <utility>

namespace TM::Exceptions{
    class SystemFailure : std::exception{
        private:
            const char* msg;
        public:
            SystemFailure(const char* m = "Unknown System Failure") : msg(m){}
            const char* what() const noexcept override{
                return msg;
            }
    };
}

namespace TM_PRIVATE_DETAILS {
    template <typename T, std::size_t ratio>
        requires std::is_arithmetic_v<T>
    struct time_unit;

    template <typename>
    struct is_time_units { static constexpr bool VALUE = false; };

    template <typename T, std::size_t V>
    struct is_time_units<time_unit<T, V>> { static constexpr bool VALUE = true; };

    template <class U>
    concept TIME_UNIT = is_time_units<std::remove_cvref_t<U>>::VALUE;

    template <typename T, std::size_t ratio>
        requires std::is_arithmetic_v<T>
    struct time_unit {
        T count;
        static constexpr std::size_t R = ratio;
        // Constructors & Assignment
        time_unit();
        explicit time_unit(T c) noexcept;
        time_unit(const time_unit& source);
        time_unit(time_unit&& source) noexcept;
        time_unit& operator=(const time_unit& source);
        time_unit& operator=(time_unit&& source) noexcept;
        template <TIME_UNIT RR>
            requires (!std::same_as<std::remove_cvref_t<RR>, time_unit>)
            explicit (!(std::is_floating_point_v<T> || RR::R > R))
        time_unit(const RR& source);

        template <TIME_UNIT RR>
            requires (!std::same_as<std::remove_cvref_t<RR>, time_unit>)
            explicit (!(std::is_floating_point_v<T> || RR::R > R))
        time_unit& operator=(const RR& source);

        // Destructor
        ~time_unit() noexcept = default;

        // Member Operators
        time_unit& operator++() noexcept;
        time_unit operator++(int) noexcept;
        time_unit& operator--() noexcept;
        time_unit operator--(int) noexcept;

        // Hidden Friend Functions (defined inline)
        friend std::ostream& operator<<(std::ostream& printer, const time_unit& source) {
            return printer << source.count;
        }

        template <TIME_UNIT RR>
        friend time_unit operator+(const time_unit& lhs, const RR& rhs) {
            return time_unit(lhs.count + time_unit(rhs).count);
        }

        template <TIME_UNIT RR>
        friend time_unit operator-(const time_unit& lhs, const RR& rhs) {
            return time_unit(lhs.count - time_unit(rhs).count);
        }
    };
}

namespace TM{
// Base unit: 1 nanosecond = 1 tick
template <typename T = std::uint64_t>
using Nanoseconds = TM_PRIVATE_DETAILS::time_unit<T, 1ULL>;

template <typename T = std::uint64_t>
using Microseconds = TM_PRIVATE_DETAILS::time_unit<T, 1'000ULL>;

template <typename T = std::uint64_t>
using Milliseconds = TM_PRIVATE_DETAILS::time_unit<T, 1'000'000ULL>;

template <typename T = std::uint64_t>
using Seconds = TM_PRIVATE_DETAILS::time_unit<T, 1'000'000'000ULL>;

template <typename T = std::uint64_t>
using Minutes = TM_PRIVATE_DETAILS::time_unit<T, 60'000'000'000ULL>;

template <typename T = std::uint64_t>
using Hours = TM_PRIVATE_DETAILS::time_unit<T, 3'600'000'000'000ULL>;

template <typename T = std::uint64_t>
using Days = TM_PRIVATE_DETAILS::time_unit<T, 86'400'000'000'000ULL>;

template <typename T = std::uint64_t>
using Weeks = TM_PRIVATE_DETAILS::time_unit<T, 604'800'000'000'000ULL>;

template <typename T = std::uint64_t>
using Months = TM_PRIVATE_DETAILS::time_unit<T, 2'629'746'000'000'000ULL>;

template <typename T = std::uint64_t>
using Years = TM_PRIVATE_DETAILS::time_unit<T, 31'556'952'000'000'000ULL>;

template <typename T = std::uint64_t>
using Decades = TM_PRIVATE_DETAILS::time_unit<T, 315'569'520'000'000'000ULL>;
}

namespace TM_PRIVATE_DETAILS{
    struct DATETIME{
        unsigned short Year;
        unsigned short Month;
        unsigned short DayOfWeek;
        unsigned short DayOfMonth;
        unsigned short Hour;
        unsigned short Minute;
        unsigned short Second;

        constexpr DATETIME() noexcept;
        DATETIME(unsigned short y, unsigned short m, unsigned short dw, unsigned short dm,
            unsigned short th, unsigned short tm, unsigned short ts) noexcept;
        
        template <class T>
        T& serialize(T& printer) noexcept(noexcept(printer << Year << '-' << " - ")){
            printer << Year << '-' << Month << '-' << DayOfMonth 
             << " - " << Hour << ':' << Minute << ':' << Second;
            return printer;
        }

        friend std::ostream& operator<<(std::ostream& printer, const DATETIME& source){
            printer << source.Year << '-' << source.Month << '-' << source.DayOfMonth 
             << " - " << source.Hour << ':' << source.Minute << ':' << source.Second;
            return printer;
        }
    };
}

namespace TM{ // structs
    template <typename RETURN = void>
    struct PERF{
        RETURN return_value;
        TM::Nanoseconds<> performance;
        constexpr PERF(RETURN&& val, TM::Nanoseconds<> per) noexcept(std::is_nothrow_move_constructible_v<RETURN>) : 
            return_value(std::forward<RETURN>(val)), performance(per){}
    };

    struct PERF_ALL{
        TM::Nanoseconds<> idle,
                          kernel_mode,
                          user_mode;
        PERF_ALL() noexcept;
        PERF_ALL(std::uint64_t i, std::uint64_t k, std::uint64_t u) noexcept;
    };
}

namespace TM{ // functions
    void sleep(Nanoseconds<> ns) noexcept;
    TM::Nanoseconds<> uptime() noexcept;
    PERF_ALL system_profile() noexcept;
}

namespace TM::HighPrecisionTimer{
    TM::Nanoseconds<> now() noexcept;
    
    template <typename FUNC, typename... ARGS>
    [[nodiscard]] auto perf_time(FUNC function, ARGS&&... args) noexcept(noexcept(function(std::forward<ARGS>(args)...)));
}

namespace TM::SystemTime{
    TM_PRIVATE_DETAILS::DATETIME getcurrenttime(bool UTC = false);
}


#include "tm.inl"

#endif