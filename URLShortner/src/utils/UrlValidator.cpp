#include "utils/UrlValidator.h"

#include <algorithm>
#include <cctype>

namespace
{
	std::string toLower(const std::string& text)
	{
		std::string lowered = text;

		std::transform(
			lowered.begin(),
			lowered.end(),
			lowered.begin(),
			[](unsigned char character)
			{
				return static_cast<char>(std::tolower(character));
			}
		);

		return lowered;
	}

	std::string trim(const std::string& text)
	{
		const std::string whitespace = " \t\r\n";

		size_t start = text.find_first_not_of(whitespace);

		if (start == std::string::npos)
		{
			return "";
		}

		size_t end = text.find_last_not_of(whitespace);

		return text.substr(start, end - start + 1);
	}


	bool hasIllegalCharacter(const std::string& text)
	{
		for (unsigned char character : text)
		{
			if (character <= 0x20 || character == 0x7F)
			{
				return true;
			}
		}

		return false;
	}

	bool startsWith(const std::string& text, const std::string& prefix)
	{
		return toLower(text).rfind(prefix, 0) == 0;
	}
}

std::string UrlValidator::extractHost(const std::string& url)
{
	size_t schemeEnd = url.find("://");

	if (schemeEnd == std::string::npos)
	{
		return "";
	}

	size_t hostStart = schemeEnd + 3;

	size_t hostEnd = url.find_first_of("/?#", hostStart);

	std::string authority = (hostEnd == std::string::npos)
		? url.substr(hostStart)
		: url.substr(hostStart, hostEnd - hostStart);

	size_t userInfoEnd = authority.rfind('@');

	if (userInfoEnd != std::string::npos)
	{
		authority = authority.substr(userInfoEnd + 1);
	}

	return toLower(authority);
}

UrlValidator::Result UrlValidator::validate(
	const std::string& url,
	const std::string& selfHost)
{
	std::string trimmed = trim(url);

	if (trimmed.empty())
	{
		return { false, "URL must not be empty." };
	}

	if (trimmed.length() > MAX_URL_LENGTH)
	{
		return {
			false,
			"URL must be at most "
			+ std::to_string(MAX_URL_LENGTH)
			+ " characters."
		};
	}

	if (hasIllegalCharacter(trimmed))
	{
		return {
			false,
			"URL must not contain spaces or control characters."
		};
	}

	if (!startsWith(trimmed, "http://") && !startsWith(trimmed, "https://"))
	{
		return { false, "URL must start with http:// or https://." };
	}

	std::string host = extractHost(trimmed);

	if (host.empty())
	{
		return { false, "URL must contain a host." };
	}

	if (host.front() == ':')
	{
		return { false, "URL must contain a host." };
	}


	if (!selfHost.empty() && host == toLower(selfHost))
	{
		return { false, "URL must not point back at this server." };
	}

	return { true, "", trimmed };
}
