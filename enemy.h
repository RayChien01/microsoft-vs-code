#pragma once

#include <SDL3/SDL.h>

enum class EnemyType {
    null,
    Windows,
    Word
};

class Enemy
{
    protected:
        static int num;
        Uint64 last;
        int x;
        EnemyType type;
        int damage;
        int speed; // per second when x1
        int width;
        int stage; //0123
        bool enabled;
    public:
        void reset_num(){num = 0;}
        Enemy(int d, int s, int w, int x):damage(d), speed(s), width(w), x(x), stage(0), enabled(true){last = SDL_GetTicks();}
        EnemyType get_type(){return type;}
        int get_width(){return width;}
        int get_x(){return x;}
        int get_stage(){return stage;}
        virtual bool attack(){return false;}
        bool move()
        {
            x -= (SDL_GetTicks() - last)/1000.0f;
            last = SDL_GetTicks();
            return true;//if no obstructed
        }
};

class Windows: public Enemy
{
    protected:
        inline static int num = 0;
    public:
        Windows(): Enemy(10, 20, 42, 700){type = EnemyType::Windows;}
};
