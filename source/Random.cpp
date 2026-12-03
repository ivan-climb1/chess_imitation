#include "Random.h"

#include <mutex>
#include <random>

#include "Log.h"

int Random::Board_index()
{
	return random_between(0, BOARD_SIZE - 1);
}

Square Random::Next_square(Square current)
{
	Square target{current};

	if (need_move_by_columns())
	{
		target.col = other_in_range(0, BOARD_SIZE - 1, current.col);
	}
	else
	{
		target.row = other_in_range(0, BOARD_SIZE - 1, current.row);
	}

	Log::Write("get new sqare row = " + std::to_string(target.row) + "; column = " + std::to_string(target.col));
	return target;
}

int Random::other_in_range(int min, int max, int current)
{
	const int candidate{random_between(min, max)};
	if (candidate != current)
	{
		return candidate;
	}

	if (current > min)
	{
		return current - 1;
	}

	return min + 1;
}

int Random::random_between(int min, int max)
{
	static std::mutex mutex;
	static std::mt19937 engine{std::random_device{}()};

	std::lock_guard lock{mutex};
	std::uniform_int_distribution<int> dist(min, max);
	return dist(engine);
}

int Random::need_move_by_columns()
{
	return random_between(0, 1) == 0;
}