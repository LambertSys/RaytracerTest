#pragma once

#include "Math/Math.hpp"
#include "Math/Vector.hpp"

struct Ray
{
    Vec3f source;
    Vec3f direction;

    // сдвигает точку из source на коэффициент t в направлении direction.
    Vec3f TracePoint(float t)
    {
        return source + t * direction;
    }
};

struct HitInfo
{
    Vec3f hitPoint;
    Vec3f normal;
    Color color;
    float t;
    bool isFrontFace;
};

class IHittable
{
public:
    virtual bool Hit(Ray& ray, float tMin, float tMax, HitInfo& info) = 0;
};

class HitSphere : public IHittable
{
public:
    Vec3f center;
    float radius;
    Color color;

    HitSphere(Vec3f center, float radius, Color color) : center(center), radius(radius), color(color) {}

    bool Hit(Ray& ray, float tMin, float tMax, HitInfo& info) override
    {
        Vec3f point = center - ray.source;

        //float a = Pow( ray.direction.Length(), 2);
        float a = Pow(Length(ray.direction), 2);
        float h = Dot(ray.direction, point);

        //float c = Pow(point.Length(), 2) - radius * radius;
        float c = Pow(Length(point), 2) - radius * radius;

        float discriminant = h * h - a * c;

        if (discriminant < 0)
        {
            return false;
        }

        float sqrtD = Sqrt(discriminant);

        float root = (h - sqrtD) / a;

        if (root <= tMin || root >= tMax)
        {
            root = (h + sqrtD) / a;

            if (root <= tMin || root >= tMax)
            {
                return false;
            }
        }

        info.t = root;
        info.hitPoint = ray.TracePoint(info.t);
        //info.normal = (info.hitPoint - center).Normalize();
        info.normal = Normalize(info.hitPoint - center);

        info.isFrontFace = Dot(ray.direction, info.normal) < 0;

        if (!info.isFrontFace)
        {
            info.normal = -info.normal;
        }

        //info.normal = 0.5f * Vector3f(info.normal.x + 1, info.normal.y + 1, info.normal.z + 1);
        info.color = color;

        return true;
    }
};

class HitRect : public IHittable
{
public:
    Vec3f normal;
    // x - полуширина, y - полувысота
    Vec2f halfExtents;

    Vec3f u;
    Vec3f v;

    // p0 в формулах
    Vec3f position;

    Color color;

    HitRect(Vec3f position, Vec2f size, Vec3f normal, Color color)
    {
        Vec3f temp = fabs(normal.x) < 0.99f ? Vec3f(1.0f, 0.0f, 0.0f) : Vec3f(0.0f, 1.0f, 0.0f);

        u = Cross(normal, temp);
        u = Normalize(u);
        v = Cross(normal, u);

        this->normal = normal;
        this->halfExtents.x = size.x / 2;
        this->halfExtents.y = size.y / 2;
        this->position = position;
        this->color = color;
    }

    bool Hit(Ray& ray, float tMin, float tMax, HitInfo& info) override
    {
        float denom = Dot(normal, ray.direction);

        // луч параллелен плоскости
        if (fabs(denom) < 1e-8f)
        {
            return false;
        }

        float t = Dot(normal, position - ray.source) / denom;

        // луч не попадает в плоскость
        if (t < 0.0f)
        {
            return false;
        }

        if (t <= tMin || t >= tMax)
        {
            return false;
        }

        info.hitPoint = ray.TracePoint(t);

        Vec3f local = info.hitPoint - position;

        float localS = Dot(local, u);
        float localT = Dot(local, v);

        if (localS < -halfExtents.x || localS > halfExtents.y || localT < -halfExtents.y || localT > halfExtents.y)
        {
            return false;
        }

        info.t = t;
        info.normal = normal;
        info.color = color;

        info.isFrontFace = Dot(ray.direction, info.normal) < 0;

        if (!info.isFrontFace)
        {
            info.normal = -info.normal;
        }

        return true;
    }

};