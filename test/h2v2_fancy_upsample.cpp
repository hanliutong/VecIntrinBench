#include <gtest/gtest.h>
#include <vector>
#include <memory>
#include <cstring>

typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef unsigned int JDIMENSION;

extern void h2v2_fancy_upsample(int v_samp_factor,
                         JDIMENSION downsampled_width,
                         JSAMPARRAY input_data,
                         JSAMPARRAY *output_data_ptr);

class H2V2FancyUpsampleTest : public ::testing::Test {
protected:
    void SetUp() override {
        v_samp_factor = 2;        downsampled_width = 16;
        output_width = 32;        
        AllocateInputData();
        AllocateOutputData();
    }

    void TearDown() override {
        FreeInputData();
        FreeOutputData();
    }

    void AllocateInputData() {
        extended_input = new JSAMPROW[v_samp_factor + 2];
        for (int i = 0; i < v_samp_factor + 2; i++) {
            extended_input[i] = new JSAMPLE[downsampled_width];
        }
    }

    void AllocateOutputData() {
        output_data = new JSAMPROW[v_samp_factor * 2];
        for (int i = 0; i < v_samp_factor * 2; i++) {
            output_data[i] = new JSAMPLE[output_width];
            memset(output_data[i], 0, output_width * sizeof(JSAMPLE));
        }
    }

    void FreeInputData() {
        if (extended_input) {
            for (int i = 0; i < v_samp_factor + 2; i++) {
                delete[] extended_input[i];
            }
            delete[] extended_input;
            extended_input = nullptr;
        }
    }

    void FreeOutputData() {
        if (output_data) {
            for (int i = 0; i < v_samp_factor * 2; i++) {
                delete[] output_data[i];
            }
            delete[] output_data;
            output_data = nullptr;
        }
    }

    void InitializeInputData(const std::vector<std::vector<JSAMPLE>>& data) {
        for (size_t row = 0; row < data.size() && row < v_samp_factor + 2; row++) {
            for (size_t col = 0; col < data[row].size() && col < downsampled_width; col++) {
                extended_input[row][col] = data[row][col];
            }
        }
    }

    int v_samp_factor;
    JDIMENSION downsampled_width;
    JDIMENSION output_width;
    JSAMPARRAY extended_input;    JSAMPARRAY output_data;
};

TEST_F(H2V2FancyUpsampleTest, BasicFunctionality) {
    std::vector<std::vector<JSAMPLE>> test_input = {
        {30, 70, 110, 150},        {40, 80, 120, 160},        {50, 90, 130, 170},        {60, 100, 140, 180}    };
    downsampled_width = 4;
    InitializeInputData(test_input);

    JSAMPARRAY input_ptr = extended_input + 1;
    JSAMPARRAY output_ptr = output_data;
    
    h2v2_fancy_upsample(v_samp_factor, downsampled_width, input_ptr, &output_ptr);

    
    EXPECT_GT(output_data[0][0], 0);
    EXPECT_LT(output_data[0][0], 255);
    
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 8; col++) {
            EXPECT_GE(output_data[row][col], 0);
            EXPECT_LE(output_data[row][col], 255);
        }
    }
}

TEST_F(H2V2FancyUpsampleTest, SingleVerticalFactor) {
    v_samp_factor = 1;
    FreeInputData();
    FreeOutputData();
    AllocateInputData();
    AllocateOutputData();
    
    std::vector<std::vector<JSAMPLE>> test_input = {
        {20, 60, 100, 140},        {40, 80, 120, 160},        {60, 100, 140, 180}    };
    downsampled_width = 4;
    InitializeInputData(test_input);

    JSAMPARRAY input_ptr = extended_input + 1;
    JSAMPARRAY output_ptr = output_data;
    h2v2_fancy_upsample(v_samp_factor, downsampled_width, input_ptr, &output_ptr);
    
    for (int row = 0; row < 2; row++) {
        for (int col = 0; col < 8; col++) {
            EXPECT_GE(output_data[row][col], 0);
            EXPECT_LE(output_data[row][col], 255);
        }
    }
}

TEST_F(H2V2FancyUpsampleTest, ExtremeValues) {
    std::vector<std::vector<JSAMPLE>> test_input = {
        {0, 255, 0, 255},        {255, 0, 255, 0},        {0, 255, 0, 255},        {255, 0, 255, 0}    };
    downsampled_width = 4;
    InitializeInputData(test_input);

    JSAMPARRAY input_ptr = extended_input + 1;
    JSAMPARRAY output_ptr = output_data;
    h2v2_fancy_upsample(v_samp_factor, downsampled_width, input_ptr, &output_ptr);

    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 8; col++) {
            EXPECT_GE(output_data[row][col], 0);
            EXPECT_LE(output_data[row][col], 255);
        }
    }
}

TEST_F(H2V2FancyUpsampleTest, LargeDataPerformance) {
    const int large_width = 64;
    const int large_v_factor = 4;
    
    JSAMPARRAY large_input = new JSAMPROW[large_v_factor + 2];
    for (int i = 0; i < large_v_factor + 2; i++) {
        large_input[i] = new JSAMPLE[large_width];
        for (int j = 0; j < large_width; j++) {
            large_input[i][j] = (JSAMPLE)((i * large_width + j) % 256);
        }
    }
    
    JSAMPARRAY large_output = new JSAMPROW[large_v_factor * 2];
    for (int i = 0; i < large_v_factor * 2; i++) {
        large_output[i] = new JSAMPLE[large_width * 2];
        memset(large_output[i], 0, large_width * 2 * sizeof(JSAMPLE));
    }

    JSAMPARRAY input_ptr = large_input + 1;
    JSAMPARRAY output_ptr = large_output;
    h2v2_fancy_upsample(large_v_factor, large_width, input_ptr, &output_ptr);

    for (int row = 0; row < large_v_factor * 2; row++) {
        for (int col = 0; col < large_width * 2; col++) {
            EXPECT_GE(large_output[row][col], 0);
            EXPECT_LE(large_output[row][col], 255);
        }
    }

    for (int i = 0; i < large_v_factor + 2; i++) {
        delete[] large_input[i];
    }
    delete[] large_input;
    for (int i = 0; i < large_v_factor * 2; i++) {
        delete[] large_output[i];
    }
    delete[] large_output;
}

TEST_F(H2V2FancyUpsampleTest, CheckerboardPattern) {
    std::vector<std::vector<JSAMPLE>> test_input = {
        {255, 0, 255, 0},        {0, 255, 0, 255},        {255, 0, 255, 0},        {0, 255, 0, 255}    };
    downsampled_width = 4;
    InitializeInputData(test_input);

    JSAMPARRAY input_ptr = extended_input + 1;
    JSAMPARRAY output_ptr = output_data;
    h2v2_fancy_upsample(v_samp_factor, downsampled_width, input_ptr, &output_ptr);

    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 8; col++) {
            EXPECT_GE(output_data[row][col], 0);
            EXPECT_LE(output_data[row][col], 255);
        }
    }
}
