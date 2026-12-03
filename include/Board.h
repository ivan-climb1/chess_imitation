#ifndef BOARD_H
#define BOARD_H

#include "Square.h"

#include <mutex>
#include <condition_variable>
#include <unordered_map>
#include <array>

class Board
{
public:
	explicit Board(int rook_count);

	bool Move_roock(int rook_id, Square target);
	Square Get_position(int rook_id) const;

private:
	bool is_path_free(Square from, Square to) const;

	mutable std::mutex m_mutex;
	std::condition_variable m_con_var;
	std::array<int, BOARD_SIZE * BOARD_SIZE> m_cells;
	std::unordered_map<int, Square> m_positions;
	int m_rook_count;
};

#endif /* BOARD_H */