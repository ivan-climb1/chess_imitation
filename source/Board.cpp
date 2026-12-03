#include "Board.h"

#include "Random.h"

#include <chrono>

namespace
{
	constexpr int EMPTY_CELL{0};
	constexpr auto TIMEOUT{std::chrono::seconds(5)};
	using Clock =std::chrono::steady_clock;


	int to_index(Square square)
	{
		return square.row * BOARD_SIZE + square.col;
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

Board::Board(int rook_count):
	m_cells{},
	m_rook_count{rook_count}
{
	for (int id{1}; id <= rook_count; ++id)
	{
		while (true)
		{
			const Square candidate{Random::Board_index(), Random::Board_index()};
			if (m_cells[to_index(candidate)] == EMPTY_CELL)
			{
				m_cells[to_index(candidate)] = id;
				m_positions[id] = candidate;
				break;
			}
		}
	}
}

bool Board::Move_roock(int rook_id, Square target)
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

	m_cells[to_index(from)] = EMPTY_CELL;
	m_cells[to_index(target)] = rook_id;
	position->second = target;
	m_con_var.notify_all();

	return true;
}

Square Board::Get_position(int rook_id) const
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
		if (m_cells[to_index(current)] != EMPTY_CELL)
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