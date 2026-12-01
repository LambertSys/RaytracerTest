#include "Camera.hpp"

#include <iostream>

Camera::Camera(Vec3f position, base::uint viewportWidth, base::uint viewportHeight)
{
    m_position = position;

    constexpr float fov = 80.f;

    float focalLength = 1.0f;

    float aspect = (float)viewportWidth / viewportHeight;
    constexpr float theta = DegToRad(fov);
    float h = std::tan(theta / 2);

    float viewportAspectHeight = 2.0f * h * focalLength;
    float viewportAspectWidth = viewportAspectHeight * aspect;

    Vec3f viewportVecU(viewportAspectWidth, 0, 0);
    Vec3f viewportVecV(0, -((float)viewportAspectHeight), 0);

    m_pixelDeltaU = viewportVecU / (float)viewportWidth;
    m_pixelDeltaV = viewportVecV / (float)viewportHeight;

    Vec3f pixelUpperLeftCorner = m_position - Vec3f(0, 0, focalLength) - viewportVecU / 2 - viewportVecV / 2;

    m_firstPixelPos = pixelUpperLeftCorner + 0.5f * (m_pixelDeltaU + m_pixelDeltaV);
}

Ray Camera::GenerateRay(float uOffset, float vOffset, int seed)
{
    Vec3f offset(RandomFloat() - 0.5f, RandomFloat() - 0.5f, 0);

    Vec3f pixelCenter = m_firstPixelPos + ((uOffset + offset.x) * m_pixelDeltaU) + ((vOffset + offset.y) * m_pixelDeltaV);
    Vec3f rayDirection = pixelCenter - m_position;

    Ray ray;

    ray.source = m_position;
    ray.direction = rayDirection;

    return ray;
}
