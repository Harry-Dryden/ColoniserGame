#ifndef MAPGENERATOR_H
#define MAPGENERATOR_H

#include <vector>
#include <memory>
#include "Province.h"

class MapGenerator {
    public:
    static std::vector<std::vector<std::unique_ptr<Province>>> generate(int width, int height);

    private:
    using ProvinceGrid = std::vector<std::vector<std::unique_ptr<Province>>>;

    static Terrain rollBiomeFromNeighbors(Terrain leftTerrain, Terrain aboveTerrain);
    static Terrain applyLatitudeClimate(Terrain terrain, int y, int height);
    static void smoothCoastlinesAndIslands(ProvinceGrid& grid, int width, int height);
    static void generateCoasts(ProvinceGrid& grid, int width, int height);
    static void carveRivers(ProvinceGrid& grid, int width, int height, int riverCount);
    static int countAdjacentTerrain(const ProvinceGrid& grid, int x, int y, Terrain targetTerrain);
};

#endif