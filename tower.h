#pragma once

#include <cstring>
#include <SDL3/SDL.h>
#include "bullet.h"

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
        int width;
        int tokens;
    public:
        Tower(int d, int w, int t):damage(d),  width(w), tokens(t){}
        virtual bool attack(){return false;}

};

class CinTower: public Tower
{
    public:
        CinTower(): Tower(10, 80, tokensNeeded(TowerType::Cin)){}
};
