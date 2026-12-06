#pragma once
#include "Day.h"
#include <set>
#include <map>

class Day6 : public Day
{
public:
	Day6();

protected:
	void IngestData() override;

	uint64_t PartA_impl() override;
	uint64_t PartB_impl() override;

private:

	struct Node
	{
	public:
		std::set<uint64_t> connectionSet;
		uint64_t distFromA = (uint64_t)-1, distFromB = (uint64_t)-1;

	};

	std::map<uint64_t, Node> m_NodeList;
	std::map<const uint64_t, Node>::iterator m_NodeA, m_NodeB;
};