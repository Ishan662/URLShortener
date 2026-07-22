#include "repositories/UrlRepository.h"

#include <iostream>

UrlRepository::UrlRepository(Database& database) : database(database){}

bool UrlRepository::saveUrl(const std::string& originalUrl,
	const std::string& shortCode) {

	sqlite3* db = database.getConnection();

	const char* sql = "INSERT INTO urls(original_url, short_code) VALUES(?,?);";

	sqlite3_stmt* statement = nullptr;

	if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK)
	{
		std::cout << "Failed to prepare statement\n";
		return false;
	}

	sqlite3_bind_text(statement, 1, originalUrl.c_str(), -1, SQLITE_TRANSIENT);
	sqlite3_bind_text(statement, 2, shortCode.c_str(), -1, SQLITE_TRANSIENT);

	int result = sqlite3_step(statement);

	if (result != SQLITE_DONE)
	{
		std::cout << "Failed to save URL: " << sqlite3_errmsg(db) << std::endl;
	}

	sqlite3_finalize(statement);

	return result == SQLITE_DONE;
}

bool UrlRepository::shortCodeExists(const std::string& shortCode) {
	sqlite3* db = database.getConnection();

	const char* sql =
		"SELECT COUNT(*) FROM urls WHERE short_code = ?;";

	sqlite3_stmt* statement = nullptr;

	if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK)
	{
		return false;
	}
	sqlite3_bind_text(
		statement,
		1,
		shortCode.c_str(),
		-1,
		SQLITE_TRANSIENT
	);

	int result = sqlite3_step(statement);

	bool exists = false;

	if (result == SQLITE_ROW)
	{
		exists = sqlite3_column_int(statement, 0) > 0;
	}

	sqlite3_finalize(statement);

	return exists;
}