#include <cstddef>

float
fvec_norm_L2sqr(const float* x, size_t d) {
    double res = 0;
    for (size_t i = 0; i < d; i++) {
        res += x[i] * x[i];
    }
    return res;
}
