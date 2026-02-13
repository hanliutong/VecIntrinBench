#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cmath>

extern void volk_32f_s32f_32f_fm_detect_32f(float* outputVector,
                                            const float* inputVector,
                                            const float bound,
                                            float* saveValue,
                                            unsigned int num_points);

TEST(Volk32fS32f32fFmDetect32f, Size1) {
    std::vector<float> input = {1.5f};
    std::vector<float> output(1);
    float saveValue = 0.0f;
    float bound = 3.14159f;
    
    volk_32f_s32f_32f_fm_detect_32f(output.data(), input.data(), bound, &saveValue, 1);
    EXPECT_NEAR(output[0], 1.5f, 1e-5f);
    EXPECT_NEAR(saveValue, 1.5f, 1e-5f);
}

TEST(Volk32fS32f32fFmDetect32f, Size7) {
    std::vector<float> input = {0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f};
    std::vector<float> output(7);
    float saveValue = 0.0f;
    float bound = 3.14159f;
    
    volk_32f_s32f_32f_fm_detect_32f(output.data(), input.data(), bound, &saveValue, 7);
    
    EXPECT_NEAR(output[0], 0.1f, 1e-5f);
    for (int i = 1; i < 7; i++) {
        EXPECT_NEAR(output[i], 0.1f, 1e-5f);
    }
}

TEST(Volk32fS32f32fFmDetect32f, Size64) {
    std::vector<float> input(64);
    std::vector<float> output(64);
    float saveValue = 0.0f;
    float bound = 3.14159f;
    
    for (int i = 0; i < 64; i++) {
        input[i] = static_cast<float>(i) * 0.1f;
    }
    
    volk_32f_s32f_32f_fm_detect_32f(output.data(), input.data(), bound, &saveValue, 64);
    
    EXPECT_NEAR(output[0], 0.0f, 1e-5f);
    for (int i = 1; i < 64; i++) {
        EXPECT_NEAR(output[i], 0.1f, 1e-4f);
    }
}

TEST(Volk32fS32f32fFmDetect32f, Size1000) {
    std::vector<float> input(1000);
    std::vector<float> output(1000);
    float saveValue = 0.0f;
    float bound = 3.14159f;
    
    for (int i = 0; i < 1000; i++) {
        input[i] = static_cast<float>(i) * 0.01f;
    }
    
    volk_32f_s32f_32f_fm_detect_32f(output.data(), input.data(), bound, &saveValue, 1000);
    
    for (int i = 1; i < 1000; i++) {
        EXPECT_NEAR(output[i], 0.01f, 1e-4f);
    }
}
