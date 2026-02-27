# tests/kernel/CMakeLists.txt - Kernel layer tests
add_executable(kernel_tests
    cadkernel_test.cpp
    pckernel_test.cpp
    mathkernel_test.cpp
)

target_link_libraries(kernel_tests PRIVATE
    GTest::gtest
    GTest::gtest_main
    kernel::cadkernel
    kernel::pckernel
    kernel::mathkernel
    data::entities
)

include(GoogleTest)
gtest_discover_tests(kernel_tests)
