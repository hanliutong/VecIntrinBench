#include <complex>

typedef std::complex<float> lv_32fc_t;

void volk_32fc_deinterleave_imag_32f(float* qBuffer, const lv_32fc_t* complexVector, unsigned int num_points)
{
    unsigned int number = 0;
    const float* complexVectorPtr = (float*)complexVector;
    float* qBufferPtr = qBuffer;
    for (number = 0; number < num_points; number++) {
        complexVectorPtr++;
        *qBufferPtr++ = *complexVectorPtr++;
    }
}