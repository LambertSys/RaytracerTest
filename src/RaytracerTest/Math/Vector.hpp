#pragma once

#include "Math.hpp"

#include <Base/Base.hpp>

#include <cmath>

#include <emmintrin.h>

#ifdef _MSC_VER
#pragma warning(disable: 4201)
#endif

template<int size, typename TypeT>
struct Vec;

namespace intern
{
	/// concepts
	template<typename TypeT>
	concept IsArithmeticType = std::is_arithmetic_v<TypeT>;

	template<typename Type1T, typename Type2T, int size>
	constexpr Vec<size, Type1T> VecAddVec(Vec<size, Type1T>& vec1, Vec<size, Type2T>& vec2)
	{
		Vec<size, Type1T> ret;

		for (int i = 0; i < size; i++)
		{
			ret[i] = vec1[i] + static_cast<Type1T>(vec2[i]);
		}

		return ret;
	}

	template<typename Type1T, typename Type2T, int size>
	constexpr Vec<size, Type1T> VecSubVec(Vec<size, Type1T>& vec1, Vec<size, Type2T> vec2)
	{
		Vec<size, Type1T> ret;

		for (int i = 0; i < size; i++)
		{
			ret[i] = vec1[i] - static_cast<Type1T>(vec2[i]);
		}

		return ret;
	}

	template<typename Type1T, typename Type2T, int size>
	constexpr Vec<size, Type1T> VecMulVec(Vec<size, Type1T> vec1, Vec<size, Type2T> vec2)
	{
		Vec<size, Type1T> ret;

		for (int i = 0; i < size; i++)
		{
			ret[i] = vec1[i] * static_cast<Type1T>(vec2[i]);
		}

		return ret;
	}

	template<typename Type1T, typename Type2T, int size>
	constexpr Vec<size, Type1T> VecDivVec(Vec<size, Type1T> vec1, Vec<size, Type2T> vec2)
	{
		Vec<size, Type1T> ret;

		for (int i = 0; i < size; i++)
		{
			ret[i] = vec1[i] / static_cast<Type1T>(vec2[i]);
		}

		return ret;
	}

	template<typename Type1T, typename Type2T, int size>
	constexpr Vec<size, Type1T> VecAddScalar(Vec<size, Type1T> vec1, Type2T val)
	{
		Vec<size, Type1T> ret;

		for (int i = 0; i < size; i++)
		{
			ret[i] = vec1[i] + static_cast<Type1T>(val);
		}

		return ret;
	}

	template<typename Type1T, typename Type2T, int size>
	constexpr Vec<size, Type1T> VecSubScalar(Vec<size, Type1T> vec1, Type2T val)
	{
		Vec<size, Type1T> ret;

		for (int i = 0; i < size; i++)
		{
			ret[i] = vec1[i] - static_cast<Type1T>(val);
		}

		return ret;
	}

	template<typename Type1T, typename Type2T, int size>
	constexpr Vec<size, Type1T> VecMulScalar(Vec<size, Type1T> vec1, Type2T val)
	{
		Vec<size, Type1T> ret;

		for (int i = 0; i < size; i++)
		{
			ret[i] = vec1[i] * static_cast<Type1T>(val);
		}

		return ret;
	}


	template<typename Type1T, typename Type2T, int size>
	constexpr Vec<size, Type1T> VecDivScalar(Vec<size, Type1T> vec1, Type2T val)
	{
		Vec<size, Type1T> ret;

		for (int i = 0; i < size; i++)
		{
			ret[i] = vec1[i] / static_cast<Type1T>(val);
		}

		return ret;
	}
}

template<typename TypeT>
struct Vec<2, TypeT>
{
	static constexpr int SIZE = 2;

	using VecType = TypeT;

	union
	{
		TypeT data[2];
		struct
		{
			TypeT x;
			TypeT y;
		};
	};

	Vec() : x(), y() {}

	template<typename VecT>
	Vec(const Vec<2, VecT>& copy) : x(copy.x), y(copy.y) {}

	template<typename VecT>
	Vec(Vec<2, VecT>&& move) noexcept : x(move.x), y(move.y)
	{
		move.x = move.y = 0;
	}

	Vec(TypeT x, TypeT y) : x(x), y(y) {}
	Vec(TypeT fillValue) : x(fillValue), y(fillValue) {}

	TypeT& operator[](unsigned int index)
	{
		return data[index];
	}

	Vec operator-()
	{
		return Vec(-(this->x), -(this->y));
	}

	template<typename Type2T>
		requires intern::IsArithmeticType<TypeT>
	Vec operator*(Type2T val)
	{
		return intern::VecMulScalar(*this, val);
	}

	template<typename Type2T>
		requires intern::IsArithmeticType<TypeT>
	Vec operator/(Type2T val)
	{
		return intern::VecDivScalar(*this, val);
	}

	template<typename VecT>
	Vec operator+(Vec<2, VecT> val)
	{
		return intern::VecAddVec(*this, val);
	}

	template<typename VecT>
	Vec operator-(Vec<2, VecT> val)
	{
		return intern::VecSubVec(*this, val);
	}

	template<typename VecT>
	Vec operator*(Vec<2, VecT> val)
	{
		return intern::VecMulVec(*this, val);
	}

	template<typename VecT>
	Vec operator/(Vec<2, VecT> val)
	{
		return intern::VecDivVec(*this, val);
	}

	template<typename VecT>
	void operator+=(Vec<2, VecT> val)
	{
		*this = intern::VecAddVec(*this, val);
	}

	template<typename VecT>
	void operator-=(Vec<2, VecT> val)
	{
		*this = intern::VecSubVec(*this, val);
	}

	template<typename VecT>
	void operator*=(Vec<2, VecT> val)
	{
		*this = intern::VecMulVec(*this, val);
	}

	template<typename VecT>
	void operator/=(Vec val)
	{
		*this = intern::VecDivVec(*this, val);
	}

	bool operator>(Vec val)
	{
		return x > val.x || y > val.y;
	}

	bool operator<(Vec val)
	{
		return x < val.x && y < val.y;
	}

	bool operator==(Vec val)
	{
		return x == val.x && y == val.y;
	}

	template<typename VecT>
	Vec& operator=(const Vec<2, VecT>& copy)
	{
		x = copy.x;
		y = copy.y;

		return *this;
	}

	template<typename VecT>
	Vec& operator=(Vec<2, VecT>&& move) noexcept
	{
		x = move.x;
		y = move.y;

		move.x = move.y = 0;

		return *this;
	}
};

using Vec2f = Vec<2, float>;
using Vec2d = Vec<2, double>;
using Vec2i = Vec<2, int>;
using Vec2u = Vec<2, unsigned int>;

template<typename TypeT>
struct Vec<3, TypeT>
{
	static constexpr int SIZE = 3;

	using VecType = TypeT;

	union
	{
		TypeT data[3];
		struct
		{
			TypeT x;
			TypeT y;
			TypeT z;
		};
	};

	Vec() : x(), y(), z() {}

	template<typename VecT>
	Vec(const Vec<3, VecT>& copy) : x(copy.x), y(copy.y), z(copy.z) {}

	template<typename VecT>
	Vec(Vec<3, VecT>&& move) noexcept : x(move.x), y(move.y), z(move.z)
	{
		move.x = move.y = move.z = 0;
	}
	Vec(TypeT x, TypeT y, TypeT z) : x(x), y(y), z(z) {}
	Vec(TypeT fillValue) : x(fillValue), y(fillValue), z(fillValue) {}

	template<typename TypeT2>
	Vec(Vec<2, TypeT2> vec, TypeT z) : x(vec.x), y(vec.y), z(z) {}

	inline TypeT& operator[](unsigned int index)
	{
		return data[index];
	}

	Vec operator-()
	{
		return Vec(-(this->x), -(this->y), -(this->z));
	}

	template<typename Type2T>
		requires intern::IsArithmeticType<TypeT>
	Vec operator*(Type2T val)
	{
		return intern::VecMulScalar(*this, val);
	}

	template<typename Type2T>
		requires intern::IsArithmeticType<TypeT>
	Vec operator/(Type2T val)
	{
		return intern::VecDivScalar(*this, val);
	}

	template<typename VecT>
	Vec operator+(Vec<3, VecT> val)
	{
		return intern::VecAddVec(*this, val);
	}

	template<typename VecT>
	Vec operator-(Vec<3, VecT> val)
	{
		return intern::VecSubVec(*this, val);
	}

	template<typename VecT>
	Vec operator*(Vec<3, VecT> val)
	{
		return intern::VecMulVec(*this, val);
	}

	template<typename VecT>
	Vec operator/(Vec<3, VecT> val)
	{
		return intern::VecDivVec(*this, val);
	}

	template<typename VecT>
	void operator+=(Vec<3, VecT> val)
	{
		*this = intern::VecAddVec(*this, val);
	}

	template<typename VecT>
	void operator-=(Vec<3, VecT> val)
	{
		*this = intern::VecSubVec(*this, val);
	}

	template<typename VecT>
	void operator*=(Vec<3, VecT> val)
	{
		*this = intern::VecMulVec(*this, val);
	}

	template<typename VecT>
	void operator/=(Vec val)
	{
		*this = intern::VecDivVec(*this, val);
	}

	bool operator>(Vec val)
	{
		return x > val.x && y > val.y && z > val.z;
	}

	bool operator<(Vec val)
	{
		return x < val.x && y < val.y && z < val.z;
	}

	bool operator==(Vec val)
	{
		return x == val.x && y == val.y && z == val.z;
	}

	template<typename VecT>
	Vec& operator=(const Vec<3, VecT>& copy)
	{
		x = copy.x;
		y = copy.y;
		z = copy.z;

		return *this;
	}

	template<typename VecT>
	Vec& operator=(Vec<3, VecT>&& move) noexcept
	{
		x = move.x;
		y = move.y;
		z = move.z;

		move.x = move.y = move.z = 0;

		return *this;
	}
};

template<typename TypeT, typename VecT>
	requires intern::IsArithmeticType<TypeT>
inline Vec<3, VecT> operator*(TypeT value, Vec<3, VecT> vec)
{
	return intern::VecMulScalar(vec, value);
}

using Vec3f = Vec<3, float>;
using Vec3d = Vec<3, double>;
using Vec3i = Vec<3, int>;
using Vec3u = Vec<3, unsigned int>;

template<typename TypeT>
struct Vec<4, TypeT>
{
	static constexpr int SIZE = 4;

	using VecType = TypeT;

	union
	{
		TypeT data[4];
		struct
		{
			TypeT x;
			TypeT y;
			TypeT z;
			TypeT w;
		};
	};

	Vec() : x(), y(), z(), w() {}

	template<typename VecT>
	Vec(const Vec<4, VecT>& copy) : x(copy.x), y(copy.y), z(copy.z), w(copy.w) {}

	template<typename VecT>
	Vec(Vec<4, VecT>&& move) noexcept : x(move.x), y(move.y), z(move.z), w(move.w)
	{
		move.x = move.y = move.z = move.w = static_cast<VecT>(0);
	}

	Vec(TypeT x, TypeT y, TypeT z, TypeT w) : x(x), y(y), z(z), w(w) {}
	Vec(TypeT fillValue) : x(fillValue), y(fillValue), z(fillValue), w(fillValue) {}

	inline TypeT& operator[](unsigned int index)
	{
		return data[index];
	}

	Vec operator-()
	{
		return Vec(-(this->x), -(this->y), -(this->z), -(this->w));
	}

	template<typename Type2T>
		requires intern::IsArithmeticType<TypeT>
	Vec operator*(Type2T val)
	{
		return intern::VecMulScalar(*this, val);
	}

	template<typename Type2T>
		requires intern::IsArithmeticType<TypeT>
	Vec operator/(Type2T val)
	{
		return intern::VecDivScalar(*this, val);
	}

	template<typename VecT>
	Vec operator+(Vec<4, VecT> val)
	{
		return intern::VecAddVec(*this, val);
	}

	template<typename VecT>
	Vec operator-(Vec<4, VecT> val)
	{
		return intern::VecSubVec(*this, val);
	}

	template<typename VecT>
	Vec operator*(Vec<4, VecT> val)
	{
		return intern::VecMulVec(*this, val);
	}

	template<typename VecT>
	Vec operator/(Vec<4, VecT> val)
	{
		return intern::VecDivVec(*this, val);
	}

	template<typename VecT>
	void operator+=(Vec<4, VecT> val)
	{
		*this = intern::VecAddVec(*this, val);
	}

	template<typename VecT>
	void operator-=(Vec<4, VecT> val)
	{
		*this = intern::VecSubVec(*this, val);
	}

	template<typename VecT>
	void operator*=(Vec<4, VecT> val)
	{
		*this = intern::VecMulVec(*this, val);
	}

	template<typename VecT>
	void operator/=(Vec val)
	{
		*this = intern::VecDivVec(*this, val);
	}

	template<typename Type2T>
	Vec& operator=(const Vec<4, Type2T>& copy)
	{
		x = static_cast<TypeT>(copy.x);
		y = static_cast<TypeT>(copy.y);
		z = static_cast<TypeT>(copy.z);
		w = static_cast<TypeT>(copy.w);

		return *this;
	}

	template<typename Type2T>
	Vec& operator=(Vec<4, Type2T>&& move) noexcept
	{
		x = static_cast<TypeT>(move.x);
		y = static_cast<TypeT>(move.y);
		z = static_cast<TypeT>(move.z);
		w = static_cast<TypeT>(move.w);

		move.x = move.y = move.z = move.w = 0;

		return *this;
	}
};

using Vec4f = Vec<4, float>;
using Vec4d = Vec<4, double>;
using Vec4i = Vec<4, int>;
using Vec4u = Vec<4, unsigned int>;

template<typename VecT, typename TypeT = VecT::VecType>
inline TypeT Length(VecT vec)
{
	TypeT sum = static_cast<TypeT>(0);

	for (int i = 0; i < VecT::SIZE; i++)
	{
		sum += vec[i] * vec[i];
	}

	return static_cast<TypeT>(sqrt(sum));
}

template<typename VecT, typename TypeT = VecT::VecType>
inline VecT Normalize(VecT vec)
{
	TypeT len = Length(vec);

	return vec / len;
}

template<typename VecT, typename TypeT = VecT::VecType>
inline TypeT Distance(VecT a, VecT b)
{
	VecT temp = a - b;

	return Length(temp);
}

template<typename VecT, typename TypeT = VecT::VecType>
inline TypeT Dot(VecT a, VecT b)
{
	TypeT sum = 0;

	for (int i = 0; i < VecT::SIZE; i++)
	{
		sum += a[i] * b[i];
	}

	return sum;
}

template<typename TypeT>
inline Vec<3, TypeT> Cross(Vec<3, TypeT> a, Vec<3, TypeT> b)
{
	return Vec<3, TypeT>(a.y * b.z - a.z * b.y,
						 a.z * b.x - a.x * b.z,
						 a.x * b.y - a.y * b.x);
}

//template<typename ValueT>
//struct Vector3
//{
//	ValueT x;
//	ValueT y;
//	ValueT z;
//
//	Vector3() : x(), y(), z() {}
//
//	Vector3(ValueT fillValue) : x(fillValue), y(fillValue), z(fillValue) {}
//	Vector3(ValueT x, ValueT y, ValueT z) : x(x), y(y), z(z) {  }
//
//	Vector3 operator+(float value)
//	{
//		return Vector3(this->x + value, this->y + value, this->z + value);
//	}
//
//	Vector3 operator*(float value)
//	{
//		return Vector3(this->x * value, this->y * value, this->z * value);
//	}
//
//	Vector3 operator/(float value)
//	{
//		return Vector3(this->x / value, this->y / value, this->z / value);
//	}
//
//	Vector3 operator-()
//	{
//		return Vector3(-x, -y, -z);
//	}
//
//	float Length()
//	{
//		return (float)Sqrt(x * x + y * y + z * z);
//	}
//
//	float SquaredLength()
//	{
//		return x * x + y * y + z * z;
//	}
//
//	Vector3 Normalize()
//	{
//		return *this / Length();
//	}
//};
//
//template<typename T1, typename T2>
//Vector3<T1> operator+(Vector3<T1> vec1, Vector3<T2> vec2)
//{
//	return Vector3<T1>(vec1.x + vec2.x, vec1.y + vec2.y, vec1.z + vec2.z);
//}
//
//template<typename T1, typename T2>
//Vector3<T1> operator-(Vector3<T1> vec1, Vector3<T2> vec2)
//{
//	return Vector3<T1>(vec1.x - vec2.x, vec1.y - vec2.y, vec1.z - vec2.z);
//}
//
//template<typename T1, typename T2>
//Vector3<T1> operator*(Vector3<T1> vec1, Vector3<T2> vec2)
//{
//	return Vector3<T1>(vec1.x * vec2.x, vec1.y * vec2.y, vec1.z * vec2.z);
//}
//
//template<typename T1, typename T2>
//Vector3<T1> operator/(Vector3<T1> vec1, Vector3<T2> vec2)
//{
//	return Vector3<T1>(vec1.x / vec2.x, vec1.y / vec2.y, vec1.z / vec2.z);
//}
//
//template<typename T1>
//Vector3<T1> operator*(float t, Vector3<T1> vector)
//{
//	return vector * t;
//}
//
//using Vector3f = Vector3<float>;
//using Vector3i = Vector3<int>;
//using Vector3u = Vector3<base::uint>;
//
//template<typename ValueT>
//struct Vector2
//{
//	ValueT x;
//	ValueT y;
//
//	Vector2() : x(), y() {}
//
//	Vector2(ValueT fillValue) : x(fillValue), y(fillValue) {}
//	Vector2(ValueT x, ValueT y) : x(x), y(y) {}
//
//	Vector2<ValueT> operator+(Vector2<ValueT> value)
//	{
//		return Vector2<ValueT>(this->x + value.x, this->y + value.y);
//	}
//
//	Vector2<ValueT> operator-(Vector2<ValueT> value)
//	{
//		return Vector2<ValueT>(this->x - value.x, this->y - value.y);
//	}
//
//	Vector2<ValueT> operator*(float value)
//	{
//		return Vector2<ValueT>(this->x * value, this->y * value);
//	}
//};
//
//using Vector2i = Vector2<int>;
//using Vector2f = Vector2<float>;
//
//template<typename T1, typename T2>
//float Dot(Vector3<T1> vec1, Vector3<T2> vec2)
//{
//	return vec1.x * vec2.x + vec1.y * vec2.y + vec1.z * vec2.z;
//}
//
//template<typename TypeT>
//inline Vector3<TypeT> Cross(Vector3<TypeT> a, Vector3<TypeT> b)
//{
//	return Vector3<TypeT>(a.y * b.z - a.z * b.y,
//					   a.z * b.x - a.x * b.z,
//					   a.x * b.y - a.y * b.x);
//}

inline float SquaredLength(Vec3f vec)
{
	return vec.x * vec.x + vec.y * vec.y + vec.z * vec.z;
}

inline Vec3f RandomVector(float min, float max)
{
	return Vec3f(RandomFloat(min, max), RandomFloat(min, max), RandomFloat(min, max));
}

inline Vec3f UnitRandomVector()
{
	while(true)
	{
		Vec3f vec = RandomVector(-1.0f, 1.0f);

		float lenq = SquaredLength(vec);

		if (1e-160 < lenq && lenq <= 1)
		{
			return vec / Sqrt(lenq);
		}
	}
}

inline Vec3f HemisphereRandom(Vec3f normal)
{
	Vec3f randomVec = UnitRandomVector();

	if (Dot(randomVec, normal) > 0.0f)
	{
		return randomVec;
	}
	else
	{
		return -randomVec;
	}
}

struct Color
{
	float red;
	float green;
	float blue;

	Color() : red(0), green(0), blue(0) {}

	Color(float red, float green, float blue) : red(red), green(green), blue(blue) {}

	Color(float grayscale) : red(grayscale), green(grayscale), blue(grayscale) {}

	Color(Vec3f& vec3) : red(vec3.x), green(vec3.y), blue(vec3.z) {}

	Color operator*(float value)
	{
		return Color(red * value, green * value, blue * value);
	}

	Color operator*(Color color)
	{
		return Color(red * color.red, green * color.green, blue * color.blue);
	}

	Color operator+(Color color)
	{
		return Color(red + color.red, green + color.green, blue + color.blue);
	}

	Color& operator+=(Color color)
	{
		this->red += color.red;
		this->green += color.green;
		this->blue += color.blue;

		return *this;
	}
};

inline Color operator*(float value, Color color)
{
	return color * value;
}

