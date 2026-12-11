#include <crow.h>
#include "kalmansocket.hpp"


KalmanSocket::KalmanSocket(crow::SimpleApp& kalmanApp) :
	kalmanApp_(kalmanApp)
{
	CROW_WEBSOCKET_ROUTE(kalmanApp_, "/ws")
		.onopen([](crow::websocket::connection& conn){
			conn.send_text("Hello world");
		})
		.onclose([](crow::websocket::connection& conn, const std::string& reason, uint16_t){
			conn.send_text("Goodbye!");
		})
		.onmessage([](crow::websocket::connection& conn, const std::string& data, bool is_binary){
			if (is_binary)
				conn.send_text("Binary messages not supported. Please send data as a structured JSON.");
			else
				conn.send_text("Nice string message!");
		});
}
