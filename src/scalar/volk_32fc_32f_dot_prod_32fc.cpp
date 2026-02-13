#include <stdint.h>
#include <complex>

typedef std::complex<float> lv_32fc_t;

template <typename T>
inline std::complex<T> lv_cmake(const T& r, const T& i) { return std::complex<T>(r, i); }

void volk_32fc_32f_dot_prod_32fc(lv_32fc_t* result,
                                  const lv_32fc_t* input,
                                  const float* taps,
                                  unsigned int num_points)
{
    lv_32fc_t returnValue = lv_cmake(0.0f, 0.0f);
    const float* aPtr = (float*)input;
    const float* bPtr = taps;
    unsigned int number = 0;

    for (number = 0; number < num_points; number++) {
        returnValue += lv_cmake(aPtr[0] * bPtr[0], aPtr[1] * bPtr[0]);
        aPtr += 2;
        bPtr += 1;
    }

    *result = returnValue;
}
