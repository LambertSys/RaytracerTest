#pragma once

#include "Concepts.hpp"
#include "String.hpp"

namespace base
{
	template<typename T1, typename T2>
		requires IsCopyable<T1> && IsCopyable<T2> &&
				 IsMovable<T1> && IsMovable<T2>
	struct Pair
	{
		T1 first;
		T2 second;

		Pair() : first(), second() {}

		Pair(Pair& copy)
		{
			first = copy.first;
			second = copy.second;
		}

		Pair(Pair&& move)
		{
			first = std::move(move.first);
			second = std::move(move.second);
		}

		Pair(T1& first) : first(first), second() {}
		Pair(T1& first, T2& second) : first(first), second(second) {}

		Pair& operator=(Pair& copy)
		{
			first = copy.first;
			second = copy.second;

			return *this;
		}

		Pair& operator=(Pair&& move)
		{
			first = std::move(move.first);
			second = std::move(move.second);

			return *this;
		}
	};

	template<typename T1, typename T2>
	bool operator<(Pair<T1, T2> pair1, Pair<T1, T2> pair2)
	{
		return pair1.first < pair2.first;
	}

	template<typename T1, typename T2>
	bool operator>(Pair<T1, T2> pair1, Pair<T1, T2> pair2)
	{
		return pair1.first > pair2.first;
	}

	template<typename T1, typename T2>
	bool operator==(Pair<T1, T2> pair1, Pair<T1, T2> pair2)
	{
		return pair1.first == pair2.first;
	}


	template<typename T1, typename T2>
	String ToString(Pair<T1, T2> pair)
	{
		return ToString(pair.first) + " " + ToString(pair.second);
	}
}