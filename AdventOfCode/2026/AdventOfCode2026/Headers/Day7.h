#pragma once
#include <iostream>
#include <cstdint>
#include <vector>
#include <string_view>
#include <unordered_map>
#include "PookieHelp.h"

namespace DiggyDiggyHole
{
	void ExecuteInstruction(std::string_view glyph);

	const std::string SHOVEL_INSTRUCTION = std::string("SHOVEL");
	const std::string LOCATION_INSTRUCTION = "at";
	const std::string MOVE_INSTRUCTION = "from";
	const std::string HALFWAY_INSTRUCTION = "between";

	std::unordered_map<std::string_view, std::vector<std::string_view>> instructionsList = std::unordered_map<std::string_view, std::vector<std::string_view>>();
	std::unordered_map<std::string_view, std::pair<std::int32_t, std::int32_t>> memory = std::unordered_map<std::string_view, std::pair<std::int32_t, std::int32_t>>();

	void ExecuteInstruction(std::string_view glyph)
	{
		std::pair<int32_t, int32_t> result = std::pair<int32_t, int32_t>();
		std::vector<std::string_view> line = instructionsList[glyph];

		if (line[1] == LOCATION_INSTRUCTION)
		{
			std::vector<std::string_view> coordinates = PookieHelp::tokenize(line[2], ",");
			result.first = static_cast<int32_t>(std::stoi(std::string(coordinates[0])));
			result.second = static_cast<int32_t>(std::stoi(std::string(coordinates[1])));
		}
		else if (line[2] == MOVE_INSTRUCTION)
		{
			std::string_view variableGlyph = line[3];
			ExecuteInstruction(variableGlyph);
			std::vector<std::string_view> coordinates = PookieHelp::tokenize(line[1], ",");
			std::pair variableData = memory[variableGlyph];
			result.first = variableData.first + static_cast<int32_t>(std::stoi(std::string(coordinates[0])));
			result.second = variableData.second + static_cast<int32_t>(std::stoi(std::string(coordinates[1])));
		}
		else if (line[1] == HALFWAY_INSTRUCTION)
		{
			std::string_view aGlyph = line[2];
			ExecuteInstruction(aGlyph);
			std::string_view bGlyph = line[4];
			ExecuteInstruction(bGlyph);
			
			// Calculate between
			std::pair aData = memory[aGlyph];
			std::pair bData = memory[bGlyph];
			int32_t smallest1 = aData.first > bData.first ? bData.first : aData.first;
			int32_t smallest2 = aData.second > bData.second ? bData.second : aData.second;
			result.first = (std::abs(aData.first - bData.first) / 2) + smallest1;
			result.second = (std::abs(aData.second - bData.second) / 2) + smallest2;
		}

		memory[glyph] = result;
	}
	
	std::string FindShovel(std::vector<std::vector<std::string_view>>& instructions)
	{
		// Store instructions
		for (std::vector<std::string_view> line : instructions)
		{
			std::string_view glyph = *line.begin();
			line.erase(line.begin());
			instructionsList[glyph] = line;
		}

		// Calculate result
		ExecuteInstruction(SHOVEL_INSTRUCTION);
		std::string result = std::to_string(memory[SHOVEL_INSTRUCTION].first) + "," + std::to_string(memory[SHOVEL_INSTRUCTION].second);
		instructionsList.clear();
		memory.clear();

		return result;
	}
}