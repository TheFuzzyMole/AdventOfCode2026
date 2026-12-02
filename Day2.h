#pragma once
#include "Day.h"
#include <vector>

class Day2 : public Day
{
public:
	Day2();

protected:
	void IngestData() override;

	uint64_t PartA_impl() override;
	uint64_t PartB_impl() override;

private:
	std::vector<char> m_Targets;
};