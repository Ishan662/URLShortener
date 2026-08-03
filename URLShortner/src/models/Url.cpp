#include "Url.h"

Url::Url(
	int id,
	std::string originalUrl,
	std::string shortCode,
	int clicks,
	std::string createdAt
)
{
	this->id = id;
	this->originalUrl = originalUrl;
	this->shortCode = shortCode;
	this->clicks = clicks;
	this->createdAt = createdAt;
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

std::string Url::getCreatedAt()
{
	return createdAt;
}