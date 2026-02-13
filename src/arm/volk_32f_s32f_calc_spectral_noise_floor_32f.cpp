#include <arm_neon.h>

void volk_32f_s32f_calc_spectral_noise_floor_32f(float* noiseFloorAmplitude,
                                                 const float* realDataPoints,
                                                 const float spectralExclusionValue,
                                                 const unsigned int num_points)
{
    unsigned int number = 0;
    const unsigned int eighthPoints = num_points / 8;

    const float* dataPointsPtr = realDataPoints;
    float32x4_t avgPointsVal0 = vdupq_n_f32(0.0f);
    float32x4_t avgPointsVal1 = vdupq_n_f32(0.0f);

    for (; number < eighthPoints; number++) {
        float32x4_t dataPointsVal0 = vld1q_f32(dataPointsPtr);
        float32x4_t dataPointsVal1 = vld1q_f32(dataPointsPtr + 4);
        dataPointsPtr += 8;
        avgPointsVal0 = vaddq_f32(avgPointsVal0, dataPointsVal0);
        avgPointsVal1 = vaddq_f32(avgPointsVal1, dataPointsVal1);
    }

    float32x4_t avgPointsVal = vaddq_f32(avgPointsVal0, avgPointsVal1);
    float sumMean = vaddvq_f32(avgPointsVal);

    number = eighthPoints * 8;
    for (; number < num_points; number++) {
        sumMean += realDataPoints[number];
    }

    const float meanAmplitude = (sumMean / ((float)num_points)) + spectralExclusionValue;

    dataPointsPtr = realDataPoints;
    float32x4_t vMeanAmplitudeVector = vdupq_n_f32(meanAmplitude);
    float32x4_t vOnesVector = vdupq_n_f32(1.0f);
    float32x4_t vValidBinCount0 = vdupq_n_f32(0.0f);
    float32x4_t vValidBinCount1 = vdupq_n_f32(0.0f);
    avgPointsVal0 = vdupq_n_f32(0.0f);
    avgPointsVal1 = vdupq_n_f32(0.0f);
    number = 0;

    for (; number < eighthPoints; number++) {
        float32x4_t dataPointsVal0 = vld1q_f32(dataPointsPtr);
        float32x4_t dataPointsVal1 = vld1q_f32(dataPointsPtr + 4);
        dataPointsPtr += 8;

        uint32x4_t compareMask0 = vcleq_f32(dataPointsVal0, vMeanAmplitudeVector);
        uint32x4_t compareMask1 = vcleq_f32(dataPointsVal1, vMeanAmplitudeVector);

        float32x4_t maskedData0 =
            vbslq_f32(compareMask0, dataPointsVal0, vdupq_n_f32(0.0f));
        float32x4_t maskedData1 =
            vbslq_f32(compareMask1, dataPointsVal1, vdupq_n_f32(0.0f));
        avgPointsVal0 = vaddq_f32(avgPointsVal0, maskedData0);
        avgPointsVal1 = vaddq_f32(avgPointsVal1, maskedData1);

        float32x4_t maskedOnes0 = vbslq_f32(compareMask0, vOnesVector, vdupq_n_f32(0.0f));
        float32x4_t maskedOnes1 = vbslq_f32(compareMask1, vOnesVector, vdupq_n_f32(0.0f));
        vValidBinCount0 = vaddq_f32(vValidBinCount0, maskedOnes0);
        vValidBinCount1 = vaddq_f32(vValidBinCount1, maskedOnes1);
    }

    avgPointsVal = vaddq_f32(avgPointsVal0, avgPointsVal1);
    sumMean = vaddvq_f32(avgPointsVal);

    float32x4_t vValidBinCount = vaddq_f32(vValidBinCount0, vValidBinCount1);
    float validBinCount = vaddvq_f32(vValidBinCount);

    number = eighthPoints * 8;
    for (; number < num_points; number++) {
        if (realDataPoints[number] <= meanAmplitude) {
            sumMean += realDataPoints[number];
            validBinCount += 1.0f;
        }
    }

    float localNoiseFloorAmplitude = 0;
    if (validBinCount > 0.0f) {
        localNoiseFloorAmplitude = sumMean / validBinCount;
    } else {
        localNoiseFloorAmplitude = meanAmplitude;
    }

    *noiseFloorAmplitude = localNoiseFloorAmplitude;
}
