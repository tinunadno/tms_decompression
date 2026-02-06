#pragma once

#include <cassert>

namespace tms::internal
{

struct OwningStorage {
    std::vector<std::uint8_t> data;

    OwningStorage(std::size_t bytes)
        : data(bytes) {}

    std::uint8_t* ptr() { return data.data(); }
    [[nodiscard]] const std::uint8_t* ptr() const { return data.data(); }
};

struct ViewStorage {
    const std::uint8_t* data;
    std::size_t size;

    ViewStorage(const std::uint8_t* p, std::size_t s)
        : data(p), size(s) {}

    [[nodiscard]] const std::uint8_t* ptr() const { return data; }
};


template<typename T>
struct is_owning_storage : std::false_type {};

template<>
struct is_owning_storage<OwningStorage> : std::true_type {};

template<typename T>
inline constexpr bool is_owning_storage_v = is_owning_storage<T>::value;

template <std::size_t ElemSize, typename Storage>
class BitBuffer {
public:

    BitBuffer(Storage storage, std::size_t elementCount)
        : _storage(std::move(storage))
        , _elementCount(elementCount)
    {}

    template<typename T>
    T get(std::size_t idx) const {
        assert(idx < _elementCount);
        constexpr std::size_t BITS = 8;

        std::size_t bit_offset = idx * ElemSize;
        std::size_t byte_idx   = bit_offset / BITS;
        std::size_t bit_idx    = bit_offset % BITS;

        std::uint64_t value = 0;
        std::size_t bits_read = 0;

        const std::uint8_t* data = _storage.ptr();

        while (bits_read < ElemSize) {
            std::uint8_t current = data[byte_idx];
            std::size_t take = std::min(ElemSize - bits_read, BITS - bit_idx);

            value |= ((current >> bit_idx) & ((1ULL << take) - 1)) << bits_read;

            bits_read += take;
            bit_idx = 0;
            ++byte_idx;
        }
        return static_cast<T>(value);
    }

    template<
        typename T,
        typename S = Storage,
        typename std::enable_if<is_owning_storage_v<S>, int>::type = 0
    >
    void set(std::size_t idx, T v) {
        assert(idx < _elementCount);

        constexpr std::size_t BITS = 8;
        auto value = static_cast<std::uint64_t>(v);

        std::size_t bit_offset = idx * ElemSize;
        std::size_t byte_idx   = bit_offset / BITS;
        std::size_t bit_idx    = bit_offset % BITS;

        std::uint8_t* data = _storage.ptr();
        std::size_t bits_written = 0;

        while (bits_written < ElemSize) {
            std::size_t put = std::min(ElemSize - bits_written, BITS - bit_idx);
            std::uint8_t mask = ((1u << put) - 1) << bit_idx;

            data[byte_idx] =
                (data[byte_idx] & ~mask) |
                (((value >> bits_written) << bit_idx) & mask);

            bits_written += put;
            bit_idx = 0;
            ++byte_idx;
        }
    }

    [[nodiscard]] std::size_t getElementCount() const { return _elementCount; }

private:
    Storage _storage;
    std::size_t _elementCount;
};


template<std::size_t ElemSize>
auto makeBitBufferOwner(std::size_t elements) {
    std::size_t bytes = (elements * ElemSize + 7) / 8;
    return BitBuffer<ElemSize, OwningStorage>(
        OwningStorage(bytes),
        elements
    );
}

template<std::size_t ElemSize>
auto makeBitBufferView(const std::uint8_t* data, std::size_t elements) {
    return BitBuffer<ElemSize, ViewStorage>(
        ViewStorage(data, (elements * ElemSize + 7) / 8),
        elements
    );
}

} // namespace tms::internal