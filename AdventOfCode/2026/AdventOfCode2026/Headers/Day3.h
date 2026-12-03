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
					for (uint32_t squareSize = 1; squareSize <= MaxPossibleSquareSize; squareSize++)
					{
						if (forestMap[y + squareSize][x] == TREE_CHARACTER &&
							forestMap[y][x + squareSize] == TREE_CHARACTER &&
							forestMap[y + squareSize][x + squareSize] == TREE_CHARACTER)
							numberOfSquares += 1;
					}
				}
			}
		}

		return numberOfSquares;
	}

	uint32_t ForestRotatedSquareCounter(const std::vector<std::string_view>& forestMap)
	{
		uint32_t numberOfSquares = 0;
		uint32_t maxY = forestMap.size();
		uint32_t maxX = maxY > 0 ? forestMap[0].size() : 0;

		// Loop over all map coordinates
		for (uint32_t x = 0; x < maxX - 1; x++)
		{
			for (uint32_t y = 0; y < maxY - 1; y++)
			{
				// Does square contain tree
				if (forestMap[y][x] == TREE_CHARACTER)
				{
					// Loop over all possible square sizes
					for (uint32_t squareSize = 1; squareSize <= (maxX - 1); squareSize++)
					{
						// Check all possible rotations
						for (uint32_t split = 0; split < squareSize; split++)
						{
							uint32_t forward = squareSize - split;
							uint32_t right = split;
							
							// Get all square corners
							int32_t x1 = x + forward;
							int32_t y1 = y + right;
							int32_t x2 = x1 - right;
							int32_t y2 = y1 + forward;
							int32_t x3 = x2 - forward;
							int32_t y3 = y2 - right;

							if(	x1 >= 0 && x1 < maxX &&
								x2 >= 0 && x2 < maxX &&
								x3 >= 0 && x3 < maxX &&
								y1 >= 0 && y1 < maxY &&
								y2 >= 0 && y2 < maxY &&
								y3 >= 0 && y3 < maxY)
								if (forestMap[y1][x1] == TREE_CHARACTER &&
									forestMap[y2][x2] == TREE_CHARACTER &&
									forestMap[y3][x3] == TREE_CHARACTER)
									numberOfSquares += 1;
						}
					}
				}
			}
		}

		return numberOfSquares;
	}
}