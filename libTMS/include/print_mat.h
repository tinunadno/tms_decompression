#pragma once

#include <iostream>

#include "mat.h"

namespace tms::debug {


template<typename T, std::size_t Rows, std::size_t Cols>
void printMat(const internal::Mat<T, Rows, Cols>& mat) {
    for (std::size_t r = 0; r < Rows; ++r) {
        for (std::size_t c = 0; c < Cols; ++c) {
            std::cout << mat(r, c) << ", ";
        }
        std::cout << "\n";
    }
}

} // namespace tms::debug