#pragma once
#include "Player.h"
#include <vector>

class Scoreboard {
public:
   
    static void showScoreboard(std::vector<Player*> players);
};