# renderkernel/CMakeLists.txt - 3D rendering kernel
add_library(renderkernel
    src/Viewer3D.cpp
)

target_include_directories(renderkernel PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src/data/entities/include
)

target_link_libraries(renderkernel PUBLIC
    VTK::CommonCore
    VTK::FiltersCore
    VTK::FiltersSources
    VTK::RenderingCore
    VTK::RenderingOpenGL2
    kernel::cadkernel
    kernel::pckernel
    TKernel
    TKMath
    TKMesh
)

add_library(kernel::renderkernel ALIAS renderkernel)
