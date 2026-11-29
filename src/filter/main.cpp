#include <iostream>
#include <sstream>
#include <string>
#include "kalmanfilter.hpp"
#include "simulate.hpp"

int main(int argc, const char * argv[])
{
	if (argc > 1 && (std::string(argv[1]) == "--version" || std::string(argv[1]) == "-V")) {
		std::cout << "Kalman version " << KALMAN_VERSION << "\n";
		return 0;
	}

	// Uncomment for simulator loop test
	Simulator simulator;
	Measurement currentMeas;
	KalmanFilter kalmanFilter;
	for (size_t i = 0; i <= 500; i++) {
		std::cout << "Step: " << i << "\n";
		currentMeas = simulator.step();
		std::cout << "Current noisy position value: " << currentMeas.noisyPosition << "\n";
		std::cout << "Current true position value: " << currentMeas.truePosition << "\n";
		std::cout << "Current true velocity value: " << currentMeas.trueVelocity << "\n\n";

		// Apply filter and print filtered values
		kalmanFilter.predictState();
		kalmanFilter.updateSystem(currentMeas.noisyPosition);
		Eigen::Vector2d currentState = kalmanFilter.getCurrentState();
		std::cout << "Current state position: " << currentState[0] << "\n";
		std::cout << "Current state velocity: " << currentState[1] << "\n\n";
	}

	return 0;
}
