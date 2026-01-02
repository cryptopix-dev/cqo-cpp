cmake_minimum_required(VERSION 3.10)
project(cqo-cpp VERSION 1.0.0 LANGUAGES CXX)

# Header-Only Library
add_library(cqo INTERFACE)
target_include_directories(cqo INTERFACE include)

# Test Executable
enable_testing()
add_executable(cqo_test tests/test.cpp)
target_link_libraries(cqo_test PRIVATE cqo)

# Install Instructions
include(GNUInstallDirs)
install(TARGETS cqo
    EXPORT cqoTargets
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)
install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
