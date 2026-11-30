cmake_minimum_required (VERSION 3.23 FATAL_ERROR)


project (kalman VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Release)
endif()

add_library(kalman_warnings INTERFACE)
target_compile_options(kalman_warnings INTERFACE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

add_library(kalman_core
		src/filter/simulate.cpp
		src/filter/kalmanfilter.cpp
)

target_include_directories(kalman_core PUBLIC
				${PROJECT_SOURCE_DIR}/src/filter
)
target_include_directories(kalman_core SYSTEM PUBLIC
				${PROJECT_SOURCE_DIR}/deps/eigen
)
target_link_libraries(kalman_core PRIVATE kalman_warnings)

add_subdirectory(src/app)

option(KALMAN_BUILD_TESTS "Build unit tests" ON)
if(KALMAN_BUILD_TESTS)
    enable_testing()
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)  # only matters on MSVC
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    add_subdirectory(deps/googletest)
    add_subdirectory(tests)
endif()
