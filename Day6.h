#pragma once
#include "Day.h"

class Day6 : public Day
{
public:
	Day6();

protected:
	void IngestData() override;

	uint64_t PartA_impl() override;
	uint64_t PartB_impl() override;

private:
};