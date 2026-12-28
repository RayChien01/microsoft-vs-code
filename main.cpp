#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>

#include <SDL3/SDL.h>
//#include <SDL3_image/SDL_image.h>
#include <cstdlib>
#include <ctime>
#include "audio.h"
#include "ticker.h"
#include "input.h"
#include "timer.h"
#include "render.h"
#include "enemy.h"
#include "tower.h"
#include "bullet.h"
#include "fight.h"
#include "compiler.h"
//compile command g++ -std=c++20 *.cpp -o main -lSDL3
//or g++ -std=c++20 *.cpp -o main.exe -I SDL3-devel-3.4.20-mingw/SDL3-3.4.20/x86_64-w64-mingw32/include -L SDL3-devel-3.4.20-mingw/SDL3-3.4.20/x86_64-w64-mingw32/lib -lSDL3
//-lSDL3_image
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
    AudioPlaybackState audio1Playback;
    SDL_AudioStream *stream1 = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec1, Audio1, &audio1Playback);
    restartAudio(stream1, audio1Playback);
    SDL_AudioSpec spec2;
    spec2.format = SDL_AUDIO_F32;
    spec2.channels = 1;
    spec2.freq = 9000;
    AudioPlaybackState audio2Playback;
    SDL_AudioStream *stream2 = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec1, Audio2, &audio2Playback);
    restartAudio(stream2, audio2Playback);


    Render render(window);
    Input input(window);

    Ticker ticker(60);
    FPS_Detector fps_detector;
    int fps;
    bool abort = false;
    bool running = true;
    bool quit = false;
    bool success = false;
    bool dummy;

    while (running)
    {
        input.press_any_key(running, quit);
        render.start_screen();

        ticker.delay();
        if(fps_detector.get_fps(fps)) std::cout << "fps = " << fps << '\n';
        if(quit) Quit();
    }

    stopAudio(stream1);
    stopAudio(stream2);

    const Uint64 game_start = SDL_GetTicks();
    int wa_count = 0, re_count = 0, ce_count = 0;

    for(int level = 0; level < 10; level++)
    {

        running = true;
        Uint64 time = SDL_GetTicks();
        while (running && SDL_GetTicks() - time < 1500)
        {
            input.press_any_key(dummy, quit);
            render.level_start(level);

            ticker.delay();
            if(fps_detector.get_fps(fps)) std::cout << "fps = " << fps << '\n';
            if(quit) Quit();
        }


        if(level == 9)
        {
            Uint64 last = SDL_GetTicks();
            running = true;
            while (running)
            {
                input.press_any_key(running, quit);
                render.level_nine_start();

                ticker.delay();
                if(fps_detector.get_fps(fps)) std::cout << "fps = " << fps << '\n';
                if(quit) Quit();
                if(SDL_GetTicks() - last < 1500) running = true;
            }
        }
        
        Code code;
        int line = 0, max_line = 0;
        int x = 0; int y = 0;

        coding:
        running = true;
        while (running) {
            input.type(running, quit, code.text, x, y, line);
            render.ide(code.text, x, y, line, level);
            ticker.delay();
            if(fps_detector.get_fps(fps)) std::cout << "fps = " << fps << '\n';
            if(quit) Quit();
        }
        std::string error_msg;
        if(!code.compile(error_msg, level))
        {
            ce_count++;
            running = true;
            while (running)
            {
                input.press_any_key(running, quit);
                render.compile_error(error_msg);

                ticker.delay();
                if(fps_detector.get_fps(fps)) std::cout << "fps = " << fps << '\n';
                if(quit) Quit();
            }
            goto coding;
        }

        running = true;
        Enemy* enemies[4][800] = {};
        Tower* towers[4][4] = {};
        std::vector<Bullet> bullets;
        int round = 0;
        int tokens = 100;
        bool reset = true;
        success = false;
        abort = false;

        restartAudio(stream1, audio1Playback);
        restartAudio(stream2, audio2Playback);

        srand(std::time(0));
        while (running) {
            if(level == 9 && round > 30)
            {
                tokens -= (rand() % 2) * 5;
                if(tokens <= 0) tokens = 0;
            }
            input.await_abort(running, quit, abort);
            if(!running) break;
            render.fight(enemies, towers, bullets, tokens, round);
            fightUpdate(enemies, towers, bullets, running, success, level, tokens, round, &code, reset);
            reset = false;
            ticker.delay();
            if(fps_detector.get_fps(fps)) std::cout << "fps = " << fps << '\n';
            if(quit) Quit();
        }

        stopAudio(stream1);
        stopAudio(stream2);

        running = true;
        if(abort)
        {
            re_count++;
            while (running)
            {
                input.press_any_key(running, quit);
                render.run_error();

                ticker.delay();
                if(fps_detector.get_fps(fps)) std::cout << "fps = " << fps << '\n';
                if(quit) Quit();
            }
            goto coding;
        }
        else if(success)
        {
            while (running)
            {
                input.press_any_key(running, quit);
                render.accept();

                ticker.delay();
                if(fps_detector.get_fps(fps)) std::cout << "fps = " << fps << '\n';
                if(quit) Quit();
            }
        }
        else
        {
            wa_count++;
            while (running)
            {
                input.press_any_key(running, quit);
                render.wrongAnswer();

                ticker.delay();
                if(fps_detector.get_fps(fps)) std::cout << "fps = " << fps << '\n';
                if(quit) Quit();
            }
            goto coding;
        }
    }

    const Uint64 total_time = SDL_GetTicks() - game_start;
    running = true;
    while (running)
    {
        input.press_any_key(running, quit);
        render.ending(total_time, wa_count, re_count, ce_count);

        ticker.delay();
        if(fps_detector.get_fps(fps)) std::cout << "fps = " << fps << '\n';
        if(quit) Quit();
    }

    Quit();

    return 0;
}
