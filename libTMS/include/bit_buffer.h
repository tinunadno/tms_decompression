#pragma once

#include <cassert>

namespace tms::internal
{

template <
    std::size_t ElemSize,
    typename Container = std::vector<std::uint8_t>
>
class BitBuffer {
public:
    BitBuffer() = default;

    BitBuffer(const Container& data, std::size_t size)
        : _data(data)
        , _elementCount(size)
    { }

    BitBuffer(Container&& data, std::size_t size)
        : _data(std::move(data))
        , _elementCount(size)
    { }

    BitBuffer(const std::uint8_t* data, std::size_t size)
        : _data(data, data + (size * ElemSize / 8 + 1))
        , _elementCount(size)
    { }

    explicit BitBuffer(std::size_t size)
        : _data(size * ElemSize / 8 + 1)
        , _elementCount(size)
    { }

    template<typename T>
    explicit BitBuffer(const std::vector<T>& src, std::size_t size)
        : _data(size * ElemSize / 8 + 1)
        , _elementCount(size)
    {
        for (std::size_t i = 0; i < size; ++i)
            set(i, src[i]);
    }

    template<
    typename... Args,
    typename = std::enable_if_t<
        (std::is_integral_v<Args> && ...)
        >
    >
    explicit BitBuffer(Args&&... args)
        : _data(sizeof...(Args) * ElemSize / 8 + 1)
        , _elementCount(sizeof...(Args))
    {
        std::size_t i = 0;
        (set(i++, args), ...);
    }


    template<typename NumericT>
    NumericT get(std::size_t idx) const
    {
#ifndef NDEBUG
        assert(idx < _elementCount);
#endif
        constexpr std::size_t BITS = 8;

        std::size_t bit_offset = idx * ElemSize;
        std::size_t byte_idx   = bit_offset / BITS;
        std::size_t bit_idx    = bit_offset % BITS;

        std::uint64_t value = 0;
        std::size_t bits_read = 0;

        while (bits_read < ElemSize)
        {
            std::uint8_t current = _data[byte_idx];
            std::size_t available = BITS - bit_idx;
            std::size_t take = std::min(ElemSize - bits_read, available);

            std::uint64_t mask = ((1ULL << take) - 1);
            value |= ((current >> bit_idx) & mask) << bits_read;

            bits_read += take;
            bit_idx = 0;
            ++byte_idx;
        }

        return static_cast<NumericT>(value);
    }

    template<typename NumericT>
    void set(std::size_t idx, NumericT v)
    {
#ifndef NDEBUG
        assert(idx < _elementCount);
#endif
        constexpr std::size_t BITS = 8;

        auto value = static_cast<std::uint64_t>(v);
        std::size_t bit_offset = idx * ElemSize;
        std::size_t byte_idx   = bit_offset / BITS;
        std::size_t bit_idx    = bit_offset % BITS;

        std::size_t bits_written = 0;

        while (bits_written < ElemSize)
        {
            std::size_t available = BITS - bit_idx;
            std::size_t put = std::min(ElemSize - bits_written, available);

            std::uint8_t mask = ((1u << put) - 1) << bit_idx;
            _data[byte_idx] &= ~mask;
            _data[byte_idx] |= ((value >> bits_written) << bit_idx) & mask;

            bits_written += put;
            bit_idx = 0;
            ++byte_idx;
        }
    }

    [[nodiscard]] std::size_t lineSize() const { return _elementCount; }

    template<typename NumericT, typename OtherContainer>
    static BitBuffer fromNonPackedArray(const OtherContainer& data) {
        BitBuffer result(data.size());
        for (std::size_t i = 0; i < data.size(); ++i)
            result.set<NumericT>(i, data[i]);
        return result;
    }

    /// \warning lines must be aligned!!
    [[deprecated]] static std::vector<BitBuffer> fromArray(const std::vector<std::uint8_t>& data, std::size_t lineSize)
    {
        std::vector<BitBuffer> result;
        std::size_t totalLines = data.size() * 8 / ElemSize / lineSize;
        result.resize(totalLines);
        for (std::size_t i = 0; i < totalLines; ++i) {
            result[i] = BitBuffer(data.data() + i * lineSize, lineSize);
        }
        return result;
    }

private:

    Container _data;
    std::size_t _elementCount;
};

} // namespace tms::internal