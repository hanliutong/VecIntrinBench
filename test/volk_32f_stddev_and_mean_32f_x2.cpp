#include <gtest/gtest.h>
#include <vector>
#include <cmath>

void volk_32f_stddev_and_mean_32f_x2(float* stddev,
                                      float* mean,
                                      const float* inputBuffer,
                                      unsigned int num_points);

TEST(Volk32fStddevAndMean32fX2, Size1) {
    std::vector<float> input = {5.0f};
    float stddev, mean;
    
    volk_32f_stddev_and_mean_32f_x2(&stddev, &mean, input.data(), 1);
    EXPECT_NEAR(stddev, 0.0f, 1e-5);
    EXPECT_FLOAT_EQ(mean, 5.0f);
}

TEST(Volk32fStddevAndMean32fX2, Size7) {
    std::vector<float> input = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f};
    float stddev, mean;
    
    volk_32f_stddev_and_mean_32f_x2(&stddev, &mean, input.data(), 7);
    EXPECT_FLOAT_EQ(mean, 4.0f);
    EXPECT_NEAR(stddev, 2.0f, 0.1f);
}

TEST(Volk32fStddevAndMean32fX2, Size64) {
    std::vector<float> input(64);
    
    for (int i = 0; i < 64; i++) {
        input[i] = static_cast<float>(i);
    }
    
    float stddev, mean;
    volk_32f_stddev_and_mean_32f_x2(&stddev, &mean, input.data(), 64);
    
    EXPECT_NEAR(mean, 31.5f, 0.1f);
    EXPECT_GT(stddev, 0.0f);
    EXPECT_LT(stddev, 50.0f);
}

TEST(Volk32fStddevAndMean32fX2, Size1000) {
    std::vector<float> input(1000);
    
    for (int i = 0; i < 1000; i++) {
        input[i] = static_cast<float>(i);
    }
    
    float stddev, mean;
    volk_32f_stddev_and_mean_32f_x2(&stddev, &mean, input.data(), 1000);
    
    EXPECT_NEAR(mean, 499.5f, 1.0f);
    EXPECT_GT(stddev, 0.0f);
    EXPECT_LT(stddev, 500.0f);
}
