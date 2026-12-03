#pragma once
#include "Day.h"

class Day3 : public Day
{
public:
	Day3();

protected:
	void IngestData() override;

	uint64_t PartA_impl() override;
	uint64_t PartB_impl() override;

private:
	uint64_t m_Width, m_Height;
	std::vector<uint64_t> m_TreeIndexList;
};