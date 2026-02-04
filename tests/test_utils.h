#pragma once

#include "mat.h"

template<typename NumericT, std::size_t Rows, std::size_t Cols>
bool MatEq(
    const tms::internal::Mat<NumericT, Rows, Cols>& a,
    const tms::internal::Mat<NumericT, Rows, Cols>& b,
    NumericT epsilon)
{
    for (std::size_t r = 0; r < Rows; ++r)
        for (std::size_t c = 0; c < Cols; ++c)
            if (std::abs(a(r, c) - b(r, c)) > epsilon) return false;
    return true;
}
