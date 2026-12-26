#pragma once
#include "enemy.h"
#include "tower.h"
#include "bullet.h"

void fightUpdate(Enemy* enemies[][800], Tower* towers[][800], Bullet* bullets[][800], bool&, bool&, int);
