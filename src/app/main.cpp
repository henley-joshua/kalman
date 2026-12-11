#include <crow.h>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include "kalmanfilter.hpp"
#include "runfilter.hpp"
#include "simulate.hpp"
#include "kalmansocket.hpp"

int main(int argc, const char * argv[])
{
	if (argc > 1 && (std::string(argv[1]) == "--version" || std::string(argv[1]) == "-V")) {
		std::cout << "Kalman version " << KALMAN_VERSION << "\n";
		return 0;
	}

	crow::SimpleApp kalmanApp;
	KalmanSocket kalmanSocket(kalmanApp);

	kalmanApp.bindaddr("0.0.0.0")
	.port(18080)
	.multithreaded()
	.run();


	//Simulator simulator;
	//KalmanFilter kalmanFilter;
	//size_t iterations = 25;
	//std::thread logThread(logFilter, simulator, kalmanFilter, iterations);

	return 0;
}
