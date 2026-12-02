#pragma once
#include "Day.h"

class Day9 : public Day
{
public:
	Day9();

protected:
	void IngestData() override;

	uint64_t PartA_impl() override;
	uint64_t PartB_impl() override;

private:
};