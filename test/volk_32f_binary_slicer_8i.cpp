#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cstdint>

extern void volk_32f_binary_slicer_8i(int8_t* cVector, const float* aVector, unsigned int num_points);

TEST(Volk32fBinarySlicer8i, Size1) {
    std::vector<float> input(1);
    std::vector<int8_t> result(1);
    
    input[0] = 1.0f;
    
    volk_32f_binary_slicer_8i(result.data(), input.data(), 1);
    
    EXPECT_EQ(result[0], 1);
}

TEST(Volk32fBinarySlicer8i, Size7) {
    std::vector<float> input = {1.0f, -0.5f, 0.0f, -1.0f, 2.0f, -3.0f, 0.5f};
    std::vector<int8_t> result(7);
    std::vector<int8_t> expected = {1, 0, 1, 0, 1, 0, 1};
    
    volk_32f_binary_slicer_8i(result.data(), input.data(), 7);
    
    for (int i = 0; i < 7; i++) {
        EXPECT_EQ(result[i], expected[i]);
    }
}

TEST(Volk32fBinarySlicer8i, Size64) {
    std::vector<float> input(64);
    std::vector<int8_t> result(64);
    
    for (int i = 0; i < 64; i++) {
        input[i] = static_cast<float>(i % 10) - 5.0f;
    }
    
    volk_32f_binary_slicer_8i(result.data(), input.data(), 64);
    
    for (int i = 0; i < 64; i++) {
        int8_t expected = (input[i] >= 0.0f) ? 1 : 0;
        EXPECT_EQ(result[i], expected);
    }
}

TEST(Volk32fBinarySlicer8i, Size1000) {
    std::vector<float> input(1000);
    std::vector<int8_t> result(1000);
    
    for (int i = 0; i < 1000; i++) {
        input[i] = static_cast<float>(i % 100) - 50.0f;
    }
    
    volk_32f_binary_slicer_8i(result.data(), input.data(), 1000);
    
    for (int i = 0; i < 1000; i++) {
        int8_t expected = (input[i] >= 0.0f) ? 1 : 0;
        EXPECT_EQ(result[i], expected);
    }
}
