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
    void press_any_key(bool &is_running, bool &quit)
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
    void await_abort(bool& is_running, bool& quit, bool& abort)
    {
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
                case SDL_EVENT_KEY_DOWN:
                    if ((event.key.mod & SDL_KMOD_CTRL) &&
                        event.key.key == SDLK_C)
                    {
                        is_running = false;
                        abort = true;
                    }
                    break;

                case SDL_EVENT_QUIT:
                    quit = true;
                    break;
            }
        }
    }
    void type(bool &is_running, bool &quit, std::vector<std::string> &code, int &x, int &y, int &line)
    {
        static const int max_line = 25;
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
                case SDL_EVENT_KEY_DOWN:
                    if (event.key.mod & SDL_KMOD_CTRL)
                    {
                        if(event.key.key == 'x') is_running = false;
                    }
                    else
                    {
                        if('0' <= event.key.key && event.key.key <= '9' || ('a' <=  event.key.key && event.key.key <= 'z') || event.key.key == ';' || event.key.key == SDLK_SPACE)
                        {
                            char c = static_cast<char>(event.key.key);
                            bool shift = event.key.mod & SDL_KMOD_SHIFT;
                            bool caps = event.key.mod & SDL_KMOD_CAPS;
                            if('a' <= c && c <= 'z' && shift != caps) c = c - 'a' + 'A';

                            code[y].insert(x, 1, c);
                            x++;
                            std::cout << c << " key down" << '\n';
                        }
                        else if(event.key.key == SDLK_RETURN)
                        {
                                code.insert(code.begin() + y + 1, code[y].substr(x));
                                code[y].erase(x);
                                y++;
                                x = 0;
                        }
                        else if(event.key.key == SDLK_BACKSPACE)
                        {
                            if(x == 0)
                            {
                                if(y != 0)
                                {
                                    x = code[y - 1].length();
                                    code[y - 1] += code[y];
                                    code.erase(code.begin() + y);
                                    y--;
                                }
                            }
                            else
                            {
                                code[y].erase(x - 1, 1);
                                x--;
                            }
                        }
                        else if(event.key.key == SDLK_DELETE)
                        {
                            if(x != code[y].length())
                            {
                                code[y].erase(x, 1);
                            }
                            else if(x == code[y].length() && y != code.size() - 1)
                            {
                                code[y] += code[y + 1];
                                code.erase(code.begin() + y + 1);
                            }
                        }
                        else if(event.key.key == SDLK_RIGHT)
                        {
                            x++;
                            if(x > code[y].length()) x = code[y].length();
                        }
                        else if(event.key.key == SDLK_LEFT)
                        {
                            x--;
                            if(x < 0) x = 0;
                        }
                        else if(event.key.key == SDLK_UP)
                        {
                            y--;
                            if(y < 0) y = 0;
                            if(x > code[y].length()) x = code[y].length();
                        }
                        else if(event.key.key == SDLK_DOWN)
                        {
                            y++;
                            if(y > code.size() - 1) y = code.size() - 1;
                            if(x > code[y].length()) x = code[y].length();
                        }
                    }
                    if(y < line) line = y;
                    if(y >= line + max_line){line = y - max_line + 1;}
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
