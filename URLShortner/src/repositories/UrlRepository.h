#pragma once

#include<string>
#include "database/Database.h"
#include "models/Url.h"

class UrlRepository
{
private:
	Database& database;

public:
	UrlRepository(Database& database);

	bool saveUrl(const std::string& originalUrl,
		const std::string& shortCode);
	
	bool shortCodeExists(const std::string& shortCode);

	Url findByShortCode(const std::string& shortCode);

	bool incrementClicks(const std::string& shortCode);
};