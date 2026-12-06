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
	std::map<const uint64_t, Node>::iterator nodeA = std::find_if(m_NodeList.begin(), m_NodeList.end(), [](std::pair<const uint64_t, Node>& check) { return check.second.connectionSet.size() == 2; });
	
	std::deque<uint64_t> openList;
	std::set<uint64_t> closedList;

	nodeA->second.distFromA = 0;
	openList.emplace_back(nodeA->first);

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


	std::map<const uint64_t, Node>::iterator nodeB = std::find_if(std::next(nodeA), m_NodeList.end(), [](std::pair<const uint64_t, Node>& check) { return check.second.connectionSet.size() == 2; });
	std::map<const uint64_t, Node>::iterator otherNodeB = std::find_if(std::next(nodeB), m_NodeList.end(), [](std::pair<const uint64_t, Node>& check) { return check.second.connectionSet.size() == 2; });
	//choose the corner which is actually closer to A. If they are the same then it doesnt matter
	nodeB = nodeB->second.distFromA > otherNodeB->second.distFromA ? otherNodeB : nodeB;
	
	closedList.clear();
	nodeB->second.distFromB = 0;
	openList.emplace_back(nodeB->first);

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

	return std::find_if(m_NodeList.begin(), m_NodeList.end(), [&nodeA](std::pair<const uint64_t, Node>& check) { return check.second.distFromB == check.second.distFromA && check.second.distFromB == nodeA->second.distFromB; })->first;
}

uint64_t Day6::PartB_impl()
{
	//work out what way round A and B are
	std::deque<uint64_t> openList;
	openList.emplace_back(1);

	while (openList != 0;)
	return 0;
}
