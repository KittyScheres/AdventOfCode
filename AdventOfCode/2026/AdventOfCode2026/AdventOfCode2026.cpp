#include <iostream>
#include <cstdint>
#include "PookieHelp.h"
#include "Day7.h"

int main()
{
    std::string input = PookieHelp::ReadFileContents("../Results/Day7/input1.txt");
    std::vector<std::string_view> instructions = PookieHelp::tokenize(input, "\r\n");
    std::vector<std::vector<std::string_view>> splitInstructions = std::vector<std::vector<std::string_view>>();
    splitInstructions.reserve(instructions.size());
    
    for (std::string_view line : instructions)
    {
        splitInstructions.push_back(PookieHelp::tokenize(line, " "));
    }

    std::cout << DiggyDiggyHole::FindShovel(splitInstructions) << std::endl;

    return 0;
}