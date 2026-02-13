#include <complex>
#include <cmath>
#include <limits.h>

typedef std::complex<float> lv_32fc_t;
typedef std::complex<int16_t> lv_16sc_t;

void volk_32fc_convert_16ic(lv_16sc_t* outputVector,
                             const lv_32fc_t* inputVector,
                             unsigned int num_points)
{
    float* inputVectorPtr = (float*)inputVector;
    int16_t* outputVectorPtr = (int16_t*)outputVector;
    const float min_val = (float)SHRT_MIN;
    const float max_val = (float)SHRT_MAX;
    float aux;
    unsigned int i;
    for (i = 0; i < num_points * 2; i++) {
        aux = *inputVectorPtr++;
        if (aux > max_val)
            aux = max_val;
        else if (aux < min_val)
            aux = min_val;
        *outputVectorPtr++ = (int16_t)rintf(aux);
    }
}
