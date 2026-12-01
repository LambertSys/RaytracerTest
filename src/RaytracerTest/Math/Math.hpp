#pragma once

#include<cmath>
#include <limits>
#include <random>

double Sqrt(double value);

float Sqrt(float value);

template<typename T1>
inline T1 Pow(T1 base, int exponent)
{
	return (T1)pow(base, exponent);
}

constexpr float fInfinity = std::numeric_limits<float>::infinity();
constexpr double pi = 3.1415926535897932385;

constexpr inline float DegToRad(float degrees)
{
	return degrees * pi / 180.0f;
}

template<typename T1>
struct Interval
{
	T1 min;
	T1 max;

	Interval() : min(), max() { }
	Interval(T1 min, T1 max) : min(min), max(max) { }

	inline T1 Length()
	{
		return max - min;
	}

	inline bool Constains(T1 value)
	{
		return value >= min && value <= max;
	}

	inline bool Surrounds(T1 value)
	{
		return value > min && value < max;
	}

	inline T1 Clamp(T1 value)
	{
		if (value < min) return min;
		if (value > max) return max;

		return value;
	}
};

inline float RandomFloat() 
{
	static std::uniform_real_distribution<float> distribution(0.0, 1.0);
	static std::mt19937 generator;
	return distribution(generator);

}

inline float RandomFloat(float min, float max)
{
	static std::uniform_real_distribution<float> distribution(min, max);
	static std::mt19937 generator;
	return distribution(generator);

}

