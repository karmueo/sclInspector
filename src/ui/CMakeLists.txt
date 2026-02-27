# ui/CMakeLists.txt - Presentation layer
add_subdirectory(widgets)

add_library(ui INTERFACE)

target_include_directories(ui INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(ui INTERFACE
    widgets
    kernel::renderkernel
    Qt5::Widgets
    Qt5::OpenGL
)
