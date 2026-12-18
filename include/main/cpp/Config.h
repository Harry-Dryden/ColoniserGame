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
    constexpr int STARTING_FOOD = 50;
    constexpr double WORKFORCE_GROWTH_FACTOR = 0.2;

    //Province
    constexpr int PROVINCE_UPKEEP = 5;
    constexpr double FOOD_CONSUMED_PER_POP = 0.2;
    constexpr double POPULATION_GROWTH_FACTOR = 0.2;
    constexpr float TAX_FACTOR = 10.0f;
    constexpr float PRODUCTION_FACTOR = 50.0f;

    //MAP GENERATION
    constexpr int SEA_BIAS_STRENGTH = 25;
    extern const std::vector<std::pair<int,int>> DIRECTIONS;
    constexpr int COMPANIES = 4;
    constexpr int MAP_HEIGHT = 160;
    constexpr int MAP_WIDTH = 240;
    constexpr int MIN_COMPANY_GAP = 15;
    constexpr int MIN_X_GAP = 4;
    constexpr float TILE_SIZE = 20.0f;
}

#endif