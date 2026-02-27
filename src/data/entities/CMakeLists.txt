# data/entities/CMakeLists.txt - Entity definitions
add_library(entities
    src/CadEntity.cpp
    src/PointCloudEntity.cpp
)

target_include_directories(entities PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(entities PUBLIC
    kernel::cadkernel
    kernel::pckernel
    TKernel
    TKMath
)
