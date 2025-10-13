#include <gtest/gtest.h>
#include <vector>
#include <memory>
#include <cstring>

typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef unsigned int JDIMENSION;

extern void h2v1_fancy_upsample(int max_v_samp_factor,
                         JDIMENSION downsampled_width,
                         JSAMPARRAY input_data,
                         JSAMPARRAY *output_data_ptr);

class H2V1FancyUpsampleTest : public ::testing::Test {
protected:
    void SetUp() override {
        max_v_samp_factor = 2;
        downsampled_width = 16;
        output_width = 32;        
        AllocateInputData();
        AllocateOutputData();
    }

    void TearDown() override {
        FreeInputData();
        FreeOutputData();
    }

    void AllocateInputData() {
        input_data = new JSAMPROW[max_v_samp_factor];
        for (int i = 0; i < max_v_samp_factor; i++) {
            input_data[i] = new JSAMPLE[downsampled_width];
        }
    }

    void AllocateOutputData() {
        output_data = new JSAMPROW[max_v_samp_factor];
        for (int i = 0; i < max_v_samp_factor; i++) {
            output_data[i] = new JSAMPLE[output_width];
            memset(output_data[i], 0, output_width * sizeof(JSAMPLE));
        }
    }

    void FreeInputData() {
        if (input_data) {
            for (int i = 0; i < max_v_samp_factor; i++) {
                delete[] input_data[i];
            }
            delete[] input_data;
            input_data = nullptr;
        }
    }

    void FreeOutputData() {
        if (output_data) {
            for (int i = 0; i < max_v_samp_factor; i++) {
                delete[] output_data[i];
            }
            delete[] output_data;
            output_data = nullptr;
        }
    }

    void InitializeInputData(const std::vector<std::vector<JSAMPLE>>& data) {
        for (size_t row = 0; row < data.size() && row < max_v_samp_factor; row++) {
            for (size_t col = 0; col < data[row].size() && col < downsampled_width; col++) {
                input_data[row][col] = data[row][col];
            }
        }
    }

    int max_v_samp_factor;
    JDIMENSION downsampled_width;
    JDIMENSION output_width;
    JSAMPARRAY input_data;
    JSAMPARRAY output_data;
};

TEST_F(H2V1FancyUpsampleTest, BasicFunctionality) {
    std::vector<std::vector<JSAMPLE>> test_input = {
        {10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120, 130, 140, 150, 160},
        {15, 25, 35, 45, 55, 65, 75, 85, 95, 105, 115, 125, 135, 145, 155, 165}
    };
    InitializeInputData(test_input);

    JSAMPARRAY output_ptr = output_data;
    h2v1_fancy_upsample(max_v_samp_factor, downsampled_width, input_data, &output_ptr);

    EXPECT_EQ(output_data[0][0], 10);
    
    EXPECT_EQ(output_data[0][1], 13);
    
    EXPECT_EQ(output_data[0][30], 157);
    EXPECT_EQ(output_data[0][31], 160);
    EXPECT_EQ(output_data[1][0], 15);
    EXPECT_EQ(output_data[1][31], 165);
}

TEST_F(H2V1FancyUpsampleTest, SingleRowUpsampling) {
    max_v_samp_factor = 1;
    FreeInputData();
    FreeOutputData();
    AllocateInputData();
    AllocateOutputData();
    
    std::vector<std::vector<JSAMPLE>> test_input = {
        {100, 150, 200, 250}
    };
    downsampled_width = 4;
    InitializeInputData(test_input);

    JSAMPARRAY output_ptr = output_data;
    h2v1_fancy_upsample(max_v_samp_factor, downsampled_width, input_data, &output_ptr);
    
    EXPECT_EQ(output_data[0][0], 100);    EXPECT_GT(output_data[0][1], 100);
    EXPECT_LT(output_data[0][1], 150);
    EXPECT_EQ(output_data[0][7], 250);}

TEST_F(H2V1FancyUpsampleTest, ExtremeValues) {
    std::vector<std::vector<JSAMPLE>> test_input = {
        {0, 255, 0, 255},
        {255, 0, 255, 0}
    };
    downsampled_width = 4;
    InitializeInputData(test_input);

    JSAMPARRAY output_ptr = output_data;
    h2v1_fancy_upsample(max_v_samp_factor, downsampled_width, input_data, &output_ptr);

    EXPECT_EQ(output_data[0][0], 0);    EXPECT_EQ(output_data[0][7], 255);    
    for (int col = 1; col < 7; col++) {
        EXPECT_GE(output_data[0][col], 0);
        EXPECT_LE(output_data[0][col], 255);
    }
    
    EXPECT_EQ(output_data[1][0], 255);
    EXPECT_EQ(output_data[1][7], 0);
}

TEST_F(H2V1FancyUpsampleTest, UniformValues) {
    std::vector<std::vector<JSAMPLE>> test_input = {
        {128, 128, 128, 128},
        {64, 64, 64, 64}
    };
    downsampled_width = 4;
    InitializeInputData(test_input);

    JSAMPARRAY output_ptr = output_data;
    h2v1_fancy_upsample(max_v_samp_factor, downsampled_width, input_data, &output_ptr);

    for (int col = 0; col < 8; col++) {
        EXPECT_EQ(output_data[0][col], 128);
        EXPECT_EQ(output_data[1][col], 64);
    }
}

TEST_F(H2V1FancyUpsampleTest, LinearGradient) {
    std::vector<std::vector<JSAMPLE>> test_input = {
        {0, 64, 128, 192},
        {32, 96, 160, 224}
    };
    downsampled_width = 4;
    InitializeInputData(test_input);

    JSAMPARRAY output_ptr = output_data;
    h2v1_fancy_upsample(max_v_samp_factor, downsampled_width, input_data, &output_ptr);

    EXPECT_EQ(output_data[0][0], 0);
    EXPECT_EQ(output_data[0][7], 192);
    EXPECT_EQ(output_data[1][0], 32);
    EXPECT_EQ(output_data[1][7], 224);

    for (int row = 0; row < 2; row++) {
        for (int col = 1; col < 7; col++) {
            EXPECT_GT(output_data[row][col], output_data[row][col-1]);
        }
    }
}

TEST_F(H2V1FancyUpsampleTest, LargeDataPerformance) {
    const int large_width = 64;
    const int large_output_width = 128;
    
    JSAMPARRAY large_input = new JSAMPROW[max_v_samp_factor];
    JSAMPARRAY large_output = new JSAMPROW[max_v_samp_factor];
    
    for (int i = 0; i < max_v_samp_factor; i++) {
        large_input[i] = new JSAMPLE[large_width];
        for (int j = 0; j < large_width; j++) {
            large_input[i][j] = (JSAMPLE)((i * large_width + j) % 256);
        }
        
        large_output[i] = new JSAMPLE[large_output_width];
        memset(large_output[i], 0, large_output_width * sizeof(JSAMPLE));
    }

    JSAMPARRAY output_ptr = large_output;
    h2v1_fancy_upsample(max_v_samp_factor, large_width, large_input, &output_ptr);

    EXPECT_EQ(large_output[0][0], large_input[0][0]);
    EXPECT_EQ(large_output[0][large_output_width-1], large_input[0][large_width-1]);

    for (int row = 0; row < max_v_samp_factor; row++) {
        for (int col = 0; col < large_output_width; col++) {
            EXPECT_GE(large_output[row][col], 0);
            EXPECT_LE(large_output[row][col], 255);
        }
    }

    for (int i = 0; i < max_v_samp_factor; i++) {
        delete[] large_input[i];
        delete[] large_output[i];
    }
    delete[] large_input;
    delete[] large_output;
}
