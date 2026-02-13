#include <cstdint>

void volk_64f_convert_32f(float* outputVector, const double* inputVector, unsigned int num_points)
{
    for (unsigned int i = 0; i < num_points; i++) {
        outputVector[i] = (float)inputVector[i];
    }
}
