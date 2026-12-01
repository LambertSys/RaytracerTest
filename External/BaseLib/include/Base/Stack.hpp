#pragma once

#include "Vector.hpp"

namespace base
{
	template<typename ValueT>
	class Stack
	{
	private:
		Vector<ValueT> data;

	public:
		Stack() = default;

		void Push(ValueT& value)
		{
			data.Add(value);
		}

		void Push(ValueT&& value)
		{
			Push(value);
		}

		ValueT& Pop()
		{

		}
	};
}