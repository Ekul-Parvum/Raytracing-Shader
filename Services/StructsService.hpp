#ifndef STRUCTS_SERVICE_HPP
#define STRUCTS_SERVICE_HPP

#include <vector>
#include <SDL2/SDL.h>

using namespace std;

struct RGBAcolor
{
    int red;
    int green;
    int blue;
    int alpha;

    RGBAcolor()
    {
        red = 0.0;
        green = 0.0;
        blue = 0.0;
        alpha = 0.0;
    }

    RGBAcolor(int r, int g, int b, int a)
    {
        red = r;
        green = g;
        blue = b;
        alpha = a;
    }

    Uint32 SDL32bitHexadecimalConversion()
    {
        return SDL_MapRGBA(SDL_AllocFormat(SDL_PIXELFORMAT_RGBA8888), red, green, blue, alpha);
    }
};

struct Point2d
{
    double x;
    double y;

    // Constructor to initialize x and y
    Point2d(double xCord, double yCord) 
    {
        x = xCord;
        y = yCord;
    }

    // Default Constructor to initialize x and y
    Point2d() 
    {
        x = 0;
        y = 0;
    }

    // Rule on how Point worth with "==" operator.
    bool operator==(const Point2d& other) const {
        return (x == other.x && y == other.y);
    }

    // Rule on how Point worth with "!=" operator.
    bool operator!=(const Point2d& other) const {
        return !(x == other.x && y == other.y);
    }

    // Rule on how Point worth with "+" operator.
    Point2d operator+(const Point2d& other) const {
        return {x + other.x, y + other.y};
    }

    // Rule on how Point worth with "-" operator.
    Point2d operator-(const Point2d& other) const {
        return {x - other.x, y - other.y};
    }

    // Rule on how Point worth with "<=>" operator.
    bool operator<=(const Point2d& other) const {
        return (x <= other.x && y <= other.y);
    }
};


struct Vector3d
{
    double x, y, z;

    Vector3d NormalizeVector()
    {
        double magnitude = GetMagnitude();
        if (x != 0) x = x / magnitude;
        if (y != 0) y = y / magnitude;
        if (z != 0) z = z / magnitude;

        return {x, y, z};
    }

    Vector3d Cross(Vector3d otherVector)
    {
        return {
            y * otherVector.z - z * otherVector.y,
            z * otherVector.x - x * otherVector.z,
            x * otherVector.y - y * otherVector.x
        };
    }

    double Dot(const Vector3d& other) const
    {
        return x * other.x + y * other.y + z * other.z;
    }

    double GetMagnitude()
    {
        return sqrt((x * x) + (y * y) + (z * z));
    }

    Vector3d operator-(const Vector3d& other)
    {
        return {
            x - other.x,
            y - other.y,
            z - other.z
        };
    }

    Vector3d operator+(const Vector3d& other)
    {
        return {
            x + other.x,
            y + other.y,
            z + other.z
        };
    }

    Vector3d operator*(const double& num)
    {
        return {
            x * num,
            y * num,
            z * num,
        };
    }
};

struct Point3d
{
    double x, y, z;

    // Point3d()
    // {
    //     x = 0;
    //     y = 0;
    //     z = 0;
    // }

    // Point3d(double setXTo, double setYTo, double setZTo)
    // {
    //     x = setXTo;
    //     y = setYTo;
    //     z = setZTo;
    // }

    // Point3d(Vector3d vector)
    // {
    //     x = vector.x;
    //     y = vector.y;
    //     z = vector.z;
    // }
};

#endif