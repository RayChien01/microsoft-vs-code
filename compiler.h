#pragma once

#include <vector>
#include <string>
#include <cstring>
#include "tower.h"
#include "enemy.h"
#include "bullet.h"

class Command
{
    protected:
        int enable_level;
    public:
        Command(int level = 0) : enable_level(level) {}
        int get_enable_level(){return enable_level;}
        virtual ~Command() = default;
        virtual bool exe(Enemy* enemies[][800], Tower* towers[][4], std::vector<Bullet> &bullets, int &tokens, int round){return false;} //return true if success
};

class touch: public Command
{
    public:
    int i;
    int j;
    TowerType type;
    touch(TowerType ty, int i, int j):Command(0), type(ty), i(i), j(j){}
    bool exe(Enemy* enemies[][800], Tower* towers[][4], std::vector<Bullet> &bullets, int &tokens, int round)
    {
        if(i < 0 || i > 3 || j < 0 || j > 3) return false;

        switch(type)
        {
            case TowerType::Claude:
                delete towers[i][j];
                towers[i][j] = new ClaudeTower();
                break;
            case TowerType::Cin:
                if(tokens < towersTokensNeeded(TowerType::Cin)) return false;
                delete towers[i][j];
                towers[i][j] = new CinTower();
                tokens -= towersTokensNeeded(TowerType::Cin);
                break;
            case TowerType::New:
                if(tokens < towersTokensNeeded(TowerType::New)) return false;
                delete towers[i][j];
                towers[i][j] = new NewTower();
                tokens -= towersTokensNeeded(TowerType::New);
                break;
            case TowerType::Double:
                if(tokens < towersTokensNeeded(TowerType::Double)) return false;
                delete towers[i][j];
                towers[i][j] = new DoubleTower();
                tokens -= towersTokensNeeded(TowerType::Double);
                break;
            case TowerType::Static:
                if(tokens < towersTokensNeeded(TowerType::Static)) return false;
                delete towers[i][j];
                towers[i][j] = new StaticTower();
                tokens -= towersTokensNeeded(TowerType::Static);
                break;
            default:
                return false;
        }

        return true;
    }
};

class swap: public Command
{
    public:
    int i1;
    int j1;
    int i2;
    int j2;
    swap(int i1, int j1, int i2, int j2): Command(1), i1(i1), j1(j1), i2(i2), j2(j2){}
    bool exe(Enemy* enemies[][800], Tower* towers[][4], std::vector<Bullet> &bullets, int &tokens, int round)
    {
        Tower* temp = towers[i1][j1];
        towers[i1][j1] = towers[i2][j2];
        towers[i2][j2] = temp;
        return true;
    }
};

class rm: public Command
{
    public:
    int i;
    int j;
    rm(int i, int j):Command(2), i(i), j(j){}
    bool exe(Enemy* enemies[][800], Tower* towers[][4], std::vector<Bullet> &bullets, int &tokens, int round)
    {
        if(towers[i][j] != nullptr)
        {
            tokens += 10;
            delete towers[i][j];
            towers[i][j] = nullptr;
        }
        return true;
    }
};

class waitUntil: public Command
{
    public:
    int t;
    waitUntil(int t):Command(1), t(t){}
    bool exe(Enemy* enemies[][800], Tower* towers[][4], std::vector<Bullet> &bullets, int &tokens, int round)
    {
        if(round >= t) return true;
        else return false;
    }
};

class callSteveJobs: public Command
{
    public:
        callSteveJobs():Command(2) {}
    bool exe(Enemy* enemies[][800], Tower* towers[][4], std::vector<Bullet> &bullets, int &tokens, int round)
    {
        if(tokens < 130) return false;
        
        tokens -= 130; 

        for(int i = 0; i < 4; i++)
        {
            for(int j = 0; j < 4; j++)
            {
                delete towers[i][j];
                towers[i][j] = nullptr;
            }
        }
        for(int i = 0; i < 4; i++)
        {
            for(int j = 0; j < 800; j++)
            {
                if(enemies[i][j] != nullptr)
                {
                    int width = enemies[i][j]->get_width();
                    delete enemies[i][j];
                    for(int k = 0; k < width && j + k < 800; k++)
                    {
                        enemies[i][j + k] = nullptr;
                    }
                    j += width - 1;
                }
            }
        }
        return true;
    }
};

class getLine: public Command
{
    public:
        int row;
        getLine(int row):Command(7), row(row) {}
    bool exe(Enemy* enemies[][800], Tower* towers[][4], std::vector<Bullet> &bullets, int &tokens, int round)
    {
        if(tokens < 100) return false;
        
        tokens -= 100; 

        for(int j = 0; j < 4; j++)
        {
            delete towers[row][j];
            towers[row][j] = nullptr;
        }

        for(int j = 0; j < 800; j++)
        {
            if(enemies[row][j] != nullptr)
            {
                int width = enemies[row][j]->get_width();
                delete enemies[row][j];
                for(int k = 0; k < width && j + k < 800; k++)
                {
                    enemies[row][j + k] = nullptr;
                }
                j += width - 1;
            }
        }
        return true;
    }
};

class Code
{
    private:
        bool getIJ(int line, int &i, const char* const tok, std::string &error_msg)
        {
            if (tok == nullptr)
            {
                error_msg = "Missing row or column on line " + std::to_string(line);
                return false;
            }
            else if(std::strcmp(tok, "0") == 0)
            {
                i = 0;
                return true;
            }
            else if(std::strcmp(tok, "1") == 0)
            {
                i = 1;
                return true;
            }
            else if(std::strcmp(tok, "2") == 0)
            {
                i = 2;
                return true;
            }
            else if(std::strcmp(tok, "3") == 0)
            {
                i = 3;
                return true;
            }
            else
            {
                error_msg = "Wrong row or column on line " + std::to_string(line);
                return false;
            }
        }
    public:
        std::vector<std::string> text;
        std::vector<Command*> commands;
        Code() : text(1, "") {}
        ~Code()
        {
            clearCommands();
        }
        Code(const Code&) = delete;
        Code& operator=(const Code&) = delete;
        void clearCommands()
        {
            for(Command* cmd : commands)
            {
                delete cmd;
            }
            commands.clear();
        }
        bool compile(std::string &error_msg, int level)//return true if success
        {
            clearCommands();
            for(int command_line = 0; command_line < text.size(); command_line++)
            {
                std::string copy = text[command_line];

                char* text_tok = std::strtok(copy.data(), " ");
                while(text_tok != nullptr)
                {
                    if(std::strcmp(text_tok, "touch") == 0)
                    {
                        TowerType type;
                        text_tok = std::strtok(nullptr, " ");
                        if(text_tok == nullptr)
                        {
                            error_msg = "Undefined tower type on line " + std::to_string(command_line);
                            clearCommands();
                            return false;
                        }
                        type = getTowerType(text_tok);
                        if(type == TowerType::null)
                        {
                            error_msg = "Undefined tower type on line " + std::to_string(command_line);
                            clearCommands();
                            return false;
                        }
                        else if(towersEnableLevel(type) > level)
                        {
                            error_msg = "Locked tower type on line " + std::to_string(command_line);
                            clearCommands();
                            return false;
                        }                        
                        int i, j;
                        text_tok = std::strtok(nullptr, " ");
                        if(!getIJ(command_line, i, text_tok, error_msg)){ clearCommands(); return false; }
                        text_tok = std::strtok(nullptr, " ");
                        if(!getIJ(command_line, j, text_tok, error_msg)){ clearCommands(); return false; }
                        commands.push_back(new touch(type, i, j));
                    }
                    else if(std::strcmp(text_tok, "waitUntil") == 0)
                    {
                        int t;
                        text_tok = std::strtok(nullptr, " ");
                        if(text_tok == nullptr)
                        {
                            error_msg = "Missing round on line " + std::to_string(command_line);
                            clearCommands();
                            return false;
                        }
                        try {
                            t = std::stoi(text_tok);
                        }
                        catch (...) {
                            error_msg = "Undefined round on line " + std::to_string(command_line);
                            clearCommands();
                            return false;
                        }
                        commands.push_back(new waitUntil(t));
                    }
                    else if(std::strcmp(text_tok, "rm") == 0)
                    {
                        int i, j;
                        text_tok = std::strtok(nullptr, " ");
                        if(!getIJ(command_line, i, text_tok, error_msg)){ clearCommands(); return false; }
                        text_tok = std::strtok(nullptr, " ");
                        if(!getIJ(command_line, j, text_tok, error_msg)){ clearCommands(); return false; }
                        commands.push_back(new rm(i, j));
                    }
                    else if(std::strcmp(text_tok, "swap") == 0)
                    {
                        int i1, j1, i2, j2;
                        text_tok = std::strtok(nullptr, " ");
                        if(!getIJ(command_line, i1, text_tok, error_msg)){ clearCommands(); return false; }
                        text_tok = std::strtok(nullptr, " ");
                        if(!getIJ(command_line, j1, text_tok, error_msg)){ clearCommands(); return false; }
                        text_tok = std::strtok(nullptr, " ");
                        if(!getIJ(command_line, i2, text_tok, error_msg)){ clearCommands(); return false; }
                        text_tok = std::strtok(nullptr, " ");
                        if(!getIJ(command_line, j2, text_tok, error_msg)){ clearCommands(); return false; }
                        commands.push_back(new swap(i1, j1, i2, j2));
                    }
                    else if(std::strcmp(text_tok, "callSteveJobs") == 0)
                    {
                        commands.push_back(new callSteveJobs());
                    }
                    else if(std::strcmp(text_tok, "getLine") == 0)
                    {
                        int i;
                        text_tok = std::strtok(nullptr, " ");
                        if(!getIJ(command_line, i, text_tok, error_msg)){ clearCommands(); return false; }
                        text_tok = std::strtok(nullptr, " ");
                        commands.push_back(new getLine(i));
                    }
                    else
                    {
                        error_msg = "Undefined command on line " + std::to_string(command_line);
                        clearCommands();
                        return false;
                    }
                    text_tok = std::strtok(nullptr, " ");

                    if(commands[commands.size() - 1]->get_enable_level() > level)
                    {
                        error_msg = "Locked command on line " + std::to_string(command_line);
                        return false;
                    }
                }
            }
            return true;
        }
};
