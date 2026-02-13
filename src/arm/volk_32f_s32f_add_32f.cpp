#include <arm_neon.h>

void volk_32f_s32f_add_32f(float* cVector, const float* aVector, const float scalar, unsigned int num_points) {
    unsigned int number = 0;
    unsigned int eighth_points = num_points / 8;
    
    float32x4_t aVal1, aVal2, cVal1, cVal2, scalarVec;
    const float* aPtr = aVector;
    float* cPtr = cVector;
    
    scalarVec = vdupq_n_f32(scalar);
    
    for (number = 0; number < eighth_points; number++) {
        aVal1 = vld1q_f32(aPtr);
        aPtr += 4;
        aVal2 = vld1q_f32(aPtr);
        aPtr += 4;
        
        cVal1 = vaddq_f32(aVal1, scalarVec);
        cVal2 = vaddq_f32(aVal2, scalarVec);
        
        vst1q_f32(cPtr, cVal1);
        cPtr += 4;
        vst1q_f32(cPtr, cVal2);
        cPtr += 4;
    }
    
    for (number = eighth_points * 8; number < num_points; number++) {
        *cPtr++ = (*aPtr++) + scalar;
    }
}
