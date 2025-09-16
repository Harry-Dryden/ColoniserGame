#include "Config.h"

namespace Config {
    const std::vector<std::pair<int,int>> DIRECTIONS = {
        {0, -1}, // north
        {0,  1}, // south
        {-1, 0}, // west
        {1,  0}  // east
    };
}
