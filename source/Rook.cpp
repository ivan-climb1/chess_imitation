#include "Rook.h"

#include "Random.h"
#include "Log.h"

#include <chrono>
#include <string>
#include <thread>

namespace
{
	constexpr std::size_t TOTAL_STEPS{50};
	constexpr auto SLEEP_TIME{std::chrono::milliseconds(300)};
}

namespace chess
{
	Rook::Rook(std::size_t id, std::shared_ptr<Board> board):
		m_id{id},
		m_board{board}
	{
	}

	void Rook::Run()
	{
		std::size_t step{0};
		while (step < TOTAL_STEPS)
		{
			Square current{m_board->Get_position(m_id)};
			Square target{m_random.Next_square(current)};

			const bool isMoved{m_board->Move_roock(m_id, target)};
			if (isMoved)
			{
				++step;
				log::Write("Rook " + std::to_string(m_id) + " move number " + std::to_string(step) +
						   " -> (" + std::to_string(target.row) + ", " + std::to_string(target.col) + ")");

				if (step < TOTAL_STEPS)
				{
					std::this_thread::sleep_for(SLEEP_TIME);
				}
			}
			else
			{
				log::Write("Rook " + std::to_string(m_id) + " move number " + std::to_string(step) +
						   " -> timeout");
			}
		}
	}
}