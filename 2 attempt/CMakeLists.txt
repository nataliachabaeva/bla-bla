cmake_minimum_required(VERSION 3.15)
project(matrix VERSION 1.0.0 LANGUAGES CXX)

add_library(matrix INTERFACE)
add_library(matrix::matrix ALIAS matrix)

target_include_directories(matrix INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(matrix INTERFACE cxx_std_17)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

install(DIRECTORY include/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(TARGETS matrix EXPORT matrixTargets)
install(EXPORT matrixTargets
    FILE matrixTargets.cmake
    NAMESPACE matrix::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/matrix
)

configure_package_config_file(
    cmake/matrixConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/matrixConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/matrix
)
write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/matrixConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY SameMajorVersion
)
install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/matrixConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/matrixConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/matrix
)

option(MATRIX_BUILD_EXAMPLES "Build examples" ON)
if (MATRIX_BUILD_EXAMPLES)
    add_executable(matrix_example examples/main.cpp)
    target_link_libraries(matrix_example PRIVATE matrix::matrix)
endif()