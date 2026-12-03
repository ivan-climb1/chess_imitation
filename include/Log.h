#ifndef LOG_H
#define LOG_H

#include <string_view>

class Log
{
public:
	static void Write(std::string_view message);
};

#endif /* LOG_H */