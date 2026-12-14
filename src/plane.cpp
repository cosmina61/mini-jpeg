#include "plane.hpp"

#include <algorithm>

namespace mjpeg {

Plane pad_to_multiple(const Plane& src, int multiple) {
    const int w = (src.width + multiple - 1) / multiple * multiple;
    const int h = (src.height + multiple - 1) / multiple * multiple;
    Plane out(w, h);
    for (int y = 0; y < h; ++y) {
        for (int x = 0; x < w; ++x) {
            // Past the original edge, reuse the last column or row.
            out.at(x, y) = src.at(std::min(x, src.width - 1),
                                  std::min(y, src.height - 1));
        }
    }
    return out;
}

Plane subsample_420(const Plane& src) {
    // An odd-sized plane gets one extra row and column first, so every 2x2 group is complete.
    const Plane padded = pad_to_multiple(src, 2);
    Plane out(padded.width / 2, padded.height / 2);
    for (int y = 0; y < out.height; ++y) {
        for (int x = 0; x < out.width; ++x) {
            const float sum = padded.at(2 * x, 2 * y) + padded.at(2 * x + 1, 2 * y)
                            + padded.at(2 * x, 2 * y + 1) + padded.at(2 * x + 1, 2 * y + 1);
            out.at(x, y) = sum / 4.0f;
        }
    }
    return out;
}

Plane upsample_420(const Plane& src, int out_width, int out_height) {
    Plane out(out_width, out_height);
    for (int y = 0; y < out_height; ++y) {
        for (int x = 0; x < out_width; ++x) {
            // Each chroma value covers a 2x2 area of the full-size plane.
            out.at(x, y) = src.at(std::min(x / 2, src.width - 1),
                                  std::min(y / 2, src.height - 1));
        }
    }
    return out;
}

std::vector<Block> split_into_blocks(const Plane& src) {
    const Plane padded = pad_to_multiple(src, 8);
    const int blocks_x = padded.width / 8;
    const int blocks_y = padded.height / 8;

    std::vector<Block> blocks;
    blocks.reserve(static_cast<std::size_t>(blocks_x) * blocks_y);
    for (int by = 0; by < blocks_y; ++by) {
        for (int bx = 0; bx < blocks_x; ++bx) {
            Block b{};
            for (int y = 0; y < 8; ++y) {
                for (int x = 0; x < 8; ++x) {
                    b[y * 8 + x] = padded.at(bx * 8 + x, by * 8 + y);
                }
            }
            blocks.push_back(b);
        }
    }
    return blocks;
}

}  // namespace mjpeg