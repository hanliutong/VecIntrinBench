#include <gtest/gtest.h>
#include <cstdint>
#include <vector>
#include <cmath>
#include <cstring>

extern void quantsmooth_predict(const unsigned char* image, const unsigned char* image2,
                                  int stride, float* fbuf, int n);

// 内嵌的标量参考实现（用于对比测试）
#define DCTSIZE 8
#define CENTERJSAMPLE 128

static void quantsmooth_predict_ref(const unsigned char* image, const unsigned char* image2,
                          int stride, float* fbuf, int n) {
    for (int y = 0; y < n; y++) {
        for (int x = 0; x < n; x++) {
            int32_t sumA = 0, sumB = 0, sumAA = 0, sumAB = 0;
            float divN = 1.0f / 16, scale, a;
            
            #define M1(xx, yy) { \
	int a = image2[(y + yy) * stride + x + xx]; \
	int b = image[(y + yy) * stride + x + xx]; \
	sumA += a; sumAA += a * a; \
	sumB += b; sumAB += a * b; }
#define M2 sumA += sumA; sumB += sumB; \
	sumAA += sumAA; sumAB += sumAB;
			M1(0, 0) M2
			M1(0, -1) M1(-1, 0) M1(1, 0) M1(0, 1) M2
			M1(-1, -1) M1(1, -1) M1(-1, 1) M1(1, 1)
#undef M2
#undef M1
			sumAA = sumAA * 16 - sumA * sumA;
			sumAB = sumAB * 16 - sumA * sumB;
			scale = sumAA;
			if (sumAA) scale = sumAB / scale;
			scale = scale < -16.0f ? -16.0f : scale;
			scale = scale > 16.0f ? 16.0f : scale;
			a = ((image2[y * stride + x] * 16 - sumA) * scale + sumB) * divN;
			a = (a < 0 ? 0 : a) - CENTERJSAMPLE;
			fbuf[y * n + x] = a > CENTERJSAMPLE ? CENTERJSAMPLE : a;
		}
    }
}

class QuantsmoothPredictTest : public ::testing::Test {
protected:
    void SetUp() override {
        n = 8;
        size = n * n;
        stride = n + 2;
        image_size = (n + 2) * stride;
    }

    void TearDown() override {}

    int n, size, stride, image_size;
};

TEST_F(QuantsmoothPredictTest, UniformImage) {
    std::vector<unsigned char> image(image_size, 128);
    std::vector<unsigned char> image2(image_size, 128);
    std::vector<float> fbuf(size);
    std::vector<float> fbuf_ref(size);
    
    quantsmooth_predict(image.data() + stride + 1, image2.data() + stride + 1, stride, fbuf.data(), n);
    quantsmooth_predict_ref(image.data() + stride + 1, image2.data() + stride + 1, stride, fbuf_ref.data(), n);
    
    for (int i = 0; i < size; i++) {
        EXPECT_NEAR(fbuf[i], fbuf_ref[i], 1e-4f) << "Mismatch at index " << i;
    }
}

TEST_F(QuantsmoothPredictTest, ZeroImage) {
    std::vector<unsigned char> image(image_size, 0);
    std::vector<unsigned char> image2(image_size, 0);
    std::vector<float> fbuf(size);
    std::vector<float> fbuf_ref(size);
    
    quantsmooth_predict(image.data() + stride + 1, image2.data() + stride + 1, stride, fbuf.data(), n);
    quantsmooth_predict_ref(image.data() + stride + 1, image2.data() + stride + 1, stride, fbuf_ref.data(), n);
    
    for (int i = 0; i < size; i++) {
        EXPECT_NEAR(fbuf[i], fbuf_ref[i], 1e-4f) << "Mismatch at index " << i;
        EXPECT_FLOAT_EQ(fbuf[i], -128.0f);
    }
}

TEST_F(QuantsmoothPredictTest, MaxValueImage) {
    std::vector<unsigned char> image(image_size, 255);
    std::vector<unsigned char> image2(image_size, 255);
    std::vector<float> fbuf(size);
    std::vector<float> fbuf_ref(size);
    
    quantsmooth_predict(image.data() + stride + 1, image2.data() + stride + 1, stride, fbuf.data(), n);
    quantsmooth_predict_ref(image.data() + stride + 1, image2.data() + stride + 1, stride, fbuf_ref.data(), n);
    
    for (int i = 0; i < size; i++) {
        EXPECT_NEAR(fbuf[i], fbuf_ref[i], 1e-4f) << "Mismatch at index " << i;
    }
}

TEST_F(QuantsmoothPredictTest, GradientImage) {
    std::vector<unsigned char> image(image_size);
    std::vector<unsigned char> image2(image_size);
    std::vector<float> fbuf(size);
    std::vector<float> fbuf_ref(size);
    
    for (int y = 0; y < n + 2; y++) {
        for (int x = 0; x < stride; x++) {
            int idx = y * stride + x;
            image[idx] = (y * 25) % 256;
            image2[idx] = (x * 25) % 256;
        }
    }
    
    quantsmooth_predict(image.data() + stride + 1, image2.data() + stride + 1, stride, fbuf.data(), n);
    quantsmooth_predict_ref(image.data() + stride + 1, image2.data() + stride + 1, stride, fbuf_ref.data(), n);
    
    for (int i = 0; i < size; i++) {
        EXPECT_NEAR(fbuf[i], fbuf_ref[i], 1e-4f) << "Mismatch at index " << i;
    }
}

TEST_F(QuantsmoothPredictTest, CheckerboardPattern) {
    std::vector<unsigned char> image(image_size);
    std::vector<unsigned char> image2(image_size);
    std::vector<float> fbuf(size);
    std::vector<float> fbuf_ref(size);
    
    for (int y = 0; y < n + 2; y++) {
        for (int x = 0; x < stride; x++) {
            int idx = y * stride + x;
            image[idx] = ((x + y) % 2) ? 0 : 255;
            image2[idx] = ((x + y) % 2) ? 255 : 0;
        }
    }
    
    quantsmooth_predict(image.data() + stride + 1, image2.data() + stride + 1, stride, fbuf.data(), n);
    quantsmooth_predict_ref(image.data() + stride + 1, image2.data() + stride + 1, stride, fbuf_ref.data(), n);
    
    for (int i = 0; i < size; i++) {
        EXPECT_NEAR(fbuf[i], fbuf_ref[i], 1e-4f) << "Mismatch at index " << i;
    }
}

TEST_F(QuantsmoothPredictTest, CorrelatedImages) {
    std::vector<unsigned char> image(image_size);
    std::vector<unsigned char> image2(image_size);
    std::vector<float> fbuf(size);
    std::vector<float> fbuf_ref(size);
    
    for (int y = 0; y < n + 2; y++) {
        for (int x = 0; x < stride; x++) {
            int idx = y * stride + x;
            int val = (x * 10 + y * 5) % 256;
            image[idx] = val;
            image2[idx] = (val + 10) % 256;
        }
    }
    
    quantsmooth_predict(image.data() + stride + 1, image2.data() + stride + 1, stride, fbuf.data(), n);
    quantsmooth_predict_ref(image.data() + stride + 1, image2.data() + stride + 1, stride, fbuf_ref.data(), n);
    
    for (int i = 0; i < size; i++) {
        EXPECT_NEAR(fbuf[i], fbuf_ref[i], 1e-4f) << "Mismatch at index " << i;
    }
}

TEST_F(QuantsmoothPredictTest, RandomPattern) {
    std::vector<unsigned char> image(image_size);
    std::vector<unsigned char> image2(image_size);
    std::vector<float> fbuf(size);
    std::vector<float> fbuf_ref(size);
    
    for (int i = 0; i < image_size; i++) {
        image[i] = (i * 13 + 7) % 256;
        image2[i] = (i * 17 + 11) % 256;
    }
    
    quantsmooth_predict(image.data() + stride + 1, image2.data() + stride + 1, stride, fbuf.data(), n);
    quantsmooth_predict_ref(image.data() + stride + 1, image2.data() + stride + 1, stride, fbuf_ref.data(), n);
    
    for (int i = 0; i < size; i++) {
        EXPECT_NEAR(fbuf[i], fbuf_ref[i], 1e-4f) << "Mismatch at index " << i;
    }
}

TEST_F(QuantsmoothPredictTest, OutputRange) {
    std::vector<unsigned char> image(image_size);
    std::vector<unsigned char> image2(image_size);
    std::vector<float> fbuf(size);
    std::vector<float> fbuf_ref(size);
    
    for (int test = 0; test < 10; test++) {
        for (int i = 0; i < image_size; i++) {
            image[i] = (i * test * 3) % 256;
            image2[i] = (i * test * 7 + test) % 256;
        }
        
        quantsmooth_predict(image.data() + stride + 1, image2.data() + stride + 1, stride, fbuf.data(), n);
        quantsmooth_predict_ref(image.data() + stride + 1, image2.data() + stride + 1, stride, fbuf_ref.data(), n);
        
        for (int i = 0; i < size; i++) {
            EXPECT_NEAR(fbuf[i], fbuf_ref[i], 1e-4f) << "Test " << test << " failed at index " << i;
        }
    }
}
