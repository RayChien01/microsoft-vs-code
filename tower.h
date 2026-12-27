#pragma once

#include <cstring>
#include <vector>
#include <SDL3/SDL.h>
#include "bullet.h"

inline constexpr int towerCellRightEdgeX(int column)
{
    return (column + 1) * 100;
}

enum class TowerType
{
    null,
    Cin,
    Double
};

inline TowerType getTowerType(const char* const c)
{
    if(std::strcmp(c, "cin") == 0) return TowerType::Cin;
    else if(std::strcmp(c, "Double") == 0) return TowerType::Double;
    else return TowerType::null;
}

inline int tokensNeeded(TowerType type)
{
    switch(type)
    {
        case TowerType::Cin:
            return 30;
        case TowerType::Double:
        default:
            return -1;
    }
}

class Tower
{
    protected:
        static int num;
        int damage;
        int tokens;
        int stage;
        int hp;
        int max_hp;
        TowerType type;
        Uint64 last_attack = 0;
        bool has_attacked = false;
    public:
        Tower(int d, int t, int m):damage(d), tokens(t), stage(0), hp(m), max_hp(m), type(TowerType::null){}
        virtual ~Tower() = default;
        TowerType get_type(){return type;}
        int get_stage(){return stage;}
        float get_hp_ratio(){return (float)hp / (float)max_hp;}
        virtual bool attack(int row, int column, std::vector<Bullet>& bullets)
        {
            (void)row;
            (void)column;
            (void)bullets;
            return false;
        }

};

class CinTower: public Tower
{
    public:
        CinTower(): Tower(10, tokensNeeded(TowerType::Cin), 100){type = TowerType::Cin;}
        bool attack(int row, int column, std::vector<Bullet>& bullets) override
        {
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
