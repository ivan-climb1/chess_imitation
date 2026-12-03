#ifndef ROOK_H
#define ROOK_H

#include "Board.h"
#include "Random.h"

#include <memory>

namespace chess
{
	class Rook
	{
	public:
		Rook(int id, std::shared_ptr<Board> board);
		void Run();

	private:
		int m_id;
		Random m_random;
		std::shared_ptr<Board> m_board;
	};
}

#endif /* ROOK_H */