#pragma once
#include <iostream>
#include <cstdint>
#include <vector>
#include <string_view>
#include <math.h>

// Disclaimer, I only bruteforced it because I thought it would be funny.
namespace FartFarm
{
	constexpr char TREE_CHARACTER = '#';

	uint32_t ForestSquareCounter(const std::vector<std::string_view>& forestMap)
	{
		uint32_t numberOfSquares = 0;
		uint32_t maxY = forestMap.size() - 1;
		uint32_t maxX = maxY > 0 ? forestMap[0].size() - 1 : 0;

		// Loop over all map coordinates
		for (uint32_t x = 0; x < maxX; x++)
		{
			for (uint32_t y = 0; y < maxY; y++)
			{
				// Does square contain tree
				if (forestMap[y][x] == TREE_CHARACTER)
				{
					uint32_t MaxPossibleSquareSize = maxX - std::max(x, y);

					// Loop over all possible square sizes
					for (uint32_t z = 1; z <= MaxPossibleSquareSize; z++)
					{
						if (forestMap[y + z][x] == TREE_CHARACTER && forestMap[y][x + z] == TREE_CHARACTER && forestMap[y + z][x + z] == TREE_CHARACTER)
							numberOfSquares += 1;
					}
				}
			}
		}

		return numberOfSquares;
	}
}