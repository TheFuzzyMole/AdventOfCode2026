#include "Day4.h"

Day4::Day4()
{
	m_InputFile = "Inputs/Day4.txt";
}

void Day4::IngestData()
{
	std::ifstream inputFile(m_InputFile);

	if (!inputFile.is_open())
	{
		std::println("Failed to open input file");
		return;
	}

	m_BarcodeList.clear();
	std::string barcode;
	while (std::getline(inputFile, barcode))
	{
		m_BarcodeList.emplace_back(barcode);
	}
}

uint64_t Day4::PartA_impl()
{
	uint64_t totalRequiredInstructions = 0;
	for (std::string barcode : m_BarcodeList)
	{
		for (uint64_t pattSize = 1; pattSize <= barcode.size(); pattSize++) //start with the best case and get worse as proven negative
		{
			bool patternCorrect = true;
			for (uint64_t startPattIdx = 0; startPattIdx < pattSize; startPattIdx++) //check each char in the pattern...
			{
				char check = barcode[startPattIdx];
				for (uint64_t currPattIdx = startPattIdx + pattSize; currPattIdx < barcode.size(); currPattIdx += pattSize) //...against it's repeat positions
				{
					if (barcode[currPattIdx] == '?') { continue; } //skip wildcards
					
					if (check == '?') { check = barcode[currPattIdx]; } //found a requirement of position
					else if (check != barcode[currPattIdx]) { patternCorrect = false; break; } //requirement of position doesnt match, fail condition
				}

				if (!patternCorrect) { break; } //if this pattern position broke it, fail condition
			}

			if (patternCorrect) { totalRequiredInstructions += pattSize; break; } //found the minimum valid pattern size, success condition
		}
	}

	return totalRequiredInstructions;
}

uint64_t Day4::PartB_impl()
{
	std::string barcode;
	for (std::string barcodePiece : m_BarcodeList)
	{
		barcode += barcodePiece;
	}

	for (uint64_t pattSize = 6; pattSize <= barcode.size(); pattSize++) //start with the best case and get worse as proven negative assuming at least 6 as all letters will be present
	{
		bool patternCorrect = true;
		for (uint64_t startPattIdx = 0; startPattIdx < pattSize; startPattIdx++) //check each char in the pattern...
		{
			char check = barcode[startPattIdx];
			for (uint64_t currPattIdx = startPattIdx + pattSize; currPattIdx < barcode.size(); currPattIdx += pattSize) //...against it's repeat positions
			{
				if (barcode[currPattIdx] == '?') { continue; } //skip wildcards

				if (check == '?') { check = barcode[currPattIdx]; } //found a requirement of position
				else if (check != barcode[currPattIdx]) { patternCorrect = false; break; } //requirement of position doesnt match, fail condition
			}

			if (!patternCorrect) { break; } //if this pattern position broke it, fail condition
		}

		if (patternCorrect) { return pattSize;} //found the minimum valid pattern size, success condition
	}

	return 0;
}
