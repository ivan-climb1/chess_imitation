#ifndef SQUARE_H
#define SQUARE_H

namespace chess
{
	struct Square
	{
		int row{0};
		int col{0};

		bool operator==(const Square& other) const
		{
			return this->row == other.row && this->col == other.col;
		}
	};
}

#endif /* SQUARE_H */