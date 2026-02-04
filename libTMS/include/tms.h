#pragma once

#include <numeric>

#include "mat.h"
#include "bit_buffer.h"

namespace tms {

struct BasicImage {
    char* data;
    std::size_t w, h;
    const int pixelSize = 3;
    bool isOwner;
    BasicImage(BasicImage&& src) noexcept
        : data(src.data), w(src.w), h(src.h), isOwner(true)
    {
        src.data = nullptr;
        src.w = src.h = 0;
        src.isOwner = false;
    }
    BasicImage(const BasicImage& src)
        : data(static_cast<char*>(malloc(src.w * src.h))), w(src.w), h(src.h), isOwner(true)
    {
        memcpy(data, src.data, w * h * pixelSize);
    }
    BasicImage(char* data_, std::size_t w_, std::size_t h_)
        : data(data_), w(w_), h(h_), isOwner(false)
    { }
    BasicImage(const char* data_, std::size_t w_, std::size_t h_)
        : data(static_cast<char*>(malloc(w_ * h_))), w(w_), h(h_), isOwner(true)
    {
        memcpy(data, data_, w * h * pixelSize);
    }
    BasicImage(std::size_t w_, std::size_t h_)
        : data(static_cast<char*>(malloc(w_ * h_))), w(w_), h(h_), isOwner(true)
    { }
    ~BasicImage() {
        if (isOwner)
            free(data);
    }
};

} // namespace tms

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

inline internal::BitBuffer<10>
decompressToSndStage(const std::array<internal::BitBuffer<2>, 3>& threeLines)
{
    internal::BitBuffer<10> ret(threeLines[0].lineSize());
    for (std::size_t i = 0; i < threeLines[0].lineSize() - 2; ++i)
    {
        internal::Mat<std::uint8_t, 3, 3> c;
        for (std::size_t row = 0; row < 3; ++row) {
            for (std::size_t col = 0; col < 3; ++col) {
                c(row, col) = threeLines[row + i + 1].get<std::uint8_t>(col);
            }
        }
        auto c1 = fstStage(c);
        ret.set(i, sndStage(c1));
    }
    return ret;
}

inline std::vector<std::uint8_t>
decompressLine(const std::array<internal::BitBuffer<10>, 3>& linesAfterSndStage) {
    std::vector<std::uint8_t> ret;
    ret.resize(linesAfterSndStage[0].lineSize() - 2);
    for (std::size_t lineCol = 1; lineCol < linesAfterSndStage[0].lineSize() - 1; ++lineCol)
    {
        internal::Mat<std::uint16_t, 3, 3> c;
        for (std::size_t row = 0; row < 3; ++row) {
            for (std::size_t col = 0; col < 3; ++col) {
                c(row, col) = linesAfterSndStage[row].get<std::uint16_t>(col+ lineCol - 1);
            }
        }
        ret[lineCol - 1] = thdStage(c);
    }
    return ret;
}


} // namespace tms::decompress