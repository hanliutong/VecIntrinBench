#include <complex>

typedef std::complex<float> lv_32fc_t;

template <typename T>
inline std::complex<T> lv_cmake(const T& r, const T& i) { return std::complex<T>(r, i); }

void volk_32fc_accumulator_s32fc(lv_32fc_t* result,
                                  const lv_32fc_t* inputBuffer,
                                  unsigned int num_points)
{
    const lv_32fc_t* aPtr = inputBuffer;
    unsigned int number = 0;
    lv_32fc_t returnValue = lv_cmake(0.f, 0.f);

    for (; number < num_points; number++) {
        returnValue += (*aPtr++);
    }
    *result = returnValue;
}
