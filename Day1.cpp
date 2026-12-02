#include "Day1.h"

Day1::Day1() : Day()
{
	m_InputFile = "Inputs/Day1.txt";
}

void Day1::IngestData()
{
	std::ifstream inputFile(m_InputFile);

	if (!inputFile.is_open())
	{
		std::println("Failed to open input file");
		return;
	}

	uint64_t value = 0;
	std::string line;
	while (std::getline(inputFile, line))
	{
		value = std::stoull(line);
		std::map<uint64_t, uint64_t>::iterator it = m_NumFreq.find(value);
		if (it != m_NumFreq.end())
		{
			it->second++;
		}
		else
		{
			m_NumFreq.insert({ value, 1 });
		}
	}
}

uint64_t Day1::PartA_impl()
{
	std::vector<std::pair<uint64_t, uint64_t>> v(m_NumFreq.begin(), m_NumFreq.end());
	std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) {return a.second > b.second; });
	return v[0].first * v[1].first * v[2].first;
}

uint64_t Day1::PartB_impl()
{
	std::vector<std::pair<uint64_t, uint64_t>> v(m_NumFreq.begin(), m_NumFreq.end());
	std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) {return a.second < b.second; });
	return v[0].first * v[1].first * v[2].first;
}
