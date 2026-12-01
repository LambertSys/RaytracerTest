#include "MathLimits.hpp"

#include <climits>

namespace base::math
{
	template<>
	int MaxValue()
	{
		return INT_MAX;
	}

	template<>
	int MinValue()
	{
		return INT_MIN;
	}
}
