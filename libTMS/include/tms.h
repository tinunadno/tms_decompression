#pragma once

#include <numeric>

#include "mat.h"

namespace tms::decompress {

inline internal::Mat<std::int16_t, 3, 3> fstStage(const internal::Mat<std::uint8_t, 3, 3>& c)
{
    constexpr int16_t tc = 85;
    constexpr internal::Mat<int16_t, 3, 3> fad{-24, 32, -8, 16, 0, -16, 8, -32, 24};

    return (c * tc) - fad;
}

inline std::int16_t sndStage(const internal::Mat<std::int16_t, 3, 3>& v)
{
    return static_cast<std::int16_t>(std::accumulate(std::begin(v), std::end(v), 0))
            / static_cast<std::int16_t>(9);
}

inline std::uint8_t thdStage(const internal::Mat<std::int16_t, 3, 3>& v)
{
    constexpr internal::Mat<std::int16_t, 3, 3> A{-9, -17, -9, -17, 359, -17, -9, -17, -9};
    auto product = v * A;
    return (std::accumulate(std::begin(product), std::end(product),
        static_cast<std::int16_t>(0))) & static_cast<std::int8_t>(0xFF);
}


} // namespace tms::decompress