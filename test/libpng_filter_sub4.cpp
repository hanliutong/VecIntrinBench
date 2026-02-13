#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cstring>

extern void libpng_filter_sub4(unsigned char *row, int rowbytes);

static std::vector<unsigned char> RandomRow(int size)
{
    std::vector<unsigned char> row(size);
    for (auto& v : row)
    {
        v = static_cast<unsigned char>(rand() % 256);
    }
    return row;
}

void ReferenceFilterSub4(unsigned char *row, int rowbytes)
{
    unsigned int bpp = 4;
    for (int i = bpp; i < rowbytes; i++)
    {
        row[i] = (unsigned char)(((int)(row[i]) + (int)(row[i - bpp])) & 0xff);
    }
}

void TestFilterSub4(int rowbytes)
{
    auto row = RandomRow(rowbytes);
    
    std::vector<unsigned char> expected = row;
    ReferenceFilterSub4(expected.data(), rowbytes);

    libpng_filter_sub4(row.data(), rowbytes);

    for (int i = 0; i < rowbytes; ++i)
    {
        EXPECT_EQ(row[i], expected[i])
            << "Mismatch at index " << i;
    }
}

TEST(FilterSub4Test, BasicTest)
{
    TestFilterSub4(16);
    TestFilterSub4(32);
    TestFilterSub4(64);
}

TEST(FilterSub4Test, DifferentSizes)
{
    TestFilterSub4(256);
    TestFilterSub4(512);
    TestFilterSub4(1024);
    TestFilterSub4(4096);
}

TEST(FilterSub4Test, MinimalTest)
{
    std::vector<unsigned char> row = {10, 20, 30, 40, 50, 60, 70, 80};
    std::vector<unsigned char> expected = {10, 20, 30, 40, 60, 80, 100, 120};

    libpng_filter_sub4(row.data(), 8);

    for (size_t i = 0; i < row.size(); ++i)
    {
        EXPECT_EQ(row[i], expected[i])
            << "Mismatch at index " << i;
    }
}

TEST(FilterSub4Test, OverflowTest)
{
    std::vector<unsigned char> row = {200, 200, 200, 200, 100, 100, 100, 100};
    std::vector<unsigned char> expected = {200, 200, 200, 200, 44, 44, 44, 44};

    libpng_filter_sub4(row.data(), 8);

    for (size_t i = 0; i < row.size(); ++i)
    {
        EXPECT_EQ(row[i], expected[i])
            << "Mismatch at index " << i;
    }
}
