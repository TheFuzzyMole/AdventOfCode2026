#include "Day7.h"
#include <regex>
#include <stack>

Day7::Day7()
{
	m_InputFile = "Inputs/Day7.txt";
}

void Day7::IngestData()
{
	std::ifstream inputFile(m_InputFile);

	if (!inputFile.is_open())
	{
		std::println("Failed to open input file");
		return;
	}

	m_CoordList.clear();
	std::string line;

	while (std::getline(inputFile, line))
	{
		std::string ID, ruleStr;
		std::stringstream lineStream(line);

		std::getline(lineStream, ID, ' ');
		std::getline(lineStream, ruleStr);
		m_RuleList.insert({ ID, ruleStr});
	}
}

uint64_t Day7::PartA_impl()
{
	FindLocation("SHOVEL");
	return 0;
}

uint64_t Day7::PartB_impl()
{
	FindLocation("X");
	return 0;
}

void Day7::FindLocation(std::string location)
{
	std::regex const rAt{ R"~(at (\d+),(\d+))~" };
	std::regex const rFrom{ R"~(([+|-]\d+),([+|-]\d+) from ([A-Z]+))~" };
	std::regex const rBetween{ R"~(between ([A-Z]+) and ([A-Z]+))~" };

	std::stack<std::string> processStack;
	processStack.push(location);

	while (processStack.size() != 0)
	{
		if (m_CoordList.contains(processStack.top())) { processStack.pop(); continue; }

		std::smatch ruleMatch;
		if (m_RuleList[processStack.top()].contains("at"))
		{
			std::regex_search(m_RuleList[processStack.top()], ruleMatch, rAt);
			m_CoordList.insert({ processStack.top(), AoC::Vector2<int64_t>(std::stoll(ruleMatch[1]),std::stoll(ruleMatch[2])) });
			processStack.pop();
		}
		else if (m_RuleList[processStack.top()].contains("from"))
		{
			std::regex_search(m_RuleList[processStack.top()], ruleMatch, rFrom);
			if (m_CoordList.contains(ruleMatch[3]))
			{
				m_CoordList.insert({ processStack.top(), AoC::Vector2<int64_t>(std::stoll(ruleMatch[1]), std::stoll(ruleMatch[2])) + m_CoordList[ruleMatch[3]] });
				processStack.pop();
			}
			else
			{
				processStack.push(ruleMatch[3]);
			}
		}
		else
		{
			std::regex_search(m_RuleList[processStack.top()], ruleMatch, rBetween);
			bool requirementsMet = true;
			if (!m_CoordList.contains(ruleMatch[1]))
			{
				processStack.push(ruleMatch[1]);
				requirementsMet = false;
			}
			if (!m_CoordList.contains(ruleMatch[2]))
			{
				processStack.push(ruleMatch[2]);
				requirementsMet = false;
			}
			if (requirementsMet)
			{
				m_CoordList.insert({ processStack.top(), ((m_CoordList[ruleMatch[2]] - m_CoordList[ruleMatch[1]]) / 2.f) + m_CoordList[ruleMatch[1]] });
				processStack.pop();
			}
		}
	}

	std::println("{} is at {},{}", location, m_CoordList[location].x, m_CoordList[location].y);
}
