#pragma once

namespace base
{
	class Allocator
	{

	};

	template<typename T, typename... Args>
	T* Alloc(const char* name, Args&&... args)
	{

	}

	template<typename T>
	void Free(T* pointer)
	{

	}
}