#pragma once
#include <crow.h>

class KalmanSocket {

public:

	KalmanSocket(crow::SimpleApp& kalmanApp);

private:
	crow::SimpleApp& kalmanApp_;
};
