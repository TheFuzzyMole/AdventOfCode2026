#include <iostream>
#include <string>
#include <algorithm> 
#include <cctype>  
#include "Days.h"

Day* const g_Days[] = { new Day1(), new Day2(), new Day3(), new Day4(), new Day5(), new Day6(), new Day7(), new Day8(), new Day9(), new Day10(), new Day11(), new Day12() };

int main()
{
	int choice = 0;
	std::string quit = "n";
	while (quit != "y")
	{
		do
		{
			std::cout << "Choose which day to run (1-12)" << std::endl;
			while (!(std::cin >> choice))
			{
				std::cout << "That's not a number, try again!" << std::endl;
				std::cin.clear();
				std::cin.ignore(10000, '\n');
			}
		} while (choice < 1 || choice > 12);

		g_Days[choice - 1]->Run();

		
		std::cout << "Would you like to quit? (y/n)" << std::endl;
		std::cin >> quit;
		std::transform(quit.begin(), quit.end(), quit.begin(), ::tolower);
	}
}
