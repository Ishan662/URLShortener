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