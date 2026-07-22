#include "crow.h"
#include <nlohmann/json.hpp>
#include "Database/Database.h"
#include "repositories/UrlRepository.h"
#include "services/UrlService.h"
#include "controllers/UrlController.h"

using json = nlohmann::json;

int main()
{
	Database database;

	UrlRepository repository(database);
	
	UrlService service(repository);

	UrlController controller(service);

	crow::SimpleApp app;

	controller.registerRoutes(app);
	

	app.port(18080)
		.multithreaded()
		.run();
}