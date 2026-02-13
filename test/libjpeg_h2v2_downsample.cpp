#include <gtest/gtest.h>
#include <vector>
#include <cstring>

extern void h2v2_downsample(unsigned int image_width, int max_v_samp_factor,
                            unsigned int v_samp_factor, unsigned int width_in_blocks,
                            unsigned char **input_data, unsigned char **output_data);

class H2V2DownsampleTest : public ::testing::Test {
protected:
    void SetUp() override {
        input_width = 16;        max_v_factor = 2;
        v_factor = 1;
        blocks_width = 2;        
        for (int row = 0; row < max_v_factor; row++) {
            input_data[row] = new unsigned char[input_width + 16];            for (int col = 0; col < input_width; col++) {
                input_data[row][col] = (unsigned char)(row * 64 + col * 8);
            }
        }
        
        for (int row = 0; row < v_factor; row++) {
            output_data[row] = new unsigned char[blocks_width * 8];
        }
    }
    
    void TearDown() override {
        for (int row = 0; row < max_v_factor; row++) {
            delete[] input_data[row];
        }
        for (int row = 0; row < v_factor; row++) {
            delete[] output_data[row];
        }
    }
    
    unsigned int input_width;
    int max_v_factor;
    unsigned int v_factor;
    unsigned int blocks_width;
    unsigned char *input_data[4];    unsigned char *output_data[4];};

TEST_F(H2V2DownsampleTest, BasicDownsampling) {
    unsigned char test_input_row1[24] = {100, 120, 140, 160};
    unsigned char test_input_row2[24] = {110, 130, 150, 170};
    unsigned char *test_input[2] = {test_input_row1, test_input_row2};
    unsigned char test_output[8];    unsigned char *test_out_row = test_output;
    
    h2v2_downsample(4, 2, 1, 1, test_input, &test_out_row);
    
    EXPECT_NEAR(test_output[0], 115, 2);    EXPECT_NEAR(test_output[1], 155, 2);}

TEST_F(H2V2DownsampleTest, UniformInput) {
    unsigned char uniform_row1[24] = {128, 128, 128, 128, 128, 128, 128, 128};
    unsigned char uniform_row2[24] = {128, 128, 128, 128, 128, 128, 128, 128};
    unsigned char *uniform_input[2] = {uniform_row1, uniform_row2};
    unsigned char uniform_output[8];    unsigned char *uniform_out_row = uniform_output;
    
    h2v2_downsample(8, 2, 1, 1, uniform_input, &uniform_out_row);
    
    for (int i = 0; i < 4; i++) {
        EXPECT_NEAR(uniform_output[i], 128, 2);
    }
}

TEST_F(H2V2DownsampleTest, LargeInput) {
    v_factor = 1;    
    h2v2_downsample(input_width, max_v_factor, v_factor, blocks_width, input_data, output_data);
    
    int output_pixels = blocks_width * 8;
    for (int col = 0; col < output_pixels; col++) {
        EXPECT_GE(output_data[0][col], 0);
        EXPECT_LE(output_data[0][col], 255);
    }
}

TEST_F(H2V2DownsampleTest, BiasPattern) {
    unsigned char pattern1[24] = {100, 101, 102, 103};
    unsigned char pattern2[24] = {100, 101, 102, 103};
    unsigned char *rows[2] = {pattern1, pattern2};
    unsigned char output[8];    unsigned char *out_row = output;
    
    h2v2_downsample(4, 2, 1, 1, rows, &out_row);
    
    EXPECT_NEAR(output[0], 100, 2);    EXPECT_NEAR(output[1], 102, 2);}

TEST_F(H2V2DownsampleTest, CheckerboardPattern) {
    unsigned char row1[24] = {0, 255, 0, 255, 0, 255, 0, 255};
    unsigned char row2[24] = {255, 0, 255, 0, 255, 0, 255, 0};
    unsigned char *checkerboard[2] = {row1, row2};
    unsigned char output[8];
    unsigned char *out_row = output;
    
    h2v2_downsample(8, 2, 1, 1, checkerboard, &out_row);
    
    for (int i = 0; i < 4; i++) {
        EXPECT_NEAR(output[i], 127, 5);
    }
}

TEST_F(H2V2DownsampleTest, GradientPattern) {
    unsigned char row1[24] = {0, 16, 32, 48, 64, 80, 96, 112};
    unsigned char row2[24] = {8, 24, 40, 56, 72, 88, 104, 120};
    unsigned char *gradient[2] = {row1, row2};
    unsigned char output[8];
    unsigned char *out_row = output;
    
    h2v2_downsample(8, 2, 1, 1, gradient, &out_row);
    
    EXPECT_NEAR(output[0], 12, 2);
    EXPECT_NEAR(output[1], 44, 2);
    EXPECT_NEAR(output[2], 76, 2);
    EXPECT_NEAR(output[3], 108, 2);
}
