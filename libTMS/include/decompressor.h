#pragma once

#include <queue>

#include "tms.h"

namespace tms::decompress
{

class Decompressor {
public:
    Decompressor() = default;

    void addCompressedLine(const internal::BitBuffer<2>& cl) {
        _compressedQueue.push_front(cl);
        while (_compressedQueue.size() > 3) {
            std::array<internal::BitBuffer<2>, 3> threeLines;
            for (int i = 0; i < 3; i++) {
                threeLines[i] = _compressedQueue[i];
            }
            _compressedQueue.pop_back();
            _uncompressedQueue.push_front(decompressToSndStage(threeLines));
        }
    }

    std::vector<std::uint8_t> decompressNextLine() {
        if (_uncompressedQueue.size() < 3) throw std::exception();
        std::array<internal::BitBuffer<10>, 3> threeLines;
        for (int i = 0; i < 3; i++) {
            threeLines[i] = _uncompressedQueue[i];
        }
        _uncompressedQueue.pop_back();
        return decompressLine(threeLines);
    }

private:
    std::deque<internal::BitBuffer<2>> _compressedQueue;
    std::deque<internal::BitBuffer<10>> _uncompressedQueue;
};

inline std::vector<std::vector<std::uint8_t>>
decompressHoleImage(const std::vector<std::uint8_t>& data, std::size_t lineSize)
{
    Decompressor decompressor;
    const auto compressedLines = internal::BitBuffer<2>::fromArray(data, lineSize);
    for (std::size_t i = 0; i < 5; i++) {
        decompressor.addCompressedLine(compressedLines[i]);
    }
    std::vector<std::vector<std::uint8_t>> ret;
    for (std::size_t i = 5; i < compressedLines.size(); i++) {
        ret.push_back(decompressor.decompressNextLine());
        decompressor.addCompressedLine(compressedLines[i]);
    }
    return ret;
}


} // namespace tms::decompress