#include "Board.h"

#include "Definitions.h"
#include "Random.h"

#include <chrono>

namespace
{
	constexpr auto TIMEOUT{std::chrono::seconds(5)};
	using Clock =std::chrono::steady_clock;


	int to_index(chess::Square square)
	{
		return square.row * chess::BOARD_SIZE + square.col;
	}

	int step_towards(int from, int to)
	{
		if (to > from)
		{
			return 1;
		}

		if (to < from)
		{
			return -1;
		}

		return 0;
	}
}

namespace chess
{
	Board::Board(std::size_t rook_count):
		m_rook_count{rook_count},
		m_cells{}
	{
		for (std::size_t id{1}; id <= rook_count; ++id)
		{
			while (true)
			{
				const Square candidate{m_random.Board_index(), m_random.Board_index()};
				if (!m_cells[to_index(candidate)])
				{
					m_cells[to_index(candidate)] = true;
					m_positions[id] = candidate;
					break;
				}
			}
		}
	}

	bool Board::Move_roock(std::size_t rook_id, Square target)
	{
		std::unique_lock lock{m_mutex};

		const auto position{m_positions.find(rook_id)};
		if (position == m_positions.end())
		{
			return false;
		}

		const Square from{position->second};
		auto deadline{Clock::now() + TIMEOUT};

		while (!is_path_free(from, target))
		{
			if (m_con_var.wait_until(lock, deadline) == std::cv_status::timeout)
			{
				return false;
			}
		}

		m_cells[to_index(from)] = false;
		m_cells[to_index(target)] = true;
		position->second = target;
		m_con_var.notify_all();

		return true;
	}

	Square Board::Get_position(std::size_t rook_id) const
	{
		std::lock_guard lock{m_mutex};
		const auto position{m_positions.find(rook_id)};
		if (position == m_positions.end())
		{
			return {};
		}

		return position->second;
	}

	bool Board::is_path_free(Square from, Square to) const
	{
		int row_step{step_towards(from.row, to.row)};
		int col_step{step_towards(from.col, to.col)};

		Square current{from.row + row_step, from.col + col_step};
		while (true)
		{
			if (m_cells[to_index(current)])
			{
				return false;
			}

			if (current == to)
			{
				break;
			}

			current.row += row_step;
			current.col += col_step;
		}

		return true;
	}
}