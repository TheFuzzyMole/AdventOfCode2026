#pragma once
#include "Day.h"

class Day4 : public Day
{
public:
	Day4();

protected:
	void IngestData() override;

	uint64_t PartA_impl() override;
	uint64_t PartB_impl() override;

private:
	std::vector<std::string> m_BarcodeList;
};