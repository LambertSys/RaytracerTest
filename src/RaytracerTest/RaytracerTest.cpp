#include <iostream>
#include <string>
#include <format>

#include <Base\Base.hpp>
#include <Base/Console.hpp>
#include <Base/Vector.hpp>
#include <Base/Debug.hpp>
#include <Base/Utils/Utils.hpp>

#include "Camera.hpp"
#include "Ray.hpp"
#include "Math/Vector.hpp"
#include "Stb.hpp"

#include <chrono>


using std::to_string;

class Image
{
private:
    unsigned char* image;
    base::uint width;
    base::uint height;

public:
    Image(base::uint width, base::uint height)
    {
        image = (unsigned char*)std::malloc(width * height * 3);
        
        this->height = height;
        this->width = width;
    }

    void Fill(Color& color)
    {
        for (base::uint y = 0; y < height; y++)
        {
            for (base::uint x = 0; x < width; x++)
            {
                SetPixel(x, y, color);
            }
        }
    }

    void SetPixel(base::uint x, base::uint y, Color color)
    {
        if (x >= width || y >= height)
        {
            base::BreakPoint();
        }

        base::uint offset = (y * width + x) * 3;

        // преобразовываем цвет из диапазона 0...1 в 0...255. 

        Interval<float> colorInterval(0.0f, 0.999f);

        int red = int(256 * colorInterval.Clamp(color.red));
        int green = int(256 * colorInterval.Clamp(color.green));
        int blue = int(256 * colorInterval.Clamp(color.blue));

        image[offset] = red;
        image[offset + 1] = green;
        image[offset + 2] = blue;
    }

    void SetPixel(Vec2i& coord, Color& color)
    {
        SetPixel(coord.x, coord.y, color);
    }

    ~Image()
    {
        std::free(image);
    }

    void* Pointer()
    {
        return image;
    }
};

static Color Shade(Ray& ray, HitInfo& info, bool isObjectHit)
{
    if (isObjectHit)
    {
        Vec3f sunPos = { 0.0f, 0.5f, 1.0f };

        Vec3f worldPos = ray.TracePoint(info.t);

        //Vec3f lightDir = (sunPos - worldPos).Normalize();
        Vec3f lightDir = Normalize(sunPos - worldPos);

        //float light = base::Max(Dot(info.normal.Normalize(), lightDir), 0.1f);
        float light = base::Max(Dot(Normalize(info.normal), lightDir), 0.1f);

        return Color(light * info.color);
    }

    // рисуем фон

    //Vec3f temp = ray.direction.Normalize();
    Vec3f temp = Normalize(ray.direction);

    float factor = 0.5f * temp.y + 1.0f;

    return (1.0f - factor) * Color(1.0f, 1.0f, 1.0f) + factor * Color(0.5f, 0.7f, 1.0f);
}

class RayDispatcher
{
private:
    Camera camera;
    base::Vector<IHittable*> objects;

    const int maxDepth = 5;
    const int diffuseSamples = 4;

public:
    RayDispatcher(Camera camera, base::Vector<IHittable*> objects) : camera(camera), objects(objects)
    {

    }

    Color TraceRay(Ray& ray, int depthCount)
    {
        if (depthCount == maxDepth)
        {
            return Color(0.0f);
        }

        HitInfo info;
        float tMax = fInfinity;

        bool isHit = false;

        for (auto object : objects)
        {
            if (object->Hit(ray, 0.001f, tMax, info))
            {
                tMax = info.t;
                isHit = true;
            }
        }

        if (isHit)
        {
            Color diffuseColor;
            
            for (int i = 0; i < diffuseSamples; i++)
            {
                Ray diffuseRay;

                diffuseRay.source = info.hitPoint;
                diffuseRay.direction = info.normal + UnitRandomVector();

                diffuseColor += info.color * TraceRay(diffuseRay, depthCount + 1);
            }

            return diffuseColor * (1.0f / diffuseSamples);
        }
        else
        {
            return Shade(ray, info, false);
        }
    }

    Color GetColor(int x, int y)
    {
        //if (x == 139 && y == 130)
        //{
        //    __debugbreak();
        //}

        const int samplesCount = 4;

        Color color;
        
        for (int i = 0; i < samplesCount; i++)
        {
            Ray primaryRay = camera.GenerateRay(x, y, i);

            color += TraceRay(primaryRay, 0);
        }

        return color * (1.0f / samplesCount);
    }
};

int main()
{
    int height = 200;
    int width = 300;

    Image image(width, height);

    Camera camera({ 0.0f, 0.0f, 0.0f }, width, height);

    base::Vector<IHittable*> hittables;

    hittables.Add(new HitSphere(Vec3f(0.0f, -0.0f, -1.0f), 0.4f, Color(1.0f, 0.0f, 0.0f)));
    hittables.Add(new HitSphere(Vec3f(0.0f, 1.0f, -1.0f), 0.7f, Color(0.25f, 1.0f, 0.5f)));
    hittables.Add(new HitRect(Vec3f(0.0f, -0.1f, -0.01f), Vec2f(1.5f, 1.5f), Vec3f(0.0f, 1.0f, 0.0f), Color(0.5f, 0.5f, 0.5f)));

    const int samplesCount = 7;
    const float samplesScale = 1.0f / samplesCount;

    RayDispatcher dispatcher(camera, hittables);

    auto start = std::chrono::steady_clock::now();

    for (int y = 0; y < height; y++)
    {        
        base::Println("Position Y " + base::ToString(y));

        for (int x = 0; x < width; x++)
        {
            Color resultColor = dispatcher.GetColor(x, y);

            image.SetPixel(x, y, resultColor);
        }
    }

    auto end = std::chrono::steady_clock::now();

    auto total = end - start;

    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(total);

    std::cout << "Speed: " << ms.count() << " ms\n";


    if (!stb::WritePNG("test.png", width, height, 3, image.Pointer(), width * 3))
    {
        base::Println("error write file");
        return -1;
    }

    for (auto hittable : hittables)
    {
        delete hittable;
    }

    return 0;
}
