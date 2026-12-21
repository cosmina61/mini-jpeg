#pragma once

#include "plane.hpp"  // for the Block type

namespace mjpeg {

// Forward DCT, computed directly from the formula (slow, used as the reference).
Block dct2_naive(const Block& in);

// Inverse DCT, computed directly from the formula.
Block idct2_naive(const Block& in);

// Forward DCT using two 1D passes (rows, then columns).
Block dct2_separable(const Block& in);

// Inverse DCT using two 1D passes.
Block idct2_separable(const Block& in);

}  // namespace mjpeg