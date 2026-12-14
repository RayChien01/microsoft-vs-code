#pragma once

#include <SDL3/SDL.h>

class Ticker
{
    private:
        Uint64 target_interval;
        Uint64 last;
    public:
        //fps interval in ms
        Ticker(int target_fps):target_interval(1000000000/target_fps), last(SDL_GetTicksNS()){}
        void delay()
        {
            Uint64 dt = SDL_GetTicksNS() - last;
            if(dt < target_interval) SDL_DelayNS(target_interval - dt);
            last = SDL_GetTicksNS();
        }
};
