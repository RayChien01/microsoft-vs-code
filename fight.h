#pragma once

#include <vector>
#include "enemy.h"
#include "tower.h"
#include "bullet.h"

void fightUpdate(Enemy* enemies[][800], Tower* towers[][4], std::vector<Bullet>, bool&, bool&, int);
