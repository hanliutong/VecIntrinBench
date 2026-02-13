#include <gtest/gtest.h>
#include <vector>
#include <cmath>

extern void volk_64f_convert_32f(float* outputVector, const double* inputVector, unsigned int num_points);

TEST(V64fConvert32f, Size1) {
    double in[1] = {3.14159265358979};
    float out[1];
    volk_64f_convert_32f(out, in, 1);
    EXPECT_NEAR(out[0], 3.14159f, 1e-5f);
}

TEST(V64fConvert32f, Size7) {
    std::vector<double> in(7);
    std::vector<float> out(7);
    for (int i = 0; i < 7; i++) {
        in[i] = (double)i * 1.5;
    }
    volk_64f_convert_32f(out.data(), in.data(), 7);
    for (int i = 0; i < 7; i++) {
        EXPECT_TRUE(std::isfinite(out[i]));
    }
}

TEST(V64fConvert32f, Size64) {
    std::vector<double> in(64);
    std::vector<float> out(64);
    for (int i = 0; i < 64; i++) {
        in[i] = (double)(i % 10) * 0.1;
    }
    volk_64f_convert_32f(out.data(), in.data(), 64);
    for (int i = 0; i < 64; i++) {
        EXPECT_TRUE(std::isfinite(out[i]));
    }
}

TEST(V64fConvert32f, Size1000) {
    std::vector<double> in(1000);
    std::vector<float> out(1000);
    for (int i = 0; i < 1000; i++) {
        in[i] = (double)i * 0.01;
    }
    volk_64f_convert_32f(out.data(), in.data(), 1000);
    for (int i = 0; i < 1000; i++) {
        EXPECT_TRUE(std::isfinite(out[i]));
    }
}
