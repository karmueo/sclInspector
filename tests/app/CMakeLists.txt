# tests/app/CMakeLists.txt - Application layer tests
add_executable(app_tests
    services_test.cpp
)

target_link_libraries(app_tests PRIVATE
    GTest::gtest
    GTest::gtest_main
    app::services
)

include(GoogleTest)
gtest_discover_tests(app_tests)
