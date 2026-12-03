#ifndef SIMULATION_H
#define SIMULATION_H

#include "Board.h"
#include "Rook.h"

#include <vector>

namespace chess
{
	class Simulation
	{
	public:
		explicit Simulation(int rook_count);
		void Start();

	private:
		std::shared_ptr<Board> m_board;
		std::vector<Rook> m_rooks;
	};
}

#endif /* SIMULATION_H */