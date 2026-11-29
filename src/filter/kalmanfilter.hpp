#pragma once
#include <Eigen/Dense>

class KalmanFilter {

public:
	KalmanFilter(
		double dt = 0.1, double x0 = 0.0,
		double v0 = 60.0, double sigmaA = 2.0,
		double sigmaZ = 8.0, double posVariance0 = 100.0,
		double velVariance0 = 25.0
	);
	
	Eigen::Vector2d getCurrentState() const;
	Eigen::Matrix2d getCurrentP() const;
	void predictState();
	void updateSystem(double measuredPosition);

private:
	double dt_, sigmaA_, sigmaZ_, R_;
	Eigen::Vector2d x_;
	Eigen::RowVector2d H_;
	Eigen::Matrix2d P_;
	Eigen::Matrix2d F_;
	Eigen::Matrix2d Q_;
};
