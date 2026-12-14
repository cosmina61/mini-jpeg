#include "plane.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>

using namespace mjpeg;

static int failures = 0;

static void check(bool ok, const char* what)
{
    if (!ok) {
        std::cerr << "FAILED: " << what << std::endl;
        ++failures;
    }
}

static Plane constant_plane(int w, int h, float v)
{
    Plane p(w, h);
    std::fill(p.data.begin(), p.data.end(), v);
    return p;
}

static bool all_equal(const Plane& p, float v)
{
    return std::all_of(p.data.begin(), p.data.end(),
                       [v](float x) { return std::fabs(x - v) < 1e-5f; });
}

int main()
{
    // Padding: 17x9 becomes 24x16, and new pixels copy the nearest original edge.
    Plane p(17, 9);
    p.at(16, 8) = 200.0f;
    Plane padded = pad_to_multiple(p, 8);
    check(padded.width == 24 && padded.height == 16, "pad 17x9 to 24x16");
    check(padded.at(23, 15) == 200.0f, "padding repeats the bottom-right pixel");

    // Subsampling: odd size rounds up, and a flat plane stays flat.
    Plane half = subsample_420(constant_plane(17, 9, 100.0f));
    check(half.width == 9 && half.height == 5, "subsample 17x9 gives 9x5");
    check(all_equal(half, 100.0f), "subsampling a flat plane keeps its value");

    // Subsampling averages each 2x2 group.
    Plane small(2, 2);
    small.data = {1.0f, 2.0f, 3.0f, 4.0f};
    Plane avg = subsample_420(small);
    check(avg.width == 1 && avg.height == 1, "2x2 subsamples to 1x1");
    check(std::fabs(avg.at(0, 0) - 2.5f) < 1e-5f, "2x2 average of 1,2,3,4 is 2.5");

    // Upsampling restores the original size, even when it was odd.
    Plane back = upsample_420(half, 17, 9);
    check(back.width == 17 && back.height == 9, "upsample restores 17x9");
    check(all_equal(back, 100.0f), "upsampling a flat plane keeps its value");

    // Blocks: a 1x1 plane becomes one block, and the value appears in every position.
    auto one = split_into_blocks(constant_plane(1, 1, 7.0f));
    check(one.size() == 1, "1x1 gives one block");
    check(one[0][0] == 7.0f && one[0][63] == 7.0f, "padded 1x1 block is all 7");

    // Blocks: gradient values check raster order. 16x16 gives 4 blocks.
    Plane g(16, 16);
    for (int y = 0; y < 16; ++y)
        for (int x = 0; x < 16; ++x)
            g.at(x, y) = static_cast<float>(x + 100 * y);
    auto blocks = split_into_blocks(g);
    check(blocks.size() == 4, "16x16 gives 4 blocks");
    check(blocks[1][0] == g.at(8, 0), "block 1 starts at column 8, row 0");
    check(blocks[2][0] == g.at(0, 8), "block 2 starts at column 0, row 8");

    // A real HD size: 1921x1080 pads to 1928x1080, giving 241 x 135 blocks.
    auto hd = split_into_blocks(Plane(1921, 1080));
    check(hd.size() == 241u * 135u, "1921x1080 gives 32535 blocks");

    if (failures > 0) {
        std::cerr << failures << " check(s) failed\n";
        return EXIT_FAILURE;
    }
    std::cout << "all block tests passed\n";
    return EXIT_SUCCESS;
}