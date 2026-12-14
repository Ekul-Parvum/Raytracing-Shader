#ifndef CORE_SYSTEM_HPP
#define CORE_SYSTEM_HPP

#include "./RenderEngine/RenderEngine.hpp"
#include "./Camera.hpp"
#include "./Inputs/UserInput.hpp"
#include "./Mesh3d.hpp"
#include "./RenderEngine/LightSource.hpp"

class CoreSystem
{
    public:
        CoreSystem();

        ~CoreSystem();

        void coreSystemLoop();

        void userInputs();

        bool running;

        RenderEngine* renderEngine;

        Camera* playerCamera;

        UserInput* playerInput;

        vector<Mesh3d> meshes;

        int lightMeshIndex;
        Point3d lightingPoint;

        // Event Object.
        SDL_Event event;
};


#endif