#include <complex>

typedef std::complex<float> lv_32fc_t;

void volk_32fc_32f_multiply_32fc(lv_32fc_t* cVector,
                                  const lv_32fc_t* aVector,
                                  const float* bVector,
                                  unsigned int num_points)
{
    lv_32fc_t* cPtr = cVector;
    const lv_32fc_t* aPtr = aVector;
    const float* bPtr = bVector;
    unsigned int number = 0;

    for (number = 0; number < num_points; number++) {
        *cPtr++ = (*aPtr++) * (*bPtr++);
    }
}
