#ifndef RANDOM_H
#define RANDOM_H

#include "Square.h"

class Random
{
public:
	static int Board_index();
	static Square Next_square(Square current);

private:
	static int other_in_range(int min, int max, int current);
	static int random_between(int min, int max);
	static int need_move_by_columns();
};

#endif /* RANDOM_H */