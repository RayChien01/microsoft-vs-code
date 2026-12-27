#include "bullet.h"
#include "enemy.h"

bool Bullet::move_attack(Enemy* enemies[][800])
{
    const Uint64 now = SDL_GetTicks();
    const int distance = static_cast<int>(speed * (now - last_time) / 1000);
    last_time = now;

    for(int i = 0; i < distance; i++)
    {
        if(x >= 799)
            return false;

        x++;
        if(enemies[row][x] != nullptr)
        {
            enemies[row][x]->damaged(damage, enemies);
            return false;
        }
    }

    return true;
}
