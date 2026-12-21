#include "dct.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <random>

using namespace mjpeg;

static int failures = 0;

static void check(bool ok, const char* what)
{
    if (!ok) {
        std::cerr << "FAILED: " << what << std::endl;
        ++failures;
    }
}

// The largest difference between any two matching values in two blocks.
static float max_abs_diff(const Block& a, const Block& b)
{
    float m = 0.0f;
    for (int i = 0; i < 64; ++i) {
        m = std::max(m, std::fabs(a[i] - b[i]));
    }
    return m;
}

// A block of random values in the range -128 to 127 (after the level shift).
static Block random_block(std::mt19937& rng)
{
    std::uniform_real_distribution<float> dist(-128.0f, 127.0f);
    Block b{};
    for (auto& v : b) {
        v = dist(rng);
    }
    return b;
}

int main()
{
    const float tol = 0.01f;

    // A flat block has only a DC term. For value 10, DC = 0.25 * (1/2) * 64 * 10 = 80.
    Block flat{};
    flat.fill(10.0f);
    Block f = dct2_naive(flat);
    check(std::fabs(f[0] - 80.0f) < tol, "flat block DC is 80");

    bool ac_zero = true;
    for (int i = 1; i < 64; ++i) {
        if (std::fabs(f[i]) > tol) ac_zero = false;
    }
    check(ac_zero, "flat block has zero AC terms");

    // A zero block stays zero in both directions.
    Block zero{};
    check(max_abs_diff(dct2_separable(zero), zero) < tol, "zero block gives zero coefficients");

    // Random blocks: naive and separable agree, and the inverse recovers the input.
    std::mt19937 rng(2024);  // fixed seed so failures are reproducible
    float worst_agree = 0.0f;
    float worst_roundtrip = 0.0f;
    for (int t = 0; t < 1000; ++t) {
        Block x = random_block(rng);
        Block naive = dct2_naive(x);
        Block sep = dct2_separable(x);

        worst_agree = std::max(worst_agree, max_abs_diff(naive, sep));
        worst_roundtrip = std::max(worst_roundtrip, max_abs_diff(idct2_naive(naive), x));
        worst_roundtrip = std::max(worst_roundtrip, max_abs_diff(idct2_separable(sep), x));
    }

    std::cout << "worst naive vs separable difference: " << worst_agree << "\n";
    std::cout << "worst round-trip difference: " << worst_roundtrip << "\n";

    check(worst_agree < tol, "naive and separable DCT agree");
    check(worst_roundtrip < tol, "inverse recovers the input");

    if (failures > 0) {
        std::cerr << failures << " check(s) failed\n";
        return EXIT_FAILURE;
    }
    std::cout << "all DCT tests passed\n";
    return EXIT_SUCCESS;
}