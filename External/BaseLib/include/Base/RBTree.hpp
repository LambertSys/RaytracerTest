#pragma once

#include "Types.hpp"
#include "Concepts.hpp"

namespace base
{
	enum class RBNodeColor : short
	{
		Red,
		Black
	};

	template<typename ValueT>
		requires IsMovable<ValueT>
	class RBNode
	{
	private:
		RBNode* parent;
		RBNode* left;
		RBNode* right;

		ValueT value;

		RBNodeColor color;

	public:
		RBNode() = default;

		RBNode(ValueT& value, RBNodeColor color)
		{
			this->value = value;
			this->color = color;

			left = right = parent = nullptr;
		}

		RBNode(RBNode& copy)
		{
			this->value = copy.value;
			this->color = copy.color;

			left = right = parent = nullptr;
		}

		RBNode(RBNode&& move)
		{
			this->value = std::move(move.value);
			this->color = move.color;

			this->parent = move.parent;
			this->left = move.left;
			this->right = move.right;

			move.parent = nullptr;
			move.left = nullptr;
			move.right = nullptr;
		}

		/// <summary>
		/// Устаналивает указанную ноду как левую для объекта, обновляя связи с обеих сторон.
		/// </summary>
		inline void SetLeftNode(RBNode* node)
		{
			left = node;

			if (node != nullptr)
				node->parent = this;
		}

		inline RBNode* GetLeftNode() { return left; }

		/// <summary>
		/// Устаналивает указанную ноду как правую для объекта, обновляя связи с обеих сторон.
		/// </summary>
		inline void SetRightNode(RBNode* node)
		{
			right = node;

			if (node != nullptr)
				node->parent = this;
		}

		inline RBNode* GetRightNode() { return right; }

		/// <summary>
		/// Устаналивает указанную ноду как родителя для объекта, изменяя только поле parent.
		/// </summary>
		inline void SetParent(RBNode* node) { parent = node; }

		inline RBNode* GetParent() { return parent; }

		inline void SetValue(ValueT& NewValue) { this->value = NewValue; }
		inline ValueT& GetValue() { return value; }

		inline void SetColor(RBNodeColor newColor) { this->color = newColor; }
		inline RBNodeColor GetColor() { return color; }

		/// <summary>
		/// Возвращает результат проверки, является ли нода левым ребенком у родителя.
		/// </summary>
		inline bool IsLeft() 
		{ 
			if (parent == nullptr)
			{
				return false;
			}
			else
			{
				return parent->GetLeftNode() == this ? true : false;
			}
		}

		RBNode* GetUncle()
		{
			if (parent == nullptr) return nullptr;

			RBNode* grandParent = parent->GetParent();

			if (grandParent == nullptr)	return nullptr;

			if (parent->IsLeft())
			{
				return grandParent->GetRightNode();
			}
			else
			{
				return grandParent->GetLeftNode();
			}
		}

		RBNode* GetBrother()
		{
			if (parent == nullptr) return nullptr;

			if (IsLeft())
			{
				return parent->GetRightNode();
			}
			else
			{
				return parent->GetLeftNode();
			}
		}

		RBNode& operator=(RBNode& copy)
		{
			this->value = copy.value;
			this->color = copy.color;

			return *this;
		}

		RBNode& operator=(RBNode&& move)
		{
			this->value = std::move(move.value);
			this->color = move.color;

			this->parent = move.parent;
			this->left = move.left;
			this->right = move.right;

			move.parent = nullptr;
			move.left = nullptr;
			move.right = nullptr;

			return *this;
		}
	};

	/*
	* реализовано (в основном) по данной статье https://habr.com/ru/companies/otus/articles/472040/.
	*/

	/// <summary>
	/// Красно-черное дерево
	/// </summary>
	template<typename ValueT>
		requires IsComparable<ValueT, ValueT>
	class RBTree
	{
	public:
		using Node = RBNode<ValueT>;

	private:
		Node* rootNode;

		uint count;

		/*
		* Вращения влево.
		*/

		void RotateLeftSmall(Node* node)
		{
			Node* parent = node->GetParent();
			Node* grandParent = parent->GetParent();

			if (parent->IsLeft())
			{
				grandParent->SetLeftNode(node);
			}
			else
			{
				grandParent->SetRightNode(node);
			}

			parent->SetRightNode(node->GetLeftNode());
			node->SetLeftNode(parent);
		}

		/*
		*        p
		*      /  \
		*     b    n
		*         / \
		*        a   d
		*
		*    RotateLeftBig(n)
		*
		*   <---------
		*       n
		*      / \
		*     p   d
		*    / \
		*   b   a
		*
		*/

		void RotateLeftBig(Node* node)
		{
			Node* parent = node->GetParent();
			Node* grandParent = parent->GetParent();

			if (parent == rootNode)
			{
				rootNode = node;
				rootNode->SetParent(nullptr);
			}
			else
			{
				if (parent->IsLeft())
				{
					grandParent->SetLeftNode(node);
				}
				else
				{
					grandParent->SetRightNode(node);
				}
			}

			parent->SetRightNode(node->GetLeftNode());

			node->SetLeftNode(parent);
		}

		/*
		* Вращения вправо.
		*/

		void RotateRightSmall(Node* node)
		{
			Node* parent = node->GetParent();
			Node* grandParent = parent->GetParent();

			if (parent->IsLeft())
			{
				grandParent->SetLeftNode(node);
			}
			else
			{
				grandParent->SetRightNode(node);
			}

			parent->SetLeftNode(node->GetRightNode());
			node->SetRightNode(parent);
		}


		/*
		*        p
		*      /  \
		*     n    b
		*    / \
		*   a   d
		*
		*    RotateRightBig(n)
		*
		*   --------->
		*       n
		*      / \
		*     a   p
		*        / \
		*       d   b
		*
		*/

		void RotateRightBig(Node* node)
		{
			Node* parent = node->GetParent();
			Node* grandParent = parent->GetParent();

			if (parent == rootNode)
			{
				rootNode = node;
				rootNode->SetParent(nullptr);
			}
			else
			{
				if (parent->IsLeft())
				{
					grandParent->SetLeftNode(node);
				}
				else
				{
					grandParent->SetRightNode(node);
				}
			}

			parent->SetLeftNode(node->GetRightNode());

			node->SetRightNode(parent);
		}

		/*
		* Поиск случаев, требующих балансировки.
		*/

		bool IsDifferentSidesCase(Node* node, Node* parent, bool isUncleBlack)
		{
			Node* grandParent = parent->GetParent();

			if (grandParent == nullptr) return false;

			if (node->IsLeft())
			{
				return isUncleBlack && parent->GetParent()->GetRightNode() == parent && parent->GetColor() == RBNodeColor::Red;
			}
			else
			{
				return isUncleBlack && parent->GetParent()->GetLeftNode() == parent && parent->GetColor() == RBNodeColor::Red;
			}
		}

		bool IsThindCase(Node* node, Node* parent, bool isUncleBlack)
		{
			Node* grandParent = parent->GetParent();

			if (grandParent == nullptr) return false;

			if (node->IsLeft())
			{
				return isUncleBlack && parent->GetParent()->GetLeftNode() == parent &&
					parent->GetColor() == RBNodeColor::Red;
			}
			else
			{
				return isUncleBlack && parent->GetParent()->GetRightNode() == parent &&
					parent->GetColor() == RBNodeColor::Red;
			}
		}


		void FixAdd(Node* node)
		{
			Node* current = node;

			while (true)
			{
				if (current == rootNode)
				{
					current->SetColor(RBNodeColor::Black);
					break;
				}

				Node* parent = current->GetParent();
				Node* uncle = current->GetUncle();

				bool isUncleBlack = uncle == nullptr ? true : uncle->GetColor() == RBNodeColor::Black;
				bool isLeft = current->IsLeft();

				if (!isUncleBlack && current->GetColor() == RBNodeColor::Red) // первый случай.
				{
					Node* grandParent = parent->GetParent();

					parent->SetColor(RBNodeColor::Black);
					uncle->SetColor(RBNodeColor::Black);

					grandParent->SetColor(RBNodeColor::Red);

					current = grandParent;
				}
				else if (IsDifferentSidesCase(current, parent, isUncleBlack)) // второй случай.
				{
					if (isLeft)
					{
						RotateRightSmall(current);

						current = current->GetRightNode();
					}
					else
					{
						RotateLeftSmall(current);

						current = current->GetLeftNode();
					}
				}
				else if (IsThindCase(current, parent, isUncleBlack)) // третий случай.
				{
					if (isLeft)
					{
						RotateRightBig(parent);

						parent->SetColor(RBNodeColor::Black);
						parent->GetRightNode()->SetColor(RBNodeColor::Red);
					}
					else
					{
						RotateLeftBig(parent);

						parent->SetColor(RBNodeColor::Black);
						parent->GetLeftNode()->SetColor(RBNodeColor::Red);
					}
				}
				else
				{
					break;
				}
			}
		}

		/*
		* Убрать double-black у удаляемой ноды
		*/
		void FixRemove(Node* node)
		{
			Node* brother;
			Node* parent;

			while (true)
			{
				if (node == rootNode)
				{
					return;
				}

				brother = node->GetBrother();
				parent = node->GetParent();

				if (brother == nullptr)
				{
					node = parent;
					continue;
				}

				if (brother->GetColor() == RBNodeColor::Black)
				{
					Node* leftNode = brother->GetLeftNode();
					Node* rightNode = brother->GetRightNode();

					bool isleftRed, isRightRed;

					if (leftNode != nullptr)
					{
						isleftRed = leftNode->GetColor() == RBNodeColor::Red ? true : false;
					}
					else
					{
						isleftRed = false;
					}

					if (rightNode != nullptr)
					{
						isRightRed = rightNode->GetColor() == RBNodeColor::Red ? true : false;
					}
					else
					{
						isRightRed = false;
					}

					if (brother->IsLeft())
					{
						if (leftNode != nullptr)
						{
							if (isleftRed)
							{
								leftNode->SetColor(brother->GetColor());
								brother->SetColor(parent->GetColor());

								RotateRightBig(brother);
							}
						}
						else if (rightNode != nullptr)
						{
							if (isRightRed)
							{
								rightNode->SetColor(RBNodeColor::Black);

								RotateLeftSmall(rightNode);
								RotateRightBig(rightNode);
							}
						}

						parent->SetColor(RBNodeColor::Black);

						break;
					}
					else
					{
						if (rightNode != nullptr)
						{
							if (isRightRed)
							{
								rightNode->SetColor(brother->GetColor());
								brother->SetColor(parent->GetColor());

								RotateLeftBig(brother);
							}
						}
						else if (leftNode != nullptr)
						{
							if (isleftRed)
							{
								leftNode->SetColor(RBNodeColor::Black);

								RotateRightSmall(leftNode);
								RotateLeftBig(leftNode);
							}
						}

						parent->SetColor(RBNodeColor::Black);

						break;
					}

					/* тут недостижимый код из-за break вверху, нужно посмотреть, зачем нужен этот кондишен */
					if (!isleftRed && !isRightRed)
					{
						brother->SetColor(RBNodeColor::Red);

						if (parent->GetColor() == RBNodeColor::Black)
						{
							node = parent;
						}
						else
						{
							parent->SetColor(RBNodeColor::Black);
							break;
						}
					}
				}
				else
				{
					parent->SetColor(RBNodeColor::Red);
					brother->SetColor(RBNodeColor::Black);

					if (brother->IsLeft())
					{
						RotateRightBig(brother);
					}
					else
					{
						RotateLeftBig(brother);
					}

					// алгоритм продолжается с той же нодой...
				}
			}
		}

		void CopyFromTree(RBTree& tree)
		{
			rootNode = new Node(*tree.rootNode);

			// так как дерево должно быть сбалансированным, можно использовать такую формулу: (uint)log2(tree.count) + 1
			uint returnTableSize = (uint)clib::Log2(tree.count) + 1;

			// для перемещения по дереву для копирования
			Node** returnTable = new Node * [returnTableSize];

			// для перемещения по уже скопированному дереву
			Node** copyReturnTable = new Node * [returnTableSize + 1];


			Node* current = tree.rootNode;
			Node* copyCurrent = rootNode;

			uint returnsCount = 0;
			uint copyReturnsCount = 0;

			while (returnsCount != 0 || current != nullptr)
			{
				if (current != nullptr)
				{
					returnTable[returnsCount] = current;

					if (current->GetLeftNode() != nullptr)
					{
						Node* newNode = new Node(*current->GetLeftNode());

						copyCurrent->SetLeftNode(newNode);
						copyReturnTable[copyReturnsCount] = copyCurrent;
						copyCurrent = newNode;

						copyReturnsCount++;
					}
					else
					{
						copyReturnTable[copyReturnsCount] = copyCurrent;
						copyReturnsCount++;
					}

					current = current->GetLeftNode();

					returnsCount++;
				}
				else
				{
					Node* node = returnTable[returnsCount - 1];
					copyCurrent = copyReturnTable[copyReturnsCount - 1];

					if (node->GetRightNode() != nullptr)
					{
						Node* newNode = new Node(*node->GetRightNode());

						copyCurrent->SetRightNode(newNode);
						copyCurrent = newNode;
					}

					returnsCount--;
					copyReturnsCount--;

					current = node->GetRightNode();
				}
			}

			delete[] returnTable;
			delete[] copyReturnTable;
		}

		void DestroyTree()
		{
			if (rootNode == nullptr)
			{
				return;
			}

			if (rootNode->GetLeftNode() == nullptr && rootNode->GetRightNode() == nullptr)
			{
				delete rootNode;
				return;
			}

			int returnsCount = 1;

			Node* prev = nullptr;
			Node* current = rootNode;

			while (returnsCount > 0)
			{
				if (current->GetLeftNode() != nullptr)
				{
					prev = current;

					current = current->GetLeftNode();

					returnsCount++;

					continue;
				}
				else if (current->GetRightNode() != nullptr)
				{
					prev = current;

					current = current->GetRightNode();

					returnsCount++;

					continue;
				}

				if (current->GetParent() == nullptr)
				{
					delete current;
					break;
				}

				bool isLeft = current->IsLeft();

				Node* temp = prev;

				prev = prev->GetParent();

				delete current;

				current = temp;

				if (isLeft)
				{
					current->SetLeftNode(nullptr);
				}
				else
				{
					current->SetRightNode(nullptr);
				}

				returnsCount--;
			}
		}

	public:
		struct Iterator
		{
			Node* returnTable;

			Iterator()
			{

			}


		};

		RBTree() : rootNode(nullptr), count(0) {}

		RBTree(RBTree& copy)
		{
			if (this->rootNode != nullptr)
			{
				DestroyTree();
			}

			this->count = copy.count;

			CopyFromTree(copy);
		}

		RBTree(RBTree&& move)
		{
			if (this->rootNode != nullptr)
			{
				DestroyTree();
			}

			this->count = move.count;
			this->rootNode = move.rootNode;

			move.count = 0;
			move.rootNode = nullptr;
		}

		/// <summary>
		/// Ищет ноду по указанному значению, останавливаясь на первом результате
		/// </summary>
		Node* FindNode(ValueT& value)
		{
			if (count == 0)
			{
				return nullptr;
			}

			Node* current = rootNode;

			while (current != nullptr)
			{
				ValueT& temp = current->GetValue();

				if (temp == value)
				{
					return current;
				}

				if (value > temp)
				{
					current = current->GetRightNode();
				}
				else
				{
					current = current->GetLeftNode();
				}
			}

			return nullptr;
		}

		void Add(ValueT& value)
		{
			count++;

			if (rootNode == nullptr)
			{
				rootNode = new Node(value, RBNodeColor::Black);

				return;
			}

			Node* current = rootNode;

			while (true)
			{
				if (value > current->GetValue())
				{
					if (current->GetRightNode() == nullptr)
					{
						break;
					}
					else
					{
						current = current->GetRightNode();
					}
				}
				else
				{
					if (current->GetLeftNode() == nullptr)
					{
						break;
					}
					else
					{
						current = current->GetLeftNode();
					}
				}
			}

			Node* node = new Node(value, RBNodeColor::Red);

			if (value > current->GetValue())
			{
				current->SetRightNode(node);
			}
			else
			{
				current->SetLeftNode(node);
			}

			FixAdd(node);
		}

		void Add(ValueT&& value)
		{
			ValueT temp = std::move(value);

			Add(temp);
		}

		bool Contains(ValueT& value)
		{
			return FindNode(value) == nullptr ? false : true;
		}

		bool Contains(ValueT&& value)
		{
			return Contains(value);
		}

		/*
		* Использовано это: https://www.geeksforgeeks.org/deletion-in-red-black-tree/
		*/

		void Remove(Node* node)
		{
			count--;

			bool isRoot = node == rootNode;

			if (isRoot &&
				(node->GetLeftNode() == nullptr && node->GetRightNode() == nullptr))
			{
				delete rootNode;
				rootNode = nullptr;
				return;
			}

			bool isLeft = node->IsLeft();

			bool hasLeftNode = node->GetLeftNode() != nullptr, hasRightNode = node->GetRightNode() != nullptr;

			Node* parent = node->GetParent();
			Node* child;

			RBNodeColor color = node->GetColor();

			if (!hasLeftNode && !hasRightNode) // нет детей
			{

				if (color == RBNodeColor::Black)
				{
					FixRemove(node);
				}

				if (isLeft)
				{
					parent->SetLeftNode(nullptr);
				}
				else
				{
					parent->SetRightNode(nullptr);
				}

				delete node;
			}
			else if (hasLeftNode && hasRightNode) // есть обе ноды
			{
				// В будущем это можно будет заменить на функцию поиска следующего элемента
				Node* successor = node->GetRightNode();

				while (successor->GetLeftNode() != nullptr)
				{
					successor = successor->GetLeftNode();
				}

				node->SetValue(successor->GetValue());

				child = successor->GetRightNode();
				parent = successor->GetParent();
				color = successor->GetColor();
				isLeft = successor->IsLeft();

				if (child != nullptr)
				{
					if (child->GetColor() == RBNodeColor::Black && color == RBNodeColor::Black)
					{
						FixRemove(successor);
					}
					else
					{
						child->SetColor(RBNodeColor::Black);
					}

					if (isLeft)
					{
						parent->SetLeftNode(child);
					}
					else
					{
						parent->SetRightNode(child);
					}

				}
				else
				{
					if (color == RBNodeColor::Black)
					{
						FixRemove(successor);
					}

					if (isLeft)
					{
						parent->SetLeftNode(nullptr);
					}
					else
					{
						parent->SetRightNode(nullptr);
					}

				}

				delete successor;
			}
			else // есть одна из нод
			{
				if (hasLeftNode)
					child = node->GetLeftNode();
				else
					child = node->GetRightNode();

				if (color == RBNodeColor::Red || child->GetColor() == RBNodeColor::Red)
				{
					child->SetColor(RBNodeColor::Black);
				}
				else
				{
					FixRemove(node);
				}

				if (!isRoot)
				{
					if (isLeft)
					{
						parent->SetLeftNode(child);
					}
					else
					{
						parent->SetRightNode(child);
					}
				}
				else
				{
					rootNode = child;
					child->SetParent(nullptr);
				}

				delete node;
			}
		}

		void Remove(ValueT& value)
		{
			Node* node = FindNode(value);

			if (node != nullptr)
			{
				Remove(node);
			}
		}

		void Remove(ValueT&& value)
		{
			ValueT temp = std::move(value);

			Remove(temp);
		}

		Node* GetRoot() { return rootNode; }

		uint GetCount() { return count; }

		RBTree& operator=(RBTree&& copy)
		{
			this->rootNode = copy.rootNode;
			this->count = copy.count;

			copy.rootNode = nullptr;
			copy.count = 0;
		}

#ifdef _DEBUG
		/// <summary>
		/// Perfomance Testing only!!!! Don`t use!!
		/// </summary>
		void Destroy()
		{
			DestroyTree();
		}
#endif

		~RBTree()
		{
			DestroyTree();
		}
	};
}