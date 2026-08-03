#pragma once

#include<string>

#include "repositories/UrlRepository.h"

class UrlService {
private:
	UrlRepository& repository;

public:
	UrlService(UrlRepository& repository);

	std::string createShortUrl(const std::string& originalUrl);

	Url getUrlByShortCode(const std::string& shortCode);
};

