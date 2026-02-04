#include <gtest/gtest.h>

#include <tms.h>

#include "test_utils.h"

TEST(tms_stages_test, fst_stage_test) { // i wanna test convertion
    tms::internal::Mat<unsigned char, 3, 3> input{1, 2, 3, 4, 5, 6, 7, 8, 9};
    auto out = tms::decompress::fstStage(input);
    ASSERT_TRUE(MatEq(out,
        tms::internal::Mat<int, 3, 3>{109, 138, 263, 324, 425, 526, 587, 712, 741},
        0));
}

int main(int argc, char **argv) {
    testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}