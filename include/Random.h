#ifndef RANDOM_H
#define RANDOM_H

#include "Square.h"

#include <random>

namespace chess
{
	class Random
	{
	public:
		Random();

		int Board_index();
		Square Next_square(Square current);

	private:
		int other_in_range(int min, int max, int current);
		int random_between(int min, int max);
		int need_move_by_columns();

		std::mt19937 m_engine;
	};
}

#endif /* RANDOM_H */