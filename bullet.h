#pragma once

#include <SDL3/SDL.h>

enum class BulletType
{
    RightArrow,
};

class Bullet
{
    protected:
        int damage;
        int speed; // per second when x1
        int width;
        int x;
        int row;
        BulletType type;
        bool enabled;
    public:
        Bullet(int d, int s, int w, int x, int row):damage(d), speed(s), width(w), x(x), row(row), enabled(true){}
        BulletType get_type() const {return type;}
        int get_x() const {return x;}
        int get_row() const {return row;}
};

class RightArrow: public Bullet
{
    public:
        RightArrow(int row, int x):Bullet(30, 150, 32, x, row){type = BulletType::RightArrow;}
};
