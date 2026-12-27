#pragma once

#include <SDL3/SDL.h>
#include "tower.h"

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
        void move(Enemy* enemies[][800], Tower* towers[][4], int row)
        {
            Uint64 now = SDL_GetTicks();
            int dist = (int)(speed * (now - last) / 1000.0f);
            if (dist <= 0) return;

            for (int j = 1; j <= dist && x - j >= 0; j++)
            {
                int col = (x - j) / 100;
                bool has_tower = (col >= 0 && col < 4 && towers[row][col] != nullptr);
                if (enemies[row][x - j] != nullptr || has_tower)
                    break;
                x = x - j;
            }
            last += (Uint64)(dist * 1000.0f / speed);
        }

};

class Windows: public Enemy
{
    protected:
        inline static int num = 0;
    public:
        Windows(): Enemy(100, 10, 50, 42, 700){type = EnemyType::Windows;}
};
