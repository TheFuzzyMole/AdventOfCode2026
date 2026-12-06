#include "Day5.h"
#include <string>
#include <cmath>
#include <numeric>
#include <print>
#include <queue>

Day5::Day5()
{
	m_InputFile = "Inputs/Day5.txt";
}

void Day5::IngestData()
{
	std::ifstream inputFile(m_InputFile);

	if (!inputFile.is_open())
	{
		std::println("Failed to open input file");
		return;
	}

	m_BtnFuncList.clear();
	std::string buffer;
	char ch;
	while (inputFile.get(ch))
	{
		if (ch == ' ' || ch == '[') { continue; }
		if (ch == ']')
		{
			if (buffer.size() == 1)
			{
				m_BtnFuncList.emplace_back(std::bind(&Day5::Append, std::placeholders::_1, buffer[0] - 48));
			}
			else if (buffer.starts_with('*'))
			{
				m_BtnFuncList.emplace_back(std::bind(&Day5::Multiply, std::placeholders::_1, buffer[1] - 48));
			}
			else if (buffer.starts_with('/'))
			{
				m_BtnFuncList.emplace_back(std::bind(&Day5::Divide, std::placeholders::_1, buffer[1]-48));
			}
			else if (buffer == "oct")
			{
				m_BtnFuncList.emplace_back(std::bind(&Day5::Octal, std::placeholders::_1));
			}
			else if (buffer == "bksp")
			{
				m_BtnFuncList.emplace_back(std::bind(&Day5::Bksp, std::placeholders::_1));
			}
			else //must be replace
			{
				m_BtnFuncList.emplace_back(std::bind(&Day5::Replace, std::placeholders::_1, buffer[0]-48, buffer[3]-48));
			}
			buffer = "";
			continue;
		}
		buffer += ch;
	}
}



uint64_t Day5::PartA_impl()
{
	m_PossibleResultList.clear();
	m_PossibleResultList.insert(0);
	std::vector<uint64_t> frontier, next;
	frontier.emplace_back(0);

	for (int i = 0; i < 3; i++)
	{
		for (uint64_t numFront : frontier)
		{
			for (uint32_t btnIdx = 0; btnIdx < m_BtnFuncList.size(); btnIdx++)
			{
				uint64_t num = numFront;
				m_BtnFuncList[btnIdx](num);
				if (num < 10000 && !m_PossibleResultList.contains(num))
				{
					m_PossibleResultList.insert(num);
					next.emplace_back(num);
				}
			}
		}
		frontier = next;
		next.clear();
	}
	return std::accumulate(m_PossibleResultList.begin(), m_PossibleResultList.end(), 0);
}



uint64_t Day5::PartB_impl()
{
	m_PossibleResultList.clear();
	m_PossibleResultList.insert(0);

	std::queue<uint64_t> openList;
	openList.push(0);

	while (openList.size() != 0)
	{
		for (int btnIdx = 0; btnIdx < m_BtnFuncList.size(); btnIdx++)
		{
			uint64_t testNum = openList.front();
			m_BtnFuncList[btnIdx](testNum);
			if (testNum < 10000 && !m_PossibleResultList.contains(testNum))
			{
				m_PossibleResultList.emplace(testNum);
				openList.push(testNum);
			}
		}
		openList.pop();
	}

	return std::accumulate(m_PossibleResultList.begin(), m_PossibleResultList.end(), 0);
}

void Day5::Append(uint64_t& source, uint64_t newDigit)
{
	source *= 10;
	source += newDigit;
}

void Day5::Multiply(uint64_t& source, uint64_t factor)
{
	source *= factor;
}

void Day5::Divide(uint64_t& source, uint64_t divisor)
{
	long double res = (long double)source / divisor;
	source = std::floor(res);
}

void Day5::Replace(uint64_t& source, uint64_t target, uint64_t result)
{
	std::string sourceStr = std::to_string(source);
	target += 48;
	result += 48;
	for (char& digit : sourceStr)
	{
		if (digit == target) { digit = result; }
	}
	source = std::stoull(sourceStr);
}

void Day5::Octal(uint64_t& source)
{
	uint64_t decimal = source;
	source = 0;
	for (uint64_t decDigitVal = 1; decimal > 0; decDigitVal *= 10)
	{
		uint64_t remainder = decimal % 8;
		source += remainder * decDigitVal;
		decimal /= 8;
	}
}

void Day5::Bksp(uint64_t& source)
{
	source /= 10;
}
