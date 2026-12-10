#include "Day9.h"
#include <set>

const std::bitset<6> NONE(0b000000);
const std::bitset<6> ALL(0b111111);
const std::bitset<6> UD(0b000001);
const std::bitset<6> LR(0b000010);
const std::bitset<6> RD(0b000100);
const std::bitset<6> LD(0b001000);
const std::bitset<6> RU(0b010000);
const std::bitset<6> LU(0b100000);

Day9::Day9()
{
	m_InputFile = "Inputs/Day9.txt";
}

void Day9::IngestData()
{
	std::ifstream inputFile(m_InputFile);

	if (!inputFile.is_open())
	{
		std::println("Failed to open input file");
		return;
	}

	m_Map.clear();
	std::string line; 
	while (std::getline(inputFile, line))
	{
		for (int64_t lineIdx = 0; lineIdx < line.size(); ++lineIdx)
		{
			switch (line[lineIdx])
			{
			case '#':
				m_Map.emplace_back(NONE);
				break;
			case '.':
				m_Map.emplace_back(ALL);
				break;
			case '|':
				m_Map.emplace_back(UD);
				break;
			case '-':
				m_Map.emplace_back(LR);
				break;
			case 'F':
				m_Map.emplace_back(RD);
				break;
			case '7':
				m_Map.emplace_back(LD);
				break;
			case 'L':
				m_Map.emplace_back(RU);
				break;
			case 'J':
				m_Map.emplace_back(LU);
				break;
			}

			if (lineIdx == 0) //left
			{
				m_Map.back() &= ~(LR | LU | LD);
			}
			else if (lineIdx == line.size() - 1) //right
			{
				m_Map.back() &= ~(LR | RU | RD);
			}
		}
	}

	m_Width = line.size();
	for (int64_t mapIdx = 0; mapIdx < m_Width; ++mapIdx)
	{
		m_Map[mapIdx] &= ~(UD | LU | RU); // top
		m_Map[m_Map.size() - (1 + mapIdx)] &= ~(UD | LD | RD); //bottom
	}
}

uint64_t Day9::PartA_impl()
{
	bool collapsed = true;
	std::set<int64_t> closed;
	while (collapsed)
	{
		collapsed = false;
		for (int64_t mapIdx = 0; mapIdx < m_Map.size(); ++mapIdx)
		{
			//we have already been here
			if (closed.contains(mapIdx)) { continue; }

			//this cell is not decided
			if (m_Map[mapIdx].count() > 1) { continue; }

			//if this cell is a wall
			if (m_Map[mapIdx].count() == 0)
			{
				//not on the left
				if ((mapIdx % m_Width) != 0)
				{
					if (m_Map[mapIdx - 1].count() > 1)
					{
						m_Map[mapIdx - 1] &= ~(LR | RD | RU); collapsed = true;
					}
				}
				//not on the right
				if ((mapIdx + 1) % m_Width != 0)
				{
					if (m_Map[mapIdx + 1].count() > 1)
					{
						m_Map[mapIdx + 1] &= ~(LR | LD | LU); collapsed = true;
					}
				}
				//not on the top
				if ((mapIdx - m_Width) > 0)
				{
					if (m_Map[mapIdx - m_Width].count() > 1)
					{
						m_Map[mapIdx - m_Width] &= ~(UD | LD | RD); collapsed = true;
					}
				}
				//not on the bottom
				if ((mapIdx + m_Width) < m_Map.size())
				{
					if (m_Map[mapIdx + m_Width].count() > 1)
					{
						m_Map[mapIdx + m_Width] &= ~(UD | LU | RU); collapsed = true;
					}
				}
			}
			else
			{
				// left cell valid
				if (mapIdx % m_Width != 0)
				{
					//this cell points left
					if ((m_Map[mapIdx] & (LR | LU | LD)).count() > 0)
					{
						//accept only right
						m_Map[mapIdx - 1] &= (LR | RU | RD);
					}
					else
					{
						//block right
						m_Map[mapIdx - 1] &= ~(LR | RU | RD);
					}
				}
				//right cell valid
				if ((mapIdx + 1) % m_Width != 0)
				{
					//this cell points right
					if ((m_Map[mapIdx] & (LR | RU | RD)).count() > 0)
					{
						//accept only left
						m_Map[mapIdx + 1] &= (LR | LU | LD);
					}
					else
					{
						//block left
						m_Map[mapIdx + 1] &= ~(LR | LU | LD);
					}
				}
				//top cell valid
				if (mapIdx - m_Width > 0)
				{
					//this cell points up
					if ((m_Map[mapIdx] & (UD | LU | RU)).count() > 0)
					{
						//accept only down
						m_Map[mapIdx - m_Width] &= (UD | LD | RD);
					}
					else
					{
						//block down
						m_Map[mapIdx - m_Width] &= ~(UD | LD | RD);
					}
				}
				//bottom cell valid
				if (mapIdx + m_Width < m_Map.size())
				{
					//this cell points down
					if ((m_Map[mapIdx] & (UD | LD | RD)).count() > 0)
					{
						//accept only up
						m_Map[mapIdx + m_Width] &= (UD | LU | RU);
					}
					else
					{
						//block up
						m_Map[mapIdx + m_Width] &= ~(UD | LU | RU);
					}
				}
			}
			
			closed.insert(mapIdx);
		}
	}
	uint64_t cost = 0, x = 0, y = 0;
	for (uint64_t mapIdx = 0; mapIdx < m_Map.size(); ++mapIdx)
	{
		if (m_Map[mapIdx].count() > 1) { continue; }
		uint64_t posFac = 1 + std::floor(mapIdx / m_Width) + ((mapIdx % m_Width) * 1000);
		if ((m_Map[mapIdx] & UD).count() > 0) // |
		{
			cost += 2 * posFac;
		}
		else if ((m_Map[mapIdx] & LR).count() > 0) // -
		{
			cost += 3 * posFac;
		}
		else if ((m_Map[mapIdx] & RD).count() > 0) // F
		{
			cost += 5 * posFac;
		}
		else if ((m_Map[mapIdx] & LD).count() > 0) // 7
		{
			cost += 7 * posFac;
		}
		else if ((m_Map[mapIdx] & RU).count() > 0) // L
		{
			cost += 11 * posFac;
		}
		else if ((m_Map[mapIdx] & LU).count() > 0) // J
		{
			cost += 13 * posFac;
		}
		x++;
		y += (x == m_Width); x %= m_Width;
	}

	return cost;
}

uint64_t Day9::PartB_impl()
{
	return 0;
}
