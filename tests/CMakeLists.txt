include(FetchContent)
FetchContent_Declare(googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG main
)
FetchContent_MakeAvailable(googletest)

function(add_test test_name)
    set(TARGET_NAME "${test_name}_test")
    add_executable(${TARGET_NAME}
        ${test_name}_test.cpp
    )
    set_target_properties(${TARGET_NAME}
        PROPERTIES
        CXX_STANDARD 14
        CXX_STANDARD_REQUIRED ON
        COMPILE_OPTIONS "-Wpedantic;-Wall;-Wextra"
    )
    target_link_libraries(${TARGET_NAME}
        PUBLIC
        GTest::gtest_main
        libTMS
    )
endfunction()

add_test(mat)
add_test(tms_stages)
add_test(decomp)
add_test(bit_buffer)