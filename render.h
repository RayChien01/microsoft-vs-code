#pragma once

#include <string>
#include <cstring>
#include <vector>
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
        std::string format(int num)
        {
            char buf[16];
            std::snprintf(buf, sizeof(buf), "%03d", num);
            return std::string(buf);
        }

    public:
        Render(SDL_Window* w):window(w)
        {
            renderer = SDL_CreateRenderer(window, nullptr);
            SDL_SetRenderLogicalPresentation(renderer, window_w, window_h, SDL_LOGICAL_PRESENTATION_LETTERBOX);
            start_img = IMG_LoadTexture(renderer, "./assets/start_screen.webp");
        }
        void start_screen()
        {
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
            SDL_RenderTexture(renderer, start_img, nullptr, nullptr);
            SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
            {
                const char* c1 = "Talk is cheap, show me the code.";
                SDL_SetRenderScale(renderer, 3.0f, 3.0f);
                SDL_RenderDebugText(renderer, ((float)window_w / 3.0f - (float)std::strlen(c1) * 8.0f) / 2.0f, (float)window_h * 4.0f / 5.0f / 3.0f, c1);

                const char* c2 = "Press any key to continue...";
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255 * ((SDL_GetTicks() / 1000) % 2));
                SDL_RenderDebugText(renderer, ((float)window_w / 3.0f - (float)std::strlen(c2) * 8.0f) / 2.0f, (float)window_h * 4.0f / 5.0f / 3.0f + 16.0f, c2);
                SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            }
            SDL_RenderPresent(renderer);
            return;
        }
        void ide(const std::vector<std::string>& code, int x, int y, int &line)
        {
            static const int max_line = 25;
            SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
            SDL_RenderClear(renderer);
            SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
            SDL_SetRenderScale(renderer, 2.0f, 2.0f);

            for(int i = 0; i < max_line && line + i < code.size(); i++)
            {
                SDL_RenderDebugText(renderer, 0.0f, (i + 1) * 10.0f, format(line + i).c_str());
                SDL_RenderDebugText(renderer, 28.0f, (i + 1) * 10.0f, code[line + i].c_str());
            }

            float cursor_x = 28.0f + x * 8.0f;
            float cursor_y = (y - line + 1) * 10.0f;

            if(y - line < max_line)
            {
                SDL_FRect block = { cursor_x, cursor_y, 8.0f, 8.0f };
                SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                SDL_RenderFillRect(renderer, &block);
                if(x < code[y].length())
                {
                    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
                    char ch[2] = { code[y][x], '\0' };
                        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
                        SDL_RenderDebugText(renderer, cursor_x, cursor_y, ch);
                }
            }


            SDL_SetRenderScale(renderer, 1.0f, 1.0f);
            SDL_RenderPresent(renderer);
        }
};
