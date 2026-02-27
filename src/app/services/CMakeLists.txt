# app/services/CMakeLists.txt - Application services
add_library(services
    src/ImportService.cpp
    src/CommandManager.cpp
    src/SelectionService.cpp
    src/TransformService.cpp
    src/InteractionStateMachine.cpp
    src/CmdMoveEntity.cpp
    src/AxisConstraintSolver.cpp
    src/SnapCalculator.cpp
    src/DragInteractionHandler.cpp
)

target_include_directories(services PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(services PUBLIC
    data::entities
    kernel::cadkernel
    kernel::pckernel
    Qt5::Core
)

add_library(app::services ALIAS services)
