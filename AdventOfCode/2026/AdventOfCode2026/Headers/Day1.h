#pragma once
#include <iostream>
#include <cstdint>
#include <vector>
#include <unordered_map>

namespace WaresManagement
{
	const std::uint32_t FindTopThreeIds(const std::vector<std::uint32_t>& idList)
	{
		// Count occurances
		std::unordered_map<std::uint32_t, std::uint32_t> idCount = std::unordered_map<std::uint32_t, std::uint32_t>();
		for (std::uint32_t id : idList)
		{
			idCount[id] += 1;
		}

		// Find top 3
		std::pair<std::uint32_t, std::uint32_t> topThree[3] = { { 0, 0 }, { 0, 0 },{ 0, 0 } };
		for (auto entry : idCount)
		{
			if (topThree[0].second < entry.second)
			{
				topThree[2] = topThree[1];
				topThree[1] = topThree[0];
				topThree[0] = entry;
			}
			else if (topThree[1].second < entry.second)
			{
				topThree[2] = topThree[1];
				topThree[1] = entry;
			}
			else if (topThree[2].second < entry.second)
			{
				topThree[2] = entry;
			}
		}

		return topThree[0].first * topThree[1].first * topThree[2].first;
	}

	const std::uint32_t FindBottomThreeIds(const std::vector<std::uint32_t>& idList)
	{
		// Count occurances
		std::unordered_map<std::uint32_t, std::uint32_t> idCount = std::unordered_map<std::uint32_t, std::uint32_t>();
		for (std::uint32_t id : idList)
		{
			idCount[id] += 1;
		}

		// Find bottom 3
		std::pair<std::uint32_t, std::uint32_t> topThree[3] = { { 0, std::numeric_limits<std::uint32_t>::max() }, {0, std::numeric_limits<std::uint32_t>::max() }, {0, std::numeric_limits<std::uint32_t>::max() }};
		for (auto entry : idCount)
		{
			if (topThree[0].second > entry.second)
			{
				topThree[2] = topThree[1];
				topThree[1] = topThree[0];
				topThree[0] = entry;
			}
			else if (topThree[1].second > entry.second)
			{
				topThree[2] = topThree[1];
				topThree[1] = entry;
			}
			else if (topThree[2].second > entry.second)
			{
				topThree[2] = entry;
			}
		}

		return topThree[0].first * topThree[1].first * topThree[2].first;
	}
}