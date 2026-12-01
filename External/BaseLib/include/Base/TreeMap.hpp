#pragma once

#include <type_traits>

#include "RBTree.hpp"
#include "Pair.hpp"

namespace base
{
	template<typename KeyT, typename ValueT>
	class TreeMap
	{
	private:
		using TreePair = Pair<KeyT, ValueT>;
		using TreeT = RBTree<Pair<KeyT, ValueT>>;
		using NodeT = TreeT::Node;

		TreeT tree;

	public:
		TreeMap() : tree() { }

		TreeMap(TreeMap& copy)
		{
			this->tree = copy.tree;
		}

		TreeMap(TreeMap&& move)
		{
			this->tree = std::move(move.tree);
		}

		void Add(KeyT& key, ValueT& value)
		{
			tree.Add(TreePair(key, value));
		}

		void Add(KeyT&& key, ValueT&& value)
		{
			Add(key, value);
		}

		void Add(KeyT& key, ValueT&& value)
		{
			ValueT temp = std::move(value);

			Add(key, temp);
		}

		void Remove(KeyT& key)
		{
			TreePair pair{ key };

			tree.Remove(pair);
		}

		void Remove(KeyT&& key)
		{
			tree.Remove({ key });
		}

		TreeT& GetTree()
		{
			return tree;
		}

		ValueT& operator[](KeyT& key)
		{
			TreePair pair(key);

			NodeT* node = tree.FindNode(pair);

			return node->GetValue().second;
		}

		ValueT& operator[](KeyT&& key)
		{
			KeyT temp = std::move(key);

			return operator[](temp);
		}

		TreeMap& operator=(TreeMap& copy)
		{
			this->tree = copy.tree;

			return *this;
		}

		TreeMap& operator=(TreeMap&& move)
		{
			this->tree = std::move(move.tree);

			return *this;
		}
	};
}

