#pragma once

#include <string>
#include <cstring>
#include <vector>
#include <SDL3/SDL.h>
#include "bullet.h"

inline constexpr int towerCellWidth = 100;

inline constexpr int towerCellRightEdgeX(int column)
{
    return (column + 1) * towerCellWidth;
}

enum class TowerType
{
    null = 0,
    Claude,
    Cin,
    New,
    Double,
    Static
};

inline TowerType getTowerType(const char* const c)
{
    if(std::strcmp(c, "cin") == 0) return TowerType::Cin;
    else if(std::strcmp(c, "new") == 0) return TowerType::New;
    else if(std::strcmp(c, "double") == 0) return TowerType::Double;
    else if(std::strcmp(c, "claude") == 0) return TowerType::Claude;
    else if(std::strcmp(c, "static") == 0) return TowerType::Static;
    else return TowerType::null;
}

inline std::string getTowerText(TowerType type)
{
    switch(type)
    {
        case TowerType::Claude:
            return "claude";
        case TowerType::Cin:
            return "cin";
        case TowerType::New:
            return "new";
        case TowerType::Double:
            return "double";
        case TowerType::Static:
            return "static";
        default:
            return "";
    }
}

inline int towersTokensNeeded(TowerType type)
{
    switch(type)
    {
        case TowerType::Claude:
            return 0;
        case TowerType::Cin:
            return 30;
        case TowerType::New:
            return 50;
        case TowerType::Double:
            return 60;
        case TowerType::Static:
            return 20;
        default:
            return -1;
    }
}

inline int towersEnableLevel(TowerType type)
{
    switch(type)
    {
        case TowerType::Claude:
            return 0;
        case TowerType::Cin:
            return 0;
        case TowerType::New:
            return 2;
        case TowerType::Double:
            return 4;
        case TowerType::Static:
            return 5;
        default:
            return 1000;
    }
}

class Tower
{
    protected:
        static int num;
        int damage;
        int hp;
        int max_hp;
        TowerType type;
        Uint64 last_attack = 0;
        bool has_attacked = false;
    public:
        Tower(int d, int m):damage(d), hp(m), max_hp(m), type(TowerType::null){}
        virtual ~Tower() = default;
        TowerType get_type(){return type;}
        float get_hp_ratio(){return (float)hp / (float)max_hp;}
        virtual bool attack(int row, int column, std::vector<Bullet>& bullets, int& tokens)
        {
            (void)row;
            (void)column;
            (void)bullets;
            (void)tokens;
            return false;
        }
        virtual void get_damage(int d, int row, int column, Tower* towers[][4])
        {
            hp -= d;
            if(hp <= 0)
            {
                towers[row][column] = nullptr;
                delete this;
            }
            return;
        }

};

class ClaudeTower: public Tower
{
    public:
        ClaudeTower(): Tower(10, 100){type = TowerType::Claude;}
};

class CinTower: public Tower
{
    public:
        CinTower(): Tower(10, 100){type = TowerType::Cin;}
        bool attack(int row, int column, std::vector<Bullet>& bullets, int& tokens) override
        {
            (void)tokens;
            if (row < 0 || row >= 4 || column < 0 || column >= 4)
                return false;

            const Uint64 now = SDL_GetTicks();
            if (has_attacked && now - last_attack < 2000)
                return false;

            bullets.emplace_back(RightArrow(row, towerCellRightEdgeX(column)));
            last_attack = now;
            has_attacked = true;
            return true;
        }
};

class DoubleTower: public Tower
{
    public:
        DoubleTower(): Tower(10, 100){type = TowerType::Double;}
        bool attack(int row, int column, std::vector<Bullet>& bullets, int& tokens) override
        {
            (void)tokens;
            if (row < 0 || row >= 4 || column < 0 || column >= 4)
                return false;

            const Uint64 now = SDL_GetTicks();
            if (has_attacked && now - last_attack < 1000)
                return false;

            bullets.emplace_back(RightArrow(row, towerCellRightEdgeX(column)));
            last_attack = now;
            has_attacked = true;
            return true;
        }
};


class NewTower: public Tower
{
    public:
        NewTower(): Tower(10, 100){type = TowerType::New;}
        bool attack(int row, int column, std::vector<Bullet>& bullets, int& tokens) override
        {
            /*
            if (row < 0 || row >= 4 || column < 0 || column >= 4)
                return false;

            const Uint64 now = SDL_GetTicks();
            if (has_attacked && now - last_attack < 2000)
                return false;

            tokens += 10;
            last_attack = now;
            has_attacked = true;
            */
            return true;
        }
};

class StaticTower: public Tower
{
    public:
        StaticTower(): Tower(10, 400){type = TowerType::Static;}
        bool attack(int row, int column, std::vector<Bullet>& bullets, int& tokens) override
        {
            (void)row;
            (void)column;
            (void)bullets;
            (void)tokens;
            return false;
        }
};
