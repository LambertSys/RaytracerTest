#include "CLib.hpp"

#include <cstring>
#include <cmath>
#include <cctype>

namespace base::clib
{
	void* Memcpy(void* destination, void const* source, usize size)
	{
		return ::memcpy(destination, source, size);
	}

	usize Strlen(const char* str)
	{
		return ::strlen(str);
	}

	float Log2f(float value)
	{
		return ::log2f(value);
	}

	double Log2(double value)
	{
		return ::log2(value);
	}

	bool IsDigit(char value)
	{
		return static_cast<bool>(isdigit(value));
	}

}

