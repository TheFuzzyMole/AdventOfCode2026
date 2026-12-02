#pragma once
#include "Day.h"

class Day7 : public Day
{
public:
	Day7();

protected:
	void IngestData() override;

	uint64_t PartA_impl() override;
	uint64_t PartB_impl() override;

private:
};