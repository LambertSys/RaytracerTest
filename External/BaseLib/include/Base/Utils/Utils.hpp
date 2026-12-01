#pragma once

namespace base
{
	template <typename T>
	struct RemoveReference_ { using Type = T; };

	template <typename T>
	struct RemoveReference_<T&> { using Type = T; };

	template <typename T>
	struct RemoveReference_<T&&> { using Type = T; };

	template <typename T>
	using RemoveReference = typename RemoveReference_<T>::Type;

	template <typename T>
	constexpr RemoveReference<T>&& Move(T&& arg)
	{
		return static_cast<RemoveReference<T>&&>(arg);
	}

	template<typename ValueT>
	class Optional
	{
	private:
		ValueT value;
		bool hasValue;

	public:
		Optional() : hasValue(false), value() {}

		Optional(ValueT& value)
		{
			this->value = value;
			hasValue = true;
		}

		Optional(ValueT&& value)
		{
			this->value = Move(value);
			hasValue = true;
		}

		bool HasValue() { return hasValue; }

		ValueT& Value() { return value; }

		void operator=(ValueT& newValue)
		{
			this->value = newValue;
			hasValue = true;
		}

		void operator=(ValueT&& NewValue)
		{
			this->value = Move(NewValue);
			hasValue = true;
		}
	};

	template<typename ValueT>
	bool operator==(Optional<ValueT>& left, Optional<ValueT>& right)
	{
		return left.Value() == right.Value();
	}

	class NonMovable
	{
	public:
		NonMovable(NonMovable&& move) = delete;
	};

	class NonCopyable
	{
	public:
		NonCopyable(NonCopyable& copy) = delete;
	};

	/*
	*
	*/

	template<typename ValueT>
	ValueT Max(ValueT value1, ValueT value2)
	{
		if (value1 > value2)
		{
			return value1;
		}
		else
		{
			return value2;
		}
	}

	template<typename ValueT>
	ValueT Min(ValueT value1, ValueT value2)
	{
		if (value1 < value2)
		{
			return value1;
		}
		else
		{
			return value2;
		}
	}

	template<typename ValueT>
	ValueT MaxValue();

	template<typename ValueT>
	ValueT MinValue();
}
