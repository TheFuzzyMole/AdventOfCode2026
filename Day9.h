#pragma once
#include "Day.h"
#include <bitset>
#include <vector>

class Day9 : public Day
{
public:
	Day9();

protected:
	void IngestData() override;

	uint64_t PartA_impl() override;
	uint64_t PartB_impl() override;

private:
	int64_t m_Width;
	std::vector<std::bitset<6>> m_Map;

};