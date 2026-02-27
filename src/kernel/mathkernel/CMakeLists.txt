# mathkernel/CMakeLists.txt - Math computation kernel
add_library(mathkernel INTERFACE)

target_include_directories(mathkernel INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(mathkernel INTERFACE
    Eigen3::Eigen
)

add_library(kernel::mathkernel ALIAS mathkernel)
