#include <iostream>
#include <cstdint>
#include "PookieHelp.h"
#include "Day2.h"

int main()
{
    std::string input = PookieHelp::ReadFileContents("../Results/Day2/input1.txt");
    RoboSteppy::SetupCache();
    std::string maximizedDistanceInput = RoboSteppy::MaximizeDistance(input);

    std::cout << RoboSteppy::CountSteps(maximizedDistanceInput) << std::endl;

    return 0;
}