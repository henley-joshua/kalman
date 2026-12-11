add_executable(kalman
		main.cpp
		kalmansocket.cpp
)

target_link_libraries(kalman PRIVATE kalman_core kalman_warnings)
target_compile_definitions(kalman PRIVATE KALMAN_VERSION="${PROJECT_VERSION}")
