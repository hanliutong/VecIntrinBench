#include <gtest/gtest.h>
#include <vector>
#include <cstdint>
#include <complex>

typedef std::complex<int8_t> lv_8sc_t;
typedef std::complex<int16_t> lv_16sc_t;

extern void volk_8ic_x2_multiply_conjugate_16ic(lv_16sc_t* cVector,
                                                  const lv_8sc_t* aVector,
                                                  const lv_8sc_t* bVector,
                                                  unsigned int num_points);

static void reference_volk_8ic_x2_multiply_conjugate_16ic(lv_16sc_t* cVector,
                                                            const lv_8sc_t* aVector,
                                                            const lv_8sc_t* bVector,
                                                            unsigned int num_points)
{
    // Compute a * conj(b) in int16 precision to avoid int8 overflow
    for (unsigned int i = 0; i < num_points; i++) {
        int16_t ar = (int16_t)aVector[i].real();
        int16_t ai = (int16_t)aVector[i].imag();
        int16_t br = (int16_t)bVector[i].real();
        int16_t bi = (int16_t)bVector[i].imag();
        // a * conj(b) = (ar + ai*j) * (br - bi*j)
        // real = ar*br + ai*bi, imag = ai*br - ar*bi
        int16_t cr = (int16_t)(ar * br + ai * bi);
        int16_t ci = (int16_t)(ai * br - ar * bi);
        cVector[i] = lv_16sc_t(cr, ci);
    }
}

static void test_case(int n)
{
    std::vector<lv_8sc_t> a(n);
    std::vector<lv_8sc_t> b(n);
    std::vector<lv_16sc_t> result(n);
    std::vector<lv_16sc_t> ref(n);

    for (int i = 0; i < n; i++) {
        a[i] = lv_8sc_t(i % 100 - 50, (i * 2) % 100 - 50);
        b[i] = lv_8sc_t((i * 3) % 100 - 50, (i * 5) % 100 - 50);
    }

    reference_volk_8ic_x2_multiply_conjugate_16ic(ref.data(), a.data(), b.data(), n);
    volk_8ic_x2_multiply_conjugate_16ic(result.data(), a.data(), b.data(), n);

    for (int i = 0; i < n; i++) {
        EXPECT_EQ(result[i].real(), ref[i].real()) << "Mismatch at index " << i;
        EXPECT_EQ(result[i].imag(), ref[i].imag()) << "Mismatch at index " << i;
    }
}

TEST(volk_8ic_x2_multiply_conjugate_16ic_test, Size1)    { test_case(1); }
TEST(volk_8ic_x2_multiply_conjugate_16ic_test, Size7)    { test_case(7); }
TEST(volk_8ic_x2_multiply_conjugate_16ic_test, Size64)   { test_case(64); }
TEST(volk_8ic_x2_multiply_conjugate_16ic_test, Size1000) { test_case(1000); }
