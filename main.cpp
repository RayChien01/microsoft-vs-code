#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "audio.h"
#include "ticker.h"
#include "input.h"
#include "render.h"

#include <iostream>

//compile command g++ -std=c++20 *.cpp -o main -lSDL3 -lSDL3_image

bool Init()
{
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    return true;
}

bool Quit()
{
    SDL_Quit();
    return true;
}

int main()
{
    Init();

    SDL_Window* window = SDL_CreateWindow("Microsoft VS. Code", 800, 600, SDL_WINDOW_RESIZABLE);
    //| SDL_WINDOW_FULLSCREEN
    SDL_AudioSpec spec1;
    spec1.format = SDL_AUDIO_F32;
    spec1.channels = 1;
    spec1.freq = 9000;
    SDL_AudioStream *stream1 = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec1, Audio1, NULL);
    //SDL_ResumeAudioStreamDevice(stream1);


    Render render(window);
    render.start_screen();

    Input input(window);

    Ticker ticker(60);

    bool running = true;

    while (running)
    {
        input.press_any_kay(running);
        render.start_screen();
        ticker.delay();
    }
    

    Quit();

    return 0;
}
