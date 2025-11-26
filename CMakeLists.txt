cmake_minimum_required(VERSION 3.14)

project(BasicRequests LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Network)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Network)

add_library(BasicRequests STATIC
    src/basicrequests.cpp
    include/basicrequests.h
)

target_link_libraries(BasicRequests
    PUBLIC
        Qt${QT_VERSION_MAJOR}::Core
        Qt${QT_VERSION_MAJOR}::Network
)

target_include_directories(BasicRequests
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)

target_compile_definitions(BasicRequests PRIVATE BASICREQUESTS_LIBRARY)

install(TARGETS BasicRequests
    EXPORT BasicRequestsTargets
    ARCHIVE DESTINATION lib/$<CONFIG>
    LIBRARY DESTINATION lib/$<CONFIG>
    RUNTIME DESTINATION bin/$<CONFIG>
    INCLUDES DESTINATION include
)

install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/
    DESTINATION include
    FILES_MATCHING PATTERN "*.h"
)

install(EXPORT BasicRequestsTargets
    FILE BasicRequestsTargets.cmake
    NAMESPACE BasicRequests::
    DESTINATION lib/cmake/BasicRequests
)

include(CMakePackageConfigHelpers)

write_basic_package_version_file(
    "${CMAKE_CURRENT_BINARY_DIR}/BasicRequestsConfigVersion.cmake"
    VERSION 1.0.0
    COMPATIBILITY AnyNewerVersion
)

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/cmake/BasicRequestsConfig.cmake.in"
    "${CMAKE_CURRENT_BINARY_DIR}/BasicRequestsConfig.cmake"
    @ONLY
)

install(FILES
    "${CMAKE_CURRENT_BINARY_DIR}/BasicRequestsConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/BasicRequestsConfigVersion.cmake"
    DESTINATION lib/cmake/BasicRequests
)
