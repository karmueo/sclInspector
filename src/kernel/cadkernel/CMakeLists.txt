# cadkernel/CMakeLists.txt - CAD geometry processing kernel
add_library(cadkernel
    src/CadImporter.cpp
)

target_include_directories(cadkernel PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_SOURCE_DIR}/src/data/entities/include
)

target_link_libraries(cadkernel PUBLIC
    TKernel
    TKBRep
    TKTopAlgo
    TKGeomBase
    TKDEIGES
    TKDESTEP
    TKDESTL
    TKMath
)

add_library(kernel::cadkernel ALIAS cadkernel)
