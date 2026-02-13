#include <arm_neon.h>

void volk_32f_x2_max_32f(float* cVector, const float* aVector, const float* bVector, unsigned int num_points) {
    unsigned int number = 0;
    unsigned int eighth_points = num_points / 8;
    
    float32x4_t aVal1, aVal2, bVal1, bVal2, cVal1, cVal2;
    const float* aPtr = aVector;
    const float* bPtr = bVector;
    float* cPtr = cVector;
    
    for (number = 0; number < eighth_points; number++) {
        aVal1 = vld1q_f32(aPtr);
        bVal1 = vld1q_f32(bPtr);
        aPtr += 4;
        bPtr += 4;
        
        aVal2 = vld1q_f32(aPtr);
        bVal2 = vld1q_f32(bPtr);
        aPtr += 4;
        bPtr += 4;
        
        cVal1 = vmaxq_f32(aVal1, bVal1);
        cVal2 = vmaxq_f32(aVal2, bVal2);
        
        vst1q_f32(cPtr, cVal1);
        cPtr += 4;
        vst1q_f32(cPtr, cVal2);
        cPtr += 4;
    }
    
    for (number = eighth_points * 8; number < num_points; number++) {
        *cPtr++ = (*aPtr > *bPtr) ? *aPtr : *bPtr;
        aPtr++;
        bPtr++;
    }
}
