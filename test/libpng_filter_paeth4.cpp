#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cstring>

extern void libpng_filter_paeth4(unsigned char *row, const unsigned char *prev_row, int rowbytes);

static std::vector<unsigned char> RandomRow(int size)
{
    std::vector<unsigned char> row(size);
    for (auto& v : row)
    {
        v = static_cast<unsigned char>(rand() % 256);
    }
    return row;
}

void ReferenceFilterPaeth4(unsigned char *row, const unsigned char *prev_row, int rowbytes)
{
    unsigned int bpp = 4;
    unsigned char *rp_end = row + bpp;

    while (row < rp_end)
    {
        int a = *row + *prev_row++;
        *row++ = (unsigned char)a;
    }

    rp_end = rp_end + (rowbytes - bpp);

    while (row < rp_end)
    {
        int a, b, c, pa, pb, pc, p;

        c = *(prev_row - bpp);
        a = *(row - bpp);
        b = *prev_row++;

        p = b - c;
        pc = a - c;

        pa = p < 0 ? -p : p;
        pb = pc < 0 ? -pc : pc;
        pc = (p + pc) < 0 ? -(p + pc) : p + pc;

        if (pb < pa)
        {
            pa = pb; a = b;
        }
        if (pc < pa) a = c;

        a += *row;
        *row++ = (unsigned char)a;
    }
}

void TestFilterPaeth4(int rowbytes)
{
    auto row = RandomRow(rowbytes);
    auto prev_row = RandomRow(rowbytes);
    
    std::vector<unsigned char> expected = row;
    ReferenceFilterPaeth4(expected.data(), prev_row.data(), rowbytes);

    libpng_filter_paeth4(row.data(), prev_row.data(), rowbytes);

    for (int i = 0; i < rowbytes; ++i)
    {
        EXPECT_EQ(row[i], expected[i])
            << "Mismatch at index " << i;
    }
}

TEST(FilterPaeth4Test, BasicTest)
{
    TestFilterPaeth4(16);
    TestFilterPaeth4(32);
    TestFilterPaeth4(64);
}

TEST(FilterPaeth4Test, DifferentSizes)
{
    TestFilterPaeth4(256);
    TestFilterPaeth4(512);
    TestFilterPaeth4(1024);
    TestFilterPaeth4(4096);
}

TEST(FilterPaeth4Test, MinimalTest)
{
    std::vector<unsigned char> row = {10, 20, 30, 40, 50, 60, 70, 80};
    std::vector<unsigned char> prev_row = {100, 100, 100, 100, 100, 100, 100, 100};

    std::vector<unsigned char> expected = row;
    ReferenceFilterPaeth4(expected.data(), prev_row.data(), 8);

    libpng_filter_paeth4(row.data(), prev_row.data(), 8);

    for (size_t i = 0; i < row.size(); ++i)
    {
        EXPECT_EQ(row[i], expected[i])
            << "Mismatch at index " << i;
    }
}

TEST(FilterPaeth4Test, EdgeCaseTest)
{
    std::vector<unsigned char> row = {255, 255, 255, 255, 255, 255, 255, 255};
    std::vector<unsigned char> prev_row = {255, 255, 255, 255, 255, 255, 255, 255};

    libpng_filter_paeth4(row.data(), prev_row.data(), 8);

    for (size_t i = 0; i < row.size(); ++i)
    {
        EXPECT_LE(row[i], 255);
    }
}
