#include "./LightSource.hpp"

LightSource::LightSource(Point3d lightSourcePos, double lightSourceStrength)
{
    position = lightSourcePos;
    strength = lightSourceStrength;
}