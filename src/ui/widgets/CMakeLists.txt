# ui/widgets/CMakeLists.txt - UI widgets
add_library(widgets
    MainWindow.cpp
    ViewerWidget.cpp
)

target_include_directories(widgets PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(widgets PUBLIC
    Qt5::Widgets
    Qt5::OpenGL
    app::services
    data::entities
    kernel::renderkernel
    VTK::GUISupportQt
    VTK::RenderingCore
    VTK::RenderingOpenGL2
    VTK::InteractionStyle
)

add_library(ui::widgets ALIAS widgets)
