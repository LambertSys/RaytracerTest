#pragma once

#include "Math/Vector.hpp"
#include "Ray.hpp"

class Camera
{
private:
	Vec3f m_position;

	Vec3f m_pixelDeltaU;
	Vec3f m_pixelDeltaV;

	Vec3f m_firstPixelPos;

public:
	Camera(Vec3f position, base::uint viewportWidth, base::uint viewportHeight);

	Ray GenerateRay(float uOffset, float vOffset, int seed);

};