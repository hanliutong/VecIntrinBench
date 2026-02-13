#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void volk_32f_s32f_calc_spectral_noise_floor_32f(float* noiseFloorAmplitude,
                                                        const float* realDataPoints,
                                                        const float spectralExclusionValue,
                                                        const unsigned int num_points);

TEST(Volk32fS32fCalcSpectralNoiseFloor32f, Size1) {
    std::vector<float> input = {5.0f};
    float output;
    float exclusion = 10.0f;
    
    volk_32f_s32f_calc_spectral_noise_floor_32f(&output, input.data(), exclusion, 1);
    EXPECT_NEAR(output, 5.0f, 1e-5f);
}

TEST(Volk32fS32fCalcSpectralNoiseFloor32f, Size7) {
    std::vector<float> input = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f};
    float output;
    float exclusion = 5.0f;
    
    volk_32f_s32f_calc_spectral_noise_floor_32f(&output, input.data(), exclusion, 7);
    EXPECT_GT(output, 0.0f);
    EXPECT_LT(output, 10.0f);
}

TEST(Volk32fS32fCalcSpectralNoiseFloor32f, Size64) {
    std::vector<float> input(64);
    float output;
    float exclusion = 10.0f;
    
    for (int i = 0; i < 64; i++) {
        input[i] = static_cast<float>(i + 1);
    }
    
    volk_32f_s32f_calc_spectral_noise_floor_32f(&output, input.data(), exclusion, 64);
    EXPECT_GT(output, 0.0f);
    EXPECT_LT(output, 100.0f);
}

TEST(Volk32fS32fCalcSpectralNoiseFloor32f, Size1000) {
    std::vector<float> input(1000);
    float output;
    float exclusion = 10.0f;
    
    for (int i = 0; i < 1000; i++) {
        input[i] = 10.0f + static_cast<float>(rand() % 100) / 10.0f;
    }
    
    volk_32f_s32f_calc_spectral_noise_floor_32f(&output, input.data(), exclusion, 1000);
    EXPECT_GT(output, 0.0f);
    EXPECT_LT(output, 50.0f);
}
