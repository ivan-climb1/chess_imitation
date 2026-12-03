#ifndef ROOK_H
#define ROOK_H

#include "Board.h"
#include "Random.h"

#include <memory>
#include <cstddef>

namespace chess
{
	class Rook
	{
	public:
		Rook(std::size_t id, std::shared_ptr<Board> board);
		void Run();

	private:
		std::size_t m_id;
		Random m_random;
		std::shared_ptr<Board> m_board;
	};
}

#endif /* ROOK_H */