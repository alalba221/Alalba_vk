#include "pch.h"
#include "StringUtils.h"

#include <filesystem>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <sstream>
#include <regex>

namespace vk::Utils
{
	std::string BytesToString(uint64_t bytes)
	{
		constexpr uint64_t GB = 1024 * 1024 * 1024;
		constexpr uint64_t MB = 1024 * 1024;
		constexpr uint64_t KB = 1024;

		char buffer[32];

		if (bytes > GB)
			snprintf(buffer, sizeof(buffer), "%.2f GB", (float)bytes / (float)GB);
		else if (bytes > MB)
			snprintf(buffer, sizeof(buffer), "%.2f MB", (float)bytes / (float)MB);
		else if (bytes > KB)
			snprintf(buffer, sizeof(buffer), "%.2f KB", (float)bytes / (float)KB);
		else
			snprintf(buffer, sizeof(buffer), "%.2f bytes", (float)bytes);

		return std::string(buffer);
	}

}