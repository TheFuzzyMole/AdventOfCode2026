#pragma once
#include "Day.h"

class Day10 : public Day
{
public:
	Day10();

protected:
	void IngestData() override;

	uint64_t PartA_impl() override;
	uint64_t PartB_impl() override;

private:
};