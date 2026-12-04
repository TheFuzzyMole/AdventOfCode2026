#include "Day3.h"
#include <cmath>

Day3::Day3()
{
	m_InputFile = "Inputs/Day3.txt";
}

void Day3::IngestData()
{
	std::ifstream inputFile(m_InputFile);

	if (!inputFile.is_open())
	{
		std::println("Failed to open input file");
		return;
	}

	m_TreeIndexList.clear();
	std::string rowStr;
	uint32_t rowIdx = 0;
	std::getline(inputFile, rowStr);
	m_Width = rowStr.size();
	do
	{
		for (uint32_t colIdx = 0; colIdx < m_Width; colIdx++)
		{
			if (rowStr[colIdx] == '#')
			{
				m_TreeIndexList.emplace_back((rowIdx * m_Width) + colIdx);
			}
		}
		rowIdx++;
	} while (std::getline(inputFile, rowStr));
	m_Height = rowIdx;
}

uint64_t Day3::PartA_impl()
{
	uint64_t squaresFound = 0;
	for (uint64_t TLIdx = 0; TLIdx < m_TreeIndexList.size() - 4; TLIdx++)
	{
		uint64_t TLx = m_TreeIndexList[TLIdx] % m_Width;
		uint64_t TLy = std::floor(m_TreeIndexList[TLIdx] / m_Width);

		//check all the trees to the right on the same row
		for (uint64_t TRIdx = TLIdx + 1; TRIdx < m_TreeIndexList.size() && std::floor(m_TreeIndexList[TRIdx] / m_Width) == TLy; TRIdx++)
		{
			uint64_t sideLength = (m_TreeIndexList[TRIdx] % m_Width) - TLx;
			//check the bottom left
			if (std::find(m_TreeIndexList.begin(), m_TreeIndexList.end(), m_TreeIndexList[TLIdx] + (sideLength * m_Width)) == m_TreeIndexList.end())
			{ continue; }

			//then the bottom right
			if(std::find(m_TreeIndexList.begin(), m_TreeIndexList.end(), m_TreeIndexList[TRIdx] + (sideLength * m_Width)) == m_TreeIndexList.end())
			{ continue; }

			squaresFound++;
		}

	}
	return squaresFound;
}

uint64_t Day3::PartB_impl()
{
	uint64_t squaresFound = 0;

	for (uint64_t TLIdx = 0; TLIdx < m_TreeIndexList.size() - 3; TLIdx++)
	{
		uint64_t TLx = m_TreeIndexList[TLIdx] % m_Width;
		uint64_t TLy = std::floor(m_TreeIndexList[TLIdx] / m_Width);

		for (uint64_t TRIdx = TLIdx + 1; TRIdx < m_TreeIndexList.size() - 2; TRIdx++)
		{
			uint64_t TRx = m_TreeIndexList[TRIdx] % m_Width;
			uint64_t TRy = std::floor(m_TreeIndexList[TRIdx] / m_Width);

			//if the top right has row wrapped and is actually on the left;
			if (TRx <= TLx) { continue; }

			int64_t vertX = TLy - TRy;
			int64_t vertY = TRx - TLx;

			//if the bottom left is off the left or the bottom right is off the bottom
			if (TLx < abs(vertX) || TRy + vertY > m_Height) { continue; }

			//check bottom left exists
			if(std::find(m_TreeIndexList.begin(), m_TreeIndexList.end(), (TLy + vertY) * m_Width + (TLx + vertX)) == m_TreeIndexList.end())
			{ continue; }

			//check bottom right exists
			if (std::find(m_TreeIndexList.begin(), m_TreeIndexList.end(), (TRy + vertY) * m_Width + (TRx + vertX)) == m_TreeIndexList.end())
			{ continue; }

			squaresFound++;
		}
	}

	return squaresFound;
}
