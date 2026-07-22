#pragma once

#include <string>

class Url {
private:
	int id;
	std::string originalUrl;
	std::string shortCode;
	int clicks;

public:
	Url(
		int id,
	std::string originalUrl,
	std::string shortCode,
	int clicks
		);

	int getId();
	std::string getOriginalUrl();
	std::string getShortCode();
	int getClicks();

};