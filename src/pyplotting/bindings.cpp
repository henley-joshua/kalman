#include <nanobind/nanobind.h>
#include <nanobind/eigen/dense.h>
#include "simulate.hpp"
#include "kalmanfilter.hpp"


NB_MODULE(kalman_ext, m) {
	nanobind::class_<Measurement>(m, "Measurement")
		.def(nanobind::init<>())
		.def_ro("noisyPosition", &Measurement::noisyPosition)
		.def_ro("truePosition", &Measurement::truePosition)
		.def_ro("trueVelocity", &Measurement::trueVelocity);

	nanobind::class_<Simulator>(m, "Simulator")
		.def(nanobind::init<double, double, double, double, double>(),
		nanobind::arg("dt"), nanobind::arg("x0"), nanobind::arg("v0"), nanobind::arg("sigmaA"), nanobind::arg("sigmaZ"))
		.def(nanobind::init<double, double, double, double, double, unsigned>(),
		nanobind::arg("dt"), nanobind::arg("x0"), nanobind::arg("v0"), nanobind::arg("sigmaA"), nanobind::arg("sigmaZ"), nanobind::arg("seed"))
		.def("step", &Simulator::step);

	nanobind::class_<KalmanFilter>(m, "KalmanFilter")
		.def(nanobind::init<double, double, double, double, double, double, double>(),
		nanobind::arg("dt"), nanobind::arg("x0"), nanobind::arg("v0"), nanobind::arg("sigmaA"), nanobind::arg("sigmaZ"), nanobind::arg("posVariance0"), nanobind::arg("velVariance0"))
		.def("getCurrentState", &KalmanFilter::getCurrentState)
		.def("getCurrentP", &KalmanFilter::getCurrentP)
		.def("predictState", &KalmanFilter::predictState)
		.def("updateSystem", &KalmanFilter::updateSystem, nanobind::arg("measuredPosition"));
}
