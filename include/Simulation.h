#ifndef SIMULATION_H
#define SIMULATION_H

#include "Board.h"
#include "Rook.h"

#include <vector>

class Simulation
{
public:
	explicit Simulation(int rook_count);
	void Start();

private:
	Board m_board;
	std::vector<Rook> m_rooks;
};

#endif /* SIMULATION_H */