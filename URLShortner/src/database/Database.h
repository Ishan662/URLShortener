#pragma once

#include<sqlite3.h>
#include<string>

class Database
{
private: sqlite3* db = nullptr;

public:
	Database();
	~Database();

	sqlite3* getConnection();

	void createTables();
};