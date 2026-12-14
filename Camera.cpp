#include "./Camera.hpp"

Camera::Camera()
{
    cout << "Start of Camera Constructor" << endl;
    camPos = {0, 0, 0};

    camDirectionVector = {1, 0, 0};
    yaw = 90;
    pitch = 0;
}

Camera::~Camera()
{
    cout << "Start of Camera Destructor" << endl;
}

/// @brief Translates the camera's position by the given values.
void Camera::MoveCamera(double x, double y, double z)
{
    camPos = {
        camPos.x + x,
        camPos.y + y,
        camPos.z + z,
    };
}

void Camera::RelativeMoveCamera(double forward, double strafe, double upDown)
{
    // It should be normalized, but you can never be too sure.
    camDirectionVector.NormalizeVector();

    Vector3d worldUp = {0, 1, 0};
    Vector3d camRightVector = camDirectionVector.Cross(worldUp);

    /* 
    The closer two vectors are to being parallel, the smaller the 
    magnitude of the cross product of them is. If the vector made 
    by the cross product of cameraForward, and worldUp has a magnitude
    of 0, or close to it, then they are parallel. When that is the case,
    we will just clamp cameraRight to the x axis */
    if (camRightVector.GetMagnitude() < EPSILON)
    {
        camRightVector.x = 1;
        camRightVector.y = 0;
        camRightVector.z = 0;
    }
    camRightVector.NormalizeVector();

    Vector3d camUpVector = camRightVector.Cross(camDirectionVector);
    camUpVector.NormalizeVector();

    camPos.x = camPos.x + camDirectionVector.x * forward + 
                          camRightVector.x     * strafe + 
                          camUpVector.x        * upDown;
    camPos.y = camPos.y + camDirectionVector.y * forward + 
                          camRightVector.y     * strafe + 
                          camUpVector.y        * upDown;
    camPos.z = camPos.z + camDirectionVector.z * forward + 
                          camRightVector.z     * strafe + 
                          camUpVector.z        * upDown;
}

/// @brief Rotates the camera by the given values. It needs work, as it is a little funky.
void Camera::RotateCamera(double deltaYawDeg, double deltaPitchDeg)
{
    yaw   += deltaYawDeg;
    pitch += deltaPitchDeg;

    // Clamp pitch to avoid flipping
    if (pitch > 89.0)  pitch = 89.0;
    if (pitch < -89.0) pitch = -89.0;

    if (yaw >  360) yaw = yaw - 360;
    if (yaw < -360) yaw = yaw + 360;

    // Convert to radians
    double yawRad   = yaw   * M_PI / 180.0;
    double pitchRad = pitch * M_PI / 180.0;

    // Rebuild direction vector
    camDirectionVector.x = cos(pitchRad) * sin(yawRad);
    camDirectionVector.y = sin(pitchRad);
    camDirectionVector.z = cos(pitchRad) * cos(yawRad);
}

/// @brief Sets the camera position to the given point.
void Camera::SetCameraPos(Point3d setPosTo)
{
    camPos = setPosTo;
}