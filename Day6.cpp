#include "Day6.h"
#include <sstream>
#include <deque>

Day6::Day6()
{
	m_InputFile = "Inputs/Day6.txt";
}

void Day6::IngestData()
{
	std::ifstream inputFile(m_InputFile);

	if (!inputFile.is_open())
	{
		std::println("Failed to open input file");
		return;
	}

	m_NodeList.clear();

	std::string line;
	while (std::getline(inputFile, line)) //ingest data as it is
	{
		std::stringstream lineStream(line);
		std::string token;
		std::getline(lineStream, token, '-');

		uint64_t nodeID = std::stoull(token);
		m_NodeList.insert({ nodeID,{} });
		uint64_t connectID;
		while (std::getline(lineStream, token, ','))
		{
			connectID = std::stoull(token);
			m_NodeList[nodeID].connectionSet.emplace(connectID);
		}
	}

	for (std::pair<const uint64_t, Node>& node : m_NodeList) //cross connect nodes
	{
		for (uint64_t connection : node.second.connectionSet)
		{
			m_NodeList[connection].connectionSet.emplace(node.first);
		}
	}
}

uint64_t Day6::PartA_impl()
{
	m_NodeA = std::find_if(m_NodeList.begin(), m_NodeList.end(), [](std::pair<const uint64_t, Node>& check) { return check.second.connectionSet.size() == 2; });
	
	std::deque<uint64_t> openList;
	std::set<uint64_t> closedList;

	m_NodeA->second.distFromA = 0;
	openList.emplace_back(m_NodeA->first);

	while (openList.size() != 0)
	{
		for (uint64_t neighbour : m_NodeList[openList.front()].connectionSet)
		{
			if (!closedList.contains(neighbour))
			{
				m_NodeList[neighbour].distFromA = std::min(m_NodeList[neighbour].distFromA, m_NodeList[openList.front()].distFromA + 1);
				if (std::find(openList.begin(), openList.end(), neighbour) == openList.end())
				{
					openList.emplace_back(neighbour);
				}
			}
		}
		closedList.insert(openList.front());
		openList.pop_front();
	}


	m_NodeB = std::find_if(std::next(m_NodeA), m_NodeList.end(), [](std::pair<const uint64_t, Node>& check) { return check.second.connectionSet.size() == 2; });
	std::map<const uint64_t, Node>::iterator otherNodeB = std::find_if(std::next(m_NodeB), m_NodeList.end(), [](std::pair<const uint64_t, Node>& check) { return check.second.connectionSet.size() == 2; });
	//choose the corner which is actually closer to A. If they are the same then it doesnt matter
	m_NodeB = m_NodeB->second.distFromA > otherNodeB->second.distFromA ? otherNodeB : m_NodeB;
	
	closedList.clear();
	m_NodeB->second.distFromB = 0;
	openList.emplace_back(m_NodeB->first);

	while (openList.size() != 0)
	{
		for (uint64_t neighbour : m_NodeList[openList.front()].connectionSet)
		{
			if (!closedList.contains(neighbour))
			{
				m_NodeList[neighbour].distFromB = std::min(m_NodeList[neighbour].distFromB, m_NodeList[openList.front()].distFromB + 1);
				if (std::find(openList.begin(), openList.end(), neighbour) == openList.end())
				{
					openList.emplace_back(neighbour);
				}
			}
		}
		closedList.insert(openList.front());
		openList.pop_front();
	}

	return std::find_if(m_NodeList.begin(), m_NodeList.end(), [&](std::pair<const uint64_t, Node>& check) { return check.second.distFromB == check.second.distFromA && check.second.distFromB == m_NodeA->second.distFromB; })->first;
}

uint64_t Day6::PartB_impl()
{
	//real coords are:
	//	1 - 47, 30
	//	2 - 29, 59
	//	3 - 56, 35
	// 1 -> 3 = 9, 5
	uint64_t width = m_NodeA->second.distFromB;
	uint64_t Bias1 = std::floor((m_NodeList[1].distFromA + m_NodeList[1].distFromB - width)/2);
	uint64_t Bias2 = std::floor((m_NodeList[2].distFromA + m_NodeList[2].distFromB - width)/2);
	uint64_t Bias3 = std::floor((m_NodeList[3].distFromA + m_NodeList[3].distFromB - width)/2);
	uint64_t Bias2026 = std::floor((m_NodeList[2026].distFromA + m_NodeList[2026].distFromB - width)/2);
	uint64_t Grain1 = m_NodeList[1].distFromA - Bias1;
	uint64_t Grain2 = m_NodeList[2].distFromA - Bias2;
	uint64_t Grain3 = m_NodeList[3].distFromA - Bias3;
	uint64_t Grain2026 = m_NodeList[2026].distFromA - Bias2026;

	//Grain is local x bias is local y like fabric
	//check to see if real coords are rotated from local AB space
	int64_t Grain1To3 = (int64_t)Grain3 - (int64_t)Grain1;
	int64_t Bias1To3 = (int64_t)Bias3 - (int64_t)Bias1;
	int64_t Grain1To2026 = (int64_t)Grain2026 - (int64_t)Grain1;
	int64_t Bias1To2026 = (int64_t)Bias2026 - (int64_t)Bias1;

	bool shouldRotate = abs(Grain1To3) == 5;
	bool shouldFlipGrain = shouldRotate ? Grain1To3 != 5 : Grain1To3 != 9;
	bool shouldFlipBias = shouldRotate ? Bias1To3 != 9 : Bias1To3 != 5;

	int64_t X2026 = 47 + (shouldRotate ? (shouldFlipBias ? -Bias1To2026 : Bias1To2026) : (shouldFlipGrain ? -Grain1To2026 : Grain1To2026));
	int64_t Y2026 = 30 + (shouldRotate ? (shouldFlipGrain ? -Grain1To2026 : Grain1To2026) : (shouldFlipBias ? -Bias1To2026 : Bias1To2026));

	std::println("{},{}", X2026, Y2026);
 	return 0;
}
