#version 430 core

out vec4 FragColor;

in vec2 pos;

// Camera Data:
uniform vec3 cameraPos;
uniform vec3 cameraDirection;

// Once Per Frame Calculations:
uniform vec3 cameraForward;
uniform vec3 cameraRight;
uniform float cameraRightMagnitude;
uniform vec3 cameraUp;
uniform float TanFovOver2;
uniform float fov;

// Mesh Matrices
layout(std430, binding = 2) buffer MeshMatricesBuffer {
    mat4 meshMatrices[];
};
uniform int numberOfFaces;
// -- -- -- -- If FaceType = triangle: -- -- -- -- 
// 1st column = 1st vertex
// 2nd column = 2nd vertex
// 3rd column = 3rd vertex
// 4th column = RGBA color of face
/*  0           1           2           3
0   vertex1.x   vertex2.x   vertex3.x   color.r
1   vertex1.y   vertex2.y   vertex3.y   color.g
2   vertex1.z   vertex3.z   vertex3.z   color.b
3   FaceType    0.0         0.0         color.a
*/
// So column 0, row 2 is vertex1.z
// Column 0, row 3 is FaceType

// -- -- -- -- If FaceType = Circle: -- -- -- -- 
// 1st column = 1st vertex
// 2nd column = 2nd vertex
// 3rd column = 3rd vertex
// 4th column = RGBA color of face
/*  0           1           2           3
0   center.x    radius      0.0         color.r
1   center.y    0.0         0.0         color.g
2   center.z    0.0         0.0         color.b
3   FaceType    0.0         0.0         color.a
*/
// So column 3, row 2 is color.b
// Column 1, row 3 is 0.0 - waisted space

// FaceType = 0 for Triangle,
// FaceType = 1 for Circle,

layout(std430, binding = 3) buffer LightMatricesBuffer {
    mat3 lightMatrices[];
};
uniform int numberOfLightSources;
/*  0           1           2
0   position.x  0.0         0.0
1   position.y  0.0         0.0
2   position.z  0.0         strength
*/

uniform int windowWidth;   // Window Width in Pixels
uniform int windowHeight;  // Window Height in Pixels
// What pixel we are rendering - this might be calculated using pos and the width and height of the window
uniform float aspectRatio; // Aspect Ratio
uniform float aspectRatioTimesTanFovOver2; // aspect ratio times tan over 2

// vec2 pixelCord = vec2(
//     windowWidth * pos.x,
//     windowHeight * pos.y
//     );

vec2 pixelCord = gl_FragCoord.xy;

const vec3 worldUp = {0.0, 1.0, 0.0};

const float EPSILON = 1e-6;

vec3 Cross(vec3 v1, vec3 v2)
{
    vec3 result =  vec3(
        v1.y * v2.z - v1.z * v2.y,
        v1.z * v2.x - v1.x * v2.z,
        v1.x * v2.y - v1.y * v2.x
    );

    // if ((result.x > -EPSILON && result.x < EPSILON) &&
    //     (result.y > -EPSILON && result.y < EPSILON) &&
    //     (result.z > -EPSILON && result.z < EPSILON))
    // {
    //     return vec3(
    //         0.0,
    //         0.0,
    //         1.0
    //     );
    // }

    return result;
}

float Dot(vec3 v1, vec3 v2)
{
    return v1.x * v2.x + 
           v1.y * v2.y + 
           v1.z * v2.z;
}

vec3 safeNormalize(vec3 v)
{
    float magnitude = length(v);
    if (magnitude <= EPSILON && magnitude >= -EPSILON)
    {
        return vec3(1.0);
    }

    vec3 normalizedVec = vec3(
        v.x / magnitude,
        v.y / magnitude,
        v.z / magnitude
    );

    return normalizedVec;
}

// What traceRay says thee color of the pixel should be.
vec4 raycastResult = vec4(0.0, 0.0, 0.0, 0.0);

/// @brief This method tests if a ray goes through a giwven triangle.
/// @param rayOrigin Origin point of the ray.
/// @param rayDirection The direction vector of the ray.
/// @param v1 Vertex 1 of the triangle
/// @param v2 Vertex 2 of the triangle
/// @param v3 Vertex 3 of the triangle
/// @param distanceToTriangle This double will be set to the distance between the intercetion point, and the ray origin.
/// @return Returns True if the ray intersects the triangle, and false otherwise.
bool RayIntersectsTriangle(vec3 rayOrigin, vec3 rayDirection, 
                           vec3 v1, vec3 v2, vec3 v3, out float distanceToTriangle, out vec3 normalOfFace)
{

    // Vectors representing the edges of the triangles:
    vec3 edge1 = vec3( // This is a vector from v2, to v1
        v2.x - v1.x,
        v2.y - v1.y,
        v2.z - v1.z
    );
    vec3 edge2 = vec3( // This is a vector from v3, to v1
        v3.x - v1.x,
        v3.y - v1.y,
        v3.z - v1.z
    );
    normalOfFace = Cross(edge2, edge1);

    
    // This vector is perpendicular to edge2:
    vec3 perpendicularVector = Cross(rayDirection, edge2);

    // The determinant represents how "Similar" rayDirection is to a vector perpendicular with the triangle.
    float determinant = Dot(perpendicularVector, edge1);
    // Basicaly, the dot product shows how "similar" two vectors are.
    // Dot product = 0 - That means the vectors are perpendicular.
    // If the vectors were normalized(which they are not), then:
    // Dot product = 1 - That means the vectors are parallel and point in the same direction
    // Dot product =-1 - That means the vectors are parallel and point in the opposite directions

    // We allready know that the perpendicularVector is perpendicular to rayDirection and edge2
    // But, if the determinant is 0, then the perpendicularVector is also perpendicular to edge1.
    
    // So... if the vector is perpendicular to both edges of the triangle, then it must be perpendicular to the entire triangle.
    // And since rayDirection is perpendicular to the perpendicularVector, it must be parallel to the triangle, 
    // which of course means it will never hit the triangle. 
    if (determinant <= EPSILON && determinant >= -1 * EPSILON)
    {
        distanceToTriangle = -1.0;
        return false;
    }

    float inverseDeterminant = 1.0 / determinant;

    // This is a vector pointing from rayOrigin to the v1 vertex of the triangle.
    vec3 originToV1Vector = vec3(
        rayOrigin.x - v1.x,
        rayOrigin.y - v1.y,
        rayOrigin.z - v1.z
    );

    /*
        Now we are going to sort of make our own cordinate system to represent where the ray intersects the plane the triangle is on.
        Each edge cordinate will represent where the intersection is relative to that edge, similar to how a y or x axis represents where a point is relative to it.
    */

    float edge2Cordinante = Dot(originToV1Vector, perpendicularVector) * inverseDeterminant;

    // The intersection point is only in the triangle if it is in the "1st Quadrent" of this made up cord system, 
    // so if edge2Cordinante or edge1Cordinante < 0, it can not be.
    // Other than that, 1 is the edge of the triangle, so anything beyond that is outside of that.
    if (edge2Cordinante < 0.0 || edge2Cordinante > 1.0) return false;

    // Vector3d qVector = originToV1Vector.Cross(edge1); // We use the cross of originToV1 and edge1 again later, so we will save this.
    vec3 qVector = Cross(originToV1Vector, edge1);// We use the cross of originToV1 and edge1 again later, so we will save this.
    // double edge1Cordinante = rayDirection.Dot(qVector)/determinant;
    float edge1Cordinante = Dot(rayDirection, qVector) * inverseDeterminant;

    // Same check as with edge2Cordinante, except if both of them combind are over 1, then it is also out of bounds.
    if (edge1Cordinante < 0.0 || edge1Cordinante + edge2Cordinante > 1.0) return false;

    // At this point, we are pretty sure the ray interscents the triangle, or we would have allready returned false.
    // So all that is left to do, is find how far along the ray the point of intersection is.

    // We do that here:
    distanceToTriangle = Dot(edge2, qVector) * inverseDeterminant;

    // Final check:
    // If the distance to the triangle is negative or close to 0(epsilon), then it is behind the ray and thus irelavent.
    if (distanceToTriangle >= EPSILON)
    {
        return true;
    }

    return false;
}

bool RayIntersectsCircle(out float distanceToFace, vec3 rayDirection, vec3 rayOrigin, vec3 center, float radius, out vec3 normalOfFace)
{
    normalOfFace = vec3(0.0, 0.0, 0.0);

    // This is a vector pointing from rayOrigin to the center of the sphere
    vec3 rayOriginToCenter = center - rayOrigin;

    // Distance along the ray to the point closest to the center of the sphere
    float distanceToPointOnRayClosestToCenter = Dot(rayOriginToCenter, rayDirection);

    // This is the smallest distance squared between the center and the ray
    float distanceFromCenterToRaySquared = dot(rayOriginToCenter, rayOriginToCenter) - distanceToPointOnRayClosestToCenter * distanceToPointOnRayClosestToCenter;

    // If this condition is met, then the ray is never within the sphere
    if (distanceFromCenterToRaySquared > radius * radius) return false;

    // At this point we know the ray hit the sphere, now we need to know where it hit the sphere.
    // We have the point on the ray that is closest to the center of the sphere.
    // This variable is how far from that point the point that the ray hits the sphere and the poin the ray exits the sphere is:
    float distanceFromClosestApproach = sqrt(radius * radius - distanceFromCenterToRaySquared);

    // So the two intescectiopn points, along the ray are:
    float intersection1 = distanceToPointOnRayClosestToCenter - distanceFromClosestApproach;
    float intersection2 = distanceToPointOnRayClosestToCenter + distanceFromClosestApproach;

    // If this condition is met, then the ray origin is inside of the sphere and exits at intersection2.
    if (intersection1 < 0 && intersection2 > 0)
    {
        distanceToFace = intersection2;
        return true;
    }

    // If this condition is met, then the sphere is behind the ray.
    if (intersection1 < 0 && intersection2 < 0) return false;

    if (intersection1 >= 0.0f)
    {
        distanceToFace = intersection1;
        vec3 intersectionPoint = rayDirection * distanceToFace + rayOrigin;
        normalOfFace = safeNormalize(intersectionPoint - center);
        return true;
    } else
    {
        distanceToFace = intersection2;
        vec3 intersectionPoint = rayDirection * distanceToFace + rayOrigin;
        normalOfFace = safeNormalize(intersectionPoint - center);
        return true;
    }
}

vec4 CalculateLighting(vec3 intersectionPoint, vec3 faceNormal, vec4 baseColor, float distanceToIntersectionPoint)
{
    vec3 normalizedFaceNormal = safeNormalize(faceNormal);
    vec4 finalColor = vec4(0.0, 0.0, 0.0, 1.0);

    // Looping through every light, and adding light to the finalColor:
    for (int lightIndex = 0; lightIndex < numberOfLightSources; lightIndex++)
    {
        // Setting the light's variables:
        vec3 lightPos = lightMatrices[lightIndex][0];
        float lightStrength = lightMatrices[lightIndex][1][2];

        // For now ambient light and light strength will just be set here.
        float ambientStrength = 0;
        lightStrength = 0.3;

        // A vector pointing from the light to the intersectionPoint:
        vec3 lightToFaceVector = safeNormalize(lightPos - intersectionPoint);

        // This variable represents how close the face normal is to looking right at the light.
        // 1 = looking straight at it
        // -1 = looking directly away from it
        // 0 = looking 90 degrees to the side of the light
        float dotOfNormalAndlightToFaceVector = Dot(normalizedFaceNormal, lightToFaceVector);

        // Finding the distance between the light and face:
        float distanceBetweenLightAndFace = sqrt(
            (lightPos.x - intersectionPoint.x) * (lightPos.x - intersectionPoint.x) +
            (lightPos.y - intersectionPoint.y) * (lightPos.y - intersectionPoint.y) +
            (lightPos.z - intersectionPoint.z) * (lightPos.z - intersectionPoint.z)
        );


        // Implementing all the changes to final color:
        vec4 changeInColor = vec4(0.0, 0.0, 0.0, 0.0);

        // Ambient Lighting:
        changeInColor += ((baseColor * ambientStrength) / 100);

        if (dotOfNormalAndlightToFaceVector > 0)
        {
            // How much lighting will be added from the face looking at the light
            float amountOfLighting = (dotOfNormalAndlightToFaceVector * lightStrength);
            changeInColor += baseColor * amountOfLighting * lightStrength;
        }

        // Now, translating the dotOfNormalAndlightToFaceVector to be between 0-1, so that
        // 0 is looking directly away from the light
        // and 1 is looking directly toward from the light
        float lookingAtLightValue = (dotOfNormalAndlightToFaceVector + 1) / 2.0;
        changeInColor += baseColor * lookingAtLightValue * lightStrength / 5.0;


        // The further the point is from the light, the less the color should change
        changeInColor = (10000.0 * changeInColor) / (distanceBetweenLightAndFace * distanceBetweenLightAndFace);
        
        // changing final color by changInColor:
        finalColor += changeInColor;
    };
    
    return finalColor;
}

/// @brief This method does all of the actual math for 3d rendering. All the raycasting from the camera and stuff.
/// It is called for every pixel, and sends a ray through every pixel, and then does a bunch of math with that ray to determine what color the pixel should be.
/// @param pixel The pixel that it is sending a ray through this time
/// @return Returns the color that the pixel should be.
vec4 TraceRay()
{

    // This normalizes the pixels to be 0-1. So these normalized values are 0-1. The +0.5 is to get the middle of the pixel.
    float normalizedDeviceCoordinateX = (pixelCord.x + 0.5) / windowWidth;
    float normalizedDeviceCoordinateY = (pixelCord.y + 0.5) / windowHeight;

    // Now, we find the point on the "Camera screen." 
    // This maps the pixel location onto the camera plane based on the aspectRatio and the FOV.
    float screenX = (2.0 * normalizedDeviceCoordinateX - 1.0) * aspectRatioTimesTanFovOver2;
    float screenY = (1.0 - 2.0 * normalizedDeviceCoordinateY) *-TanFovOver2;
    //cout << "screen cords: ( " << screenX << ", " << screenY << " )" << endl;

    
    vec3 rayDirection = vec3(
        cameraForward.x + (screenX * cameraRight.x) + (screenY * cameraUp.x),
        cameraForward.y + (screenX * cameraRight.y) + (screenY * cameraUp.y),
        cameraForward.z + (screenX * cameraRight.z) + (screenY * cameraUp.z)
    );
    rayDirection = safeNormalize(rayDirection);
    //cout << "RayDir: ( " << rayDirection.x << ", " << rayDirection.y << ", " << rayDirection.z << " )" << endl;
    vec3 rayOrigin = cameraPos;

    float distanceToClosestFace = 1.0 / 0.0; // This is setting it to infinity
    vec3 normalOfClosestFace;
    vec4 colorOfClosestFace = vec4(0.0, 0.0, 0.0, 0.0);
    bool hitMesh = false;
    bool hitFace = false;
    
    for (int faceIndex = 0; faceIndex < numberOfFaces; faceIndex++)
    {
        float distanceToFace;
        vec3 normalOfFace;

        // FaceType is column 0 row 3
        // FaceType = 0 for triangles
        // FaceType = 1 for Circles

        // If the face is a triangle:
        if (meshMatrices[faceIndex][0][3] == 0)
        {
            vec3 vertex1 = vec3(
                meshMatrices[faceIndex][0][0],
                meshMatrices[faceIndex][0][1],
                meshMatrices[faceIndex][0][2]
            );
            vec3 vertex2 = vec3(
                meshMatrices[faceIndex][1][0],
                meshMatrices[faceIndex][1][1],
                meshMatrices[faceIndex][1][2]
            );
            vec3 vertex3 = vec3(
                meshMatrices[faceIndex][2][0],
                meshMatrices[faceIndex][2][1],
                meshMatrices[faceIndex][2][2]
            );

            if (RayIntersectsTriangle(rayOrigin, rayDirection,
                                    vertex1,
                                    vertex2,
                                    vertex3,
                                    distanceToFace,
                                    normalOfFace))
            {
                if (distanceToFace < distanceToClosestFace)
                {
                    distanceToClosestFace = distanceToFace;
                    normalOfClosestFace = normalOfFace;
                    hitMesh = true;
                    hitFace = true;
                    colorOfClosestFace = vec4(
                        meshMatrices[faceIndex][3][0],
                        meshMatrices[faceIndex][3][1],
                        meshMatrices[faceIndex][3][2],
                        meshMatrices[faceIndex][3][3]
                    );
                }
            }
        } // If the face is a circle:
        else if (meshMatrices[faceIndex][0][3] == 1)
        {
            vec3 cicrleCenter = vec3(
                meshMatrices[faceIndex][0][0],
                meshMatrices[faceIndex][0][1],
                meshMatrices[faceIndex][0][2]
            );

            if (RayIntersectsCircle(distanceToFace, rayDirection, rayOrigin, cicrleCenter, 
                                    meshMatrices[faceIndex][1][0], normalOfFace))
            {
                if (distanceToFace < distanceToClosestFace)
                {
                    distanceToClosestFace = distanceToFace;
                    normalOfClosestFace = normalOfFace;
                    hitMesh = true;
                    hitFace = true;
                    colorOfClosestFace = vec4(
                        meshMatrices[faceIndex][3][0],
                        meshMatrices[faceIndex][3][1],
                        meshMatrices[faceIndex][3][2],
                        meshMatrices[faceIndex][3][3]
                    );
                }
            }
        }
    }
    vec3 intersectionPoint = distanceToClosestFace * safeNormalize(rayDirection) + rayOrigin;
    raycastResult = CalculateLighting(intersectionPoint, normalOfClosestFace, colorOfClosestFace, distanceToClosestFace);
    // raycastResult = colorOfClosestFace;
    // raycastResult = vec4(intersectionPoint, 1.0);
    // raycastResult = vec4(normalOfClosestFace, 1.0);

    if (!hitMesh)
    {
        // If it did not hit a mesh:
        float grey = 0.1;
        raycastResult = vec4(grey);
    //     raycastResult = vec4(vec3(rayDirection.x * 0.5 + 0.5), 1.0);
    // float v = length(rayDirection);
    // raycastResult = vec4(fract(v * 10.0));
        return raycastResult;
    } else if (!hitFace)
    {
        // If it did not hit a face:
        raycastResult = vec4(0, 0.5, 0, 1);
    //     raycastResult = vec4(vec3(rayDirection.x * 0.5 + 0.5), 1.0);
    // float v = length(rayDirection);
    // raycastResult = vec4(fract(v * 10.0));
        return raycastResult;
    }

    // int scaler = 1000;
    // raycastResult = vec4(
    //     distanceToClosestTriangle / scaler,
    //     0.0,
    //     distanceToClosestTriangle / scaler,
    //     1
    // );
    // scaler = 2;
    // raycastResult = vec4(
    //     rayDirection.x * scaler,
    //     rayDirection.z * scaler,
    //     rayDirection.y * scaler,
    //     1
    // );
    // raycastResult = vec4(
    //     normalizedDeviceCoordinateX,
    //     0.75,
    //     normalizedDeviceCoordinateY,
    //     1.0
    // );
    // float normalizedScreenX = 0.5 + screenX / (aspectRatioTimesTanFovOver2 * 2.0);
    // float normalizedScreenY = 0.5 + screenY / (TanFovOver2 * 2.0);
    // raycastResult = vec4(
    //     normalizedScreenX,
    //     normalizedScreenY,
    //     1.0,
    //     1.0
    // );
    // raycastResult = vec4(vec3(rayDirection.x * 0.5 + 0.5), 1.0);
    // float v = length(rayDirection);
    // raycastResult = vec4(fract(v * 10.0));
    return raycastResult;

    // Red if not hit
    // blue if hit
}

void main()
{

    FragColor = vec4(cameraPos.x, 0.0, 0.0, 1.0);

    // Makeing sure these variables are coming through:
    if (!isnan(cameraPos.x)         &&
        !isnan(cameraDirection.x)   &&
        !isnan(cameraForward.x)     &&
        !isnan(cameraRight.x)&&
        !isnan(cameraUp.x)          &&
        !isnan(cameraRightMagnitude)&&
        !isnan(TanFovOver2)         &&
        !isnan(windowWidth)         &&
        !isnan(windowHeight)        &&
        !isnan(aspectRatio)         &&
        !isnan(fov))
    {
        FragColor = vec4(cameraPos.x, cameraPos.x, 0.0, 1.0);
    }

    FragColor = vec4(pos.y);

    // int y = int(floor(pos.y * 100.0));

    // if (y % 10 == 0) {
    //     FragColor = vec4(1.0, 0.0, 0.0, 1.0);
    // }

    // int x = int(floor(pos.x * 100.0));
    // if (x % 10 == 0) {
    //     FragColor = vec4(1.0, 0.0, 1.0, 1.0);
    // }

    FragColor = TraceRay();

    int borderSize = 10;
    if (pixelCord.x < borderSize || pixelCord.x > (windowWidth - borderSize) ||
        pixelCord.y < borderSize || pixelCord.y > (windowHeight - borderSize))
    {
        FragColor = vec4(1.0, 1.0, 0.0, 1.0);
    }
    if (pixelCord.y < borderSize)
    {
        FragColor = vec4(1.0, 1.0, 1.0, 1.0);
    }
}