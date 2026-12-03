#include "Log.h"

#include <mutex>
#include <iostream>

namespace chess::log
{
	void Write(std::string_view message)
	{
		static std::mutex mutex;
		std::lock_guard lock{mutex};
		std::cout << message << std::endl;
	}
}