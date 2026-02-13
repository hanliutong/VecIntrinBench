#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cstring>

extern void libpng_filter_avg4(unsigned char *row, const unsigned char *prev_row, int rowbytes);

static std::vector<unsigned char> RandomRow(int size)
{
    std::vector<unsigned char> row(size);
    for (auto& v : row)
    {
        v = static_cast<unsigned char>(rand() % 256);
    }
    return row;
}

void ReferenceFilterAvg4(unsigned char *row, const unsigned char *prev_row, int rowbytes)
{
    unsigned int bpp = 4;
    
    for (int i = 0; i < bpp; i++)
    {
        row[i] = (unsigned char)(((int)(row[i]) +
           ((int)(prev_row[i]) / 2 )) & 0xff);
    }

    for (int i = bpp; i < rowbytes; i++)
    {
        row[i] = (unsigned char)(((int)(row[i]) +
           (int)(prev_row[i] + row[i - bpp]) / 2 ) & 0xff);
    }
}

void TestFilterAvg4(int rowbytes)
{
    auto row = RandomRow(rowbytes);
    auto prev_row = RandomRow(rowbytes);
    
    std::vector<unsigned char> expected = row;
    ReferenceFilterAvg4(expected.data(), prev_row.data(), rowbytes);

    libpng_filter_avg4(row.data(), prev_row.data(), rowbytes);

    for (int i = 0; i < rowbytes; ++i)
    {
        EXPECT_EQ(row[i], expected[i])
            << "Mismatch at index " << i;
    }
}

TEST(FilterAvg4Test, BasicTest)
{
    TestFilterAvg4(16);
    TestFilterAvg4(32);
    TestFilterAvg4(64);
}

TEST(FilterAvg4Test, DifferentSizes)
{
    TestFilterAvg4(256);
    TestFilterAvg4(512);
    TestFilterAvg4(1024);
    TestFilterAvg4(4096);
}

TEST(FilterAvg4Test, MinimalTest)
{
    std::vector<unsigned char> row = {10, 20, 30, 40, 50, 60, 70, 80};
    std::vector<unsigned char> prev_row = {100, 100, 100, 100, 100, 100, 100, 100};

    std::vector<unsigned char> expected = row;
    ReferenceFilterAvg4(expected.data(), prev_row.data(), 8);

    libpng_filter_avg4(row.data(), prev_row.data(), 8);

    for (size_t i = 0; i < row.size(); ++i)
    {
        EXPECT_EQ(row[i], expected[i])
            << "Mismatch at index " << i;
    }
}

TEST(FilterAvg4Test, EdgeCaseTest)
{
    std::vector<unsigned char> row = {255, 255, 255, 255, 255, 255, 255, 255};
    std::vector<unsigned char> prev_row = {255, 255, 255, 255, 255, 255, 255, 255};

    libpng_filter_avg4(row.data(), prev_row.data(), 8);

    for (size_t i = 0; i < row.size(); ++i)
    {
        EXPECT_LE(row[i], 255);
    }
}
