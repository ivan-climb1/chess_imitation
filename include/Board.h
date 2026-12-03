#ifndef BOARD_H
#define BOARD_H

#include "Definitions.h"
#include "Square.h"
#include "Random.h"

#include <mutex>
#include <condition_variable>
#include <unordered_map>
#include <array>
#include <cstddef>

namespace chess
{
	class Board
	{
	public:
		explicit Board(std::size_t rook_count);

		bool Move_roock(std::size_t rook_id, Square target);
		Square Get_position(std::size_t rook_id) const;

	private:
		bool is_path_free(Square from, Square to) const;

		std::size_t m_rook_count;
		Random m_random;
		mutable std::mutex m_mutex;
		std::condition_variable m_con_var;
		std::unordered_map<std::size_t, Square> m_positions;
		std::array<bool, BOARD_SIZE * BOARD_SIZE> m_cells;
	};
}

#endif /* BOARD_H */