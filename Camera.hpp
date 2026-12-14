#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <iostream>
#include "./Services/StructsService.hpp"
#include "./Services/ConstantsService.hpp"

using namespace std;

/// @brief The camera. I mean. Its a camera.
class Camera
{
    public:
        Camera();

        ~Camera();

        void MoveCamera(double x, double y, double z);

        void RelativeMoveCamera(double forward, double strafe, double upDown);

        void RotateCamera(double deltaYawDeg, double deltaPitchDeg);

        void MoveRelativeToFacingDirection(double forwardMovement, double strafeMovement, double upDownMovement);

        void SetCameraPos(Point3d setPosTo);

        Point3d camPos;
        Vector3d camDirectionVector;
        double yaw;
        double pitch;
        double FOV = 90;
};

#endif