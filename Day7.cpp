#include "Day7.h"
#include <regex>
#include <vector>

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

	m_RuleList.clear();
	m_CoordList.clear();
	std::string line;

	std::regex const rAt{ R"~(at (\d+),(\d+))~" };
	std::regex const rFrom{ R"~(([+|-]\d+),([+|-]\d+) from ([A-Z]+))~" };
	std::regex const rBetween{ R"~(between ([A-Z]+) and ([A-Z]+))~" };

	while (std::getline(inputFile, line))
	{
		std::string ID, ruleStr;
		std::stringstream lineStream(line);

		std::getline(lineStream, ID, ' ');
		std::getline(lineStream, ruleStr);

		std::smatch ruleMatch;
		if (ruleStr.contains("at"))
		{
			std::regex_search(ruleStr, ruleMatch, rAt);
			m_CoordList.insert({ ID, AoC::Vector2<int64_t>(std::stoll(ruleMatch[1]),std::stoll(ruleMatch[2])) });
		}
		else if (ruleStr.contains("from"))
		{
			std::regex_search(ruleStr, ruleMatch, rFrom);
			if (m_RuleList.contains(ID))
			{
				m_RuleList[ID].push_back(
				RuleOffset{
					AoC::Vector2<int64_t>(
						std::stoll(ruleMatch[1]),
						std::stoll(ruleMatch[2])),
					ruleMatch[3] });
			}
			else
			{
				m_RuleList.insert({
					ID,
					{ RuleOffset{
						AoC::Vector2<int64_t>(
							std::stoll(ruleMatch[1]),
							std::stoll(ruleMatch[2])),
						ruleMatch[3] }
					} });
			}

			if (m_RuleList.contains(ruleMatch[3]))
			{
				m_RuleList[ruleMatch[3]].push_back(
				RuleOffset{
					AoC::Vector2<int64_t>(
						std::stoll(ruleMatch[1]),
						std::stoll(ruleMatch[2])),
					ID });
			}
			else
			{
				m_RuleList.insert({
					ruleMatch[3],
					{ RuleOffset{
						AoC::Vector2<int64_t>(
							std::stoll(ruleMatch[1]),
							std::stoll(ruleMatch[2])),
						ID }
					} });
			}
		}
		else
		{
			std::regex_search(ruleStr, ruleMatch, rBetween);
			//1 -> ID -> 2
			if (m_RuleList.contains(ID))
			{
				m_RuleList[ID].push_back(
					RuleBetween{
						ruleMatch[1],
						ruleMatch[2] });
			}
			else
			{
				m_RuleList.insert({
					ID,
					{ RuleBetween{
						ruleMatch[1],
						ruleMatch[2] }
					} });
			}

			//2 -> ID * 2 = 1
			if (m_RuleList.contains(ruleMatch[1]))
			{
				m_RuleList[ID].push_back(
					RuleExtend{
						ruleMatch[2],
						ID });
			}
			else
			{
				m_RuleList.insert({
					ruleMatch[1],
					{ RuleBetween{
						ruleMatch[2],
						ID }
					} });
			}

			//1 -> ID * 2 = 2
			if (m_RuleList.contains(ruleMatch[2]))
			{
				m_RuleList[ID].push_back(
					RuleExtend{
						ruleMatch[1],
						ID });
			}
			else
			{
				m_RuleList.insert({
					ruleMatch[2],
					{ RuleBetween{
						ruleMatch[1],
						ID }
					} });
			}
			
		}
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
	std::vector<std::string> processStack;
	processStack.push_back(location);

	while (processStack.size() != 0)
	{
		if (m_CoordList.contains(processStack.back())) { processStack.pop_back(); continue; }

		for (std::variant<RuleOffset, RuleBetween, RuleExtend>& rule : m_RuleList[processStack.back()])
		{
			bool resolved = false;
			switch (rule.index())
			{
			case 0://offset
			{
				RuleOffset ruleOffset = std::get<RuleOffset>(rule);
				if (m_CoordList.contains(ruleOffset.Target))
				{
					m_CoordList.insert({ processStack.back(), m_CoordList[ruleOffset.Target] + ruleOffset.Offset });
					resolved = true;
				}
				else if (std::find(processStack.begin(), processStack.end(), ruleOffset.Target) == processStack.end())
				{
					processStack.push_back(ruleOffset.Target);
				}
			}
				break;
			case 1://between
			{
				RuleBetween ruleBetween = std::get<RuleBetween>(rule);

				bool requirementsMet = true;
				if (!m_CoordList.contains(ruleBetween.A))
				{
					if (std::find(processStack.begin(), processStack.end(), ruleBetween.A) == processStack.end())
					{
						processStack.push_back(ruleBetween.A);
					}
					requirementsMet = false;
				}
				if (!m_CoordList.contains(ruleBetween.B))
				{
					if (std::find(processStack.begin(), processStack.end(), ruleBetween.B) == processStack.end())
					{
						processStack.push_back(ruleBetween.B);
					}
					requirementsMet = false;
				}
				if (requirementsMet)
				{
					m_CoordList.insert({
						processStack.back(),
						((m_CoordList[ruleBetween.B] - m_CoordList[ruleBetween.A]) / 2.f) + m_CoordList[ruleBetween.A]
						});
					resolved = true;
				}
			}
				break;
			case 2://extend
			{
				RuleExtend ruleExtend = std::get<RuleExtend>(rule);

				bool requirementsMet = true;
				if (!m_CoordList.contains(ruleExtend.Base))
				{
					if (std::find(processStack.begin(), processStack.end(), ruleExtend.Base) == processStack.end())
					{
						processStack.push_back(ruleExtend.Base);
					}
					requirementsMet = false;
				}
				if (!m_CoordList.contains(ruleExtend.Guide))
				{
					if (std::find(processStack.begin(), processStack.end(), ruleExtend.Guide) == processStack.end())
					{
						processStack.push_back(ruleExtend.Guide);
					}
					requirementsMet = false;
				}
				if (requirementsMet)
				{
					m_CoordList.insert({
						processStack.back(),
						(m_CoordList[ruleExtend.Guide] - m_CoordList[ruleExtend.Base]) + m_CoordList[ruleExtend.Guide]
						});
					resolved = true;
				}
			}
				break;
			}

			if (resolved)
			{
				processStack.pop_back();
				break;
			}
		}
	}

	std::println("{} is at {},{}", location, m_CoordList[location].x, m_CoordList[location].y);
}
