#pragma once
#include "Day.h"

class Day8 : public Day
{
public:
	Day8();

protected:
	void IngestData() override;

	uint64_t PartA_impl() override;
	uint64_t PartB_impl() override;

private:
	std::string m_Seed;
	uint64_t m_Start, m_Length;
};