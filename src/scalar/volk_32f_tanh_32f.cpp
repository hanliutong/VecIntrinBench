#include <cmath>

void volk_32f_tanh_32f(float* cVector, const float* aVector, unsigned int num_points)
{
    unsigned int number = 0;
    float* cPtr = cVector;
    const float* aPtr = aVector;
    for (; number < num_points; number++) {
        *cPtr++ = tanhf(*aPtr++);
    }
}
