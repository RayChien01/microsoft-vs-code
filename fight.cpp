#include "fight.h"
#include "enemy.h"
#include "tower.h"
#include "bullet.h"
#include "compiler.h"

EnemyType EnemySchedule[10][50][4] =
{
    //level 0
    {{EnemyType::null}, {EnemyType::Windows}, {EnemyType::Windows},}
};


void fightUpdate(Enemy* enemies[][800], Tower* towers[][4], std::vector<Bullet> &bullets, bool &running, bool &success, int level, int &tokens, int &round, Code* code)
{
    int max_time = sizeof(EnemySchedule[level])/sizeof(EnemySchedule[level][0]);
    static int last_level = -1;
    static Uint64 last_time = SDL_GetTicks();
    static int code_index;
    if(level != last_level)
    {
        last_time = SDL_GetTicks();
        round = 0;
        tokens = 100;
        last_level = level;
        code_index = 0;
    }

    if(code_index < code->commands.size())
    {
        if(code->commands[code_index]->exe(enemies, towers, bullets, tokens, round))
        {
            code_index++;
        }
    }

    for(int row = 0; row < 4; row++)
    {
        for(int column = 0; column < 4; column++)
        {
            if(towers[row][column] != nullptr)
                towers[row][column]->attack(row, column, bullets);
        }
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
            enemies[i][j]->move(enemies, towers, i);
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
