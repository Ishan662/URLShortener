#include "utils/UrlValidator.h"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <vector>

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

	// Reads one dotted part the way inet_aton does: 0x1f is hex, 017 is
	// octal, 31 is decimal. Attackers rely on this to disguise addresses,
	// so we have to decode it the same way the network stack will.
	bool parseAddressPart(const std::string& part, uint64_t& value)
	{
		if (part.empty())
		{
			return false;
		}

		int base = 10;
		std::string digits = part;

		if (part.size() > 2 && (part.rfind("0x", 0) == 0))
		{
			base = 16;
			digits = part.substr(2);
		}
		else if (part.size() > 1 && part[0] == '0')
		{
			base = 8;
			digits = part.substr(1);
		}

		if (digits.empty())
		{
			return false;
		}

		value = 0;

		for (char character : digits)
		{
			int digit = 0;

			if (character >= '0' && character <= '9')
			{
				digit = character - '0';
			}
			else if (base == 16 && character >= 'a' && character <= 'f')
			{
				digit = character - 'a' + 10;
			}
			else
			{
				return false;
			}

			if (digit >= base)
			{
				return false;
			}

			value = value * base + digit;

			if (value > 0xFFFFFFFFULL)
			{
				return false;
			}
		}

		return true;
	}

	// Accepts every shorthand inet_aton does, so "127.0.0.1", "2130706433",
	// "0x7f.1" and "127.1" all collapse to the same address.
	bool parseIpv4(const std::string& hostname, uint32_t& address)
	{
		std::vector<std::string> parts;
		std::string current;

		for (char character : hostname)
		{
			if (character == '.')
			{
				parts.push_back(current);
				current.clear();
			}
			else
			{
				current += character;
			}
		}

		parts.push_back(current);

		if (parts.empty() || parts.size() > 4)
		{
			return false;
		}

		std::vector<uint64_t> values;

		for (const std::string& part : parts)
		{
			uint64_t value = 0;

			if (!parseAddressPart(part, value))
			{
				return false;
			}

			values.push_back(value);
		}

		// The final part absorbs whatever bytes the leading parts left over.
		size_t leading = values.size() - 1;

		uint64_t remainder = values.back();
		uint64_t remainderMax = 1ULL << (8 * (4 - leading));

		if (remainder >= remainderMax)
		{
			return false;
		}

		uint64_t result = remainder;

		for (size_t index = 0; index < leading; index++)
		{
			if (values[index] > 0xFF)
			{
				return false;
			}

			result |= values[index] << (8 * (3 - index));
		}

		address = static_cast<uint32_t>(result);

		return true;
	}

	bool isBlockedIpv4(uint32_t address)
	{
		const uint32_t first = (address >> 24) & 0xFF;
		const uint32_t second = (address >> 16) & 0xFF;
		const uint32_t third = (address >> 8) & 0xFF;

		// 0.0.0.0/8 — "this network", and 0.0.0.0 reaches localhost on Linux.
		if (first == 0) return true;

		// 10/8, 172.16/12, 192.168/16 — RFC 1918 private networks.
		if (first == 10) return true;
		if (first == 172 && second >= 16 && second <= 31) return true;
		if (first == 192 && second == 168) return true;

		// 127/8 — loopback.
		if (first == 127) return true;

		// 169.254/16 — link-local, and 169.254.169.254 is the cloud
		// metadata endpoint that hands out instance credentials.
		if (first == 169 && second == 254) return true;

		// 100.64/10 — carrier-grade NAT.
		if (first == 100 && second >= 64 && second <= 127) return true;

		// 192.0.0/24 — IETF protocol assignments.
		if (first == 192 && second == 0 && third == 0) return true;

		// 198.18/15 — benchmarking.
		if (first == 198 && (second == 18 || second == 19)) return true;

		// 224/4 multicast, 240/4 reserved, 255.255.255.255 broadcast.
		if (first >= 224) return true;

		return false;
	}

	bool isBlockedIpv6(const std::string& address)
	{
		std::string candidate = address;

		// Drop any "%eth0" zone identifier.
		size_t zone = candidate.find('%');

		if (zone != std::string::npos)
		{
			candidate = candidate.substr(0, zone);
		}

		// Unspecified and loopback.
		if (candidate == "::" || candidate == "::1") return true;

		// fc00::/7 unique local, fe80::/10 link-local.
		if (candidate.rfind("fc", 0) == 0) return true;
		if (candidate.rfind("fd", 0) == 0) return true;

		if (candidate.rfind("fe8", 0) == 0) return true;
		if (candidate.rfind("fe9", 0) == 0) return true;
		if (candidate.rfind("fea", 0) == 0) return true;
		if (candidate.rfind("feb", 0) == 0) return true;

		// IPv4-mapped or compatible, e.g. "::ffff:127.0.0.1".
		size_t lastColon = candidate.rfind(':');

		if (lastColon != std::string::npos
			&& candidate.find('.', lastColon) != std::string::npos)
		{
			uint32_t embedded = 0;

			if (parseIpv4(candidate.substr(lastColon + 1), embedded))
			{
				return isBlockedIpv4(embedded);
			}
		}

		return false;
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

std::string UrlValidator::stripPort(const std::string& authority)
{
	if (authority.empty())
	{
		return "";
	}

	// Bracketed IPv6 literal, e.g. "[::1]:8080".
	if (authority.front() == '[')
	{
		size_t closing = authority.find(']');

		if (closing == std::string::npos)
		{
			return "";
		}

		return authority.substr(1, closing - 1);
	}

	size_t colon = authority.rfind(':');

	if (colon == std::string::npos)
	{
		return authority;
	}

	// Only strip it when everything after the colon is a port number.
	std::string port = authority.substr(colon + 1);

	for (char character : port)
	{
		if (character < '0' || character > '9')
		{
			return authority;
		}
	}

	return authority.substr(0, colon);
}

bool UrlValidator::isBlockedHost(const std::string& hostname)
{
	std::string candidate = toLower(hostname);

	// A trailing dot is a valid fully qualified name, so "127.0.0.1." and
	// "localhost." have to be normalised before the checks below.
	while (!candidate.empty() && candidate.back() == '.')
	{
		candidate.pop_back();
	}

	if (candidate.empty())
	{
		return true;
	}

	if (candidate == "localhost") return true;

	const std::string blockedSuffixes[] = {
		".localhost",
		".local",
		".internal",
		".home.arpa"
	};

	for (const std::string& suffix : blockedSuffixes)
	{
		if (candidate.size() > suffix.size()
			&& candidate.compare(
				candidate.size() - suffix.size(),
				suffix.size(),
				suffix) == 0)
		{
			return true;
		}
	}

	uint32_t address = 0;

	if (parseIpv4(candidate, address))
	{
		return isBlockedIpv4(address);
	}

	if (candidate.find(':') != std::string::npos)
	{
		return isBlockedIpv6(candidate);
	}

	return false;
}

UrlValidator::Result UrlValidator::validate(
	const std::string& url,
	const std::string& selfHost,
	bool blockPrivateHosts)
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

	// Without this the shortener will happily hand out links to loopback,
	// private networks and the cloud metadata endpoint.
	if (blockPrivateHosts && isBlockedHost(stripPort(host)))
	{
		return {
			false,
			"URL must not point at a private or reserved address."
		};
	}

	return { true, "", trimmed };
}
