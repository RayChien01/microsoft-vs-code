#pragma once
#include <SDL3/SDL.h>

struct AudioPlaybackState
{
    int current_sample = 0;
};

void SDLCALL Audio1(void *userdata, SDL_AudioStream *astream, int additional_amount, int total_amount);
void SDLCALL Audio2(void *userdata, SDL_AudioStream *astream, int additional_amount, int total_amount);

bool stopAudio(SDL_AudioStream *stream);
bool restartAudio(SDL_AudioStream *stream, AudioPlaybackState &playback);