#include "./CoreSystem.hpp"

CoreSystem::CoreSystem()
{
    playerCamera = new Camera();

    playerCamera->MoveCamera(-20, 100, 100);

    renderEngine = new RenderEngine();

    playerInput = new UserInput();

    renderEngine->giveRenderEngineData(playerCamera, &meshes);  

    running = true;

    double xTriPos = 10;
    double yTriPos = -20;
    meshes.push_back(Mesh3d());
    meshes[0].AddVertex({xTriPos, yTriPos +  20, 0});
    meshes[0].AddVertex({xTriPos, yTriPos + -10, 20});
    meshes[0].AddVertex({xTriPos, yTriPos + -10,-20});
    meshes[0].AddFace(0, 1, 2, 
                      RGBAcolor(255, 0, 0, 255));

    meshes[0].AddVertex({xTriPos, yTriPos +  20,( 0  + 50)});
    meshes[0].AddVertex({xTriPos, yTriPos + -10,( 20 + 50)});
    meshes[0].AddVertex({xTriPos, yTriPos + -10,(-20 + 50)});
    meshes[0].AddFace(3, 4, 5,
                      RGBAcolor(0, 255, 0, 255));

    meshes[0].AddVertex({yTriPos +  20 - 80, xTriPos,( 0  + 50)});
    meshes[0].AddVertex({yTriPos + -10 - 80, xTriPos,( 20 + 50)});
    meshes[0].AddVertex({yTriPos + -10 - 80, xTriPos,(-20 + 50)});
    meshes[0].AddFace(6, 7, 8,
                      RGBAcolor(255, 255, 0, 255));

    int numberOfRows =      10;
    int numberOfColumns =   50;
    double faceOffsetX = 50;
    double faceOffsetY = 50;
    for (int rowIndex = 1; rowIndex <= numberOfRows; rowIndex++)
    {
        for (int faceIndex = 1; faceIndex <= numberOfColumns; faceIndex++)
        {
            meshes.push_back(Mesh3d());
            int vertex1Index = meshes[meshes.size() - 1].AddVertex({xTriPos, yTriPos +  20 + (faceOffsetY * rowIndex), 0  + (faceOffsetX * faceIndex)});
            int vertex2Index = meshes[meshes.size() - 1].AddVertex({xTriPos, yTriPos + -10 + (faceOffsetY * rowIndex), 20 + (faceOffsetX * faceIndex)});
            int vertex3Index = meshes[meshes.size() - 1].AddVertex({xTriPos, yTriPos + -10 + (faceOffsetY * rowIndex),-20 + (faceOffsetX * faceIndex)});
            meshes[meshes.size() - 1].AddFace(vertex1Index, vertex2Index, vertex3Index,
                                    RGBAcolor(0, 25 * faceIndex, 25 * rowIndex, 255));
        }
    }

    meshes.push_back(Mesh3d());
    int vertex1Index = meshes[meshes.size() - 1].AddVertex({ 0 , playerCamera->camPos.y +  20, xTriPos});
    int vertex2Index = meshes[meshes.size() - 1].AddVertex({ 20, playerCamera->camPos.y + -10, xTriPos});
    int vertex3Index = meshes[meshes.size() - 1].AddVertex({-20, playerCamera->camPos.y + -10, xTriPos});
    meshes[meshes.size() - 1].AddFace(vertex1Index, vertex2Index, vertex3Index,
                                      RGBAcolor(100, 0, 255, 255));

    meshes.push_back(Mesh3d());
    meshes[meshes.size() - 1].AddCircle({
                                         playerCamera->camPos.x + 15,
                                         playerCamera->camPos.y,
                                         playerCamera->camPos.z,
                                        },
                                         20,
                                         RGBAcolor(0, 200, 200, 255));

    lightingPoint = {
        playerCamera->camPos.x - 20,
        playerCamera->camPos.y + 20,
        playerCamera->camPos.z,
    };
    lightMeshIndex = meshes.size();

    meshes.push_back(Mesh3d());
    meshes[lightMeshIndex].AddCircle(lightingPoint,
                                         5,
                                         RGBAcolor(200, 200, 0, 255));

    renderEngine->lightSources.push_back(LightSource(lightingPoint, 10));

    cout << "COMPRESSING MESHES" << endl;
    renderEngine->compressMeshMatrices();

    // for (int faceIndex = 1; faceIndex <= numberOfFaces; faceIndex++)
    // {
    //     meshes.push_back(Mesh3d());
    //     meshes[faceIndex].AddVertex({ 0  + (faceOffset * faceIndex), yTriPos +  20,xTriPos});
    //     meshes[faceIndex].AddVertex({ 20 + (faceOffset * faceIndex), yTriPos + -10,xTriPos});
    //     meshes[faceIndex].AddVertex({-20 + (faceOffset * faceIndex), yTriPos + -10,xTriPos});
    //     meshes[faceIndex].AddFace(0, 1, 2);
    // }


    // meshes.push_back(Mesh3d());
    // meshes.push_back(Mesh3d());
    // meshes.push_back(Mesh3d());
    // meshes.push_back(Mesh3d());
    // meshes[1].AddVertex({0,  yTriPos +  20, xTriPos});
    // meshes[1].AddVertex({20, yTriPos + -10, xTriPos});
    // meshes[1].AddVertex({-20,yTriPos + -10,-xTriPos});
    // meshes[1].AddFace(0, 1, 2);
}

CoreSystem::~CoreSystem()
{
    delete playerCamera;

    delete renderEngine;

    delete playerInput;
}

void CoreSystem::coreSystemLoop()
{
    while(running)
    {
        userInputs();

        meshes[lightMeshIndex].faces[0].centerPoint = lightingPoint;
        renderEngine->lightSources[0].position = lightingPoint;

        renderEngine->renderPeriodic();

        SDL_Delay(10);
    }
}

void CoreSystem::userInputs()
{
        playerInput->inputPeriodic();

        if (playerInput->inputList["quitPressed"])
        {
            cout << "QUIT" << endl;
            running = false;
        }

    double movementSpeed = 1;
    double turnSpeed = 1;
    if (playerInput->keyState[SDL_SCANCODE_A])
    {
        //playerCamera->camPos.z = playerCamera->camPos.z - movementSpeed;
        playerCamera->RelativeMoveCamera(0, -movementSpeed, 0);
    }
    if (playerInput->keyState[SDL_SCANCODE_D])
    {
        //playerCamera->camPos.z = playerCamera->camPos.z + movementSpeed;
        playerCamera->RelativeMoveCamera(0, movementSpeed, 0);
    }
    if (playerInput->keyState[SDL_SCANCODE_W])
    {
        //playerCamera->camPos.x = playerCamera->camPos.x + movementSpeed;
        playerCamera->RelativeMoveCamera(movementSpeed, 0, 0);
    }
    if (playerInput->keyState[SDL_SCANCODE_S])
    {
        //playerCamera->camPos.x = playerCamera->camPos.x - movementSpeed;
        playerCamera->RelativeMoveCamera(-movementSpeed, 0, 0);
    }
    if (playerInput->keyState[SDL_SCANCODE_E])
    {
        playerCamera->camPos.y = playerCamera->camPos.y + movementSpeed;
    }
    if (playerInput->keyState[SDL_SCANCODE_Q])
    {
        playerCamera->camPos.y = playerCamera->camPos.y - movementSpeed;
    }
    if (playerInput->keyState[SDL_SCANCODE_RIGHT])
    {
        playerCamera->RotateCamera(-turnSpeed, 0);
    }
    if (playerInput->keyState[SDL_SCANCODE_LEFT])
    {
        playerCamera->RotateCamera(turnSpeed, 0);
    }
    if (playerInput->keyState[SDL_SCANCODE_UP])
    {
        playerCamera->RotateCamera(0, turnSpeed);
    }
    if (playerInput->keyState[SDL_SCANCODE_DOWN])
    {
        playerCamera->RotateCamera(0, -turnSpeed);
    }

    cout << "CamPos: " << playerCamera->camPos.x << ", "
                       << playerCamera->camPos.y << ", "
                       << playerCamera->camPos.z << "." << endl;
    cout << "CamVec: " << playerCamera->camDirectionVector.x << ", "
                       << playerCamera->camDirectionVector.y << ", "
                       << playerCamera->camDirectionVector.z << "." << endl;

    double lightMovementSpeed = 1;
    if (playerInput->keyState[SDL_SCANCODE_I])
    {
        lightingPoint.x += lightMovementSpeed;
    }
    if (playerInput->keyState[SDL_SCANCODE_K])
    {
        lightingPoint.x -= lightMovementSpeed;
    }
    if (playerInput->keyState[SDL_SCANCODE_L])
    {
        lightingPoint.z += lightMovementSpeed;
    }
    if (playerInput->keyState[SDL_SCANCODE_J])
    {
        lightingPoint.z -= lightMovementSpeed;
    }
}