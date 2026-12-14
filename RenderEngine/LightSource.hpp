#ifndef LIGHT_SOURCE_HPP
#define LIGHT_SOURCE_HPP

#include "../Services/StructsService.hpp"

class LightSource
{
    public:
        LightSource(Point3d lightSourcePos, double lightSourceStrength);

        Point3d position;
        double strength;
};

#endif