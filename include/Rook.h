#ifndef ROOK_H
#define ROOK_H

#include "Board.h"

class Rook
{
public:
	Rook(int id, Board& board);
	void Run();

private:
	int m_id;
	Board& m_board;
};

#endif /* ROOK_H */