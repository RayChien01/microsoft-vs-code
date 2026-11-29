#include <SDL3/SDL.h>
#include "audio.h"

#include <iostream>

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

    //SDL_Window* window = SDL_CreateWindow("i am 厲害", 800, 600, SDL_WINDOW_RESIZABLE);

    SDL_AudioSpec spec1;

    spec1.format = SDL_AUDIO_F32;
    spec1.channels = 1;
    spec1.freq = 9000;

    SDL_AudioStream *stream1 = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec1, Audio1, NULL);

    SDL_ResumeAudioStreamDevice(stream1);

    SDL_Delay(10000);

    Quit();

    return 0;
}
