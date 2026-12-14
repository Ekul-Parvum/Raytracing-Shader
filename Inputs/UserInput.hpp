#ifndef INPUT_HPP
#define INPUT_HPP

// SDL stuff:
#include <SDL2/SDL.h>

#include "../Services/StructsService.hpp"
#include <unordered_map>
#include <string>
#include <iostream>
#include <vector>

using namespace std;

/// @brief 
///
/// The quit button in the top right that looks like an X:
/// quitPressed
///
/// Mouse Variables:
/// leftMouseButtonPressed, 
/// rightMouseButtonPressed, 
/// leftMouseButtonReleased, 
/// rightMouseButtonReleased
///
/// Arrows:
/// upArrowPressed, 
/// downArrowPressed, 
/// rightArrowPressed, 
/// leftArrowPressed, 
///
/// Letters:
/// e_pressed, 
/// q_pressed, 
/// etc...
class UserInput
{
    public:
        SDL_Event event;
        
        //Camera* inputCam = nullptr;

        unordered_map<string, bool> inputList;

        const Uint8* keyState;


        Point2d mousePos;
        Point2d unAdjustedMousePos;
        Uint32 mouseState;


        UserInput();

        ~UserInput();

        void inputPeriodic();

    private:
        Point2d mouseDownPoint;

        void resetInputs();

        void setInputs();

};

#endif