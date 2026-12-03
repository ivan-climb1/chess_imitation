#ifndef SQUARE_H
#define SQUARE_H

constexpr int BOARD_SIZE{8};

struct Square
{
	int row{0};
	int col{0};

	bool operator==(const Square& other) const
	{
		return this->row == other.row && this->col == other.col;
	}
};

#endif /* SQUARE_H */