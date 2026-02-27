# data/CMakeLists.txt - Data layer
add_subdirectory(entities)

add_library(data INTERFACE)

target_include_directories(data INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(data INTERFACE
    entities
)

add_library(data::entities ALIAS entities)
