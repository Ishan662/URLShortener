#pragma once

#include <string>

class UrlValidator
{
public:

	static constexpr size_t MAX_URL_LENGTH = 2048;

	struct Result
	{
		bool valid;

		std::string error;

		// Trimmed URL to store. Only set when valid.
		std::string normalized;
	};

	static Result validate(
		const std::string& url,
		const std::string& selfHost = ""
	);

	static std::string extractHost(const std::string& url);
};
