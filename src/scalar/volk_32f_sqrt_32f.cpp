#include <math.h>

void volk_32f_sqrt_32f(float* cVector, const float* aVector, unsigned int num_points)
{
    float* cPtr = cVector;
    const float* aPtr = aVector;
    unsigned int number = 0;
    for (number = 0; number < num_points; number++) {
        *cPtr++ = sqrtf(*aPtr++);
    }
}
