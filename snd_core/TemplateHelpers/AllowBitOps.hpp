#pragma once

enum class enum1 : unsigned char { allow_bitops };
enum class enum2 : unsigned char {};

template <typename T>
auto operator|(T, T) -> decltype(T::allow_bitops) {
    return {/*your generic implementation*/};
}
template <typename T>
auto operator&(T, T) -> decltype(T::allow_bitops) {
    return {/*your generic implementation*/};
}
