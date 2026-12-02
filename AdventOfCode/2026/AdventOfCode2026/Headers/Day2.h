#pragma once
#include <iostream>
#include <cstdint>
#include <vector>
#include <unordered_map>

// Disclaimer, I only bruteforced it because I thought it would be funny.
namespace RoboSteppy
{
	std::unordered_map<char, std::unordered_map<char, uint32_t>> stepCache;

	void SetupCache()
	{
		stepCache['r']['r'] = 6;
		stepCache['r']['o'] = 1;
		stepCache['r']['y'] = 2;
		stepCache['r']['g'] = 3;
		stepCache['r']['b'] = 4;
		stepCache['r']['v'] = 5;

		stepCache['o']['r'] = 5;
		stepCache['o']['o'] = 6;
		stepCache['o']['y'] = 1;
		stepCache['o']['g'] = 2;
		stepCache['o']['b'] = 3;
		stepCache['o']['v'] = 4;
		
		stepCache['y']['r'] = 4;
		stepCache['y']['o'] = 5;
		stepCache['y']['y'] = 6;
		stepCache['y']['g'] = 1;
		stepCache['y']['b'] = 2;
		stepCache['y']['v'] = 3;

		stepCache['g']['r'] = 3;
		stepCache['g']['o'] = 4;
		stepCache['g']['y'] = 5;
		stepCache['g']['g'] = 6;
		stepCache['g']['b'] = 1;
		stepCache['g']['v'] = 2;

		stepCache['b']['r'] = 2;
		stepCache['b']['o'] = 3;
		stepCache['b']['y'] = 4;
		stepCache['b']['g'] = 5;
		stepCache['b']['b'] = 6;
		stepCache['b']['v'] = 1;

		stepCache['v']['r'] = 1;
		stepCache['v']['o'] = 2;
		stepCache['v']['y'] = 3;
		stepCache['v']['g'] = 4;
		stepCache['v']['b'] = 5;
		stepCache['v']['v'] = 6;
	}

	constexpr uint32_t MARKER_COUNT = 6;

	void IncrementOffsets(uint32_t incrementStart, uint32_t* offsetList)
	{
		for (int index = incrementStart; index < MARKER_COUNT; index++)
		{
			offsetList[index] += 1;
		}
	}

	std::string MaximizeDistance(const std::string& markerPath)
	{
		uint32_t markerOffsets[MARKER_COUNT] = { 0, 0, 0, 0, 0, 0 };
		std::string maximizedPath = "";

		for (char marker : markerPath)
		{
			switch (marker)
			{
			case 'r':
				maximizedPath.insert(markerOffsets[0], "r");
				IncrementOffsets(1, markerOffsets);
				break;
			
			case 'v':
				maximizedPath.insert(markerOffsets[1], "v");
				IncrementOffsets(2, markerOffsets);
				break;
			
			case 'b':
				maximizedPath.insert(markerOffsets[2], "b");
				IncrementOffsets(3, markerOffsets);
				break;
			
			case 'g':
				maximizedPath.insert(markerOffsets[3], "g");
				IncrementOffsets(4, markerOffsets);
				break;
			
			case 'y':
				maximizedPath.insert(markerOffsets[4], "y");
				IncrementOffsets(5, markerOffsets);
				break;

			case 'o':
				maximizedPath.insert(markerOffsets[5], "o");
				break;
			}
		}

		return maximizedPath;
	}

	uint32_t CountSteps(const std::string& markerPath)
	{
		char currentMarker = 'r';
		int totalAmountOfSteps = 0;

		for (char marker : markerPath)
		{
			totalAmountOfSteps += stepCache[currentMarker][marker];
			currentMarker = marker;
		}

		return totalAmountOfSteps;
	}
}