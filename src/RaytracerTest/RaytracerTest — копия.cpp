#include <iostream>
#include <string>

#include <Base\Base.hpp>
#include <Base/Console.hpp>
#include <Base/Vector.hpp>
#include <Base/Debug.hpp>
#include <Base/Utils/Utils.hpp>

#include "Camera.hpp"
#include "Ray.hpp"
#include "Math/Vector.hpp"
#include "Stb.hpp"


using std::to_string;

struct Color
{
    float red;
    float green;
    float blue;

    Color() : red(0), green(0), blue(0) { }

    Color(float red, float green, float blue) : red(red), green(green), blue(blue) { }

    Color(float grayscale) : red(grayscale), green(grayscale), blue(grayscale) { }

    Color(Vector3f& vec3) : red(vec3.x), green(vec3.y), blue(vec3.z) { }

    Color operator*(float value)
    {
        return Color(red * value, green * value, blue * value);
    }

    Color operator+(Color color)
    {
        return Color(red + color.red, green + color.green, blue + color.blue);
    }
};

Color operator*(float value, Color color)
{
    return color * value;
}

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

    void SetPixel(base::uint x, base::uint y, Color& color)
    {
        if (x >= width || y >= height)
        {
            base::BreakPoint();
        }

        base::uint offset = (y * width + x) * 3;

        // преобразовываем цвет из диапазона 0...1 в 0...255. 

        int red = int(255.999f * color.red);
        int green = int(255.999f * color.green);
        int blue = int(255.999f * color.blue);

        image[offset] = red;
        image[offset + 1] = green;
        image[offset + 2] = blue;
    }

    void SetPixel(Vector2i& coord, Color& color)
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



Color CalcColor(Ray& ray, HitInfo& info, bool isObjectHit)
{
    // рисуем сферу
    if (isObjectHit)
    {
        Vector3f sunPos = { 0.0f, 0.5f, 1.0f };

        Vector3f worldPos = ray.TracePoint(info.t);

        Vector3f lightDir = (sunPos - worldPos).Normalize();

        //normal = 0.5f * Vector3f(normal.x + 1, normal.y + 1, normal.z + 1);

        float light = base::Max(Dot(info.normal.Normalize(), lightDir), 0.0f);
        
        return Color(light);
    }

    // рисуем фон

    Vector3f temp = ray.direction.Normalize();

    float factor = 0.5f * temp.y + 1.0f;

    return (1.0f - factor) * Color(1.0f, 1.0f, 1.0f) + factor * Color(0.5f, 0.7f, 1.0f);
}

int main()
{
    int height = 300;
    int width = 500;

    Image image(width, height);

    Camera camera({ 0.0f, 0.0f, 0.0f }, width, height);

    float aspect = (float)width / height;

    float viewportHeight = 2.0f;
    float viewportWidth = viewportHeight * aspect;

    Vector3f cameraPos(0, 0, 0);

    float focalLength = 1.0f;

    Vector3f viewportVecU(viewportWidth, 0, 0);
    Vector3f viewportVecV(0, -viewportHeight, 0);

    Vector3f pixelDeltaU = viewportVecU / width;
    Vector3f pixelDeltaV = viewportVecV / height;

    Vector3f pixelUpperLeftCorner = cameraPos - Vector3f(0, 0, focalLength) - viewportVecU / 2 - viewportVecV / 2;

    Vector3f firstPixelPos = pixelUpperLeftCorner + 0.5f * (pixelDeltaU + pixelDeltaV);

    base::Vector<IHittable*> hittables;

    hittables.Add(new HitSphere(Vector3f(0.0f, 0.0f, -1.0f), 0.5f));
    hittables.Add(new HitSphere(Vector3f(0.0f, -100.5f, -1.0f), 100.0f));

    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            //Vector3f pixelCenter = firstPixelPos + (x * pixelDeltaU) + (y * pixelDeltaV);
            //Vector3f rayDirection = pixelCenter - cameraPos;

            Ray ray = camera.GenerateRay(x, y);

            //ray.source = cameraPos;
            //ray.direction = rayDirection;

            float tMax = fInfinity;
            HitInfo info;
            Color color;

            color = CalcColor(ray, info, false);

            for (auto hittable : hittables)
            {
                if (hittable->Hit(ray, 0, tMax, info))
                {
                    tMax = info.t;
                    color = CalcColor(ray, info, true);
                }
            }

            image.SetPixel(x, y, color);
        }
    }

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
