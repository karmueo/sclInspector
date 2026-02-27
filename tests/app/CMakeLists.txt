# tests/app/CMakeLists.txt - Application layer tests
add_executable(app_tests
    services_test.cpp
    command_test.cpp
    selection_test.cpp
    transform_test.cpp
    interaction_test.cpp
    move_command_test.cpp
    drag_handler_test.cpp
)

target_link_libraries(app_tests PRIVATE
    GTest::gtest
    GTest::gtest_main
    app::services
)

include(GoogleTest)
gtest_discover_tests(app_tests)
