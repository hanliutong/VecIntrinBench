#include <cmath>

void volk_32f_invsqrt_32f(float* cVector, const float* aVector, unsigned int num_points)
{
    for (unsigned int number = 0; number < num_points; number++) {
        cVector[number] = 1.0f / sqrtf(aVector[number]);
    }
}
