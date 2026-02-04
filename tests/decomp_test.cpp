#include <gtest/gtest.h>

#include <decompressor.h>

TEST(decomp_test, basicTest) {
    std::size_t lineSize = 10;
    std::size_t lineCount = 10;
    std::vector<std::uint8_t> compressedBuffer(lineSize * lineCount * 2 / 8);
    const auto result =
        tms::decompress::decompressHoleImage(compressedBuffer, lineSize);
    ASSERT_EQ(result.size(), (lineSize - 4) * (lineCount - 4));
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}