# tests/data/CMakeLists.txt - Data layer tests
add_executable(data_tests
    entities_test.cpp
)

target_link_libraries(data_tests PRIVATE
    GTest::gtest
    GTest::gtest_main
    data::entities
)

include(GoogleTest)
gtest_discover_tests(data_tests)
