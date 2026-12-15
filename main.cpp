#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>

#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>
#include "audio.h"
#include "ticker.h"
#include "input.h"
#include "timer.h"
#include "render.h"

//compile command g++ -std=c++20 *.cpp -o main -lSDL3 -lSDL3_image

bool Init()
{
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO);
    return true;
}

bool Quit(int exit_code = 0)
{
    SDL_Quit();
    std::exit(0);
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
    FPS_Detector fps_detector;
    int fps;

    bool running = true;
    bool quit = false;

    while (running)
    {
        input.press_any_kay(running, quit);
        render.start_screen();

        ticker.delay();
        if(fps_detector.get_fps(fps)) std::cout << "fps = " << fps << '\n';
        if(quit) Quit();
    }

    running = true;
    std::vector<std::string> code(15, "");
    int line = 0, max_line = 0;
    int x = 0; int y = 0;
    while (running) {
        input.type(running, quit, code, x, y, line);
        render.ide(code, x, y, line);
        ticker.delay();
        if(fps_detector.get_fps(fps)) std::cout << "fps = " << fps << '\n';
        if(quit) Quit();
    }


    Quit();

    return 0;
}
