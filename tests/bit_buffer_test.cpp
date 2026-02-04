#include <gtest/gtest.h>

#include "bit_buffer.h"

TEST(bit_buffer_test, variadic_contructor_test1) {
    tms::internal::BitBuffer<2> buff{0, 1, 2, 3, 1};
    ASSERT_EQ(buff.get<std::uint8_t>(0), 0);
    ASSERT_EQ(buff.get<std::uint8_t>(1), 1);
    ASSERT_EQ(buff.get<std::uint8_t>(2), 2);
    ASSERT_EQ(buff.get<std::uint8_t>(3), 3);
    ASSERT_EQ(buff.get<std::uint8_t>(4), 1);
}

TEST(bit_buffer_test, variadic_contructor_test2) {
    tms::internal::BitBuffer<2> buff{0, 1, 2, 7, 1};
    ASSERT_EQ(buff.get<std::uint8_t>(0), 0);
    ASSERT_EQ(buff.get<std::uint8_t>(1), 1);
    ASSERT_EQ(buff.get<std::uint8_t>(2), 2);
    ASSERT_EQ(buff.get<std::uint8_t>(3), 3);
    ASSERT_EQ(buff.get<std::uint8_t>(4), 1);
}

TEST(bit_buffer_test, from_array_test) {
    std::array<std::uint8_t, 5> arr{0, 1, 2, 3, 0};
    auto buff = tms::internal::BitBuffer<2>::fromNonPackedArray<std::uint8_t>(arr);
    for (std::size_t i = 0; i < 5; ++i) {
        ASSERT_EQ(buff.get<std::uint8_t>(i), arr[i]);
    }
}

TEST(bit_buffer_test, set_element_test) {
    std::array<std::uint8_t, 5> arr{0, 1, 2, 3, 0};
    auto buff = tms::internal::BitBuffer<2>::fromNonPackedArray<std::uint8_t>(arr);
    buff.set(1, std::uint8_t{7});
    arr[1] = 3;
    for (std::size_t i = 0; i < 5; ++i) {
        ASSERT_EQ(buff.get<std::uint8_t>(i), arr[i]);
    }
}

TEST(bit_buffer_test, larger_element_test) {
    std::array<std::uint16_t, 5> arr{900, 903, 888, 134, 52};
    auto buff = tms::internal::BitBuffer<10>::fromNonPackedArray<std::uint16_t>(arr);
    for (std::size_t i = 0; i < 5; ++i) {
        ASSERT_EQ(buff.get<std::uint16_t>(i), arr[i]);
    }
}

TEST(bit_buffer_test, larger_element_set_test) {
    std::array<std::uint16_t, 5> arr{900, 903, 888, 134, 52};
    auto buff = tms::internal::BitBuffer<10>::fromNonPackedArray<std::uint16_t>(arr);
    buff.set(1, std::uint16_t{0b1000000000000});
    arr[1] = 0;
    for (std::size_t i = 0; i < 5; ++i) {
        ASSERT_EQ(buff.get<std::uint16_t>(i), arr[i]);
    }
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}