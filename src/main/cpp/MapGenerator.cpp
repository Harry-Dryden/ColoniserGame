#include "MapGenerator.h"
#include "TerrainDeterminer.h"
#include <iostream>
#include <algorithm>
#include "FastNoiseLite.h"

std::vector<std::vector<std::unique_ptr<Province>>> MapGenerator::generate(int width, int height){ //generate the map which is a vector of vector of unqiue pointers to provinces. takes in the desired int width and int height of the map
    std::vector<std::vector<std::unique_ptr<Province>>> grid(height);

    FastNoiseLite continentNoise;
    continentNoise.SetSeed(rand());
    continentNoise.SetNoiseType(FastNoiseLite::NoiseType_Perlin);
    continentNoise.SetFractalType(FastNoiseLite::FractalType_FBm);
    continentNoise.SetFractalOctaves(3);
    continentNoise.SetFractalGain(0.45f);
    continentNoise.SetFrequency(0.032f);

    FastNoiseLite ridgeNoise;
    ridgeNoise.SetSeed(rand());
    ridgeNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    ridgeNoise.SetFractalType(FastNoiseLite::FractalType_Ridged);
    ridgeNoise.SetFractalOctaves(4);
    ridgeNoise.SetFrequency(0.035f);

    FastNoiseLite warpNoise;
    warpNoise.SetSeed(rand());
    warpNoise.SetDomainWarpType(FastNoiseLite::DomainWarpType_OpenSimplex2);
    warpNoise.SetDomainWarpAmp(25.0f); // How strongly it bends coastlines (try 20.0f to 40.0f)
    warpNoise.SetFrequency(0.02f);

    FastNoiseLite islandNoise;
    islandNoise.SetSeed(rand());
    islandNoise.SetNoiseType(FastNoiseLite::NoiseType_OpenSimplex2);
    islandNoise.SetFractalType(FastNoiseLite::FractalType_FBm);
    islandNoise.SetFractalOctaves(2);
    islandNoise.SetFrequency(0.50f);

    for(int y=0; y<height; ++y){
        grid[y].resize(width);//resize the current y level according to the width
        for(int x=0; x<width; ++x){
            std::string provName = "Province_" + std::to_string(y) + "_" + std::to_string(x); //create province name based on the Y and the X - wants changing later to more realistic names
            Terrain prevTerrainX; //the previous terrain to the left
            Terrain prevTerrainY; //the previous terrain above
            Terrain newTerrain; //the terrain for this province

            int distanceToEdge = std::min(x, width - 1 - x); //determins how far from the edge the province is, for creating a sea bias
            float warpedX = (float)x;
            float warpedY = (float)y;
            warpNoise.DomainWarp(warpedX, warpedY); // Bends the coordinates organically!

            float continentalElevation = (continentNoise.GetNoise(warpedX, warpedY) + 1.0f) * 0.5f;
            float normalisedX = warpedX / (float)(width - 1);
            float distFromCenterX = std::abs(normalisedX - 0.5f) * 2.0f;
            
            continentalElevation -= std::pow(distFromCenterX, 4.0f) * 0.55f;

            float elevation = continentalElevation;

            if (x == 0 || x == width - 1) {
                newTerrain = Terrain::Sea;
            } else if (elevation < 0.34f){
                float island = (islandNoise.GetNoise((float)x, (float)y) + 1.0f) * 0.5f;
                if (elevation > 0.02f && elevation < 0.22f && island > 0.80f) {
                    newTerrain = Terrain::Island;
                } else {
                    newTerrain = Terrain::Sea;
                }
            } else {
                // 2. Blend in mountain ridges ONLY on land (ramping up further inland from the coast)
                float ridge = (ridgeNoise.GetNoise((float)x, (float)y) + 1.0f) * 0.5f;
                float inlandFactor = std::clamp((continentalElevation - 0.25f) / 0.25f, 0.0f, 1.0f);
                elevation = continentalElevation + (ridge * 0.25f * inlandFactor);

                if (elevation > 0.77f) {
                    newTerrain = Terrain::Mountains;
                } else if (elevation > 0.70f) {
                    newTerrain = Terrain::Hills;
                } else if (y == 0) {
                    newTerrain = Terrain::Tundra;
                } else {
                    prevTerrainX = grid[y][x-1]->getTerrain();
                    prevTerrainY = grid[y-1][x]->getTerrain();
                    newTerrain = rollBiomeFromNeighbors(prevTerrainX,prevTerrainY);
                }
                newTerrain = applyLatitudeClimate(newTerrain, y, height);
            }
            int strength = terrainToStrength(newTerrain);
            int value = terrainToValue(newTerrain); //default value - same as above
            grid[y][x] = std::make_unique<Province>(provName, y, x, strength, value, elevation, newTerrain);
        }
    }
    smoothCoastlinesAndIslands(grid, width, height);   
    generateCoasts(grid, width, height);
    carveRivers(grid,width,height,10);

    return grid;
}

Terrain MapGenerator::rollBiomeFromNeighbors(Terrain leftTerrain, Terrain aboveTerrain)
{
    Terrain newTerrain = Terrain::Grassland;
    TerrainKey previousTerrains{leftTerrain, aboveTerrain}; //create a TerrainKey for the hash
    auto mapIterator = terrainRulesMap.find(previousTerrains); //use the TerrainKey and the unordered map of terrain possibilites to find the suitable terrains
        if( mapIterator != terrainRulesMap.end()) { //if the mapIterator is a suitable set of terrains
            auto& terrainWeightVector = mapIterator->second; //get the second part of the mapIterator, which is the possible terrains for this combination
            std::vector<std::pair<Terrain,int>> adjustedWeights = terrainWeightVector; //create a local copy for adjusting weights
            int terrainRoll = (rand() % 100)+1;
            int runningSum =0;
            for (auto& possibleTerrain : adjustedWeights){ //go through the vector of possible terrains until the terrainRoll lands in the runningSum
                runningSum+= possibleTerrain.second;
                if(runningSum>=terrainRoll){
                    newTerrain = possibleTerrain.first; //set the new terrain to the selected terrain
                    break;
                    }
                }
        }
    return newTerrain;
}

Terrain MapGenerator::applyLatitudeClimate(Terrain terrain, int y, int height) {
    float yRatio = static_cast<float>(y) / static_cast<float>(height - 1); // 0.0 (North) to 1.0 (South)
    bool isTemperateLowland = (terrain == Terrain::Grassland || terrain == Terrain::Wetland);

    // 1. Hard polar & equatorial bands: zero grass/wetland in the top 10 or bottom 10 rows
    if (y < 10 && (isTemperateLowland || terrain == Terrain::Desert)) {
        return Terrain::Tundra;
    }
    if (y >= height - 10 && (isTemperateLowland || terrain == Terrain::Tundra)) {
        return Terrain::Desert;
    }

    // 2. Keep extreme biomes out of the wrong hemisphere
    if (terrain == Terrain::Desert && yRatio < 0.45f) {
        return (yRatio < 0.25f) ? Terrain::Tundra : Terrain::Grassland;
    }
    if (terrain == Terrain::Tundra && yRatio > 0.55f) {
        return (yRatio > 0.75f) ? Terrain::Desert : Terrain::Grassland;
    }

    // 3. Gradual transition zone between row 10 and the 25% mark
    if (isTemperateLowland) {
        if (yRatio < 0.25f) {
            int freezeChance = static_cast<int>(((0.25f - yRatio) / 0.25f) * 100.0f);
            if (rand() % 100 < freezeChance) return Terrain::Tundra;
        } else if (yRatio > 0.75f) {
            int aridChance = static_cast<int>(((yRatio - 0.75f) / 0.25f) * 100.0f);
            if (rand() % 100 < aridChance) return Terrain::Desert;
        }
    }
    return terrain;
}

void MapGenerator::smoothCoastlinesAndIslands(ProvinceGrid &grid, int width, int height)
{
    for (int y = 0; y < height; ++y) {
        float yRatio = (float)y / (float)(height - 1);
        for (int x = 0; x < width; ++x) {
            Terrain currentTerrain = grid[y][x]->getTerrain();
            int adjacentSeaCount = 0;
            if(x > 0 && grid[y][x - 1]->getTerrain() == Terrain::Sea) adjacentSeaCount++;
            if(x < width - 1 && grid[y][x + 1]->getTerrain() == Terrain::Sea)adjacentSeaCount++;
            if(y > 0 && grid[y - 1][x]->getTerrain() == Terrain::Sea)adjacentSeaCount++;
            if(y < height - 1 && grid[y + 1][x]->getTerrain() == Terrain::Sea)adjacentSeaCount++;
            if (currentTerrain==Terrain::Sea && adjacentSeaCount<= 1) {
                if (yRatio < 0.25f) {
                    grid[y][x]->setTerrain(Terrain::Tundra);     // Top 25% (North)
                } else if (yRatio > 0.75f) {
                    grid[y][x]->setTerrain(Terrain::Desert);     // Bottom 25% (South)
                } else {
                    grid[y][x]->setTerrain(Terrain::Grassland);  // Middle 50% (Temperate)
                }
            }
            if (currentTerrain!=Terrain::Sea && currentTerrain!=Terrain::Island && adjacentSeaCount>= 3) {
                    grid[y][x]->setTerrain(Terrain::Sea);             
            }
        }
    }
}

void MapGenerator::generateCoasts(ProvinceGrid &grid, int width, int height)
{
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Terrain currentTerrain = grid[y][x]->getTerrain();
            if (currentTerrain != Terrain::Sea && currentTerrain != Terrain::Island && currentTerrain != Terrain::Coast) {
                int adjacentSeaCount = 0;
                if(x > 0 && grid[y][x - 1]->getTerrain() == Terrain::Sea) adjacentSeaCount++;
                if(x < width - 1 && grid[y][x + 1]->getTerrain() == Terrain::Sea)adjacentSeaCount++;
                if(y > 0 && grid[y - 1][x]->getTerrain() == Terrain::Sea)adjacentSeaCount++;
                if(y < height - 1 && grid[y + 1][x]->getTerrain() == Terrain::Sea)adjacentSeaCount++;
                if (adjacentSeaCount>0) {
                    if(adjacentSeaCount<4){
                        grid[y][x]->setTerrain(Terrain::Coast);
                    } else {
                        grid[y][x]->setTerrain(Terrain::Island);                        
                    }
                }
            }
        }
    }
}

void MapGenerator::carveRivers(ProvinceGrid &grid, int width, int height, int riverCount)
{
    int riversCarved = 0;
    int attempts = 0;

    while (riversCarved < riverCount && attempts < 500) {
        attempts++;
        int currentX = rand() % width;
        int currentY = rand() % height;

        if (grid[currentY][currentX]->getTerrain() != Terrain::Mountains) continue;

        bool isEdgeMountain =
            (currentX > 0 && grid[currentY][currentX - 1]->getTerrain() != Terrain::Mountains) ||
            (currentX < width - 1 && grid[currentY][currentX + 1]->getTerrain() != Terrain::Mountains) ||
            (currentY > 0 && grid[currentY - 1][currentX]->getTerrain() != Terrain::Mountains) ||
            (currentY < height - 1 && grid[currentY + 1][currentX]->getTerrain() != Terrain::Mountains);
        if (!isEdgeMountain) continue;

        std::vector<std::pair<int, int>> riverStack;
        std::vector<std::vector<bool>> visited(height, std::vector<bool>(width, false));
        visited[currentY][currentX] = true;

        bool reachedWater = false;

        for (int step = 0; step < 200; ++step) {
            int bestX = -1, bestY = -1;
            float bestScore = 999999.0f;

            int directX[4] = { -1, 1, 0, 0 };
            int directY[4] = { 0, 0, -1, 1 };

            for (int i = 0; i < 4; ++i) {
                int neighbourX = currentX + directX[i];
                int neighbourY = currentY + directY[i];

                if (neighbourX >= 0 && neighbourX < width && neighbourY >= 0 && neighbourY < height && !visited[neighbourY][neighbourX]) {
                    Terrain nt = grid[neighbourY][neighbourX]->getTerrain();

                    if (nt == Terrain::Mountains) continue;

                    if (nt == Terrain::Sea || nt == Terrain::Coast || grid[neighbourY][neighbourX]->containsRiver()) {
                        if (nt == Terrain::Coast) {
                            riverStack.push_back({ neighbourX, neighbourY });
                        }
                        reachedWater = true;
                        break;
                    }
                    int visitedNeighbors = 0;
                    for (int j = 0; j < 4; ++j) {
                        int adjX = neighbourX + directX[j];
                        int adjY = neighbourY + directY[j];
                        if (adjX >= 0 && adjX < width && adjY >= 0 && adjY < height) {
                            if (visited[adjY][adjX]) visitedNeighbors++;
                        }
                    }
                    if (visitedNeighbors > 1) continue;
                    float meander = (rand() % 100) * 0.0003f;
                    float score = grid[neighbourY][neighbourX]->getHeight() + meander;

                    if (score < bestScore) {
                        bestScore = score;
                        bestX = neighbourX;
                        bestY = neighbourY;
                    }
                }
            }

            if (reachedWater || bestX == -1) break;

            currentX = bestX;
            currentY = bestY;
            visited[currentY][currentX] = true;
            riverStack.push_back({ currentX, currentY });
        }
        if (reachedWater && riverStack.size() >= 4) {
            for (const auto& [pathX, pathY] : riverStack) {
                grid[pathY][pathX]->nowRiver(true);
            }
            riversCarved++;
        }
    }
}

int MapGenerator::countAdjacentTerrain(const ProvinceGrid &grid, int x, int y, Terrain targetTerrain)
{
    return 0;
}
