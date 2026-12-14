#ifndef RENDER_ENGINE_HPP
#define RENDER_ENGINE_HPP
#include <string>
#include <GL/glew.h>
#include <SDL2/SDL.h>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "../Camera.hpp"
#include "../Mesh3d.hpp"
#include "./LightSource.hpp"
#include "../Services/ConstantsService.hpp"

using namespace std;

class RenderEngine
{
    public:
        RenderEngine();

        ~RenderEngine();

        void giveRenderEngineData(Camera* setPlayerCameraTo, vector<Mesh3d>* setMeshesTo);

        string readFile(const char* filePath);

        void setUpSDL2();

        void setUpOpenGL();

        void compileShaders(GLuint &vertexShader, GLuint &fragmentShader);

        void makeShaderProgram(GLuint &shaderProgram, GLuint vertexShader, GLuint fragmentShader);

        void setUpVertexArrayObject();

        void updateWindowSize();

        vector<glm::vec4> compressMeshData();

        vector<glm::mat4> compressMeshMatrices();

        vector<glm::mat3> compressLightSourceMatrices();

        void giveShadersData();

        void OncePerFrameCalculations();

        void renderPeriodic();

        void TestForOpenGLError(int lineNumber);

        // Variables for the width and hight of the window:
        float windowScalar = 1.5; // Just a scalar to change the size of the window
        int windowWidth = 640 * windowScalar; // These variables for the window width/height should reliable, as they should be updated every frame.
        int windowHeight = 480 * windowScalar;
        float aspectRatio = (float)windowWidth / (float)windowHeight;

        SDL_Window* window;
        SDL_GLContext glContext;

        GLuint shaderProgram;

        GLuint meshMatricesSsbo;
        int numberOfFaces;
        GLuint lightSourcesSsbo;
        int numberOfLightSources;
        vector<LightSource> lightSources;

        /// These are given by coreSystem so that RenderEngine knows about the camera and meshes.
        Camera* playerCamera;
        vector<Mesh3d>* meshes;

        Vector3d worldUp = {0, 1, 0};

        // Variables Calculated once per frame:
        Vector3d cameraForward;
        Vector3d cameraRight;
        float cameraRightMagnitude;
        Vector3d cameraUp;
        float verticalFov;
        float TanFovOver2;
        float aspectRatioTimesTanFovOver2;

        int countOfErrors;
};

#endif