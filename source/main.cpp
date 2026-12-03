#include "Simulation.h"

#include <iostream>

int main()
{
	std::cout << "Chess game" << std::endl;

	Simulation simulation(1);
	simulation.Start();

	return 0;
}