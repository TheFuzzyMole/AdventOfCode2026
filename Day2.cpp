#include "Day2.h"

Day2::Day2()
{
	m_InputFile = "Inputs/Day2.txt";
}

void Day2::IngestData()
{
	std::ifstream inputFile(m_InputFile);

	if (!inputFile.is_open())
	{
		std::println("Failed to open input file");
		return;
	}

	uint64_t value = 0;
	char target;
	m_Targets.emplace_back(0);
	while (inputFile.get(target))
	{
		switch (target)
		{
		case 'r':
			m_Targets.emplace_back(6);
			break;
		case 'o':
			m_Targets.emplace_back(1);
			break;
		case 'y':
			m_Targets.emplace_back(2);
			break;
		case 'g':
			m_Targets.emplace_back(3);
			break;
		case 'b':
			m_Targets.emplace_back(4);
			break;
		case 'v':
			m_Targets.emplace_back(5);
			break;
		}
	}
}

uint64_t Day2::PartA_impl()
{
	uint64_t dist = 0;
	for (int i = 1; i < m_Targets.size(); i++)
	{
		uint8_t steps = ((m_Targets[i] - m_Targets[i - 1]) + 6) % 6;
		dist += steps == 0 ? 6 : steps;
	}
	return dist;
}

uint64_t Day2::PartB_impl()
{
	std::vector<char> orderedTargets(m_Targets);
	std::sort(orderedTargets.begin()+1, orderedTargets.end(), [](const char& a, const char& b) { return a > b; });
	uint64_t dist = 0;
	for (int i = 1; i < orderedTargets.size(); i++)
	{
		uint8_t steps = ((orderedTargets[i] - orderedTargets[i - 1]) + 6) % 6;
		dist += steps == 0 ? 6 : steps;
	}
	return dist;
}
