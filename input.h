#pragma once

#include <iostream>
#include <string>
#include <vector>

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
    void press_any_kay(bool &is_running, bool &quit)
    {
        while(SDL_PollEvent(&event))
        {
            switch(event.type)
            {
                case SDL_EVENT_KEY_DOWN:
                    std::cout << (char)event.key.key << " key down" << '\n';
                    is_running = false;
                    break;
                case SDL_EVENT_QUIT:
                    quit = true;
                    break;
            }
        }
    }
    void type(bool &is_running, bool &quit, std::vector<std::string> &code, int &x, int &y, int &line)
    {
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
                case SDL_EVENT_KEY_DOWN:
                    if('a' <=  event.key.key && event.key.key <= 'z')
                    {
                        if(x > code[y].size()) x = code[y].size();
                        code[y].insert(x, 1, static_cast<char>(event.key.key));
                        x++;
                        std::cout << (char)event.key.key << " key down" << '\n';
                    }
                    break;
                case SDL_EVENT_QUIT:
                    quit = true;
                    break;
            }
        }
        return;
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
