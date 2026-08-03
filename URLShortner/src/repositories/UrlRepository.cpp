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

Url UrlRepository::findByShortCode(const std::string& shortCode)
{
	sqlite3* db = database.getConnection();

	const char* sql =
		"SELECT id, original_url, short_code, clicks, created_at "
		"FROM urls "
		"WHERE short_code = ?;";

	sqlite3_stmt* statement = nullptr;

	sqlite3_prepare_v2(
		db,
		sql,
		-1,
		&statement,
		nullptr
	);

	sqlite3_bind_text(
		statement,
		1,
		shortCode.c_str(),
		-1,
		SQLITE_TRANSIENT
	);

	if (sqlite3_step(statement) == SQLITE_ROW)
	{
		Url url(
			sqlite3_column_int(statement, 0),

			reinterpret_cast<const char*>(sqlite3_column_text(statement, 1)),

			reinterpret_cast<const char*>(sqlite3_column_text(statement, 2)),

			sqlite3_column_int(statement, 3),

			reinterpret_cast<const char*>(sqlite3_column_text(statement, 4))
		);

		sqlite3_finalize(statement);

		return url;
	}

	sqlite3_finalize(statement);

	throw std::runtime_error("Short code not found.");
}

bool UrlRepository::incrementClicks(const std::string& shortCode)
{
	sqlite3* db = database.getConnection();

	const char* sql =
		"UPDATE urls SET clicks = clicks + 1 WHERE short_code = ?;";

	sqlite3_stmt* statement = nullptr;

	if (sqlite3_prepare_v2(db, sql, -1, &statement, nullptr) != SQLITE_OK)
	{
		return false;
	}

	sqlite3_bind_text(statement, 1, shortCode.c_str(), -1, SQLITE_TRANSIENT);

	int result = sqlite3_step(statement);

	sqlite3_finalize(statement);

	return result == SQLITE_DONE;
}