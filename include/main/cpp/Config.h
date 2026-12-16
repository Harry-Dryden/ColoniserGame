// Config.h
#ifndef CONFIG_H
#define CONFIG_H

#include <vector>

namespace Config {
    //COMPANY
    constexpr int BASE_INVESTMENT = 10;
    constexpr int MANPOWER_FACTOR = 2;
    constexpr int STARTING_WORKFORCE = 100;
    constexpr int STARTING_POPULATION = 40;
    constexpr int STARTING_MONEY = 100;
    constexpr double WORKFORCE_GROWTH_FACTOR = 0.2;

    //Province
    constexpr double POPULATION_GROWTH_FACTOR = 0.2;
    constexpr int TAX_FACTOR = 100;
    constexpr int PRODUCTION_FACTOR = 10;


    //MAP GENERATION
    constexpr int SEA_BIAS_STRENGTH = 25;
    extern const std::vector<std::pair<int,int>> DIRECTIONS;
    constexpr int COMPANIES = 4;
    constexpr int MAP_HEIGHT = 160;
    constexpr int MAP_WIDTH = 240;
    constexpr int MIN_COMPANY_GAP = 5;
    constexpr int MIN_X_GAP = 4;
    constexpr float TILE_SIZE = 20.0f;
}

#endif