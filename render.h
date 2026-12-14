#pragma once

#include <cstring>
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "ticker.h"

class Render
{
    private:
        SDL_Window* window;
        SDL_Renderer* renderer;
        SDL_Texture* start_img;
        int window_w = 800, window_h = 600;

    public:
        Render(SDL_Window* w):window(w)
        {
            renderer = SDL_CreateRenderer(window, nullptr);
            SDL_SetRenderLogicalPresentation(renderer, window_w, window_h, SDL_LOGICAL_PRESENTATION_LETTERBOX);
            start_img = IMG_LoadTexture(renderer, "./assets/start_screen.png");
        }
        void start_screen()
        {
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
            SDL_RenderTexture(renderer, start_img, nullptr, nullptr);
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            {
                const char* c = "Talk is cheap, show me the code.";
                SDL_SetRenderScale(renderer, 3.0f, 3.0f);
                SDL_RenderDebugText(renderer, (window_w / 3 - std::strlen(c) * 8) / 2, window_h * 3 / 4 / 3, c);
            }
            SDL_RenderPresent(renderer);
            return;
        }
};