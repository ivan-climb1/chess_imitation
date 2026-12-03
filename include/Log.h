#ifndef LOG_H
#define LOG_H

#include <string_view>

namespace chess::log
{
	void Write(std::string_view message);
}

#endif /* LOG_H */