#include "services/UrlService.h"
#include "utils/ShortCodeGenerator.h"

UrlService::UrlService(UrlRepository& repository) : repository(repository){}

std::string UrlService::createShortUrl(const std::string& originalUrl)
{
	std::string shortCode;
	do
	{
		shortCode = ShortCodeGenerator::generate();
	} while (repository.shortCodeExists(shortCode));

	bool success = repository.saveUrl(originalUrl, shortCode);

	if (success)
	{
		return shortCode;
	}
	return "";
}

Url UrlService::getUrlByShortCode(const std::string& shortCode)
{
	// Throws std::runtime_error if not found — caught by the controller.
	Url url = repository.findByShortCode(shortCode);

	// Only count the click once we know the code is valid.
	repository.incrementClicks(shortCode);

	return url;
}