#include <iostream>
#include <sstream>
#include <string>
#include "runfilter.hpp"

void logFilter(Simulator simulator, KalmanFilter kalmanFilter, size_t iterations) {

	Measurement currentMeas;

	for (size_t i = 0; i <= iterations; i++) {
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
}
