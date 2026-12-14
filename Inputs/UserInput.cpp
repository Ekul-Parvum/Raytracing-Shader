// .hpp file:
#include "./UserInput.hpp"

/// @brief UserInput constructor. "Declares" all of the inputs, keys, mouse buttons, etc.
/// @param setEventTo This is how it gets events(like keys being pressed).
UserInput::UserInput()
{
    event = SDL_Event();

    inputList["quitPressed"] = false;

    // For if the user resizes SDL's window.
    inputList["windowResized"] = false;

    inputList["leftMouseButtonPressed"] = false;
    inputList["rightMouseButtonPressed"] = false;
    inputList["leftMouseButtonReleased"] = false;
    inputList["rightMouseButtonReleased"] = false;

    inputList["upArrowPressed"] = false;
    inputList["downArrowPressed"] = false;
    inputList["rightArrowPressed"] = false;
    inputList["leftArrowPressed"] = false;

    inputList["w_pressed"] = false;
    inputList["a_pressed"] = false;
    inputList["s_pressed"] = false;
    inputList["d_pressed"] = false;

    inputList["e_pressed"] = false;
    inputList["q_pressed"] = false;
}

UserInput::~UserInput()
{
    
}

/// @brief The input periodic method. This updates all of the keys, and mouse inputs.
void UserInput::inputPeriodic()
{
    setInputs();
    int mouseX, mouseY;
    mouseState = SDL_GetMouseState(&mouseX, &mouseY);
    unAdjustedMousePos = {(double)mouseX, (double)mouseY};
    // mousePos = inputCam->unAjustPointForCamera(unAdjustedMousePos);
    //cout << "( " << mousePos.x << ", " << mousePos.y << " )" << endl;

    keyState = SDL_GetKeyboardState(NULL);
}

/// @brief Sets all of the keys to false(not pressed).
void UserInput::resetInputs()
{
    // Looping through input list and setting everything in it to false.
    for (auto& input : inputList)
    {
        input.second = false;
    }
}

/// @brief Sets all of the keys to true(pressed) if they were pressed. Only when pressed, not when down.
void UserInput::setInputs()
{

    resetInputs();
    while(SDL_PollEvent(&event))
    {
        if (event.type == SDL_QUIT)
        {
            inputList["quitPressed"] = true;
        }

        // Mouse button pressed inputs:
        if (event.type == SDL_MOUSEBUTTONDOWN)
        {
            if (event.button.button == SDL_BUTTON_LEFT)
            {
                inputList["leftMouseButtonPressed"] = true;
                mouseDownPoint = mousePos;
            } else if (event.button.button == SDL_BUTTON_RIGHT)
            {
                inputList["rightMouseButtonPressed"] = true;
            }

            // Mouse button released:
        } else if(event.type == SDL_MOUSEBUTTONUP)
        {
            if (event.button.button == SDL_BUTTON_LEFT)
            {
                inputList["leftMouseButtonReleased"] = true;
            } else if (event.button.button == SDL_BUTTON_RIGHT)
            {
                inputList["rightMouseButtonReleased"] = true;
            }
        // Key pressed inputs:
        } else if (event.type == SDL_KEYDOWN)
        {
            // ArrowKey Inputs:
            if (event.key.keysym.sym == SDLK_UP && event.key.repeat == 0)
            {
                inputList["upArrowPressed"] = true;

            } else if (event.key.keysym.sym == SDLK_DOWN && event.key.repeat == 0)
            {
                inputList["downArrowPressed"] = true;

            } else if (event.key.keysym.sym == SDLK_RIGHT && event.key.repeat == 0)
            {
                inputList["rightArrowPressed"] = true;

            } else if (event.key.keysym.sym == SDLK_LEFT && event.key.repeat == 0)
            {
                inputList["leftArrowPressed"] = true;

                // Letter Inputs:
                // starting with WASD Inputs:
            } else if (event.key.keysym.sym == SDLK_w && event.key.repeat == 0)
            {
                inputList["w_pressed"] = true;

            } else if (event.key.keysym.sym == SDLK_a && event.key.repeat == 0)
            {
                inputList["a_pressed"] = true;

            } else if (event.key.keysym.sym == SDLK_s && event.key.repeat == 0)
            {
                inputList["s_pressed"] = true;

            } else if (event.key.keysym.sym == SDLK_d && event.key.repeat == 0)
            {
                inputList["d_pressed"] = true;

                // Other, non-WASD Letter Inputs:
            } else if (event.key.keysym.sym == SDLK_e && event.key.repeat == 0)
            {
                inputList["e_pressed"] = true;

            } else if (event.key.keysym.sym == SDLK_q && event.key.repeat == 0)
            {
                inputList["q_pressed"] = true;

            }

        } else if (event.type == SDL_WINDOWEVENT && event.window.event == SDL_WINDOWEVENT_RESIZED)
        {
            // If the window is resized by the user:
            inputList["windowResized"] = true;
        }
    }
}










