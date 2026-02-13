#include <gtest/gtest.h>
#include <vector>
#include <cstdint>
#include <cmath>

void volk_32f_x2_s32f_interleave_16ic(int16_t* complexVector, const float* iBuffer, const float* qBuffer, const float scalar, unsigned int num_points);

TEST(Volk32fX2S32fInterleave16ic, Size1) {
    std::vector<float> i_buf = {1.0f};
    std::vector<float> q_buf = {2.0f};
    std::vector<int16_t> output(2);
    float scalar = 100.0f;
    
    volk_32f_x2_s32f_interleave_16ic(output.data(), i_buf.data(), q_buf.data(), scalar, 1);
    EXPECT_EQ(output[0], 100);
    EXPECT_EQ(output[1], 200);
}

TEST(Volk32fX2S32fInterleave16ic, Size7) {
    std::vector<float> i_buf = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f};
    std::vector<float> q_buf = {10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f, 70.0f};
    std::vector<int16_t> output(14);
    float scalar = 10.0f;
    
    volk_32f_x2_s32f_interleave_16ic(output.data(), i_buf.data(), q_buf.data(), scalar, 7);
    
    for (int i = 0; i < 7; i++) {
        EXPECT_EQ(output[2*i], static_cast<int16_t>(rintf(i_buf[i] * scalar)));
        EXPECT_EQ(output[2*i+1], static_cast<int16_t>(rintf(q_buf[i] * scalar)));
    }
}

TEST(Volk32fX2S32fInterleave16ic, Size64) {
    std::vector<float> i_buf(64);
    std::vector<float> q_buf(64);
    std::vector<int16_t> output(128);
    float scalar = 100.0f;
    
    for (int i = 0; i < 64; i++) {
        i_buf[i] = static_cast<float>(i);
        q_buf[i] = static_cast<float>(i + 100);
    }
    
    volk_32f_x2_s32f_interleave_16ic(output.data(), i_buf.data(), q_buf.data(), scalar, 64);
    
    for (int i = 0; i < 64; i++) {
        EXPECT_EQ(output[2*i], static_cast<int16_t>(rintf(i_buf[i] * scalar)));
        EXPECT_EQ(output[2*i+1], static_cast<int16_t>(rintf(q_buf[i] * scalar)));
    }
}

TEST(Volk32fX2S32fInterleave16ic, Size1000) {
    std::vector<float> i_buf(1000);
    std::vector<float> q_buf(1000);
    std::vector<int16_t> output(2000);
    float scalar = 10.0f;
    
    for (int i = 0; i < 1000; i++) {
        i_buf[i] = static_cast<float>(i % 100) * 0.1f;
        q_buf[i] = static_cast<float>(i % 200) * 0.1f;
    }
    
    volk_32f_x2_s32f_interleave_16ic(output.data(), i_buf.data(), q_buf.data(), scalar, 1000);
    
    for (int i = 0; i < 1000; i++) {
        EXPECT_EQ(output[2*i], static_cast<int16_t>(rintf(i_buf[i] * scalar)));
        EXPECT_EQ(output[2*i+1], static_cast<int16_t>(rintf(q_buf[i] * scalar)));
    }
}
