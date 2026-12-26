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
        int max_hp;
        int hp;
        int x;
        EnemyType type;
        int damage;
        int speed; // per second when x1
        int width;
        int stage; //0123
    public:
        void reset_num(){num = 0;}
        Enemy(int max_hp, int d, int s, int w, int x):max_hp(max_hp), damage(d), speed(s), width(w), x(x), stage(0){last = SDL_GetTicks(); hp = max_hp;}
        EnemyType get_type(){return type;}
        int get_width(){return width;}
        int get_x(){return x;}
        int get_stage(){return stage;}
        bool damaged(int damage, Enemy* enemies[][800])//return false if hp <= 0
        {
            if(hp <= 0)
            {
                return false;
            }
            else if (((double)hp / (double)max_hp) >= 0.75) stage = 0;
            else if (((double)hp / (double)max_hp) >= 0.5) stage = 1;
            else if (((double)hp / (double)max_hp) >= 0.25) stage = 2;
            else stage = 3;
            return true;
        }

        virtual bool attack(){return false;}
        bool move()
        {
            x -= speed * (SDL_GetTicks() - last)/1000.0f;
            last = SDL_GetTicks();
            return true;//if no obstructed
        }

};

class Windows: public Enemy
{
    protected:
        inline static int num = 0;
    public:
        Windows(): Enemy(100, 10, 50, 42, 700){type = EnemyType::Windows;}
};
