#pragma once
#include "Day.h"
#include <map>
#include <variant>
#include "Vector2.h"

class Day7 : public Day
{
public:
	Day7();

protected:
	void IngestData() override;

	uint64_t PartA_impl() override;
	uint64_t PartB_impl() override;

private:
#pragma region rules
	/*
	Every rule specifies an equation on the location X and Y. eg The between rule “a is between b and c” equates to
	a - (c-b)/2 = (0,0)
	a + b*0.5 - c*0.5 = (0,0)
	The offset rule “a is b plus some offset”
	a = b + offset
	a - b + offset = (0,0)
	*/
	struct RuleOffset
	{
		AoC::Vector2<int64_t> Offset;
		std::string Target;
	};
	struct RuleBetween
	{
		std::string A, B;
	};
	struct RuleExtend
	{
		std::string Base, Guide;
	};
#pragma endregion

	std::map <std::string, std::vector<std::variant<RuleOffset, RuleBetween, RuleExtend>>> m_RuleList;
	std::map <std::string, AoC::Vector2<int64_t>> m_CoordList;

	void FindLocation(std::string location);
};