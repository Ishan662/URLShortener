#include "Database.h"

#include <iostream>

Database::Database()
{
	int result = sqlite3_open(
		"database/urls.db",
		&db
	);

	if (result)
	{
		std::cout << "Database connection Failed.\n";
		std::cout << sqlite3_errmsg(db) << std::endl;
	}
	else {
		std::cout << "Database connected Successfully.\n";
	}

	createTables();
}

Database::~Database()
{
	sqlite3_close(db);
}

sqlite3* Database::getConnection()
{
	return db;
}

void Database::createTables()
{
	const char* sql = R"(
    
    CREATE TABLE IF NOT EXISTS urls
    (
        id INTEGER PRIMARY KEY AUTOINCREMENT,

        original_url TEXT NOT NULL,

        short_code TEXT NOT NULL UNIQUE,

        clicks INTEGER DEFAULT 0,

        created_at DATETIME DEFAULT CURRENT_TIMESTAMP
    );
)";

	char* errorMessage;

	int result = sqlite3_exec(
		db,
		sql,
		nullptr,
		nullptr,
		&errorMessage
	);

	if (result != SQLITE_OK)
	{
		std::cout << "Table creation failed.\n";
		std::cout << errorMessage << std::endl;

		sqlite3_free(errorMessage);
	}
}