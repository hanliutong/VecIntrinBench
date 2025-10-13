#include <gtest/gtest.h>
#include <vector>
#include <cstring>

typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef JSAMPARRAY *JSAMPIMAGE;
typedef unsigned int JDIMENSION;

extern void h2v2_merged_upsample(JDIMENSION output_width, JSAMPIMAGE input_buf,
                                 JDIMENSION in_row_group_ctr, JSAMPARRAY output_buf);

class H2V2MergedUpsampleTest : public ::testing::Test {
protected:
    void SetUp() override {
        input_width = 8;        output_width = 16;        height = 4;
        
        for (int row = 0; row < height; row++) {
            ycc_planes[0][row] = new unsigned char[output_width];
        }
        for (int plane = 1; plane < 3; plane++) {
            for (int row = 0; row < height / 2; row++) {
                ycc_planes[plane][row] = new unsigned char[output_width / 2];
            }
        }
        
        for (int row = 0; row < height; row++) {
            rgb_data[row] = new unsigned char[output_width * 3];
        }
        
        for (int row = 0; row < height; row++) {
            for (int col = 0; col < output_width; col++) {
                ycc_planes[0][row][col] = (unsigned char)(row * 20 + col * 8);            }
        }
        for (int plane = 1; plane < 3; plane++) {
            for (int row = 0; row < height / 2; row++) {
                for (int col = 0; col < output_width / 2; col++) {
                    ycc_planes[plane][row][col] = 128;                }
            }
        }
    }
    
    void TearDown() override {
        for (int row = 0; row < height; row++) {
            delete[] ycc_planes[0][row];
        }
        for (int plane = 1; plane < 3; plane++) {
            for (int row = 0; row < height / 2; row++) {
                delete[] ycc_planes[plane][row];
            }
        }
        for (int row = 0; row < height; row++) {
            delete[] rgb_data[row];
        }
    }
    
    int input_width, output_width, height;
    unsigned char *ycc_planes[3][4];    unsigned char **ycc_input[3] = {ycc_planes[0], ycc_planes[1], ycc_planes[2]};
    unsigned char *rgb_data[4];};

TEST_F(H2V2MergedUpsampleTest, BasicFunctionality) {
    unsigned char y_row1[4] = {100, 100, 200, 200};    unsigned char y_row2[4] = {100, 100, 200, 200};    unsigned char *y_rows[2] = {y_row1, y_row2};
    unsigned char cb_in[2] = {128, 128};    unsigned char cr_in[2] = {128, 128};    unsigned char *cb_ptr = cb_in;
    unsigned char *cr_ptr = cr_in;
    unsigned char **test_input[3] = {y_rows, &cb_ptr, &cr_ptr};
    unsigned char rgb_out1[12];    unsigned char rgb_out2[12];    unsigned char *test_output[2] = {rgb_out1, rgb_out2};
    
    h2v2_merged_upsample(4, test_input, 0, test_output);
    
    for (int i = 0; i < 3; i++) {        EXPECT_NEAR(rgb_out1[i], rgb_out1[i + 3], 5);        EXPECT_NEAR(rgb_out1[i], rgb_out2[i], 5);        EXPECT_NEAR(rgb_out1[i], rgb_out2[i + 3], 5);    }
    
    for (int i = 6; i < 9; i++) {        EXPECT_GT(rgb_out1[i], rgb_out1[i - 6]);        EXPECT_NEAR(rgb_out1[i], rgb_out1[i + 3], 5);        EXPECT_NEAR(rgb_out1[i], rgb_out2[i], 5);        EXPECT_NEAR(rgb_out1[i], rgb_out2[i + 3], 5);    }
}

TEST_F(H2V2MergedUpsampleTest, EmptyInput) {
    h2v2_merged_upsample(0, ycc_input, 0, rgb_data);
    SUCCEED();}

TEST_F(H2V2MergedUpsampleTest, LargeInput) {
    int even_height = (height % 2 == 0) ? height : height - 1;
    
    h2v2_merged_upsample(output_width, ycc_input, 0, rgb_data);
    
    for (int row = 0; row < even_height; row++) {
        for (int col = 0; col < output_width * 3; col++) {
            EXPECT_GE(rgb_data[row][col], 0);
            EXPECT_LE(rgb_data[row][col], 255);
        }
    }
}

TEST_F(H2V2MergedUpsampleTest, BlockProcessing) {
    unsigned char y_checkerboard[2][4] = {{0, 255, 0, 255}, {255, 0, 255, 0}};
    unsigned char *y_rows[2] = {y_checkerboard[0], y_checkerboard[1]};
    unsigned char cb_neutral[2] = {128, 128};
    unsigned char cr_neutral[2] = {128, 128};
    unsigned char *cb_ptr = cb_neutral;
    unsigned char *cr_ptr = cr_neutral;
    unsigned char **block_input[3] = {y_rows, &cb_ptr, &cr_ptr};
    unsigned char rgb_out1[12], rgb_out2[12];
    unsigned char *block_output[2] = {rgb_out1, rgb_out2};
    
    h2v2_merged_upsample(4, block_input, 0, block_output);
    
    for (int i = 0; i < 12; i++) {
        EXPECT_GE(rgb_out1[i], 0);
        EXPECT_LE(rgb_out1[i], 255);
        EXPECT_GE(rgb_out2[i], 0);
        EXPECT_LE(rgb_out2[i], 255);
    }
}

TEST_F(H2V2MergedUpsampleTest, ExtremeValues) {
    unsigned char y_extreme[2][8] = {{0, 255, 0, 255, 0, 255, 0, 255}, 
                                      {255, 0, 255, 0, 255, 0, 255, 0}};
    unsigned char *y_rows[2] = {y_extreme[0], y_extreme[1]};
    unsigned char cb_extreme[4] = {0, 255, 0, 255};
    unsigned char cr_extreme[4] = {255, 0, 255, 0};
    unsigned char *cb_ptr = cb_extreme;
    unsigned char *cr_ptr = cr_extreme;
    unsigned char **extreme_input[3] = {y_rows, &cb_ptr, &cr_ptr};
    unsigned char rgb_out1[24], rgb_out2[24];
    unsigned char *extreme_output[2] = {rgb_out1, rgb_out2};
    
    h2v2_merged_upsample(8, extreme_input, 0, extreme_output);
    
    for (int i = 0; i < 24; i++) {
        EXPECT_GE(rgb_out1[i], 0);
        EXPECT_LE(rgb_out1[i], 255);
        EXPECT_GE(rgb_out2[i], 0);
        EXPECT_LE(rgb_out2[i], 255);
    }
}

TEST_F(H2V2MergedUpsampleTest, GrayscaleConversion) {
    unsigned char y_gray[2][4] = {{32, 96, 160, 224}, {64, 128, 192, 255}};
    unsigned char *y_rows[2] = {y_gray[0], y_gray[1]};
    unsigned char cb_gray[2] = {128, 128};
    unsigned char cr_gray[2] = {128, 128};
    unsigned char *cb_ptr = cb_gray;
    unsigned char *cr_ptr = cr_gray;
    unsigned char **gray_input[3] = {y_rows, &cb_ptr, &cr_ptr};
    unsigned char rgb_out1[12], rgb_out2[12];
    unsigned char *gray_output[2] = {rgb_out1, rgb_out2};
    
    h2v2_merged_upsample(4, gray_input, 0, gray_output);
    
    for (int row = 0; row < 2; row++) {
        unsigned char *rgb_row = (row == 0) ? rgb_out1 : rgb_out2;
        for (int pixel = 0; pixel < 4; pixel++) {
            int base = pixel * 3;
            EXPECT_NEAR(rgb_row[base], rgb_row[base + 1], 2);            EXPECT_NEAR(rgb_row[base + 1], rgb_row[base + 2], 2);        }
    }
}

TEST_F(H2V2MergedUpsampleTest, MinimalInput) {
    unsigned char y_min[2][2] = {{100, 200}, {150, 250}};
    unsigned char *y_rows[2] = {y_min[0], y_min[1]};
    unsigned char cb_min[1] = {128};
    unsigned char cr_min[1] = {128};
    unsigned char *cb_ptr = cb_min;
    unsigned char *cr_ptr = cr_min;
    unsigned char **min_input[3] = {y_rows, &cb_ptr, &cr_ptr};
    unsigned char rgb_out1[6], rgb_out2[6];    unsigned char *min_output[2] = {rgb_out1, rgb_out2};
    
    h2v2_merged_upsample(2, min_input, 0, min_output);
    
    EXPECT_LT(rgb_out1[0], rgb_out1[3]);    EXPECT_LT(rgb_out2[0], rgb_out2[3]);}

TEST_F(H2V2MergedUpsampleTest, Reproducibility) {
    unsigned char y_data[2][4] = {{50, 100, 150, 200}, {75, 125, 175, 225}};
    unsigned char *y_rows[2] = {y_data[0], y_data[1]};
    unsigned char cb_data[2] = {128, 128};
    unsigned char cr_data[2] = {128, 128};
    unsigned char *cb_ptr = cb_data;
    unsigned char *cr_ptr = cr_data;
    unsigned char **repro_input[3] = {y_rows, &cb_ptr, &cr_ptr};
    
    unsigned char rgb1_1[12], rgb1_2[12];
    unsigned char rgb2_1[12], rgb2_2[12];
    unsigned char *output1[2] = {rgb1_1, rgb1_2};
    unsigned char *output2[2] = {rgb2_1, rgb2_2};
    
    h2v2_merged_upsample(4, repro_input, 0, output1);
    h2v2_merged_upsample(4, repro_input, 0, output2);
    
    for (int i = 0; i < 12; i++) {
        EXPECT_EQ(rgb1_1[i], rgb2_1[i]);
        EXPECT_EQ(rgb1_2[i], rgb2_2[i]);
    }
}
