#include "controllers/UrlController.h"

#include "models/Url.h"
#include "utils/UrlValidator.h"

#include <nlohmann/json.hpp>


using json = nlohmann::json;


namespace
{
    // Hardcoded until the Config class lands; both belong there.
    const std::string SELF_HOST = "localhost:18080";
    const std::string BASE_URL = "http://localhost:18080/";


    crow::response makeJson(int status, const json& body)
    {
        crow::response response(status, body.dump());

        response.set_header("Content-Type", "application/json");

        return response;
    }


    // Every failure leaves through here so clients see one error shape.
    crow::response makeError(
        int status,
        const std::string& error,
        const std::string& message)
    {
        json body;

        body["error"] = error;
        body["message"] = message;

        return makeJson(status, body);
    }
}



UrlController::UrlController(UrlService& service)
    : service(service)
{}



void UrlController::registerRoutes(crow::SimpleApp& app)
{

    CROW_ROUTE(app, "/shorten")
        .methods(crow::HTTPMethod::POST)
        ([this](const crow::request& request)
            {
                json body;

                try
                {
                    body = json::parse(request.body);
                }
                catch (const json::parse_error&)
                {
                    return makeError(
                        400,
                        "invalid_json",
                        "Request body must be valid JSON."
                    );
                }


                if (!body.is_object() || !body.contains("url"))
                {
                    return makeError(
                        400,
                        "missing_url",
                        "Request body must contain a \"url\" field."
                    );
                }


                if (!body["url"].is_string())
                {
                    return makeError(
                        400,
                        "invalid_url",
                        "The \"url\" field must be a string."
                    );
                }


                UrlValidator::Result validation =
                    UrlValidator::validate(
                        body["url"].get<std::string>(),
                        SELF_HOST
                    );

                if (!validation.valid)
                {
                    return makeError(
                        400,
                        "invalid_url",
                        validation.error
                    );
                }


                std::string shortCode =
                    service.createShortUrl(validation.normalized);

                // The service reports a failed insert as an empty code.
                if (shortCode.empty())
                {
                    return makeError(
                        500,
                        "storage_failure",
                        "Could not store the URL. Please try again."
                    );
                }


                json response;

                response["shortCode"] = shortCode;

                response["shortUrl"] = BASE_URL + shortCode;


                return makeJson(200, response);

            });


    CROW_ROUTE(app, "/<string>")
        ([this](const std::string& shortCode)
            {
                try
                {
                    Url url =
                        service.getUrlByShortCode(shortCode);

                    // 302 redirect needs a Location header, not a body.
                    crow::response redirect(302);

                    redirect.set_header(
                        "Location",
                        url.getOriginalUrl()
                    );

                    return redirect;
                }
                catch (...)
                {
                    return makeError(
                        404,
                        "not_found",
                        "No URL exists for that short code."
                    );
                }
            });

}
