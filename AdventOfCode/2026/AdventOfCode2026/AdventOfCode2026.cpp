#include <iostream>
#include <cstdint>
#include "PookieHelp.h"
#include "Day1.h"

int main()
{
    std::string file = PookieHelp::ReadFileContents("../Results/Day1/input1.txt");
    std::vector<std::uint32_t> input = PookieHelp::StringListToIntegerList(PookieHelp::tokenize(file, "\r\n"));
    
    std::cout << WaresManagement::FindBottomThreeIds(input) << std::endl;

    return 0;
}