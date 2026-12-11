#include "Day10.h"
#include <set>
#include <deque>

Day10::Day10()
{
	m_InputFile = "Inputs/Day10.txt";
}

void Day10::IngestData()
{
	std::ifstream inputFile(m_InputFile);

	if (!inputFile.is_open())
	{
		std::println("Failed to open input file");
		return;
	}

	m_RegionList.clear();
	std::string line;
	m_RegionList.emplace_back("", "", 0, "");
	while (std::getline(inputFile, line))
	{
		if (line.size() == 0)
		{
			m_RegionList.back().PathMap.resize(m_RegionList.back().Map.size(), '.');
			m_RegionList.emplace_back("", "", 0, "");
			continue;
		}
		m_RegionList.back().Map += line;
		m_RegionList.back().Width = line.size();
	}
	m_RegionList.back().PathMap.resize(m_RegionList.back().Map.size(), '.');
}

uint64_t Day10::PartA_impl()
{
	uint64_t answer = 1;
	for (Region& r : m_RegionList)
	{
		for (uint64_t startPos = r.Map.find('@'); startPos != std::string::npos;)
		{
			std::deque<uint64_t> openList;

			openList.emplace_back(startPos);
			while (openList.size() > 0)
			{
				uint64_t pos = openList.front();
				if (r.Map[pos] == 'S')
				{
					break;
				}
				//right
				if (r.PathMap[pos + 1] == '.' && r.Map[pos + 1] != '#')
				{
					openList.emplace_back(pos + 1);
					r.PathMap[pos + 1] = 'L';
				}
				//down
				if (r.PathMap[pos + r.Width] == '.' && r.Map[pos + r.Width] != '#')
				{
					openList.emplace_back(pos + r.Width);
					r.PathMap[pos + r.Width] = 'U';
				}
				//left
				if (r.PathMap[pos - 1] == '.' && r.Map[pos - 1] != '#')
				{
					openList.emplace_back(pos - 1);
					r.PathMap[pos - 1] = 'R';
				}
				//up
				if (r.PathMap[pos - r.Width] == '.' && r.Map[pos - r.Width] != '#')
				{
					openList.emplace_back(pos - r.Width);
					r.PathMap[pos - r.Width] = 'D';
				}
				openList.pop_front();
			}

			for (uint64_t pos = openList.front(); r.Map[pos] != '@';)
			{
				r.Path += r.PathMap[pos];
				switch (r.PathMap[pos])
				{
				case 'R':
					pos += 1;
					break;
				case 'D':
					pos += r.Width;
					break;
				case 'L':
					pos -= 1;
					break;
				case 'U':
					pos -= r.Width;
					break;
				}
			}

			openList.clear();
			startPos = r.Map.find('@', startPos + 1);
		}
		answer *= r.Path.size();
	}
	return answer;
}

uint64_t Day10::PartB_impl()
{
	return 0;
}
