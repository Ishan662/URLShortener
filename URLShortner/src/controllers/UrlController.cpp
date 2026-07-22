#include "controllers/UrlController.h"

#include <nlohmann/json.hpp>


using json = nlohmann::json;



UrlController::UrlController(UrlService& service)
    : service(service)
{}



void UrlController::registerRoutes(crow::SimpleApp& app)
{

    CROW_ROUTE(app, "/shorten")
        .methods(crow::HTTPMethod::POST)
        ([this](const crow::request& request)
            {

                auto body = json::parse(request.body);


                std::string originalUrl =
                    body["url"];


                std::string shortCode =
                    service.createShortUrl(originalUrl);



                json response;


                response["shortCode"] = shortCode;

                response["shortUrl"] =
                    "http://localhost:18080/"
                    + shortCode;



                return crow::response(
                    response.dump()
                );

            });

}