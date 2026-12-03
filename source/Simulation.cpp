#include "Simulation.h"

#include <thread>

namespace chess
{
	Simulation::Simulation(std::size_t rook_count):
		m_board{std::make_shared<Board>(rook_count)}
	{
		m_rooks.reserve(rook_count);
		for (std::size_t id{1}; id <= rook_count; ++id)
		{
			m_rooks.emplace_back(Rook{id, m_board});
		}
	}

	void Simulation::Start()
	{
		std::vector<std::jthread> threads;
		threads.reserve(m_rooks.size());

		for (auto& rook : m_rooks)
		{
			threads.emplace_back([&rook]()
			{
				rook.Run();
			});
		}
	}
}