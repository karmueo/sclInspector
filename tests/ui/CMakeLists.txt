# tests/ui/CMakeLists.txt - UI layer tests
add_executable(ui_tests
    widgets_test.cpp
)

target_link_libraries(ui_tests PRIVATE
    GTest::gtest
    GTest::gtest_main
    ui::widgets
)

include(GoogleTest)
gtest_discover_tests(ui_tests)
