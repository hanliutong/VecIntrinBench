#include <gtest/gtest.h>
#include <vector>

void volk_32f_x2_interleave_32fc(float* complexVector, const float* iBuffer, const float* qBuffer, unsigned int num_points);

TEST(Volk32fX2Interleave32fc, Size1) {
    std::vector<float> i_buf = {1.0f};
    std::vector<float> q_buf = {2.0f};
    std::vector<float> output(2);
    
    volk_32f_x2_interleave_32fc(output.data(), i_buf.data(), q_buf.data(), 1);
    EXPECT_FLOAT_EQ(output[0], 1.0f);
    EXPECT_FLOAT_EQ(output[1], 2.0f);
}

TEST(Volk32fX2Interleave32fc, Size7) {
    std::vector<float> i_buf = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f};
    std::vector<float> q_buf = {10.0f, 20.0f, 30.0f, 40.0f, 50.0f, 60.0f, 70.0f};
    std::vector<float> output(14);
    
    volk_32f_x2_interleave_32fc(output.data(), i_buf.data(), q_buf.data(), 7);
    
    for (int i = 0; i < 7; i++) {
        EXPECT_FLOAT_EQ(output[2*i], i_buf[i]);
        EXPECT_FLOAT_EQ(output[2*i+1], q_buf[i]);
    }
}

TEST(Volk32fX2Interleave32fc, Size64) {
    std::vector<float> i_buf(64);
    std::vector<float> q_buf(64);
    std::vector<float> output(128);
    
    for (int i = 0; i < 64; i++) {
        i_buf[i] = static_cast<float>(i);
        q_buf[i] = static_cast<float>(i + 100);
    }
    
    volk_32f_x2_interleave_32fc(output.data(), i_buf.data(), q_buf.data(), 64);
    
    for (int i = 0; i < 64; i++) {
        EXPECT_FLOAT_EQ(output[2*i], i_buf[i]);
        EXPECT_FLOAT_EQ(output[2*i+1], q_buf[i]);
    }
}

TEST(Volk32fX2Interleave32fc, Size1000) {
    std::vector<float> i_buf(1000);
    std::vector<float> q_buf(1000);
    std::vector<float> output(2000);
    
    for (int i = 0; i < 1000; i++) {
        i_buf[i] = static_cast<float>(i) * 0.5f;
        q_buf[i] = static_cast<float>(i) * 0.7f;
    }
    
    volk_32f_x2_interleave_32fc(output.data(), i_buf.data(), q_buf.data(), 1000);
    
    for (int i = 0; i < 1000; i++) {
        EXPECT_FLOAT_EQ(output[2*i], i_buf[i]);
        EXPECT_FLOAT_EQ(output[2*i+1], q_buf[i]);
    }
}
