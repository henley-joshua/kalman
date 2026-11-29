#include "kalmanfilter.hpp"


KalmanFilter::KalmanFilter(double dt, double x0, double v0, double sigmaA,
	       double sigmaZ, double posVariance0, double velVariance0) :
	       dt_(dt), sigmaA_(sigmaA), sigmaZ_(sigmaZ), R_(sigmaZ * sigmaZ)
{
		x_ << x0, v0;
		H_ << 1, 0;
		P_ << posVariance0, 0.0,
		      0.0, velVariance0;
		F_ << 1, dt,
		      0, 1;

		Eigen::Vector2d G(0.5 * dt * dt, dt);
		Q_ = sigmaA * sigmaA * G * G.transpose();
}

Eigen::Vector2d KalmanFilter::getCurrentState() const { return x_; }

Eigen::Matrix2d KalmanFilter::getCurrentP() const { return P_; }

void KalmanFilter::predictState()
{
	x_ = F_ * x_;
	P_ = F_ * P_ * F_.transpose() + Q_;
}

void KalmanFilter::updateSystem(double measuredPosition)
{
	double y = measuredPosition - H_ * x_;
	double s = H_ * P_* H_.transpose() + R_;
	Eigen::Vector2d kalmanGain = P_ * H_.transpose() * ( 1.0 / s );
	x_ = x_ + kalmanGain * y;
	P_ = (Eigen::Matrix2d::Identity() - kalmanGain * H_) * P_;
}
