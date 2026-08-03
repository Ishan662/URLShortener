#pragma once

#include <string>

class Url {
private:
	int id;
	std::string originalUrl;
	std::string shortCode;
	int clicks;
	std::string createdAt;

public:
	Url(
		int id,
		std::string originalUrl,
		std::string shortCode,
		int clicks,
		std::string createdAt
		);

	int getId();
	std::string getOriginalUrl();
	std::string getShortCode();
	int getClicks();
	std::string getCreatedAt();

};