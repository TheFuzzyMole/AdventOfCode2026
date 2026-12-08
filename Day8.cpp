#include "Day8.h"
#include<string>

Day8::Day8()
{
	m_InputFile = "Inputs/Day8.txt";
}

void Day8::IngestData()
{
	std::ifstream inputFile(m_InputFile);

	if (!inputFile.is_open())
	{
		std::println("Failed to open input file");
		return;
	}

	std::string line;
	std::getline(inputFile, line);
	m_Seed = line.substr(6);
	std::getline(inputFile, line);
	m_Start = std::stoull(line.substr(16));
	std::getline(inputFile, line);
	m_Length = std::stoull(line.substr(17));
}

uint64_t Day8::PartA_impl()
{
	for (uint64_t iteration = 0; m_Seed.size() < m_Start + m_Length; iteration++)
	{
		std::string addition = m_Seed.substr(iteration, iteration + 1);
		std::reverse(addition.begin(), addition.end());
		m_Seed += addition;
	}
	std::println("The password is: {}", m_Seed.substr(m_Start - 1, m_Length));

	return 0;
}

uint64_t Day8::PartB_impl()
{
	//m_Start += 100000000000000; lol at me thinking this would work XD
	return PartA_impl();
}
