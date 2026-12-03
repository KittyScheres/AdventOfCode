#include <iostream>
#include <cstdint>
#include "PookieHelp.h"
#include "Day3.h"

int main()
{
    std::string input = PookieHelp::ReadFileContents("../Results/Day3/input1.txt");
    std::vector<std::string_view> forestMap = PookieHelp::tokenize(input, "\r\n");

    std::cout << FartFarm::ForestRotatedSquareCounter(forestMap) << std::endl;

    return 0;
}