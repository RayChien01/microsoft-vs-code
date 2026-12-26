#include "fight.h"
#include "enemy.h"
#include "tower.h"
#include "bullet.h"

EnemyType EnemySchedule[10][50][4] =
{
    //level 0
    {{EnemyType::null}, {EnemyType::Windows}, {EnemyType::Windows},}
};


void fightUpdate(Enemy* enemies[][800], Tower* towers[][4], std::vector<Bullet> bullets, bool &running, bool &success, int level)
{
    int max_time = sizeof(EnemySchedule[level])/sizeof(EnemySchedule[level][0]);
    static int last_level = 0;
    static Uint64 last_time = SDL_GetTicks();
    static int round = 0;
    if(level != last_level)
    {
        last_time = SDL_GetTicks();
        round = 0;
        last_level = level;
    }
    if(SDL_GetTicks() - last_time >= 1000)
    {
        last_time = SDL_GetTicks();
        if(round < max_time)
        {
            for(int i = 0; i < 4; i++)
            {
                switch(EnemySchedule[level][round][i])
                {
                    case EnemyType::null:
                        break;
                    case EnemyType::Windows:
                        enemies[i][700] = new Windows;
                        for(int j = 1; j < enemies[i][700]->get_width(); j++)enemies[i][700 + j] = enemies[i][700];
                    case EnemyType::Word:
                    default:
                        break;
                }


            }
        }
        else
        {
            bool clear = true;
            for(int i = 0; i < 4; i++)
            {
                for(int j = 0; j < 800; j++)
                {
                    if(enemies[i][j] != nullptr)
                    {
                        clear = false;
                        break;
                    }
                }
                if(!clear) break;
            }
            if(clear)
            {
                running = false;
                success = true;
                return;
            }
        }

        round++;
    }


    for(int i = 0; i < 4; i++)
    {
        for(int j = 0; j < 800; j++)
        {
            if(enemies[i][j] == nullptr) continue;

            int origin_x = enemies[i][j]->get_x();
            enemies[i][j]->move();
            if(enemies[i][j]->get_x() < 10)
            {
                success = running = false;
                last_level -= 1;//so that next time level - last level isnt 0
                return;
            }
            else if(enemies[i][j]->get_x() != origin_x)
            {
                for(int k = 1; k <= origin_x - enemies[i][j]->get_x(); k++)
                {
                    enemies[i][j - k] = enemies[i][j];
                    enemies[i][j + enemies[i][j]->get_width() - k] = nullptr;
                }
            }
            j += enemies[i][j]->get_width() - 1;
        }
    }
}
