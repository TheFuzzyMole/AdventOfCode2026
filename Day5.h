#pragma once
#include "Day.h"
#include <vector>
#include <set>
#include <functional>

class Day5 : public Day
{
public:
	Day5();

protected:
	void IngestData() override;

	uint64_t PartA_impl() override;
	uint64_t PartB_impl() override;

private:
	std::vector<std::function<void(uint64_t&)>> m_BtnFuncList;
	std::set<uint64_t> m_PossibleResultList;

	void static Append(uint64_t& source, uint64_t newDigit);
	void static Multiply(uint64_t& source, uint64_t factor);
	void static Divide(uint64_t& source, uint64_t divisor);
	void static Replace(uint64_t& source, uint64_t target, uint64_t result);
	void static Octal(uint64_t& source);
	void static Bksp(uint64_t& source);
};