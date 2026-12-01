#pragma once

#include <type_traits>

#include "Types.hpp"
#include "Vector.hpp"
#include "CLib/CLib.hpp"
#include "../Base/Utils/Utils.hpp"

namespace base
{
	// Класс строки
	template<typename CharT>
	class StringBase
	{
	private:
		CharT* data;
		// размер строки без учета null-терминатора
		usize length;

		constexpr static usize charLen = sizeof(CharT);

		void AllocData(const CharT* str, usize strLength)
		{
			// символ null-терминатора не входит в размер строки, поэтому нужно выделять место под +1 символ

			this->data = new CharT[(strLength + 1)];

			clib::Memcpy(this->data, str, (strLength + 1) * charLen);
		}

	public:
		StringBase() : data(nullptr), length(0) {}

		StringBase(const StringBase& copy)
		{
			if (copy.length == 0)
			{
				data = nullptr;
				length = 0;

				return;
			}

			length = copy.length;

			AllocData(copy.data, length);
		}

		StringBase(StringBase&& move) noexcept
		{
			this->data = move.data;
			this->length = move.length;

			move.data = nullptr;
			move.length = 0;
		}


		StringBase(const CharT* str1)
		{
			length = clib::Strlen(str1);

			AllocData(str1, length);
		}

		StringBase(const CharT* str1, usize length)
		{
			AllocData(str1, length);

			data[length] = '\0';

			this->length = length;
		}

		/*
		*
		*/

		inline CharT* Pointer() const { return data; }

		// Возвращает размер строки, без учета null-терминатора
		inline usize Length() const { return length; }

		inline StringBase SubString(usize startIndex, usize endIndex) const
		{
			return StringBase(data + startIndex, (endIndex - startIndex) + 1);
		}

		// Недоделано
		void Remove(usize index)
		{
			/*if (index == 0)
			{
				for (int i = 0; i < length - 1; i++)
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

			elementsCount--;*/
		}

		void Remove(CharT symbol)
		{
			Optional<usize> pos;

			for (usize i = 0; i < length; i++)
			{
				if (data[i] == symbol)
				{
					pos = i;
				}
			}

			if (pos.HasValue() == false)
			{
				return;
			}

			Remove(pos.Value());
		}

		/*
		*
		*/

		inline CharT& operator[](usize index)
		{
			return data[index];
		}

		StringBase& operator=(const CharT* str1)
		{
			if (this->data != nullptr)
			{
				delete[] this->data;
			}

			length = clib::Strlen(str1);

			AllocData(str1, length);

			return *this;
		}

		StringBase& operator=(StringBase& str1)
		{
			if (this->data != nullptr)
			{
				delete[] this->data;
			}

			length = str1.Length();

			AllocData(str1.data, length);

			return *this;
		}

		StringBase& operator=(StringBase&& str1)
		{
			if (this->data != nullptr)
			{
				delete[] this->data;
			}

			this->data = str1.data;
			this->length = str1.length;

			str1.data = nullptr;
			str1.length = 0;

			return *this;
		}

		StringBase operator+(const CharT* str1)
		{
			StringBase temp(*this);

			temp += str1;

			return temp;
		}

		void operator+=(const CharT* str1)
		{
			usize strLen = clib::Strlen(str1);

			CharT* tempPtr = new CharT[strLen + length + 1];

			clib::Memcpy(tempPtr, this->data, length * charLen);

			CharT* tempPtr2 = tempPtr + length;

			clib::Memcpy(tempPtr2, str1, (strLen + 1) * charLen);

			length = strLen + length;

			delete[] this->data;

			this->data = tempPtr;
		}

		void operator+=(StringBase& str1)
		{
			usize strLen = str1.Length();

			CharT* tempPtr = new CharT[length + strLen + 1];

			clib::Memcpy(tempPtr, this->data, length * charLen);

			CharT* tempPtr2 = tempPtr + length;

			clib::Memcpy(tempPtr2, str1.Pointer(), (strLen + 1) * charLen);

			length = strLen + length;

			delete[] this->data;

			this->data = tempPtr;
		}

		void operator+=(StringBase&& str1)
		{
			StringBase temp = Move(str1);

			operator+=(temp);
		}

		StringBase operator+(StringBase& str1)
		{
			usize strLen = str1.Length();

			CharT* tempPtr = new CharT[length + strLen + 1];

			clib::Memcpy(tempPtr, this->data, length * charLen);

			CharT* tempPtr2 = tempPtr + length;

			clib::Memcpy(tempPtr2, str1.Pointer(), (strLen + 1) * charLen);

			length = strLen + length;

			delete[] this->data;

			this->data = tempPtr;

			return StringBase(*this);
		}

		~StringBase()
		{
			if (data != nullptr)
			{
				length = 0;
				delete[] data;
			}
		}
	};

	using String = StringBase<char>;

	template<typename TypeT>
	struct IsStringConvertableT
	{
	private:
		template<typename T>
		static auto GetValue(int) -> decltype(ToString(std::declval<T>()) == String(""), std::true_type())
		{
			return std::true_type();
		}

		template<typename>
		static std::false_type GetValue(...) { return std::false_type(); }

	public:
		static constexpr bool value = decltype(GetValue<TypeT>(0))::value;
	};

	// Не работает блять.
	template<typename TypeT>
	concept IsStringConvertable = IsStringConvertableT<TypeT>::value;


	/*
	* Операторы
	*/

	template<typename CharT>
	bool operator>(const StringBase<CharT>& left, const StringBase<CharT>& right)
	{
		return left.Length() > right.Length();
	}
	template<typename CharT>
	bool operator>(const StringBase<CharT>& left, StringBase<CharT>&& right)
	{
		return left.Length() > right.Length();
	}
	template<typename CharT>
	bool operator>(StringBase<CharT>&& left, const StringBase<CharT>& right)
	{
		return left.Length() > right.Length();
	}
	template<typename CharT>
	bool operator>(StringBase<CharT>&& left, StringBase<CharT>&& right)
	{
		return left.Length() > right.Length();
	}


	template<typename CharT>
	bool operator<(const StringBase<CharT>& left, const StringBase<CharT>& right)
	{
		return left.Length() < right.Length();
	}
	template<typename CharT>
	bool operator<(const StringBase<CharT>& left, StringBase<CharT>&& right)
	{
		return left.Length() < right.Length();
	}
	template<typename CharT>
	bool operator<(StringBase<CharT>&& left, const StringBase<CharT>& right)
	{
		return left.Length() < right.Length();
	}
	template<typename CharT>
	bool operator<(StringBase<CharT>&& left, StringBase<CharT>&& right)
	{
		return left.Length() < right.Length();
	}


	template<typename CharT>
	bool EqualStrs(StringBase<CharT>&& left, StringBase<CharT>&& right)
	{
		if (left.Length() != right.Length())
		{
			return false;
		}

		for (int i = 0; i < left.Length(); i++)
		{
			if (left.Pointer()[i] != right.Pointer()[i])
			{
				return false;
			}
		}

		return true;
	}

	template<typename CharT>
	bool operator==(const StringBase<CharT>& left, const StringBase<CharT>& right)
	{
		return EqualStrs(StringBase<CharT>(left), StringBase<CharT>(right));
	}
	template<typename CharT>
	bool operator==(const StringBase<CharT>& left, StringBase<CharT>&& right)
	{
		return EqualStrs(StringBase<CharT>(left), Move(right));
	}
	template<typename CharT>
	bool operator==(StringBase<CharT>&& left, const StringBase<CharT>& right)
	{
		return EqualStrs(Move(left), StringBase<CharT>(right));
	}
	template<typename CharT>
	bool operator==(StringBase<CharT>&& left, StringBase<CharT>&& right)
	{
		return EqualStrs(Move(left), Move(right));
	}


	template<typename CharT>
	StringBase<CharT> operator+(const char* str1, StringBase<CharT>& str2)
	{
		CharT* ptr2 = str2.Pointer();

		usize str2Len = str2.Length();
		usize str1Len = clib::Strlen(str1);

		usize strLen = str2Len + str1Len + 1;

		CharT* str = new CharT[strLen];

		clib::Memcpy(str, str1, str1Len);

		CharT* tempStr = str + str1Len;

		clib::Memcpy(tempStr, ptr2, str2Len + 1);

		StringBase<CharT> temp = str;

		return temp;
	}

	template<typename CharT>
	StringBase<CharT> operator+(const char* str1, StringBase<CharT>&& str2)
	{
		return operator+(str1, str2);
	}

	template<typename CharT>
	StringBase<CharT> operator+(StringBase<CharT>&& str1, StringBase<CharT>&& str2)
	{
		return str1 + str2;
	}


	String ToString(int value);
	String ToString(const char* value);

	constexpr String& ToString(String& value)
	{
		return value;
	}

	String ToString(String&& value);

	template<typename CharT>
	class StringBufferBase
	{
	private:
		Vector<CharT> buffer;

	public:
		StringBufferBase() : buffer() {}

		StringBufferBase(const CharT* str) = delete; //not implemeted

		void operator+=(StringBase<CharT>& str)
		{
			for (int i = 0; i < str.Length(); i++)
			{
				buffer.Add(str[i]);
			}
		}

		void operator+=(StringBase<CharT>&& str)
		{
			for (int i = 0; i < str.Length(); i++)
			{
				buffer.Add(str[i]);
			}
		}

		void operator+=(CharT* str)
		{
			int i = 0;

			while (str != '\0')
			{
				buffer.Add(str[i]);
				i++;
			}
		}

		StringBase<CharT> GetString()
		{
			return String(buffer.Pointer(), buffer.Count());
		}

		CharT* Pointer()
		{
			return buffer.Pointer();
		}

		usize Length()
		{
			return buffer.Count();
		}
	};

	using StringBuffer = StringBufferBase<char>;
}
