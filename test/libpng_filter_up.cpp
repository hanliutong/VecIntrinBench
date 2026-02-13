#include <gtest/gtest.h>
#include <vector>
#include <cstdlib>
#include <cstring>

extern void libpng_filter_up(unsigned char *row, const unsigned char *prev_row, int rowbytes);

static std::vector<unsigned char> RandomRow(int size)
{
    std::vector<unsigned char> row(size);
    for (auto& v : row)
    {
        v = static_cast<unsigned char>(rand() % 256);
    }
    return row;
}

void ReferenceFilterUp(unsigned char *row, const unsigned char *prev_row, int rowbytes)
{
    for (int i = 0; i < rowbytes; i++)
    {
        row[i] = (unsigned char)(((int)(row[i]) + (int)(prev_row[i])) & 0xff);
    }
}

void TestFilterUp(int rowbytes)
{
    auto row = RandomRow(rowbytes);
    auto prev_row = RandomRow(rowbytes);
    
    std::vector<unsigned char> expected = row;
    ReferenceFilterUp(expected.data(), prev_row.data(), rowbytes);

    libpng_filter_up(row.data(), prev_row.data(), rowbytes);

    for (int i = 0; i < rowbytes; ++i)
    {
        EXPECT_EQ(row[i], expected[i])
            << "Mismatch at index " << i;
    }
}

TEST(FilterUpTest, BasicTest)
{
    TestFilterUp(16);
    TestFilterUp(32);
    TestFilterUp(64);
}

TEST(FilterUpTest, DifferentSizes)
{
    TestFilterUp(256);
    TestFilterUp(512);
    TestFilterUp(1024);
    TestFilterUp(2048);
}

TEST(FilterUpTest, OddSizes)
{
    TestFilterUp(15);
    TestFilterUp(31);
    TestFilterUp(63);
    TestFilterUp(127);
    TestFilterUp(255);
}

TEST(FilterUpTest, OverflowTest)
{
    std::vector<unsigned char> row = {255, 128, 64, 32};
    std::vector<unsigned char> prev_row = {255, 128, 192, 224};
    std::vector<unsigned char> expected = {254, 0, 0, 0};

    libpng_filter_up(row.data(), prev_row.data(), 4);

    for (size_t i = 0; i < row.size(); ++i)
    {
        EXPECT_EQ(row[i], expected[i])
            << "Mismatch at index " << i;
    }
}
