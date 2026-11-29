cmake_minimum_required (VERSION 3.23 FATAL_ERROR)


project (kalman VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(kalman
		src/filter/main.cpp
		src/filter/simulate.cpp
		src/filter/kalmanfilter.cpp
)

target_compile_definitions(kalman PRIVATE KALMAN_VERSION="${PROJECT_VERSION}")
target_include_directories(kalman PRIVATE ${PROJECT_SOURCE_DIR}/deps/eigen)
target_compile_options(kalman PRIVATE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)
