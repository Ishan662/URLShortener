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

		std::string normalized;
	};

	static Result validate(
		const std::string& url,
		const std::string& selfHost = "",
		bool blockPrivateHosts = true
	);

	// Lowercase "host:port" from a URL, or "" if there isn't one.
	static std::string extractHost(const std::string& url);

	// Hostname without the port, with IPv6 brackets removed.
	static std::string stripPort(const std::string& authority);

	// True for loopback, private, link-local and other reserved targets.
	static bool isBlockedHost(const std::string& hostname);
};
