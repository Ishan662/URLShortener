#include "Url.h"

Url::Url(
	int id,
	std::string originalUrl,
	std::string shortCode,
	int clicks
)
{
	this->id = id;
	this->originalUrl = originalUrl;
	this->shortCode = shortCode;
	this->clicks = clicks;
}

int Url::getId()
{
	return id;
}

std::string Url::getOriginalUrl()
{
	return originalUrl;
}

std::string Url::getShortCode()
{
	return shortCode;
}

int Url::getClicks()
{
	return clicks;
}