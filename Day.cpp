#include "Day.h"
#include <chrono>

void Day::Run()
{
	IngestData();
	double timeTaken = 0;

	std::chrono::steady_clock::time_point startTime = std::chrono::steady_clock::now();
	std::print("PartA answer is : {}", PartA_impl());
	std::chrono::steady_clock::time_point PartATime = std::chrono::steady_clock::now();
	timeTaken = std::chrono::duration_cast<std::chrono::microseconds>(PartATime - startTime).count() / 1000.f;
	std::println(" in {}ms", timeTaken);

	startTime = std::chrono::steady_clock::now();
	std::print("PartB answer is : {}", PartB_impl());
	std::chrono::steady_clock::time_point PartBTime = std::chrono::steady_clock::now();
	timeTaken = std::chrono::duration_cast<std::chrono::microseconds>(PartBTime - startTime).count() / 1000.f;
	std::println(" in {}ms", timeTaken);
}
