#pragma once
#include "fwt_xor.hpp"
namespace poly998
{
inline vector<int> or_convolution(vector<int> a, vector<int> b)
{
    return bit_convolution(move(a), move(b), BitOp::Or);
}
} // namespace poly998
