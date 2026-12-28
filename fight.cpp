#include "fight.h"
#include "enemy.h"
#include "tower.h"
#include "bullet.h"
#include "compiler.h"

inline EnemyType EnemySchedule[10][50][4] = 
{
    //level 0
    {{EnemyType::Windows, EnemyType::Windows, EnemyType::Windows}},
    //level 1
    {{EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows},
    {EnemyType::Windows}},
    //level2
    {{EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {},
    {},
    {},
    {},
    {},
    {},
    {},
    {EnemyType::Windows},
    },
    //level 3
    {{EnemyType::null, EnemyType::Windows, EnemyType::null, EnemyType::null},
    {},
    {},
    {},
    {EnemyType::null, EnemyType::null, EnemyType::Windows, EnemyType::null},
    {},
    {},
    {},
    {EnemyType::Windows, EnemyType::null, EnemyType::null, EnemyType::null},
    {},
    {},
    {},
    {EnemyType::null, EnemyType::null, EnemyType::null, EnemyType::Windows},
    {},
    {},
    {},
    {EnemyType::Windows, EnemyType::null, EnemyType::null, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::null, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::null, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::null, EnemyType::null, EnemyType::Windows},
    {},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::null, EnemyType::null, EnemyType::Windows, EnemyType::null},
    {EnemyType::null, EnemyType::null, EnemyType::Windows, EnemyType::null},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::null, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::null, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::null, EnemyType::null, EnemyType::Windows},
    {},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::null, EnemyType::Windows, EnemyType::null, EnemyType::null},
    {EnemyType::null, EnemyType::null, EnemyType::Windows, EnemyType::null},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::null, EnemyType::Windows, EnemyType::Windows},
    {EnemyType::Windows, EnemyType::null, EnemyType::Windows, EnemyType::Windows},
    {},
    {EnemyType::Windows, EnemyType::null, EnemyType::null, EnemyType::null},
    {EnemyType::Windows, EnemyType::null, EnemyType::null, EnemyType::null},
    {EnemyType::Windows, EnemyType::Windows, EnemyType::Windows, EnemyType::Windows},
    },
    //level4
    {
        {EnemyType::Windows},
        {},
        {},
        {},
        {},
        {},
        {EnemyType::Windows},
        {},
        {},
        {},
        {},
        {},
        {},
        {EnemyType::null, EnemyType::null, EnemyType::Word},
        {EnemyType::null, EnemyType::null, EnemyType::Word},
        {},
        {},
        {},
        {},
        {},
        {},
        {EnemyType::Word, EnemyType::Word, EnemyType::Word},
        {EnemyType::Word, EnemyType::Word, EnemyType::Word},
        {EnemyType::Word, EnemyType::Word, EnemyType::Word},
        {EnemyType::Word, EnemyType::Word, EnemyType::Word},
        {EnemyType::Word, EnemyType::Word, EnemyType::Word},
    },
    //level5
    {
        {EnemyType::Windows},
        {EnemyType::Windows},
        {EnemyType::Windows},
        {EnemyType::Windows},
        {EnemyType::Windows},
        {EnemyType::Windows},
        {},
        {},
        {},
        {},
        {},
        {},
        {EnemyType::Windows, EnemyType::Word},
        {EnemyType::Windows, EnemyType::Word},
        {EnemyType::Windows, EnemyType::Word},
        {EnemyType::Windows, EnemyType::Word},
        {EnemyType::Windows, EnemyType::Word},
        {},
        {},
        {EnemyType::null, EnemyType::Windows, EnemyType::Word},
        {EnemyType::null, EnemyType::Windows, EnemyType::Word}
    }
};

inline int max_time[] = 
{
    4,//level 0
    4,//level 1
    19,//level 2
    48,//level 3
    23,//level 4
    22//level 5
};


void fightUpdate(Enemy* enemies[][800], Tower* towers[][4], std::vector<Bullet> &bullets, bool &running, bool &success, int level, int &tokens, int &round, Code* code, bool reset)
{
    int tokens_to_add = 0;
    static int last_level = -1;
    static Uint64 last_time = SDL_GetTicks();
    static int code_index;
    if(reset || level != last_level)
    {
        last_time = SDL_GetTicks();
        round = 0;
        tokens = 100;
        success = false;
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
            {
                if(towers[row][column]->get_type() == TowerType::Claude)
                {
                    running = false;
                    success = true;
                    return;
                }
                towers[row][column]->attack(row, column, bullets, tokens);
            }
        }
    }
    

    for(size_t i = 0; i < bullets.size();)
    {
        if(!bullets[i].move_attack(enemies))
            bullets.erase(bullets.begin() + i);
        else
            i++;
    }

    if(SDL_GetTicks() - last_time >= 1000)
    {
        last_time = SDL_GetTicks();

        for(int i = 0; i < 4; i++)
        {
            for(int j = 0; j < 4; j++)
            {
                if(towers[i][j] != nullptr)
                {
                    if(towers[i][j]->get_type() == TowerType::New)
                    {
                        tokens_to_add += 5;
                    }
                }
            }
        }

        if(round < max_time[level])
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
                        break;
                    case EnemyType::Word:
                        enemies[i][700] = new Word;
                        for(int j = 1; j < enemies[i][700]->get_width(); j++)enemies[i][700 + j] = enemies[i][700];
                        break;
                    case EnemyType::Excel:
                        enemies[i][700] = new Excel;
                        for(int j = 1; j < enemies[i][700]->get_width(); j++)enemies[i][700 + j] = enemies[i][700];
                        break;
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
            enemies[i][j]->attack(towers, i);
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
    tokens += tokens_to_add;

}
