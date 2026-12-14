#pragma once

#include <SDL3/SDL.h>
#include <cmath>

class FPS_Detector
{
    private:
        Uint64 fps_interval;
        Uint64 last;
        int frame = 0;
    public:
        //fps interval in ms
        FPS_Detector(int dt = 1000):fps_interval((Uint64)dt * (Uint64)1000000), last(SDL_GetTicksNS()), frame(0){}
        bool get_fps(int &fps, int target_fps = 60)//call per frame
        {
            Uint64 delta_time = SDL_GetTicksNS() - last;
            if(delta_time < fps_interval)
            {
                frame++;
                return false;
            }
            else
            {
                frame++;
                fps = (int)((Uint64)frame * 1000000000 / delta_time);
                frame = 0;
                last += delta_time;
                return true;
            }
        }
};