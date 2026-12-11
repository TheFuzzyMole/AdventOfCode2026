#pragma once
#include "Day.h"
#include <vector>

class Day10 : public Day
{
public:
	Day10();

protected:
	void IngestData() override;

	uint64_t PartA_impl() override;
	uint64_t PartB_impl() override;

private:
	struct Region
	{
	public:
		std::string Map;
		std::string PathMap;
		uint64_t Width;
		std::string Path;
	};
	std::vector<Region> m_RegionList;
};