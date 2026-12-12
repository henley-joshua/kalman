cmake_minimum_required (VERSION 3.25 FATAL_ERROR)

project (kalman VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
	set(CMAKE_BUILD_TYPE Release CACHE STRING "Choose the type of build." FORCE)
	set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS "Debug" "Release" "MinSizeRel" "RelWithDebInfo")
endif()

add_library(kalman_warnings INTERFACE)
target_compile_options(kalman_warnings INTERFACE
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra>
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
)

set(ASIO_INCLUDE_DIR ${PROJECT_SOURCE_DIR}/deps/asio/asio/include CACHE PATH "Standalone Asio headers" FORCE)
set(CROW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(CROW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
add_subdirectory(deps/crow SYSTEM)
add_subdirectory(deps/nlohmann_json SYSTEM)

add_library(kalman_core
		src/filter/simulate.cpp
		src/filter/kalmanfilter.cpp
		src/filter/runfilter.cpp
)

target_include_directories(kalman_core PUBLIC
				${PROJECT_SOURCE_DIR}/src/filter
)
target_include_directories(kalman_core SYSTEM PUBLIC
				${PROJECT_SOURCE_DIR}/deps/eigen
)
target_link_libraries(kalman_core
	PUBLIC Crow::Crow
	PRIVATE kalman_warnings
)
target_link_libraries(kalman_core
	PUBLIC nlohmann_json::nlohmann_json
	PRIVATE kalman_warnings
)

add_subdirectory(src/app)

option(KALMAN_BUILD_TESTS "Build unit tests" ON)
if(KALMAN_BUILD_TESTS)
    enable_testing()
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)  # only matters on MSVC
    set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
    add_subdirectory(deps/googletest)
    add_subdirectory(tests)
endif()

if (CMAKE_VERSION VERSION_LESS 3.18)
	set(DEV_MODULE Development)
else()
	set(DEV_MODULE Development.Module)
endif()


option(BUILD_PYTHON_BINDINGS, "Specify whether to build the python bindings for the Kalman filter implementation (requires nanobind)")
if( BUILD_PYTHON_BINDINGS )
	find_package(Python 3.9 COMPONENTS Interpreter ${DEV_MODULE} REQUIRED)
	execute_process(
		COMMAND "${Python_EXECUTABLE}" -m nanobind --cmake_dir
		OUTPUT_STRIP_TRAILING_WHITESPACE OUTPUT_VARIABLE nanobind_ROOT)
	find_package(nanobind CONFIG REQUIRED)

	nanobind_add_module(kalman_ext src/pyplotting/bindings.cpp)
	target_link_libraries(kalman_ext PRIVATE kalman_core)
	install(TARGETS kalman_ext LIBRARY DESTINATION .)
endif()
