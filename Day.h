#pragma once
#include <cstdint>
#include <filesystem>
#include <print>
#include <fstream>

class Day
{
public:
	Day() {}

	void Run();

protected:
	std::filesystem::path m_InputFile;

	void virtual IngestData() = 0;
	uint64_t virtual PartA_impl() = 0;
	uint64_t virtual PartB_impl() = 0;
};