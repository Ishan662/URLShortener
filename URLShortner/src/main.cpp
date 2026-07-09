#include "crow.h"
#include <nlohmann/json.hpp>

using json = nlohmann::json;

int main()
{
	crow::SimpleApp app;

	CROW_ROUTE(app,"/")
		([]() {
		json response;

		response["status"] = "success";
		response["message"] = "URL Shortner API running.";

		return crow::response(response.dump());
		});

	app.port(18080)
		.multithreaded()
		.run();
}