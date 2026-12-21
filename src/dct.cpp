#include "dct.hpp"

#include <cmath>

namespace mjpeg {

namespace {

constexpr double kPi = 3.14159265358979323846;

// C(k) from the formula: 1/sqrt(2) for the DC term (k = 0), 1 for the others.
double scale_c(int k) {
    return k == 0 ? 1.0 / std::sqrt(2.0) : 1.0;
}

// The cosine pattern for sample x and frequency u: cos((2x+1) u pi / 16).
double basis(int x, int u) {
    return std::cos((2 * x + 1) * u * kPi / 16.0);
}

// 1D forward DCT on 8 values. Output u is frequency u.
void dct1d(const double* in, double* out) {
    for (int u = 0; u < 8; ++u) {
        double sum = 0.0;
        for (int x = 0; x < 8; ++x) {
            sum += in[x] * basis(x, u);
        }
        out[u] = 0.5 * scale_c(u) * sum;
    }
}

// 1D inverse DCT on 8 coefficients. Output x is sample x.
void idct1d(const double* in, double* out) {
    for (int x = 0; x < 8; ++x) {
        double sum = 0.0;
        for (int u = 0; u < 8; ++u) {
            sum += scale_c(u) * in[u] * basis(x, u);
        }
        out[x] = 0.5 * sum;
    }
}

// Apply a 1D transform to every row, then to every column.
// Doing rows first and columns second is the 2D transform, because the
// 2D formula is a product of a row part and a column part.
Block apply_separable(const Block& in, void (*transform)(const double*, double*)) {
    double a[64], b[64];
    for (int i = 0; i < 64; ++i) {
        a[i] = in[i];
    }

    for (int y = 0; y < 8; ++y) {
        transform(&a[y * 8], &b[y * 8]);  // one row, contiguous in memory
    }

    for (int u = 0; u < 8; ++u) {
        double col_in[8], col_out[8];
        for (int y = 0; y < 8; ++y) {
            col_in[y] = b[y * 8 + u];
        }
        transform(col_in, col_out);
        for (int v = 0; v < 8; ++v) {
            a[v * 8 + u] = col_out[v];
        }
    }

    Block out{};
    for (int i = 0; i < 64; ++i) {
        out[i] = static_cast<float>(a[i]);
    }
    return out;
}

}  // namespace

Block dct2_naive(const Block& in) {
    Block out{};
    for (int v = 0; v < 8; ++v) {
        for (int u = 0; u < 8; ++u) {
            double sum = 0.0;
            for (int y = 0; y < 8; ++y) {
                for (int x = 0; x < 8; ++x) {
                    sum += in[y * 8 + x] * basis(x, u) * basis(y, v);
                }
            }
            out[v * 8 + u] = static_cast<float>(0.25 * scale_c(u) * scale_c(v) * sum);
        }
    }
    return out;
}

Block idct2_naive(const Block& in) {
    Block out{};
    for (int y = 0; y < 8; ++y) {
        for (int x = 0; x < 8; ++x) {
            double sum = 0.0;
            for (int v = 0; v < 8; ++v) {
                for (int u = 0; u < 8; ++u) {
                    sum += scale_c(u) * scale_c(v) * in[v * 8 + u]
                         * basis(x, u) * basis(y, v);
                }
            }
            out[y * 8 + x] = static_cast<float>(0.25 * sum);
        }
    }
    return out;
}

Block dct2_separable(const Block& in) {
    return apply_separable(in, dct1d);
}

Block idct2_separable(const Block& in) {
    return apply_separable(in, idct1d);
}

}  // namespace mjpeg