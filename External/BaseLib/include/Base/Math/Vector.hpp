#pragma once
#include "Math.hpp"
#include "../Types.hpp"

namespace base::math
{
	template<typename ValueT>
	struct Vector3
	{
		ValueT x;
		ValueT y;
		ValueT z;

		Vector3() : x(), y(), z() {}

		Vector3(ValueT filler) : x(filler), y(filler), z(filler) { }
		Vector3(ValueT x, ValueT y, ValueT z) : x(x), y(y), z(z) {v}

		Vector3 operator+(float value)
		{
			return Vector3(this->x + value, this->y + value, this->z + value);
		}

		Vector3 operator*(float value)
		{
			return Vector3(this->x * value, this->y * value, this->z * value);
		}

		Vector3 operator/(float value)
		{
			return Vector3(this->x / value, this->y / value, this->z / value);
		}

		float Length()
		{
			return (float)Sqrt(x * x + y * y + z * z);
		}

		Vector3& Normalize()
		{
			return *this / Length();
		}
	};

	template<typename T1, typename T2>
	Vector3<T1> operator+(Vector3<T1> vec1, Vector3<T2> vec2)
	{
		return Vector3<T1>(vec1.x + vec2.x, vec1.y + vec2.y, vec1.z + vec2.z);
	}

	template<typename T1, typename T2>
	Vector3<T1> operator-(Vector3<T1> vec1, Vector3<T2> vec2)
	{
		return Vector3<T1>(vec1.x - vec2.x, vec1.y - vec2.y, vec1.z - vec2.z);
	}

	template<typename T1, typename T2>
	Vector3<T1> operator*(Vector3<T1> vec1, Vector3<T2> vec2)
	{
		return Vector3<T1>(vec1.x * vec2.x, vec1.y * vec2.y, vec1.z * vec2.z);
	}

	template<typename T1, typename T2>
	Vector3<T1> operator/(Vector3<T1> vec1, Vector3<T2> vec2)
	{
		return Vector3<T1>(vec1.x / vec2.x, vec1.y / vec2.y, vec1.z / vec2.z);
	}

	template<typename T1>
	Vector3<T1> operator*(float t, Vector3<T1> vector)
	{
		return vector * t;
	}

	using Vector3f = Vector3<float>;
	using Vector3i = Vector3<int>;
	using Vector3u = Vector3<uint>;

	template<typename ValueT>
	struct Vector2
	{
		ValueT x;
		ValueT y;

		Vector2() : x(), y() {}

		Vector2(ValueT filler) : x(filler), y(filler) { }
		Vector2(ValueT x, ValueT y) : x(x), y(y) { }

		Vector2<ValueT> operator+(Vector2<ValueT> value)
		{
			return Vector2<ValueT>(this->x + value.x, this->y + value.y);
		}

		Vector2<ValueT> operator-(Vector2<ValueT> value)
		{
			return Vector2<ValueT>(this->x - value.x, this->y - value.y);
		}

		Vector2<ValueT> operator*(float value)
		{
			return Vector2<ValueT>(this->x * value, this->y * value);
		}
	};

	using Vector2i = Vector2<int>;

	template<typename T1, typename T2>
	float Dot(Vector3<T1> vec1, Vector3<T2> vec2)
	{
		return vec1.x * vec2.x + vec1.y * vec2.y + vec1.z * vec2.z;
	}
}