# app/CMakeLists.txt - Application layer
add_subdirectory(services)

add_library(app INTERFACE)

target_include_directories(app INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(app INTERFACE
    services
    data::entities
    Qt5::Core
)
