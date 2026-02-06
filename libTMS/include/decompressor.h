#pragma once

#include <queue>

#include "tms.h"
#include "bit_buffer.h"

namespace tms::decompress
{

template <typename BitBufferT>
struct BitBufferMatrixWrapper {
    BitBufferT& bitBuffer;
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

template<typename BitBufferT>
internal::BitBuffer<10, internal::OwningStorage>
decompToSndStageFromBBMtxWr(const BitBufferMatrixWrapper<BitBufferT>& bbmw, std::size_t row)
{
    internal::BitBuffer<10, internal::OwningStorage> ret = internal::makeBitBufferOwner<10>(bbmw.cols - 2);
    for (std::size_t col = 1; col < bbmw.cols - 1; ++col)
    {
        const internal::Mat<std::uint8_t, 3, 3> c = bbmw.template getSubMat<std::uint8_t, 3, 3>(row, col);
        const internal::Mat<std::int16_t, 3, 3> c1 = fstStage(c);
        std::int16_t uncompressedValue = sndStage(c1);
        ret.set<std::int16_t>(col - 1, uncompressedValue);
    }
    return ret;
}

template<typename OwningT>
std::vector<std::uint8_t>
decompressLine(const std::array<internal::BitBuffer<10, OwningT>, 3>& linesAfterSndStage) {
    std::vector<std::uint8_t> ret;
    ret.resize(linesAfterSndStage[0].getElementCount() - 2);
    for (std::size_t lineCol = 1; lineCol < linesAfterSndStage[0].getElementCount() - 1; ++lineCol)
    {
        internal::Mat<std::uint16_t, 3, 3> c;
        for (std::size_t row = 0; row < 3; ++row) {
            for (std::size_t col = 0; col < 3; ++col) {
                c(row, col) = linesAfterSndStage[row].template get<std::uint16_t>(col+ lineCol - 1);
            }
        }
        ret[lineCol - 1] = thdStage(c);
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

    auto uncompressedBitBuffer = internal::makeBitBufferView<2>(data.data(), totalCompressedElements);
    BitBufferMatrixWrapper<internal::BitBuffer<2, internal::ViewStorage>> bbmw
        {uncompressedBitBuffer, lineCount, lineSize};

    std::deque<internal::BitBuffer<10, internal::OwningStorage>> halfDecompLines;

    for (std::size_t row = 1; row < lineCount - 1;) {
        while (halfDecompLines.size() < 3) // excluding last one
            halfDecompLines.push_front(decompToSndStageFromBBMtxWr(bbmw, row++));
        const auto temp = decompressLine<internal::OwningStorage>({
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