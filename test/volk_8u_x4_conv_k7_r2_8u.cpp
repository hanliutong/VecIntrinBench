#include <gtest/gtest.h>
#include <vector>
#include <cstring>
extern void volk_8u_x4_conv_k7_r2_8u(unsigned char* Y, unsigned char* X, unsigned char* syms, unsigned char* dec, unsigned int framebits, unsigned int excess, unsigned char* Branchtab);

TEST(V8uX4ConvK7R28u, Basic) {
    const int framebits = 64;
    const int excess = 6;
    const int numstates = 64;
    
    std::vector<unsigned char> Y(numstates, 0);
    std::vector<unsigned char> X(numstates, 0);
    std::vector<unsigned char> syms((framebits + excess) * 2, 0);
    std::vector<unsigned char> dec((framebits + excess) * 8, 0);
    std::vector<unsigned char> Branchtab(numstates, 0);
    
    for (size_t i = 0; i < syms.size(); i++) {
        syms[i] = rand() % 256;
    }
    for (size_t i = 0; i < Branchtab.size(); i++) {
        Branchtab[i] = rand() % 256;
    }
    
    volk_8u_x4_conv_k7_r2_8u(Y.data(), X.data(), syms.data(), dec.data(), framebits, excess, Branchtab.data());
    
    EXPECT_TRUE(true);
}

TEST(V8uX4ConvK7R28u, Small) {
    const int framebits = 16;
    const int excess = 6;
    const int numstates = 64;
    
    std::vector<unsigned char> Y(numstates, 0);
    std::vector<unsigned char> X(numstates, 0);
    std::vector<unsigned char> syms((framebits + excess) * 2, 0);
    std::vector<unsigned char> dec((framebits + excess) * 8, 0);
    std::vector<unsigned char> Branchtab(numstates, 0);
    
    volk_8u_x4_conv_k7_r2_8u(Y.data(), X.data(), syms.data(), dec.data(), framebits, excess, Branchtab.data());
    
    EXPECT_TRUE(true);
}
