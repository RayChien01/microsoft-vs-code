#pragma once

#include <iostream>
#include <SDL3/SDL.h>


class Input
{
    private:
    SDL_Window* window;
    SDL_Event event;
    const bool* keys;
    SDL_MouseButtonFlags mouse;
    float mouse_x, mouse_y;

    public:
    Input(SDL_Window* w):window(w)
    {
        keys = SDL_GetKeyboardState(nullptr);
    }
    void press_any_kay(bool &is_running)
    {
        while(SDL_PollEvent(&event))
        {
            mouse = SDL_GetMouseState(&mouse_x, &mouse_y);
            switch(event.type)
            {
                case SDL_EVENT_KEY_DOWN:
                    std::cout << (char)event.key.key << " key down" << '\n';
                case SDL_EVENT_QUIT:
                    is_running = false;
                    break;
                case SDL_EVENT_MOUSE_BUTTON_DOWN:
                    std::cout << "mousedown at " << mouse_x << ", " << mouse_y << '\n' ;
                    break;
            }
        }  
    }
    bool update(bool &is_running)
    {
        bool if_event = false;

        mouse = SDL_GetMouseState(&mouse_x, &mouse_y);
        while(SDL_PollEvent(&event))
        {
            if_event = true;
            switch(event.type)
            {
                case SDL_EVENT_QUIT:
                    is_running = false;
                    break;
                case SDL_EVENT_MOUSE_BUTTON_DOWN:
                    std::cout << "mousedown at " << mouse_x << ", " << mouse_y << '\n' ;
                    break;
                case SDL_EVENT_KEY_DOWN:
                    std::cout << (char)event.key.key << " key down" << '\n';
                    break;
            }
        }
        return if_event;
    }
};