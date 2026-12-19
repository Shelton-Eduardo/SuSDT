#ifndef TS_IMPLEMENTATION_HPP
    #include "tm.hpp"
#endif

template <typename T, std::size_t ratio>
    requires std::is_arithmetic_v<T>
TM_PRIVATE_DETAILS::time_unit<T, ratio>::time_unit() : count(0) {}

template <typename T, std::size_t ratio>
    requires std::is_arithmetic_v<T>
TM_PRIVATE_DETAILS::time_unit<T, ratio>::time_unit(T c) noexcept : count(c) {}

template <typename T, std::size_t ratio>
    requires std::is_arithmetic_v<T>
TM_PRIVATE_DETAILS::time_unit<T, ratio>::time_unit(const time_unit& source) : count(source.count) {}

template <typename T, std::size_t ratio>
    requires std::is_arithmetic_v<T>
TM_PRIVATE_DETAILS::time_unit<T, ratio>::time_unit(time_unit&& source) noexcept : count(source.count) {
    source.count = 0;
}

template <typename T, std::size_t ratio>
    requires std::is_arithmetic_v<T>
TM_PRIVATE_DETAILS::time_unit<T, ratio>& TM_PRIVATE_DETAILS::time_unit<T, ratio>::operator=(const time_unit& source) {
    if (this == &source) return *this;
    count = source.count;
    return *this;
}

template <typename T, std::size_t ratio>
    requires std::is_arithmetic_v<T>
TM_PRIVATE_DETAILS::time_unit<T, ratio>& TM_PRIVATE_DETAILS::time_unit<T, ratio>::operator=(time_unit&& source) noexcept {
    if (this == &source) return *this;
    count = source.count;
    source.count = 0;
    return *this;
}

template <typename T, std::size_t ratio>
    requires std::is_arithmetic_v<T>
template <TM_PRIVATE_DETAILS::TIME_UNIT RR>
    requires (!std::same_as<std::remove_cvref_t<RR>, TM_PRIVATE_DETAILS::time_unit<T, ratio>>)
TM_PRIVATE_DETAILS::time_unit<T, ratio>::time_unit(const RR& source)
    : count(static_cast<T>((source.count * RR::R) / R)){
        if constexpr(std::is_floating_point_v<T> && !std::is_floating_point_v<decltype(source.count)>){
            count = static_cast<T>(source.count) * static_cast<T>(RR::R) / static_cast<T>(R);
        }
    }

template <typename T, std::size_t ratio>
    requires std::is_arithmetic_v<T>
template <TM_PRIVATE_DETAILS::TIME_UNIT RR>
    requires (!std::same_as<std::remove_cvref_t<RR>, TM_PRIVATE_DETAILS::time_unit<T, ratio>>)
TM_PRIVATE_DETAILS::time_unit<T, ratio>& TM_PRIVATE_DETAILS::time_unit<T, ratio>::operator=(const RR& source) {
     if constexpr(std::is_floating_point_v<T> && !std::is_floating_point_v<decltype(source.count)>){
        count = static_cast<T>(source.count) * static_cast<T>(RR::R) / static_cast<T>(R);
    } else count = static_cast<T>((source.count * RR::R) / R);
    return *this;
}

template <typename T, std::size_t ratio>
    requires std::is_arithmetic_v<T>
TM_PRIVATE_DETAILS::time_unit<T, ratio>& TM_PRIVATE_DETAILS::time_unit<T, ratio>::operator++() noexcept {
    ++count;
    return *this;
}

template <typename T, std::size_t ratio>
    requires std::is_arithmetic_v<T>
TM_PRIVATE_DETAILS::time_unit<T, ratio> TM_PRIVATE_DETAILS::time_unit<T, ratio>::operator++(int) noexcept {
    time_unit<T, ratio> temp = *this;
    ++count;
    return temp;
}

template <typename T, std::size_t ratio>
    requires std::is_arithmetic_v<T>
TM_PRIVATE_DETAILS::time_unit<T, ratio>& TM_PRIVATE_DETAILS::time_unit<T, ratio>::operator--() noexcept {
    --count;
    return *this;
}

template <typename T, std::size_t ratio>
    requires std::is_arithmetic_v<T>
TM_PRIVATE_DETAILS::time_unit<T, ratio> TM_PRIVATE_DETAILS::time_unit<T, ratio>::operator--(int) noexcept {
    time_unit<T, ratio> temp = *this;
    --count;
    return *temp;
}

namespace TM{
    template <>
    struct PERF<>{
        TM::Nanoseconds<> performance;
        explicit PERF(Nanoseconds<> per) noexcept : performance(per){}
    };
}