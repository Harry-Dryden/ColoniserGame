// Config.h
#ifndef GAME_H
#define GAME_H

namespace Config {
    //COMPANY
    constexpr int BASE_INVESTMENT = 10;
    constexpr int MANPOWER_FACTOR = 2;
    constexpr int STARTING_WORKFORCE = 100;
    constexpr int STARTING_POPULATION = 40;
    constexpr int STARTING_MONEY = 100;

    //MAP GENERATION
    constexpr int SEA_BIAS_STRENGTH = 25;

    const std::vector<std::pair<int,int>> directions = { //vector of pairs for each cardinal direction
        {0, -1}, // north
        {0,  1}, // south
        {-1, 0}, // west
        {1,  0}  // east
    };
}

#endif