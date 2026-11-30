add_executable(kalman_tests
		test_kalmanfilter.cpp
		test_simulate.cpp
)
target_link_libraries(kalman_tests PRIVATE kalman_core kalman_warnings GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(kalman_tests)
