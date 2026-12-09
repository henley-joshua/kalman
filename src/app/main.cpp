#include <iostream>
#include <sstream>
#include <string>
#include <thread>
#include "kalmanfilter.hpp"
#include "simulate.hpp"
#include "runfilter.hpp"

int main(int argc, const char * argv[])
{
	if (argc > 1 && (std::string(argv[1]) == "--version" || std::string(argv[1]) == "-V")) {
		std::cout << "Kalman version " << KALMAN_VERSION << "\n";
		return 0;
	}

	Simulator simulator;
	KalmanFilter kalmanFilter;
	size_t iterations = 25;
	std::thread logThread(logFilter, simulator, kalmanFilter, iterations);

	return 0;
}
