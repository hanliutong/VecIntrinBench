#include <gtest/gtest.h>
#include <cstdint>
#include <vector>
#include <cmath>
#include <cstring>

extern void quantsmooth_fdct_clamp(short* coef, const unsigned short* quantval, const float* buf, int n);

// 内嵌的标量参考实现（用于对比测试）
#define DCTSIZE 8
#define DCTSIZE2 64

static void quantsmooth_fdct_clamp_ref(short* coef, const unsigned short* quantval, const float* buf, int n) {
    for (int x = 0; x < n * n; x++) {
        int div = quantval[x];
        int coef1 = coef[x];
        int a0 = (int16_t)quantval[x + DCTSIZE2];
        int qshr = (int16_t)quantval[x + DCTSIZE2 * 2];
        a0 = (a0 * coef1 >> 16) + coef1;
        a0 = (-a0 * qshr + 0x4000) >> 15;
        a0 *= div;
        
        int d0 = (div - 1) >> 1;
        int d1 = div >> 1;
        int dh = a0 + (a0 < 0 ? d1 : d0);
        int dl = a0 - (a0 > 0 ? d1 : d0);
        
        int add = (int)(buf[x] + (buf[x] < 0 ? -0.5f : 0.5f));
        if (add > dh) add = dh;
        if (add < dl) add = dl;
        coef[x] = add;
    }
}

class QuantsmoothFdctClampTest : public ::testing::Test {
protected:
    void SetUp() override {
        n = 8;
        size = n * n;
    }

    void TearDown() override {}

    int n, size;
};

TEST_F(QuantsmoothFdctClampTest, BasicTest) {
    std::vector<short> coef(size);
    std::vector<unsigned short> quantval(size * 3);
    std::vector<float> buf(size);
    
    for (int i = 0; i < size; i++) {
        coef[i] = (i % 5) - 2;
        quantval[i] = 16;
        quantval[i + size] = 16384;
        quantval[i + size * 2] = 4096;
        buf[i] = (float)(i % 7) - 3.0f;
    }
    
    // 准备参考实现的输入数据（拷贝）
    std::vector<short> coef_ref = coef;
    
    // 调用两个实现
    quantsmooth_fdct_clamp(coef.data(), quantval.data(), buf.data(), n);
    quantsmooth_fdct_clamp_ref(coef_ref.data(), quantval.data(), buf.data(), n);
    
    // 逐元素比较结果
    for (int i = 0; i < size; i++) {
        EXPECT_EQ(coef[i], coef_ref[i]) << "Mismatch at index " << i;
    }
}

TEST_F(QuantsmoothFdctClampTest, ZeroInput) {
    std::vector<short> coef(size, 0);
    std::vector<unsigned short> quantval(size * 3);
    std::vector<float> buf(size, 0.0f);
    
    for (int i = 0; i < size; i++) {
        quantval[i] = 8;
        quantval[i + size] = 16384;
        quantval[i + size * 2] = 4096;
    }
    
    // 准备参考实现的输入数据
    std::vector<short> coef_ref = coef;
    
    quantsmooth_fdct_clamp(coef.data(), quantval.data(), buf.data(), n);
    quantsmooth_fdct_clamp_ref(coef_ref.data(), quantval.data(), buf.data(), n);
    
    for (int i = 0; i < size; i++) {
        EXPECT_EQ(coef[i], coef_ref[i]) << "Mismatch at index " << i;
        EXPECT_EQ(coef[i], 0) << "Should be 0 at index " << i;
    }
}

TEST_F(QuantsmoothFdctClampTest, PositiveValues) {
    std::vector<short> coef(size);
    std::vector<unsigned short> quantval(size * 3);
    std::vector<float> buf(size);
    
    for (int i = 0; i < size; i++) {
        coef[i] = 5;
        quantval[i] = 10;
        quantval[i + size] = 16384;
        quantval[i + size * 2] = 4096;
        buf[i] = 10.5f;
    }
    
    std::vector<short> coef_ref = coef;
    
    quantsmooth_fdct_clamp(coef.data(), quantval.data(), buf.data(), n);
    quantsmooth_fdct_clamp_ref(coef_ref.data(), quantval.data(), buf.data(), n);
    
    for (int i = 0; i < size; i++) {
        EXPECT_EQ(coef[i], coef_ref[i]) << "Mismatch at index " << i;
    }
}

TEST_F(QuantsmoothFdctClampTest, NegativeValues) {
    std::vector<short> coef(size);
    std::vector<unsigned short> quantval(size * 3);
    std::vector<float> buf(size);
    
    for (int i = 0; i < size; i++) {
        coef[i] = -5;
        quantval[i] = 10;
        quantval[i + size] = 16384;
        quantval[i + size * 2] = 4096;
        buf[i] = -10.5f;
    }
    
    std::vector<short> coef_ref = coef;
    
    quantsmooth_fdct_clamp(coef.data(), quantval.data(), buf.data(), n);
    quantsmooth_fdct_clamp_ref(coef_ref.data(), quantval.data(), buf.data(), n);
    
    for (int i = 0; i < size; i++) {
        EXPECT_EQ(coef[i], coef_ref[i]) << "Mismatch at index " << i;
    }
}

TEST_F(QuantsmoothFdctClampTest, MixedValues) {
    std::vector<short> coef(size);
    std::vector<unsigned short> quantval(size * 3);
    std::vector<float> buf(size);
    
    for (int i = 0; i < size; i++) {
        coef[i] = (i % 2) ? 3 : -3;
        quantval[i] = 8 + (i % 4);
        quantval[i + size] = 16384;
        quantval[i + size * 2] = 4096;
        buf[i] = ((i % 2) ? 5.3f : -5.3f);
    }
    
    std::vector<short> coef_ref = coef;
    
    quantsmooth_fdct_clamp(coef.data(), quantval.data(), buf.data(), n);
    quantsmooth_fdct_clamp_ref(coef_ref.data(), quantval.data(), buf.data(), n);
    
    for (int i = 0; i < size; i++) {
        EXPECT_EQ(coef[i], coef_ref[i]) << "Mismatch at index " << i;
    }
}

TEST_F(QuantsmoothFdctClampTest, DifferentQuantvals) {
    for (int q = 1; q <= 32; q *= 2) {
        std::vector<short> coef(size);
        std::vector<unsigned short> quantval(size * 3);
        std::vector<float> buf(size);
        
        for (int i = 0; i < size; i++) {
            coef[i] = i % 10 - 5;
            quantval[i] = q;
            quantval[i + size] = 16384;
            quantval[i + size * 2] = 4096;
            buf[i] = (float)(i % 15) - 7.0f;
        }
        
        std::vector<short> coef_ref = coef;
        
        quantsmooth_fdct_clamp(coef.data(), quantval.data(), buf.data(), n);
        quantsmooth_fdct_clamp_ref(coef_ref.data(), quantval.data(), buf.data(), n);
        
        for (int i = 0; i < size; i++) {
            EXPECT_EQ(coef[i], coef_ref[i]) << "Mismatch at index " << i << " with quantval=" << q;
        }
    }
}

TEST_F(QuantsmoothFdctClampTest, BoundaryFloatValues) {
    std::vector<short> coef(size);
    std::vector<unsigned short> quantval(size * 3);
    std::vector<float> buf(size);
    
    for (int i = 0; i < size; i++) {
        coef[i] = 0;
        quantval[i] = 16;
        quantval[i + size] = 16384;
        quantval[i + size * 2] = 4096;
    }
    
    buf[0] = 0.49f;
    buf[1] = -0.49f;
    buf[2] = 0.51f;
    buf[3] = -0.51f;
    buf[4] = 100.0f;
    buf[5] = -100.0f;
    
    for (int i = 6; i < size; i++) {
        buf[i] = 0.0f;
    }
    
    std::vector<short> coef_ref = coef;
    
    quantsmooth_fdct_clamp(coef.data(), quantval.data(), buf.data(), n);
    quantsmooth_fdct_clamp_ref(coef_ref.data(), quantval.data(), buf.data(), n);
    
    for (int i = 0; i < size; i++) {
        EXPECT_EQ(coef[i], coef_ref[i]) << "Mismatch at index " << i;
    }
}

TEST_F(QuantsmoothFdctClampTest, ClampingBehavior) {
    std::vector<short> coef(size);
    std::vector<unsigned short> quantval(size * 3);
    std::vector<float> buf(size);
    
    for (int i = 0; i < size; i++) {
        coef[i] = 10;
        quantval[i] = 5;
        quantval[i + size] = 16384;
        quantval[i + size * 2] = 4096;
        buf[i] = 1000.0f;
    }
    
    std::vector<short> coef_ref = coef;
    
    quantsmooth_fdct_clamp(coef.data(), quantval.data(), buf.data(), n);
    quantsmooth_fdct_clamp_ref(coef_ref.data(), quantval.data(), buf.data(), n);
    
    for (int i = 0; i < size; i++) {
        EXPECT_EQ(coef[i], coef_ref[i]) << "Mismatch at index " << i;
    }
}
