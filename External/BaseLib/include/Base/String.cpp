#include "String.hpp"

namespace base
{
	String ToString(int value)
	{
		char str[20]{};

		int i = 0, isNegative = 0;

		if (value == 0)
		{
			str[i++] = '0';
			str[i] = '\0';

			return String(str);
		}

		if (value < 0)
		{
			isNegative = 1;
			value = -value;
		}

		while (value != 0)
		{
			int digit = value % 10;
			str[i++] = digit + '0';
			value = value / 10;
		}

		if (isNegative)
			str[i++] = '-';

		str[i] = '\0';

		int start = 0, end = i - 1;

		while (start < end)
		{
			char temp = str[start];
			str[start] = str[end];
			str[end] = temp;
			start++;
			end--;
		}

		return String(str);
	}

	String ToString(const char* value)
	{
		return String(value);
	}

	String ToString(String&& value)
	{
		return Move(value);
	}
}