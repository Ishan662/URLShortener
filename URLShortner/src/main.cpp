#include "crow.h"
#include <nlohmann/json.hpp>
#include "Database/Database.h"
#include "repositories/UrlRepository.h"

using json = nlohmann::json;

int main()
{
	Database database;

	UrlRepository repository(database);
	repository.saveUrl(
		"https://www.google.com",
		"abc123"
	);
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