#pragma once

#include<string>
#include "database/Database.h"

class UrlRepository
{
private:
	Database& database;

public:
	UrlRepository(Database& database);

	bool saveUrl(const std::string& originalUrl,
		const std::string& shortCode);
	
	bool shortCodeExists(const std::string& shortCode);
};