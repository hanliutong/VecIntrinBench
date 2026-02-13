#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cstdint>

extern void volk_32f_index_min_16u(uint16_t* target, const float* source, uint32_t num_points);

TEST(Volk32fIndexMin16u, Size1) {
    std::vector<float> input(1);
    uint16_t output;
    
    input[0] = 5.0f;
    volk_32f_index_min_16u(&output, input.data(), 1);
    EXPECT_EQ(output, 0);
}

TEST(Volk32fIndexMin16u, Size7) {
    std::vector<float> input = {7.0f, 3.0f, 1.0f, 6.0f, 5.0f, 4.0f, 2.0f};
    uint16_t output;
    
    volk_32f_index_min_16u(&output, input.data(), 7);
    EXPECT_EQ(output, 2);
}

TEST(Volk32fIndexMin16u, Size64) {
    std::vector<float> input(64);
    uint16_t output;
    
    for (int i = 0; i < 64; i++) {
        input[i] = static_cast<float>(64 - i);
    }
    input[42] = -10.0f;
    
    volk_32f_index_min_16u(&output, input.data(), 64);
    EXPECT_EQ(output, 42);
}

TEST(Volk32fIndexMin16u, Size1000) {
    std::vector<float> input(1000);
    uint16_t output;
    
    for (int i = 0; i < 1000; i++) {
        input[i] = static_cast<float>(i % 100);
    }
    input[567] = -50.0f;
    
    volk_32f_index_min_16u(&output, input.data(), 1000);
    EXPECT_EQ(output, 567);
}
