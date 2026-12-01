#include "Utils.hpp"

#include "../Types.hpp"

#include <climits>
#include <cstdint>

namespace base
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

	template<>
	uint MaxValue()
	{
		return UINT32_MAX;
	}

	template<>
	uint MinValue()
	{
		return 0;
	}

	template<>
	usize MaxValue()
	{
		return UINT64_MAX;
	}
}