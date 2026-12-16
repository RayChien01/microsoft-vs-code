#pragma once

#include <SDL3/SDL.h>

class Enemy
{
    protected:
        int damage;
        int speed; // per second when x1
        int width;
        int x;
        int roll;
        bool enabled;
    public:
        Enemy(int d, int s, int w, int x, int r):damage(d), speed(s), width(w), roll(r), enabled(true){}
        virtual bool attack(){return false;}
        bool move()
        {
            static Uint64 last = SDL_GetTicks();
            x -= (SDL_GetTicks() - last)/1000;
            last = SDL_GetTicks();
            return true;//if no obstructed
        }
        void update()
        {
            move();
            attack();
        }
};

class Windows: public Enemy
{
    protected:
        inline static int num = 0;
    public:
        Windows(int roll): Enemy(10, 80, 80, 800, 1){}
};
