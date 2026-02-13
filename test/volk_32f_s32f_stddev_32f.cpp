#include <gtest/gtest.h>
#include <vector>
#include <cmath>

void volk_32f_s32f_stddev_32f(float* stddev,
                               const float* inputBuffer,
                               const float mean,
                               unsigned int num_points);

TEST(Volk32fS32fStddev32f, Size1) {
    std::vector<float> input = {5.0f};
    float stddev;
    float mean = 5.0f;
    
    volk_32f_s32f_stddev_32f(&stddev, input.data(), mean, 1);
    EXPECT_NEAR(stddev, 0.0f, 1e-5);
}

TEST(Volk32fS32fStddev32f, Size7) {
    std::vector<float> input = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f};
    float stddev;
    float mean = 4.0f;
    
    volk_32f_s32f_stddev_32f(&stddev, input.data(), mean, 7);
    EXPECT_NEAR(stddev, 2.0f, 0.1f);
}

TEST(Volk32fS32fStddev32f, Size64) {
    std::vector<float> input(64);
    float mean = 31.5f;
    
    for (int i = 0; i < 64; i++) {
        input[i] = static_cast<float>(i);
    }
    
    float stddev;
    volk_32f_s32f_stddev_32f(&stddev, input.data(), mean, 64);
    
    EXPECT_GT(stddev, 0.0f);
    EXPECT_LT(stddev, 50.0f);
}

TEST(Volk32fS32fStddev32f, Size1000) {
    std::vector<float> input(1000);
    float sum = 0.0f;
    
    for (int i = 0; i < 1000; i++) {
        input[i] = static_cast<float>(i);
        sum += input[i];
    }
    
    float mean = sum / 1000.0f;
    float stddev;
    volk_32f_s32f_stddev_32f(&stddev, input.data(), mean, 1000);
    
    EXPECT_GT(stddev, 0.0f);
    EXPECT_LT(stddev, 500.0f);
}
