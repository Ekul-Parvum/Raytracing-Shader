#include "./Mesh3d.hpp"

Mesh3d::Mesh3d()
{
    
}

Mesh3d::~Mesh3d()
{

}

/// @brief Adds a vertex to the Mesh
int Mesh3d::AddVertex(Point3d vertex)
{
    vertices.push_back(vertex);
    return vertices.size() - 1;
}

/// @brief Adds a face to the mesh.
/// @param v1 The index position of the first desired vertex of the new face/triangle in the vertices vector(the list, not magnitude with direction)
/// @param v2 The index position of the second desired vertex
/// @param v3 The index position of the third desired vertex
int Mesh3d::AddFace(unsigned int v1, unsigned int v2, unsigned int v3, RGBAcolor color)
{

    faces.push_back(Face(v1, v2, v3, color));
    return faces.size() - 1;
}

int Mesh3d::AddCircle(Point3d center, double setRadiusTo, RGBAcolor color)
{
    faces.push_back(Face(center, setRadiusTo, color));
    return faces.size() - 1;
}

/// @brief Prints the the number of vertices it has, and the number of faces.
void Mesh3d::PrintInfo()
{
    cout << endl
         << "|-[]-|-[]-|-[]-|-[]-|-[]-|-[]-|"           << endl
         << "Number of Vertices: " << vertices.size()   << endl
         << "Number of Faces:    " << faces.size()      << endl 
         << endl;
}