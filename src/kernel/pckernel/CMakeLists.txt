# pckernel/CMakeLists.txt - Point cloud processing kernel
add_library(pckernel
    src/PointCloudImporter.cpp
)

target_include_directories(pckernel PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src/data/entities/include
)

target_link_libraries(pckernel PUBLIC
    pcl_common
    pcl_io
    pcl_filters
    pcl_registration
    Eigen3::Eigen
    TKernel
    TKMath
)

add_library(kernel::pckernel ALIAS pckernel)
