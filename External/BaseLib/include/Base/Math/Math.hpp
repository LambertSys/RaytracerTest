#pragma once

namespace base::math
{
	template<typename ValueT>
	ValueT Max(ValueT value1, ValueT value2)
	{
		if (value1 > value2)
		{
			return value1;
		}
		else
		{
			return value2;
		}
	}

	template<typename ValueT>
	ValueT Min(ValueT value1, ValueT value2)
	{
		if (value1 < value2)
		{
			return value1;
		}
		else
		{
			return value2;
		}
	}

	double Sqrt(double value);

	float Sqrt(float value);
}
