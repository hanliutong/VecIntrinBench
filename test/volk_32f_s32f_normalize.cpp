#include <gtest/gtest.h>
#include <vector>
#include <cmath>

void volk_32f_s32f_normalize(float* vecBuffer, const float scalar, unsigned int num_points);

TEST(Volk32fS32fNormalize, Size1) {
    std::vector<float> data = {10.0f};
    float scalar = 2.0f;
    
    volk_32f_s32f_normalize(data.data(), scalar, 1);
    EXPECT_FLOAT_EQ(data[0], 5.0f);
}

TEST(Volk32fS32fNormalize, Size7) {
    std::vector<float> data = {10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f, 70.0f};
    float scalar = 10.0f;
    
    volk_32f_s32f_normalize(data.data(), scalar, 7);
    
    EXPECT_FLOAT_EQ(data[0], 1.0f);
    EXPECT_FLOAT_EQ(data[1], 2.0f);
    EXPECT_FLOAT_EQ(data[2], 3.0f);
    EXPECT_FLOAT_EQ(data[3], 4.0f);
    EXPECT_FLOAT_EQ(data[4], 5.0f);
    EXPECT_FLOAT_EQ(data[5], 6.0f);
    EXPECT_FLOAT_EQ(data[6], 7.0f);
}

TEST(Volk32fS32fNormalize, Size64) {
    std::vector<float> data(64);
    float scalar = 2.0f;
    
    for (int i = 0; i < 64; i++) {
        data[i] = static_cast<float>(i * 2);
    }
    
    volk_32f_s32f_normalize(data.data(), scalar, 64);
    
    for (int i = 0; i < 64; i++) {
        EXPECT_FLOAT_EQ(data[i], static_cast<float>(i));
    }
}

TEST(Volk32fS32fNormalize, Size1000) {
    std::vector<float> data(1000);
    float scalar = 5.0f;
    
    for (int i = 0; i < 1000; i++) {
        data[i] = static_cast<float>(i * 5);
    }
    
    volk_32f_s32f_normalize(data.data(), scalar, 1000);
    
    for (int i = 0; i < 1000; i++) {
        EXPECT_NEAR(data[i], static_cast<float>(i), 1e-5);
    }
}
