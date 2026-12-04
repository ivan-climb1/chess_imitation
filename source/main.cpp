#include "Simulation.h"

#include <iostream>
#include <cstddef>

int main()
{
	std::cout << "Hello! This programm imitation chess game!" << std::endl;

	constexpr std::size_t ROOK_COUNT{4};
	chess::Simulation simulation(ROOK_COUNT);
	simulation.Start();

	std::cout << "Finish! Goodbye" << std::endl;

	return 0;
}