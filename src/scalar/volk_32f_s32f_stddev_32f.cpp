#include <math.h>

void volk_32f_s32f_stddev_32f(float* stddev,
                               const float* inputBuffer,
                               const float mean,
                               unsigned int num_points)
{
    float returnValue = 0;
    if (num_points > 0) {
        const float* aPtr = inputBuffer;
        unsigned int number = 0;

        for (number = 0; number < num_points; number++) {
            returnValue += (*aPtr) * (*aPtr);
            aPtr++;
        }

        returnValue /= num_points;
        returnValue -= (mean * mean);
        returnValue = sqrtf(returnValue);
    }
    *stddev = returnValue;
}
