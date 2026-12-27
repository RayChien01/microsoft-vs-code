#pragma once

#include <SDL3/SDL.h>
#include "tower.h"

enum class EnemyType {
    null = 0,
    Windows,
    Word
};

class Enemy
{
    protected:
        static int num;
        Uint64 last;
        Uint64 last_attack;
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
        Enemy(int max_hp, int d, int s, int w, int x):max_hp(max_hp), damage(d), speed(s), width(w), x(x), stage(0)
        {
            last = SDL_GetTicks();
            last_attack = last;
            hp = max_hp;
        }
        virtual ~Enemy() = default;
        EnemyType get_type(){return type;}
        int get_width(){return width;}
        int get_x(){return x;}
        int get_stage(){return stage;}
        bool damaged(int damage, Enemy* enemies[][800])//return false if hp <= 0
        {
            hp -= damage;
            if(hp <= 0)
            {
                for(int i = 0; i < 4; i++)
                {
                    for(int j = 0; j < 800; j++)
                    {
                        if(enemies[i][j] == this)
                        {
                            enemies[i][j] = nullptr;
                        }
                    }
                }
                delete this;
                return false;
            }
            else if (((double)hp / (double)max_hp) >= 0.75) stage = 0;
            else if (((double)hp / (double)max_hp) >= 0.5) stage = 1;
            else if (((double)hp / (double)max_hp) >= 0.25) stage = 2;
            else stage = 3;
            return true;
        }

        virtual bool attack(Tower* towers[][4], int row)
        {
            (void)towers;
            (void)row;
            return false;
        }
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
        bool attack(Tower* towers[][4], int row) override
        {
            if(row < 0 || row >= 4)
                return false;

            const Uint64 now = SDL_GetTicks();
            if(now - last_attack < 1000)
                return false;

            const int attack_range = 10;
            const int enemy_left = x - attack_range;
            const int enemy_right = x + width + attack_range;
            int target_column = -1;
            int nearest_distance = attack_range + 1;
            for(int column = 0; column < 4; column++)
            {
                if(towers[row][column] == nullptr)
                    continue;

                const int tower_left = column * towerCellWidth;
                const int tower_right = towerCellRightEdgeX(column);
                if(tower_right < enemy_left || tower_left > enemy_right)
                    continue;

                int distance = 0;
                if(tower_right < x)
                    distance = x - tower_right;
                else if(tower_left > x + width)
                    distance = tower_left - (x + width);

                if(distance < nearest_distance)
                {
                    nearest_distance = distance;
                    target_column = column;
                }
            }

            if(target_column == -1)
                return false;

            last_attack = now;
            towers[row][target_column]->get_damage(25, row, target_column, towers);
            return true;
        }
};

class Word: public Enemy
{
    public:
        Word(): Enemy(100, 10, 100, 42, 700){type = EnemyType::Word;}
        bool attack(Tower* towers[][4], int row) override
        {
            if(row < 0 || row >= 4)
                return false;

            const Uint64 now = SDL_GetTicks();
            if(now - last_attack < 1000)
                return false;

            const int attack_range = 10;
            const int enemy_left = x - attack_range;
            const int enemy_right = x + width + attack_range;
            int target_column = -1;
            int nearest_distance = attack_range + 1;
            for(int column = 0; column < 4; column++)
            {
                if(towers[row][column] == nullptr)
                    continue;

                const int tower_left = column * towerCellWidth;
                const int tower_right = towerCellRightEdgeX(column);
                if(tower_right < enemy_left || tower_left > enemy_right)
                    continue;

                int distance = 0;
                if(tower_right < x)
                    distance = x - tower_right;
                else if(tower_left > x + width)
                    distance = tower_left - (x + width);

                if(distance < nearest_distance)
                {
                    nearest_distance = distance;
                    target_column = column;
                }
            }

            if(target_column == -1)
                return false;

            last_attack = now;
            delete towers[row][0];
            for(int column = 0; column < 3; column++)
            {
                towers[row][column] = towers[row][column + 1];
            }
            towers[row][3] = nullptr;
            return true;
        }
};
