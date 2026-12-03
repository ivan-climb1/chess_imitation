#include "Simulation.h"

#include <iostream>

int main()
{
	std::cout << "Hello! This programm imitation chess game!" << std::endl;

	chess::Simulation simulation(4);
	simulation.Start();

	std::cout << "Finish! Goodbye" << std::endl;

	return 0;
}