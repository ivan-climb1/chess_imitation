#ifndef SIMULATION_H
#define SIMULATION_H

#include "Board.h"
#include "Rook.h"

#include <vector>
#include <cstddef>

namespace chess
{
	class Simulation
	{
	public:
		explicit Simulation(std::size_t rook_count);
		void Start();

	private:
		std::shared_ptr<Board> m_board;
		std::vector<Rook> m_rooks;
	};
}

#endif /* SIMULATION_H */