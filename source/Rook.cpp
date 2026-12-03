#include "Rook.h"

#include "Random.h"
#include "Log.h"

#include <chrono>
#include <string>

namespace
{
	constexpr int TOTAL_STEPS{50};
	constexpr auto SLEEP_TIME{std::chrono::milliseconds(300)};
}

namespace chess
{
	Rook::Rook(int id, std::shared_ptr<Board> board):
		m_id{id},
		m_board{board}
	{
	}

	void Rook::Run()
	{
		for (int step{1}; step <= TOTAL_STEPS; ++step)
		{
			Square current{m_board->Get_position(m_id)};
			Square target{m_random.Next_square(current)};

			const bool isMoved{m_board->Move_roock(m_id, target)};
			if (isMoved)
			{
	//			Log::Write("Rook " + std::to_string(m_id) + " move number " + std::to_string(step) +
	//					   " -> (" + std::to_string(target.row) + ", " + std::to_string(target.col) + ")");
			}
			else
			{
	//			Log::Write("Rook " + std::to_string(m_id) + " move number " + std::to_string(step) +
	//					   " -> timeout");
			}

			if (step < TOTAL_STEPS - 1)
			{
				std::this_thread::sleep_for(SLEEP_TIME);
			}
		}
	}
}