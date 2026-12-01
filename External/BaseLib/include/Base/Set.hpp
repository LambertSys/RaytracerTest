#pragma once

#include <utility>

#include "Types.hpp"
#include "RBTree.hpp"

namespace base
{
	template<typename TypeT, typename SizeT = uint>
	class Set
	{
	private:
		RBTree<TypeT> storage;

	public:
		Set() : storage() {}

		void Add(TypeT& value)
		{
			if (!storage.Contains(value))
			{
				storage.Add(value);
			}
		}

		void Add(TypeT&& value)
		{
			Add(value);
		}

		bool Contains(TypeT& value)
		{
			return storage.Contains(value);
		}

		bool Contains(TypeT&& value)
		{
			return Contains(value);
		}

		void Remove(TypeT& value)
		{
			storage.Remove(value);
		}

		void Remove(TypeT&& value)
		{
			TypeT temp = std::move(value);

			Remove(temp);
		}

		SizeT Count() { return static_cast<SizeT>(storage.GetCount()); }
	};
}