#pragma once
#include "Day.h"
#include <map>

class Day1 : public Day
{
public:
	Day1();

protected:
	void IngestData() override;

	uint64_t PartA_impl() override;
	uint64_t PartB_impl() override;

private:
	std::map<uint64_t, uint64_t> m_NumFreq;
};