#include "./RenderEngine.hpp"

RenderEngine::RenderEngine()
{
    setUpSDL2();

    setUpOpenGL();
    TestForOpenGLError(__LINE__);

    GLuint fragmentShader;
    GLuint vertexShader;
    compileShaders(vertexShader, fragmentShader);
    TestForOpenGLError(__LINE__);
    
    makeShaderProgram(shaderProgram, vertexShader, fragmentShader);
    cout << "ShaderProgram ID: " << shaderProgram << endl;
    TestForOpenGLError(__LINE__);

    // I don't think we need these anymore:
    glDeleteShader(vertexShader);
    TestForOpenGLError(__LINE__);
    glDeleteShader(fragmentShader);
    TestForOpenGLError(__LINE__);

    setUpVertexArrayObject();
    TestForOpenGLError(__LINE__);
    
    // Now it is time to bind the Framebuffer. In this case it is just the SDL window, which is the default, so we are going to put 0.
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

RenderEngine::~RenderEngine()
{

}

void RenderEngine::giveRenderEngineData(Camera* setPlayerCameraTo, vector<Mesh3d>* setMeshesTo)
{
    playerCamera = setPlayerCameraTo;
    meshes = setMeshesTo;
}

// --- --- ---[ Variables ]--- --- ---

// OpenGL error buffer size. This is how many characters OpenGL Errors will be given to write, The errors will be at most 511 characters + 1 null terminator.
int GLErrorBufferSize = 512;

// Method that returns the contents of the given file path as a string
// The filePath should be relative to the exacutible file, NOT this .cpp file.
string RenderEngine::readFile(const char* filePath)
{
    ifstream file(filePath);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filePath << endl;
    } else {
        std::cout << "File opened successfully: " << filePath << endl;
    }

    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

void RenderEngine::setUpSDL2()
{
    SDL_Init(SDL_INIT_EVERYTHING);

    // Creading SDL window
    window = SDL_CreateWindow("Window Of Windowing", 
                              SDL_WINDOWPOS_CENTERED, 
                              SDL_WINDOWPOS_CENTERED, 
                              windowWidth, 
                              windowHeight, 
                              SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    
    // Creating the OpenGL Context that will go onto the SDL Window
    glContext = SDL_GL_CreateContext(window);

    if (!window)
    {
        cout << "The SDL2 window is null. Error recoreded at line " << __LINE__ << endl;
    }

    if (!glContext)
    {
        cout << "The SDL2 glContext is null. Error recoreded at line " << __LINE__ << endl;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

}

void RenderEngine::setUpOpenGL()
{
    // Suposedly enables some modern features in OpenGL, but idk
    glewExperimental = GL_TRUE;

    // Enabling glew, but realy for OpenGL
    if (glewInit() != GLEW_OK)
    {
        cout << "Glew failed to initialize in main.cpp at line " << __LINE__ << endl;
    }

    glEnable(GL_DEPTH_TEST);

    glGenBuffers(1, &meshMatricesSsbo);
    glGenBuffers(1, &lightSourcesSsbo);
}

void RenderEngine::compileShaders(GLuint &vertexShader, GLuint &fragmentShader)
{
    TestForOpenGLError(__LINE__);
    // Compiling the vertex shader:
    vertexShader = glCreateShader(GL_VERTEX_SHADER);
    string vertexCode = readFile("./RenderEngine/start.vert");
    const char* vertexSource = vertexCode.c_str();
    glShaderSource(vertexShader, 1, &vertexSource, nullptr);
    glCompileShader(vertexShader);

    TestForOpenGLError(__LINE__);
    // Check if the vertexShader compiled, and print the error messages if it did not:
    GLint vertexSuccess;
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &vertexSuccess);
    if (!vertexSuccess) {
        char infoLog[GLErrorBufferSize];
        glGetShaderInfoLog(vertexShader, GLErrorBufferSize, nullptr, infoLog);
        cout << "Failed at Line " << __LINE__ << ", in RenderEngine.cpp" << endl;
        printf("Shader compilation failed: %s\n", infoLog);
    }

    TestForOpenGLError(__LINE__);
    // Compiling the fragmentShader:
    fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    string fragCode = readFile("./RenderEngine/start.frag");
    const char* fragSource = fragCode.c_str();
    glShaderSource(fragmentShader, 1, &fragSource, nullptr);
    glCompileShader(fragmentShader);

    TestForOpenGLError(__LINE__);
    // Check if the fragmentShader compiled, and print the error messages if it did not:
    GLint FragmentSuccess;
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &FragmentSuccess);
    if (!FragmentSuccess) {
        char infoLog[GLErrorBufferSize];
        glGetShaderInfoLog(fragmentShader, GLErrorBufferSize, nullptr, infoLog);
        cout << "Failed at Line " << __LINE__ << ", in RenderEngine.cpp" << endl;
        printf("Shader compilation failed: %s\n", infoLog);
    }
    TestForOpenGLError(__LINE__);

    cout << "vertexShader ID: " << vertexShader << endl;
    cout << "fragmentShader ID: " << fragmentShader << endl;

    // for (size_t i = 0; i < vertexCode.size(); ++i)
    //     cout << "[ " << int(vertexCode[i]) << ", " << vertexCode[i] << " ] ";

    // for (size_t i = 0; i < vertexCode.size(); ++i)
    //     cout << vertexCode[i];

}

void RenderEngine::makeShaderProgram(GLuint &shaderProgram, GLuint vertexShader, GLuint fragmentShader)
{
    cout << "ShaderProgram ID: " << shaderProgram << endl;
    // Now Linking the shaders into a program:
    TestForOpenGLError(__LINE__);
    shaderProgram = glCreateProgram();
    cout << "ShaderProgram ID: " << shaderProgram << endl;
    TestForOpenGLError(__LINE__);
    glAttachShader(shaderProgram, vertexShader);
    TestForOpenGLError(__LINE__);
    glAttachShader(shaderProgram, fragmentShader);
    TestForOpenGLError(__LINE__);
    glLinkProgram(shaderProgram);
    TestForOpenGLError(__LINE__);

    // Check the program's status:
    GLint programSuccess;
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &programSuccess);
    TestForOpenGLError(__LINE__);
    if (!programSuccess)
    {
        char infoLog[GLErrorBufferSize];
        glGetProgramInfoLog(shaderProgram, GLErrorBufferSize, nullptr, infoLog);
        cout << "Failed at Line " << __LINE__ << ", in main.cpp" << endl;
        printf("Program linking failed: %s\n", infoLog);
    }

    cout << "ShaderProgram ID: " << shaderProgram << endl;
    TestForOpenGLError(__LINE__);
}

void RenderEngine::setUpVertexArrayObject()
{
    // Creating and Binding the Vertex Array Object:
    unsigned int vao;
    TestForOpenGLError(__LINE__);
    glGenVertexArrays(1, &vao);
    TestForOpenGLError(__LINE__);
    glBindVertexArray(vao);
    TestForOpenGLError(__LINE__);

    // Attribute
    // The verticies of the rectangle we are going to draw:
    float scalar = 1;
    float vertices[] = {
        // x, y, z
        -scalar, -scalar, 0.0f, // bottom left
         scalar, -scalar, 0.0f, // bottom right
         scalar,  scalar, 0.0f, // top right
        -scalar,  scalar, 0.0f  // top left
    };
    TestForOpenGLError(__LINE__);

    // We need to break it up into triangles. These are the indexes of the verticies previously made to create two triangles that together make the rectangle.
    unsigned int indices[] = {
        0, 1, 2,  // first triangle (bottom left → bottom right → top right)
        2, 3, 0   // second triangle (top right → top left → bottom left)
    };
    TestForOpenGLError(__LINE__);

    // Making the vbo and ebo 
    unsigned int vbo, ebo;
    TestForOpenGLError(__LINE__);
    glGenBuffers(1, &vbo);
    TestForOpenGLError(__LINE__);
    glGenBuffers(1, &ebo);

    TestForOpenGLError(__LINE__);
    
    // Giving the vbo the verticies array we previously made
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    TestForOpenGLError(__LINE__);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    TestForOpenGLError(__LINE__);
    
    // Giving the ebo the indices array we previously made
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
    TestForOpenGLError(__LINE__);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    TestForOpenGLError(__LINE__);
    
    // Now we make the Vertex Attribute Pointer.
    // This just tells OpenGL how the voa, which in this case consits of the vbo and ebo we just made, should be read.
    // I am not sure what all of the parameters in this do, but here are my best guesses for the important ones:
    // 0                 - location = 0
    // 3                 - this is the size of each "Section" of data. In this case, I beleive it is the vertices, and their are 3 numbers making up each point. It just means vec3
    // GL_FLOAT          - the data type, in this case numbers are floats
    // GL_FALSE          - a boolean representing if we want them normalized. I am not sure what the normalization would do exactly.
    // 3 * sizeof(float) - This is the size of each "Section," in this case the size of a point which is 3 floats.
    // If I don't mention it, then I have no clue what it is. Here is the data type and name of each parameter though:
    // GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void *pointer
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    TestForOpenGLError(__LINE__);
    glEnableVertexAttribArray(0); // 0  -  location = 0
    TestForOpenGLError(__LINE__);
}

void RenderEngine::updateWindowSize()
{
    SDL_GetWindowSize(window, &windowWidth, &windowHeight);
    glViewport(0, 0, windowWidth, windowHeight);

}

vector<glm::vec4> RenderEngine::compressMeshData()
{
    //cout << "vertex at Line " << __LINE__  << " is: " << (*meshes)[0].faces[0].vertex1->x;
    vector<glm::vec4> meshData;
    
    numberOfFaces = 0;
    int numberOfMeshes = 0;
    for (int meshIndex = 0; meshIndex < meshes->size(); meshIndex++)
    {
        numberOfMeshes++;
        for (int faceIndex = 0; faceIndex < (*meshes)[meshIndex].faces.size(); faceIndex++)
        {
            int v1 = (*meshes)[meshIndex].faces[faceIndex].vertex1;
            int v2 = (*meshes)[meshIndex].faces[faceIndex].vertex2;
            int v3 = (*meshes)[meshIndex].faces[faceIndex].vertex3;

            meshData.push_back({
                (*meshes)[meshIndex].vertices[v1].x,
                (*meshes)[meshIndex].vertices[v1].y,
                (*meshes)[meshIndex].vertices[v1].z,
                0.0
                });
            meshData.push_back({
                (*meshes)[meshIndex].vertices[v2].x,
                (*meshes)[meshIndex].vertices[v2].y,
                (*meshes)[meshIndex].vertices[v2].z,
                0.0
                });
            meshData.push_back({
                (*meshes)[meshIndex].vertices[v3].x,
                (*meshes)[meshIndex].vertices[v3].y,
                (*meshes)[meshIndex].vertices[v3].z,
                0.0
                });


            // cout << (*meshes)[meshIndex].faces[faceIndex].vertex1->x << endl
            //      << "faceIndex: " << faceIndex << " meshIndex: " << meshIndex << endl;
            
            numberOfFaces++;
        }
    }
    cout << "Meshes Size:    " << meshes->size() << endl
         << "MeshData Size:  " << meshData.size() << endl
         << "NumberOfFaces:  " << numberOfFaces << endl
         << "NumberOfMeshes: " << numberOfMeshes << endl;
    
    // cout << "-- -- -- -- -- -- --" << endl
    //         << "Mesh Data: " << endl;
    // for (int i = 0; i < meshData.size(); i++)
    // {
    //     cout << meshData[i].x << ", "
    //          << meshData[i].y << ", "
    //          << meshData[i].z << ", "
    //          << meshData[i].w << endl;
    // }
    // cout << "-- -- -- -- -- -- --" << endl;



    return meshData;
}

vector<glm::mat4> RenderEngine::compressMeshMatrices()
{
    vector<glm::mat4> meshMatrices;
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

    numberOfFaces = 0;
    int numberOfMeshes = 0;
    for (int meshIndex = 0; meshIndex < meshes->size(); meshIndex++)
    {
        numberOfMeshes++;
        for (int faceIndex = 0; faceIndex < (*meshes)[meshIndex].faces.size(); faceIndex++)
        {
            if ((*meshes)[meshIndex].faces[faceIndex].faceType == FaceType::triangle)
            {
                int v1 = (*meshes)[meshIndex].faces[faceIndex].vertex1;
                int v2 = (*meshes)[meshIndex].faces[faceIndex].vertex2;
                int v3 = (*meshes)[meshIndex].faces[faceIndex].vertex3;

                meshMatrices.push_back(glm::mat4(
                    // column 0:
                    (float) (*meshes)[meshIndex].vertices[v1].x,
                    (float) (*meshes)[meshIndex].vertices[v1].y,
                    (float) (*meshes)[meshIndex].vertices[v1].z,
                    0.0f, // FaceType = Triangle

                    // column 1:
                    (float) (*meshes)[meshIndex].vertices[v2].x,
                    (float) (*meshes)[meshIndex].vertices[v2].y,
                    (float) (*meshes)[meshIndex].vertices[v2].z,
                    0.0f,

                    // column 2:
                    (float) (*meshes)[meshIndex].vertices[v3].x,
                    (float) (*meshes)[meshIndex].vertices[v3].y,
                    (float) (*meshes)[meshIndex].vertices[v3].z,
                    0.0f,

                    // column 3:
                    (float)((*meshes)[meshIndex].faces[faceIndex].color.red)     / 255.0f,
                    (float)((*meshes)[meshIndex].faces[faceIndex].color.green)   / 255.0f,
                    (float)((*meshes)[meshIndex].faces[faceIndex].color.blue)    / 255.0f,
                    (float)((*meshes)[meshIndex].faces[faceIndex].color.alpha)   / 255.0f
                ));
            } else if ((*meshes)[meshIndex].faces[faceIndex].faceType == FaceType::circle)
            {
                meshMatrices.push_back(glm::mat4(
                    // column 0:
                    (float) (*meshes)[meshIndex].faces[faceIndex].centerPoint.x,
                    (float) (*meshes)[meshIndex].faces[faceIndex].centerPoint.y,
                    (float) (*meshes)[meshIndex].faces[faceIndex].centerPoint.z,
                    1.0, // FaceType = Circle

                    // column 1:
                    (float) (*meshes)[meshIndex].faces[faceIndex].radius,
                    0.0,
                    0.0,
                    0.0,

                    // column 2:
                    0.0,
                    0.0,
                    0.0,
                    0.0,
                    
                    // column 3:
                    (float)((*meshes)[meshIndex].faces[faceIndex].color.red)     / 255.0f,
                    (float)((*meshes)[meshIndex].faces[faceIndex].color.green)   / 255.0f,
                    (float)((*meshes)[meshIndex].faces[faceIndex].color.blue)    / 255.0f,
                    (float)((*meshes)[meshIndex].faces[faceIndex].color.alpha)   / 255.0f
                ));
            }

            numberOfFaces++;
        }
    }

    cout << "Meshes Size:    " << meshes->size() << endl
         << "MeshData Size:  " << meshMatrices.size() << endl
         << "NumberOfFaces:  " << numberOfFaces << endl
         << "NumberOfMeshes: " << numberOfMeshes << endl;

    // for (int i = 0; i < meshMatrices.size(); i++)
    // {
    //     cout << "Mesh [" << i << "]: " << endl
    //          << meshMatrices[i][0][0] << ", " << meshMatrices[i][1][0] << ", " << meshMatrices[i][2][0] << ", " << meshMatrices[i][3][0] << ", " << endl
    //          << meshMatrices[i][0][1] << ", " << meshMatrices[i][1][1] << ", " << meshMatrices[i][2][1] << ", " << meshMatrices[i][3][1] << ", " << endl
    //          << meshMatrices[i][0][2] << ", " << meshMatrices[i][1][2] << ", " << meshMatrices[i][2][2] << ", " << meshMatrices[i][3][2] << ", " << endl
    //          << meshMatrices[i][0][3] << ", " << meshMatrices[i][1][3] << ", " << meshMatrices[i][2][3] << ", " << meshMatrices[i][3][3] << ", " << endl;
    // }

    return meshMatrices;
}

vector<glm::mat3> RenderEngine::compressLightSourceMatrices()
{
    vector<glm::mat3> lightSourcesMatrices;
    /*  0           1           2
    0   position.x  0.0         0.0
    1   position.y  0.0         0.0
    2   position.z  0.0         strength
    */

    numberOfLightSources = 0;
    for (int lightIndex = 0; lightIndex < lightSources.size(); lightIndex++)
    {
        lightSourcesMatrices.push_back(glm::mat3(
            // Column 0:
            lightSources[lightIndex].position.x,
            lightSources[lightIndex].position.y,
            lightSources[lightIndex].position.z,

            // Column 1:
            lightSources[lightIndex].strength,
            lightSources[lightIndex].strength,
            lightSources[lightIndex].strength,

            // Column 2:
            lightSources[lightIndex].strength,
            lightSources[lightIndex].strength,
            lightSources[lightIndex].strength
        ));

        cout << "lightSource: " << endl
             << lightSources[lightIndex].position.x << ", "
             << lightSources[lightIndex].position.y << ", "
             << lightSources[lightIndex].position.z << ", "
             << endl
             << "Strength: " << lightSources[lightIndex].strength
             << endl;

        numberOfLightSources++;
    }

    return lightSourcesMatrices;
}

void RenderEngine::giveShadersData()
{
    // Camera Position:
    GLint cameraPosLocation = glGetUniformLocation(shaderProgram, "cameraPos");
    glUniform3f(cameraPosLocation, 
               (float)playerCamera->camPos.x, 
               (float)playerCamera->camPos.y, 
               (float)playerCamera->camPos.z);

    // Camera Direction:
    GLint cameraDirectionLocation = glGetUniformLocation(shaderProgram, "cameraDirection");
    glUniform3f(cameraDirectionLocation, 
               (float)playerCamera->camDirectionVector.x, 
               (float)playerCamera->camDirectionVector.y, 
               (float)playerCamera->camDirectionVector.z);
    
    OncePerFrameCalculations();

    // Camera Forward
    GLint cameraForwardLocation = glGetUniformLocation(shaderProgram, "cameraForward");
    glUniform3f(cameraForwardLocation, 
               (float)cameraForward.x, 
               (float)cameraForward.y, 
               (float)cameraForward.z);

    // Camera Right
    GLint cameraRightLocation = glGetUniformLocation(shaderProgram, "cameraRight");
    glUniform3f(cameraRightLocation, 
               (float)cameraRight.x, 
               (float)cameraRight.y, 
               (float)cameraRight.z);

    // Camera Right Magnitude
    GLint cameraRightMagnitudeLocation = glGetUniformLocation(shaderProgram, "cameraRightMagnitude");
    glUniform1f(cameraRightMagnitudeLocation,
                cameraRightMagnitude);

    // Camera Up
    GLint cameraUpLocation = glGetUniformLocation(shaderProgram, "cameraUp");
    glUniform3f(cameraUpLocation, 
               (float)cameraUp.x, 
               (float)cameraUp.y, 
               (float)cameraUp.z);
    
    // TanFovOver2
    GLint TanFovOver2Location = glGetUniformLocation(shaderProgram, "TanFovOver2");
    glUniform1f(TanFovOver2Location,
                TanFovOver2);

    // FOV
    GLint fovLocation = glGetUniformLocation(shaderProgram, "fov");
    glUniform1f(fovLocation,
                (float)verticalFov);

    // Window Width
    GLint windowWidthLocation = glGetUniformLocation(shaderProgram, "windowWidth");
    glUniform1i(windowWidthLocation,
                windowWidth);

    // Window Height
    GLint windowHeightLocation = glGetUniformLocation(shaderProgram, "windowHeight");
    glUniform1i(windowHeightLocation,
                windowHeight);
    
    // Aspect Ratio
    GLint aspectRatioLocation = glGetUniformLocation(shaderProgram, "aspectRatio");
    glUniform1f(aspectRatioLocation,
                aspectRatio);

    // Aspect Ratio * Tan Over 2
    GLint aspectRatioTimesTanFovOver2Location = glGetUniformLocation(shaderProgram, "aspectRatioTimesTanFovOver2");
    glUniform1f(aspectRatioTimesTanFovOver2Location,
                aspectRatioTimesTanFovOver2);

    // Mesh Matrices:
    vector<glm::mat4> meshMatrices = compressMeshMatrices();
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, meshMatricesSsbo);
    glBufferData(
        GL_SHADER_STORAGE_BUFFER,
        meshMatrices.size() * sizeof(glm::mat4),
        meshMatrices.data(),
        GL_DYNAMIC_DRAW
    );
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 2, meshMatricesSsbo);

    // Number of Faces
    GLint numberOfFacesLocation = glGetUniformLocation(shaderProgram, "numberOfFaces");
    glUniform1i(numberOfFacesLocation,
                numberOfFaces);

    // Light Matrices:
    vector<glm::mat3> lightMatrices = compressLightSourceMatrices();
    glBindBuffer(GL_SHADER_STORAGE_BUFFER, lightSourcesSsbo);
    glBufferData(
        GL_SHADER_STORAGE_BUFFER,
        lightMatrices.size() * sizeof(glm::mat3),
        lightMatrices.data(),
        GL_DYNAMIC_DRAW
    );
    glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 3, lightSourcesSsbo);

    // Number of Light Sources:
    GLint numberOfLightSourcesLocation = glGetUniformLocation(shaderProgram, "numberOfLightSources");
    glUniform1i(numberOfLightSourcesLocation,
                numberOfLightSources);


    cout << "--- --- --- --- --- --- --- --- --- --- ---"                   << endl
         << "    --[  Shader Input Data  ]--"                                       << endl
         << "Meshes Size:           " << meshes->size()                             << endl
         << "MeshMatrices Size:     " << meshMatrices.size()                        << endl
         << "NumberOfFaces:         " << numberOfFaces                              << endl
         << "Light Sources Size:    " << lightSources.size()                        << endl
         << "lightMatrices Size:    " << lightMatrices.size()                       << endl
         << "NumberOfLights:        " << numberOfLightSources                       << endl
         << "CameraPosition:        (" 
                                      << playerCamera->camPos.x << ", "
                                      << playerCamera->camPos.y << ", "
                                      << playerCamera->camPos.z << ")"              << endl
         << "CameraDirectionVector: (" 
                                      << playerCamera->camDirectionVector.x << ", "
                                      << playerCamera->camDirectionVector.y << ", "
                                      << playerCamera->camDirectionVector.z << ")"  << endl
         << "CameraForward:         (" 
                                      << cameraForward.x << ", "
                                      << cameraForward.y << ", "
                                      << cameraForward.z << ")"                     << endl
         << "CameraRight:           (" 
                                      << cameraRight.x << ", "
                                      << cameraRight.y << ", "
                                      << cameraRight.z << ")"                       << endl
         << "CameraRightMagnitude:  " << cameraRightMagnitude                       << endl
         << "CameraUp:              (" 
                                      << cameraUp.x << ", "
                                      << cameraUp.y << ", "
                                      << cameraUp.z << ")"                          << endl
         << "TanFovOver2:           " << TanFovOver2                                << endl
         << "verticalFov:           " << verticalFov                                << endl
         << "WindowWidth:           " << windowWidth                                << endl
         << "WindowHeight:          " << windowHeight                               << endl
         << "AspectRatio:           " << aspectRatio                                << endl
         << "--- --- --- --- --- --- --- --- --- --- ---"                   << endl;
    cout << "Camera Yaw: " << playerCamera->yaw << ", Pitch: " << playerCamera->pitch << endl;
}

void RenderEngine::OncePerFrameCalculations()
{
    cameraForward = playerCamera->camDirectionVector.NormalizeVector();
    cameraRight = cameraForward.Cross(worldUp);
    cameraRightMagnitude = cameraRight.GetMagnitude();

    /* 
    The closer two vectors are to being parallel, the smaller the 
    magnitude of the cross product of them is. If the vector made 
    by the cross product of cameraForward, and worldUp has a magnitude
    of 0, or close to it, then they are parallel. When that is the case,
    we will just clamp cameraRight to the x axis */
    if (cameraRightMagnitude < EPSILON)
    {
        cameraRight.x = 1;
        cameraRight.y = 0;
        cameraRight.z = 0;
    } else 
    {
        cameraRight.NormalizeVector();
    }
    cameraRightMagnitude = cameraRight.GetMagnitude();

    cameraUp = cameraRight.Cross(cameraForward).NormalizeVector();

    cout << "Dot Products: " << endl
         << cameraForward.Dot(cameraRight) << endl
         << cameraRight.Dot(cameraUp) << endl
         << cameraForward.Dot(cameraUp) << endl;


    aspectRatio = (float)windowWidth/(float)windowHeight;
    cout << "aspectRatio: " << aspectRatio << endl;
    double fovRadians = (playerCamera->FOV * M_PI) / 180;
    verticalFov = ((2.0 * atan((tan(fovRadians / 2.0))/aspectRatio)) * 180.0) / M_PI;
    double verticalFovRadians = (verticalFov * M_PI) / 180;
    // verticalFov = 90.0;
    TanFovOver2 = tan(verticalFovRadians / 2);
    cout << "FOV: " << verticalFov << "TanFovOver2: " << TanFovOver2 << endl;
    aspectRatioTimesTanFovOver2 = aspectRatio * TanFovOver2;

    cout << "- - - Magnitudes: - - -" << endl
         << "Right:         " << cameraRight.GetMagnitude() << endl
         << "Forward:       " << cameraForward.GetMagnitude() << endl
         << "Up:            " << cameraUp.GetMagnitude() << endl;
}

void RenderEngine::renderPeriodic()
{
    updateWindowSize();
    TestForOpenGLError(__LINE__);

    // And now we clear the screen:
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // black
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    TestForOpenGLError(__LINE__);

    // Now we select what shaders we want to use:
    glUseProgram(shaderProgram);
    TestForOpenGLError(__LINE__);

    giveShadersData();
    
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

    
    TestForOpenGLError(__LINE__);
    SDL_GL_SwapWindow(window);
    TestForOpenGLError(__LINE__);

    
}

void RenderEngine::TestForOpenGLError(int lineNumber)
{
    GLenum err;
    while ((err = glGetError()) != GL_NO_ERROR) {
        // Print out the error:
        cout << "|---| |---| |---| |---| |---| |---| |---| |---| |---|" << endl
             << ++countOfErrors << "] - OpenGL Error: " 
             << err << " (" << std::hex << err << std::dec << ") at line " << lineNumber << endl;
        
        // Print out what type of error it is:
        switch (err)
        {
            case GL_NO_ERROR:
                std::cout << "GL_NO_ERROR (0x"                      << std::hex << err << ")" << std::dec << std::endl;
                cout << "No Error Found. This should never be printed, since there must be an error for the while loop to activate" << endl;
                break;          
            case GL_INVALID_ENUM:
                std::cout << "GL_INVALID_ENUM (0x"                  << std::hex << err << ")" << std::dec << std::endl;
                break;          
            case GL_INVALID_VALUE:
                std::cout << "GL_INVALID_VALUE (0x"                 << std::hex << err << ")" << std::dec << std::endl;
                cout << "An OpenGL method was given an invalid value. Just a value that does not fit the format it wants" << endl;
                break;          
            case GL_INVALID_OPERATION:          
                std::cout << "GL_INVALID_OPERATION (0x"             << std::hex << err << ")" << std::dec << std::endl;
                break;          
            case GL_STACK_OVERFLOW:         
                std::cout << "GL_STACK_OVERFLOW (0x"                << std::hex << err << ")" << std::dec << std::endl;
                break;          
            case GL_STACK_UNDERFLOW:            
                std::cout << "GL_STACK_UNDERFLOW (0x"               << std::hex << err << ")" << std::dec << std::endl;
                break;
            case GL_OUT_OF_MEMORY:
                std::cout << "GL_OUT_OF_MEMORY (0x"                 << std::hex << err << ")" << std::dec << std::endl;
                break;
            case GL_INVALID_FRAMEBUFFER_OPERATION:
                std::cout << "GL_INVALID_FRAMEBUFFER_OPERATION (0x" << std::hex << err << ")" << std::dec << std::endl;
                break;
            default:
                std::cout << "Unknown OpenGL error: " << err << std::endl;
        }

        cout << "|---| |---| |---| |---| |---| |---| |---| |---| |---|" << endl;
    }
}