#pragma once

#include <SDL3/SDL.h>

class Bullet
{
    protected:
        int damage;
        int speed; // per second when x1
        int width;
        int x;
        int roll;
        bool enabled;
    public:
        Bullet(int d, int s, int w, int x, int r):damage(d), speed(s), width(w), roll(r), enabled(true){}
};
