#pragma once

#include <queue>

#include "tms.h"

namespace tms::decompress
{

template <std::size_t ElemSize>
struct BitBufferMatrixWrapper {
    internal::BitBuffer<ElemSize>& bitBuffer;
    std::size_t rows, cols;

    template<typename NumericT>
    [[nodiscard]] NumericT getElement(std::size_t r, std::size_t c) const
    {
#ifndef NDEBUG
        assert(r < rows);
        assert(c < cols);
#endif
        return bitBuffer.template get<NumericT>(cols * r + c);
    }
    template<
        typename NumericT,
        std::size_t MatRows,
        std::size_t MatCols
    >
    [[nodiscard]] internal::Mat<NumericT, MatRows, MatCols> getSubMat(std::size_t r, std::size_t c) const
    {
        internal::Mat<NumericT, MatRows, MatCols> result;
        for (std::size_t mr = 0; mr < MatRows; mr++)
            for (std::size_t mc = 0; mc < MatCols; mc++)
                result(mr, mc) = getElement<NumericT>(r - 1 + mr, c - 1 + mc);
        return result;
    }
};

inline internal::BitBuffer<10>
decompToSndStageFromBBMtxWr(const BitBufferMatrixWrapper<2>& bbmw, std::size_t row)
{
    internal::BitBuffer<10> ret(bbmw.cols - 2);
    for (std::size_t col = 1; col < bbmw.cols - 1; ++col)
    {
        const auto c = bbmw.getSubMat<std::uint8_t, 3, 3>(row, col);
        const auto c1 = fstStage(c);
        ret.set(col - 1, sndStage(c1));
    }
    return ret;
}


// for tests
inline std::vector<std::uint8_t>
decompressHoleImage(const std::vector<std::uint8_t>& data, std::size_t lineSize)
{
    constexpr int bitsPerCompressedLineElement = 2;
    constexpr int bitsPerByte = 8;
    std::size_t lineCount = data.size() * bitsPerByte / bitsPerCompressedLineElement / lineSize;
    std::size_t totalCompressedElements = lineCount * lineSize;
    std::size_t totalUncompressedElements = (lineCount - 4) * (lineSize - 4);
    std::vector<std::uint8_t> uncompressedBuffer;
    uncompressedBuffer.reserve(totalUncompressedElements);
    internal::BitBuffer<2> uncompressedBitBuffer(data, totalCompressedElements);
    BitBufferMatrixWrapper<2> bbmw{uncompressedBitBuffer, lineCount, lineSize};
    std::deque<internal::BitBuffer<10>> halfDecompLines;
    for (std::size_t row = 1; row < lineCount - 1;) {
        while (halfDecompLines.size() < 3) // excluding last one
            halfDecompLines.push_front(decompToSndStageFromBBMtxWr(bbmw, row++));
        const auto temp = decompressLine({
            halfDecompLines[0],
            halfDecompLines[1],
            halfDecompLines[2]
        });
        halfDecompLines.pop_back();
        std::copy(temp.begin(), temp.end(), std::back_inserter(uncompressedBuffer));
    }
    return uncompressedBuffer;
}


} // namespace tms::decompress