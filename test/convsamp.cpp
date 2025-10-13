#include <gtest/gtest.h>
#include <vector>
#include <cstring>

typedef unsigned int JDIMENSION;
typedef unsigned char JSAMPLE;
typedef JSAMPLE *JSAMPROW;
typedef JSAMPROW *JSAMPARRAY;
typedef short DCTELEM;

#define DCTSIZE             8
#define DCTSIZE2            64
#define CENTERJSAMPLE    128

extern void convsamp(JSAMPARRAY sample_data, JDIMENSION start_col,
                    DCTELEM *workspace);

class ConvsampTest : public ::testing::Test {
protected:
    void SetUp() override {
        for (int row = 0; row < DCTSIZE; row++) {
            sample_data[row] = new JSAMPLE[16];            for (int col = 0; col < 16; col++) {
                sample_data[row][col] = (JSAMPLE)((row * 32 + col * 16) % 256);
            }
        }
        
        workspace = new DCTELEM[DCTSIZE2];
        memset(workspace, 0, DCTSIZE2 * sizeof(DCTELEM));
    }
    
    void TearDown() override {
        for (int row = 0; row < DCTSIZE; row++) {
            delete[] sample_data[row];
        }
        delete[] workspace;
    }
    
    JSAMPROW sample_data[DCTSIZE];
    DCTELEM *workspace;
};

TEST_F(ConvsampTest, BasicConversion) {
    convsamp(sample_data, 0, workspace);
    
    for (int row = 0; row < DCTSIZE; row++) {
        for (int col = 0; col < DCTSIZE; col++) {
            DCTELEM expected = (DCTELEM)(sample_data[row][col] - CENTERJSAMPLE);
            EXPECT_EQ(workspace[row * DCTSIZE + col], expected);
        }
    }
}

TEST_F(ConvsampTest, CenteredValues) {
    for (int row = 0; row < DCTSIZE; row++) {
        for (int col = 0; col < DCTSIZE; col++) {
            sample_data[row][col] = CENTERJSAMPLE;
        }
    }
    
    convsamp(sample_data, 0, workspace);
    
    for (int i = 0; i < DCTSIZE2; i++) {
        EXPECT_EQ(workspace[i], 0);
    }
}

TEST_F(ConvsampTest, ExtremeValues) {
    for (int row = 0; row < DCTSIZE; row++) {
        for (int col = 0; col < DCTSIZE; col++) {
            sample_data[row][col] = (row % 2 == 0) ? 0 : 255;
        }
    }
    
    convsamp(sample_data, 0, workspace);
    
    for (int row = 0; row < DCTSIZE; row++) {
        for (int col = 0; col < DCTSIZE; col++) {
            DCTELEM expected = (row % 2 == 0) ? -128 : 127;
            EXPECT_EQ(workspace[row * DCTSIZE + col], expected);
        }
    }
}

TEST_F(ConvsampTest, WithStartColumn) {
    convsamp(sample_data, 4, workspace);
    
    for (int row = 0; row < DCTSIZE; row++) {
        for (int col = 0; col < DCTSIZE; col++) {
            DCTELEM expected = (DCTELEM)(sample_data[row][col + 4] - CENTERJSAMPLE);
            EXPECT_EQ(workspace[row * DCTSIZE + col], expected);
        }
    }
}

TEST_F(ConvsampTest, PatternRecognition) {
    for (int row = 0; row < DCTSIZE; row++) {
        for (int col = 0; col < DCTSIZE; col++) {
            sample_data[row][col] = ((row + col) % 2 == 0) ? 64 : 192;
        }
    }
    
    convsamp(sample_data, 0, workspace);
    
    for (int row = 0; row < DCTSIZE; row++) {
        for (int col = 0; col < DCTSIZE; col++) {
            DCTELEM expected = ((row + col) % 2 == 0) ? -64 : 64;
            EXPECT_EQ(workspace[row * DCTSIZE + col], expected);
        }
    }
}
