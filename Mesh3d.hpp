#ifndef MESH_3D_HPP
#define MESH_3D_HPP

#include "./Services/StructsService.hpp"
#include <vector>
#include <string>
#include <iostream>


enum FaceType
{
    triangle,
    circle
};

/// @brief A face of a mesh. It is a triangle with 3 points in 3d space.
struct Face
{
    int vertex1;
    int vertex2;
    int vertex3;

    RGBAcolor color;

    Face(int v1, int v2, int v3, RGBAcolor setColorTo)
    {
        vertex1 = v1;
        vertex2 = v2;
        vertex3 = v3;

        color = setColorTo;
    }

    Face(Point3d center, double setRadiusTo, RGBAcolor setColorTo)
    {
        centerPoint = center;
        color = setColorTo;
        radius = setRadiusTo;
        faceType = FaceType::circle;
    }

    FaceType faceType = FaceType::triangle;

    Point3d centerPoint;
    double radius;
};

using namespace std;

/// @brief A 3d mesh. Its got vertecies, faces, and all that jazz!!
/// When creating a mesh one must:
/// 1. Actually call the constructor
/// 2. Add all of the vertecies that you need in it.
/// 3. "Connect" all the vertecies together into triangles via the AddFace method.
class Mesh3d
{
    public:
        Mesh3d();

        ~Mesh3d();

        int AddVertex(Point3d vertex);

        int AddFace(unsigned int v1, unsigned int v2, unsigned int v3, RGBAcolor color);

        int AddCircle(Point3d center, double radius, RGBAcolor color);

        void PrintInfo();

        vector<Point3d> vertices;
        vector<Face> faces;
};

#endif