#include <arm_neon.h>
#include <cmath>

void volk_32f_sqrt_32f(float* cVector, const float* aVector, unsigned int num_points) {
    unsigned int number = 0;
    unsigned int quarter_points = num_points / 4;
    
    float32x4_t aVal, cVal;
    const float* aPtr = aVector;
    float* cPtr = cVector;
    
    for (number = 0; number < quarter_points; number++) {
        aVal = vld1q_f32(aPtr);
        cVal = vsqrtq_f32(aVal);
        vst1q_f32(cPtr, cVal);
        aPtr += 4;
        cPtr += 4;
    }
    
    for (number = quarter_points * 4; number < num_points; number++) {
        *cPtr++ = sqrtf(*aPtr++);
    }
}
