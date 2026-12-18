// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <algorithm>
#include <string>
#include <string_view>
#include <vector>

namespace Mem {
	inline bool match_mountpoint(std::string_view pattern, std::string_view path) {
		if (pattern.find_first_of("*?") == std::string_view::npos)
			return pattern == path;

		// matched[i] means the pattern so far matches the first i bytes of the path.
		// Keep all possible endpoints to avoid backtracking through repeated wildcards.
		std::vector<char> matched(path.size() + 1);
		matched[0] = true;
		for (size_t p = 0; p < pattern.size(); ++p) {
			if (pattern[p] == '*') {
				const bool recursive = pattern.substr(p).starts_with("**");
				// A complete **/ component can also match zero directories.
				const bool dirs = (p == 0 or pattern[p - 1] == '/') and pattern.substr(p).starts_with("**/");
				bool reachable = false;
				for (size_t i = 0; i < path.size(); ++i) {
					reachable = (reachable or matched[i]) and (recursive or path[i] != '/');
					if (reachable and (not dirs or path[i] == '/'))
						matched[i + 1] = true;
				}
				p += dirs ? 2 : recursive ? 1 : 0;
			}
			else {
				// Work backwards so each literal or '?' consumes exactly one character.
				for (size_t i = path.size(); i > 0;) {
					const auto end = i--;
					if (pattern[p] == '?') {
						// Skip UTF-8 continuation bytes.
						while (i > 0 and (static_cast<unsigned char>(path[i]) & 0xc0) == 0x80)
							matched[i--] = false;
						matched[end] = matched[i] and path[i] != '/';
					}
					else
						matched[end] = matched[i] and path[i] == pattern[p];
				}
				matched[0] = false;
			}
		}
		return matched.back();
	}

	inline bool matches_disk_filter(const std::vector<std::string>& filter, std::string_view mountpoint) {
		return std::ranges::any_of(filter, [&](const auto& pattern) { return match_mountpoint(pattern, mountpoint); });
	}
}
