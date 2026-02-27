# src/CMakeLists.txt - Main source directory
add_subdirectory(kernel)
add_subdirectory(data)
add_subdirectory(app)
add_subdirectory(ui)

# Main executable
set(MAIN_SOURCES
    main.cpp
)

add_executable(sclInspector ${MAIN_SOURCES})

target_link_libraries(sclInspector PRIVATE
    Qt5::Core
    Qt5::Widgets
    Qt5::OpenGL
    kernel::cadkernel
    kernel::pckernel
    kernel::renderkernel
    kernel::mathkernel
    data::entities
    app::services
    ui::widgets
)

# Install target
install(TARGETS sclInspector
    RUNTIME DESTINATION bin
)

# Copy resources if needed
