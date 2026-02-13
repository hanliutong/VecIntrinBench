#include <complex>

typedef std::complex<float> lv_32fc_t;

template <typename T>
inline T lv_conj(const T& x) { return std::conj(x); }

void volk_32fc_conjugate_32fc(lv_32fc_t* cVector,
                               const lv_32fc_t* aVector,
                               unsigned int num_points)
{
    lv_32fc_t* cPtr = cVector;
    const lv_32fc_t* aPtr = aVector;
    unsigned int number = 0;

    for (number = 0; number < num_points; number++) {
        *cPtr++ = lv_conj(*aPtr++);
    }
}
