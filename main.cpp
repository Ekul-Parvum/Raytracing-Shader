//g++ -Iinclude -o test ./*.cpp ./RenderEngine/*.cpp ./Inputs/*.cpp $(pkg-config --cflags --libs sdl2 SDL2_image glew) -lGL

using namespace std;
#include "./CoreSystem.hpp"

int main()
{
    CoreSystem* coreSystem = new CoreSystem();

    coreSystem->coreSystemLoop();

    return 0;
}