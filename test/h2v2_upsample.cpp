#include <gtest/gtest.h>
#include <vector>
#include <memory>
#include <cstring>

typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef unsigned int JDIMENSION;

extern void h2v2_upsample(int v_samp_factor,
                   JDIMENSION output_width,
                   JSAMPARRAY input_data,
                   JSAMPARRAY *output_data_ptr);

class H2V2UpsampleTest : public ::testing::Test {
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
        input_data = new JSAMPROW[1];
        input_data[0] = new JSAMPLE[downsampled_width];
    }

    void AllocateOutputData() {
        output_data = new JSAMPROW[v_samp_factor];
        for (int i = 0; i < v_samp_factor; i++) {
            output_data[i] = new JSAMPLE[output_width];
            memset(output_data[i], 0, output_width * sizeof(JSAMPLE));
        }
    }

    void FreeInputData() {
        if (input_data) {
            delete[] input_data[0];
            delete[] input_data;
            input_data = nullptr;
        }
    }

    void FreeOutputData() {
        if (output_data) {
            for (int i = 0; i < v_samp_factor; i++) {
                delete[] output_data[i];
            }
            delete[] output_data;
            output_data = nullptr;
        }
    }

    void InitializeInputData(const std::vector<JSAMPLE>& data) {
        for (size_t col = 0; col < data.size() && col < downsampled_width; col++) {
            input_data[0][col] = data[col];
        }
    }

    int v_samp_factor;
    JDIMENSION downsampled_width;
    JDIMENSION output_width;
    JSAMPARRAY input_data;
    JSAMPARRAY output_data;
};

TEST_F(H2V2UpsampleTest, BasicFunctionality) {
    std::vector<JSAMPLE> test_input = {10, 20, 30, 40, 50, 60, 70, 80, 90, 100, 110, 120, 130, 140, 150, 160};
    InitializeInputData(test_input);

    JSAMPARRAY output_ptr = output_data;
    h2v2_upsample(v_samp_factor, output_width, input_data, &output_ptr);

    
    for (int row = 0; row < v_samp_factor; row++) {
        EXPECT_EQ(output_data[row][0], 10);
        EXPECT_EQ(output_data[row][1], 10);
        EXPECT_EQ(output_data[row][2], 20);
        EXPECT_EQ(output_data[row][3], 20);
        EXPECT_EQ(output_data[row][4], 30);
        EXPECT_EQ(output_data[row][5], 30);
        
        EXPECT_EQ(output_data[row][30], 160);
        EXPECT_EQ(output_data[row][31], 160);
    }
}

TEST_F(H2V2UpsampleTest, ExtremeValues) {
    std::vector<JSAMPLE> test_input = {0, 255, 0, 255};
    downsampled_width = 4;
    InitializeInputData(test_input);

    JSAMPARRAY output_ptr = output_data;
    h2v2_upsample(v_samp_factor, 8, input_data, &output_ptr);

    for (int row = 0; row < v_samp_factor; row++) {
        EXPECT_EQ(output_data[row][0], 0);
        EXPECT_EQ(output_data[row][1], 0);
        EXPECT_EQ(output_data[row][2], 255);
        EXPECT_EQ(output_data[row][3], 255);
        EXPECT_EQ(output_data[row][4], 0);
        EXPECT_EQ(output_data[row][5], 0);
        EXPECT_EQ(output_data[row][6], 255);
        EXPECT_EQ(output_data[row][7], 255);
    }
}

TEST_F(H2V2UpsampleTest, UniformValues) {
    std::vector<JSAMPLE> test_input = {128, 128, 128, 128};
    downsampled_width = 4;
    InitializeInputData(test_input);

    JSAMPARRAY output_ptr = output_data;
    h2v2_upsample(v_samp_factor, 8, input_data, &output_ptr);

    for (int row = 0; row < v_samp_factor; row++) {
        for (int col = 0; col < 8; col++) {
            EXPECT_EQ(output_data[row][col], 128);
        }
    }
}

TEST_F(H2V2UpsampleTest, LargeDataPerformance) {
    const int large_width = 64;
    const int large_output_width = 128;
    
    JSAMPARRAY large_input = new JSAMPROW[1];
    large_input[0] = new JSAMPLE[large_width];
    
    for (int j = 0; j < large_width; j++) {
        large_input[0][j] = (JSAMPLE)(j % 256);
    }
    
    JSAMPARRAY large_output = new JSAMPROW[v_samp_factor];
    for (int i = 0; i < v_samp_factor; i++) {
        large_output[i] = new JSAMPLE[large_output_width];
        memset(large_output[i], 0, large_output_width * sizeof(JSAMPLE));
    }

    JSAMPARRAY output_ptr = large_output;
    h2v2_upsample(v_samp_factor, large_output_width, large_input, &output_ptr);

    for (int row = 0; row < v_samp_factor; row++) {
        EXPECT_EQ(large_output[row][0], large_input[0][0]);
        EXPECT_EQ(large_output[row][1], large_input[0][0]);
        EXPECT_EQ(large_output[row][large_output_width-2], large_input[0][large_width-1]);
        EXPECT_EQ(large_output[row][large_output_width-1], large_input[0][large_width-1]);
    }

    delete[] large_input[0];
    delete[] large_input;
    for (int i = 0; i < v_samp_factor; i++) {
        delete[] large_output[i];
    }
    delete[] large_output;
}
