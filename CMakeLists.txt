cmake_minimum_required(VERSION 3.20)
project(sclInspector VERSION 1.0.0 LANGUAGES C CXX)

# C++17 standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Export compile_commands.json for IDE support
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# RPATH settings - exclude miniconda to avoid libstdc++ version mismatch
set(CMAKE_INSTALL_RPATH_USE_LINK_PATH TRUE)
set(CMAKE_BUILD_RPATH "/usr/local/lib:/usr/lib/x86_64-linux-gnu")
set(CMAKE_INSTALL_RPATH "/usr/local/lib:/usr/lib/x86_64-linux-gnu")

# Qt5 settings (system VTK is built with Qt5)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt5
find_package(Qt5 REQUIRED COMPONENTS Core Widgets OpenGL)

# Find OpenCASCADE
set(OCCT_DIR "/home/tl/work/sclInspector/OCCT")
find_package(OpenCASCADE REQUIRED)

# Find PCL
find_package(PCL 1.14 REQUIRED COMPONENTS common io filters registration)

# Find VTK
find_package(VTK 9.1 REQUIRED)

# Find Eigen3
find_package(Eigen3 REQUIRED)

# Use system GTest directly (avoid miniconda version mismatch)
set(GTest_FOUND TRUE)
set(GTest_INCLUDE_DIR "/usr/include")
set(GTest_LIBRARY "/usr/lib/x86_64-linux-gnu/libgtest.a")
set(GTest_MAIN_LIBRARY "/usr/lib/x86_64-linux-gnu/libgtest_main.a")

# Create imported targets for GTest
add_library(GTest::gtest STATIC IMPORTED)
set_target_properties(GTest::gtest PROPERTIES
    IMPORTED_LOCATION "${GTest_LIBRARY}"
    IMPORTED_INCLUDE_DIRECTORIES "${GTest_INCLUDE_DIR}"
)

add_library(GTest::gtest_main STATIC IMPORTED)
set_target_properties(GTest::gtest_main PROPERTIES
    IMPORTED_LOCATION "${GTest_MAIN_LIBRARY}"
    IMPORTED_INCLUDE_DIRECTORIES "${GTest_INCLUDE_DIR}"
    IMPORTED_LINK_INTERFACE_LIBRARIES "GTest::gtest"
)

# Enable testing
enable_testing()

# Add subdirectories
add_subdirectory(src)
add_subdirectory(tests)

# Print configuration summary
message(STATUS "=== sclInspector Configuration Summary ===")
message(STATUS "Qt5 version: ${Qt5_VERSION}")
message(STATUS "OpenCASCADE version: ${OpenCASCADE_VERSION}")
message(STATUS "PCL version: ${PCL_VERSION}")
message(STATUS "VTK version: ${VTK_VERSION}")
message(STATUS "Eigen3 version: ${Eigen3_VERSION}")
message(STATUS "==========================================")
