#pragma once

#include <type_traits>

#include "Types.hpp"
#include "Concepts.hpp"

namespace base
{
	//// <summary>
	/// Базовый класс для вектора
	/// </summary>
	template<typename ValueT, typename SizeT = usize>
		requires IsCopyable<ValueT>
	class Vector
	{
	private:
		ValueT* data;
		SizeT elementsCount;
		SizeT capacity;

		void _Copy(Vector& vector)
		{
			data = new ValueT[vector.capacity]{};
			capacity = vector.capacity;
			elementsCount = vector.elementsCount;

			for (SizeT i = 0; i < vector.elementsCount; i++)
			{
				data[i] = vector.data[i];
			}
		}

		void _Resize(SizeT newSize, ValueT fillValue)
		{
			if (newSize == elementsCount)
			{
				return;
			}

			ValueT* temp = new ValueT[newSize];

			SizeT copiedElemsCount = 0;

			SizeT fillCount = 0;

			if (newSize > elementsCount)
			{
				copiedElemsCount = elementsCount;

				fillCount = newSize - elementsCount;
			}
			else
			{
				copiedElemsCount = newSize;
			}

			for (SizeT i = 0; i < copiedElemsCount; i++)
			{
				temp[i] = ValueT(data[i]);
			}

			if (fillCount != 0)
			{
				SizeT tempLen = elementsCount;

				if (tempLen == 0)
				{
					tempLen = 1;
				}

				for (SizeT i = tempLen - 1; i < (elementsCount + fillCount); i++)
				{
					temp[i] = fillValue;
				}
			}

			elementsCount = newSize;
			capacity = newSize;

			delete[] data;

			data = temp;
		}

	public:
		struct Iterator
		{
			ValueT* pointer;

			Iterator(ValueT* pointer)
			{
				this->pointer = pointer;
			}

			bool operator!=(Iterator value)
			{
				return this->pointer != value.pointer;
			}

			void operator++()
			{
				pointer += 1;
			}

			ValueT& operator*()
			{
				return *pointer;
			}
		};


		Vector()
		{
			data = new ValueT[2]{};
			capacity = 2;
			elementsCount = 0;
		}

		Vector(Vector& copy)
		{
			_Copy(copy);
		}

		Vector(Vector&& move)
		{
			data = move.data;
			capacity = move.capacity;
			elementsCount = move.elementsCount;

			move.capacity = 0;
			move.elementsCount = 0;
			move.data = nullptr;
		}


		Vector(const SizeT initialSize)
		{
			data = new ValueT[initialSize]{};
			capacity = initialSize;
			elementsCount = initialSize;
		}

		Vector(const SizeT initialSize, ValueT fillValue)
		{
			data = new ValueT[initialSize]{};
			capacity = initialSize;
			elementsCount = initialSize;

			for (SizeT i = 0; i < initialSize; i++)
			{
				data[i] = fillValue;
			}
		}


		void Add(ValueT& value)
		{
			if ((elementsCount + 1) > capacity)
			{
				capacity *= 2;

				ValueT* temp = new ValueT[capacity]{};

				for (SizeT i = 0; i < elementsCount; i++)
				{
					temp[i] = ValueT(data[i]);
				}

				delete[] data;

				data = temp;
			}

			data[elementsCount] = ValueT(value);

			elementsCount++;
		}

		void Add(ValueT&& value)
		{
			ValueT val = Move(value);

			Add(val);
		}

		ValueT& operator[](const SizeT index)
		{
			return data[index];
		}

		ValueT* Pointer() { return data; }
		SizeT Count() { return elementsCount; }
		SizeT Capacity() { return capacity; }

		/// <summary>
		/// Изменяет внутренный размер вектора, отбрасывая элементы, находящиеся вне нового размера.
		/// </summary>
		void Resize(const SizeT newSize)
		{
			_Resize(newSize, ValueT());
		}

		void Resize(const SizeT newSize, ValueT fillValue)
		{
			_Resize(newSize, fillValue);
		}

		/*
		* Для Range-based for
		*/

		Iterator begin() { return Iterator(data); }
		Iterator end() { return Iterator(data + elementsCount); }

		bool Contains(ValueT& value)
		{
			for (SizeT i = 0; i < elementsCount; i++)
			{
				if (value == data[i])
				{
					return true;
				}
			}

			return false;
		}

		bool Contains(ValueT&& value)
		{
			return Contains(value);
		}

		void Remove(SizeT index)
		{
			if (index == 0)
			{
				for (int i = 0; i < elementsCount - 1; i++)
				{
					data[i] = data[i + 1];
				}

				elementsCount--;

				return;
			}

			if (index == elementsCount - 1)
			{
				elementsCount--;
				return;
			}

			SizeT rightSize = elementsCount - (index + 1);

			for (SizeT i = index; i < elementsCount - 1; i++)
			{
				data[i] = data[i + 1];
			}

			elementsCount--;
		}

		Vector& operator=(Vector& copy)
		{
			if (data != nullptr)
			{
				delete[] data;
			}

			_Copy(copy);

			return *this;
		}

		Vector& operator=(Vector&& move) noexcept
		{
			if (data != nullptr)
			{
				delete[] data;
			}

			data = move.data;
			elementsCount = move.elementsCount;
			capacity = move.capacity;

			move.data = nullptr;
			move.elementsCount = 0;
			move.capacity = 0;

			return *this;
		}

		~Vector()
		{
			if (data != nullptr)
			{
				delete[] data;
			}

			elementsCount = 0;
			capacity = 0;
		}
	};
}