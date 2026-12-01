#pragma once
#include "Types.hpp"
#include "String.hpp"

namespace base
{
	void Print(String& value);

	inline void Print(String&& value)
	{
		Print(value);
	}

	void Println(String& value);

	inline void Println(String&& value)
	{
		Println(value);
	}
}