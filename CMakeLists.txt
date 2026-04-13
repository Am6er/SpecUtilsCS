cmake_minimum_required(VERSION 3.15)

project(SpecUtilsNet)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded")

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)

add_subdirectory(SpecUtils)

add_library(SpecUtilsNet SHARED
    wrapper/SpecUtilsC.cpp
)

target_include_directories(SpecUtilsNet PRIVATE
    SpecUtils
    SpecUtils/src
)

target_link_libraries(SpecUtilsNet
    SpecUtils
)

set_target_properties(SpecUtilsNet PROPERTIES
    WINDOWS_EXPORT_ALL_SYMBOLS ON
)

add_executable(SpecUtilsTest
    SpecUtilsTest.cpp
)

target_include_directories(SpecUtilsTest PRIVATE
    SpecUtils
    SpecUtils/src
    wrapper
)

target_link_libraries(SpecUtilsTest
    SpecUtilsNet
)