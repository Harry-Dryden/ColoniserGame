#include "MapGenerator.h"
#include "TerrainDeterminer.h"
#include <iostream>
#include <algorithm>

std::vector<std::vector<std::unique_ptr<Province>>> MapGenerator::generate(int width, int height){ //generate the map which is a vector of vector of unqiue pointers to provinces. takes in the desired int width and int height of the map
    std::vector<std::vector<std::unique_ptr<Province>>> grid(height);
    for(int y=0; y<height; ++y){
        grid[y].resize(width);//resize the current y level according to the width
        for(int x=0; x<width; ++x){
            std::string provName = "Province_" + std::to_string(y) + "_" + std::to_string(x); //create province name based on the Y and the X - wants changing later to more realistic names
            Terrain prevTerrainX; //the previous terrain to the left
            Terrain prevTerrainY; //the previous terrain above
            Terrain newTerrain; //the terrain for this province
            int distanceToEdge = std::min(x, y); //determins how far from the edge the province is, for creating a sea bias
            int seaBias=0;
            if(distanceToEdge<=5){seaBias=((5-distanceToEdge)*15);}; //seaBias gets weaker further into the map, then disappears 5 provinces in
            if (distanceToEdge==0){
                newTerrain=Terrain::Sea;
            } else {
                prevTerrainX = grid[y][x-1]->getTerrain();
                prevTerrainY = grid[y-1][x]->getTerrain();
                TerrainKey previousTerrains{prevTerrainX, prevTerrainY}; //create a TerrainKey for the hash
                auto mapIterator = terrainRulesMap.find(previousTerrains); //use the TerrainKey and the unordered map of terrain possibilites to find the suitable terrains
                if( mapIterator != terrainRulesMap.end()) { //if the mapIterator is a suitable set of terrains
                    auto& terrainWeightVector = mapIterator->second; //get the second part of the mapIterator, which is the possible terrains for this combination
                    std::vector<std::pair<Terrain,int>> adjustedWeights = terrainWeightVector; //create a local copy for adjusting weights
                    if(seaBias>0){
                        int totalWeight=0;
                        for(auto& possibleTerrain : adjustedWeights){
                            if(possibleTerrain.first==Terrain::Sea){
                                possibleTerrain.second += seaBias;
                            }
                            totalWeight+=possibleTerrain.second;
                        }
                        for(auto& possibleTerrain : adjustedWeights){
                            possibleTerrain.second = static_cast<int>( (possibleTerrain.second * 100.0) / totalWeight );
                        }
                    }
                    int possibiltyRoll = (rand() % 100)+1;
                    int runningSum =0;
                    for (auto& possibleTerrain : adjustedWeights){ //go through the vector of possible terrains until the possibiltyRoll lands in the runningSum
                        runningSum+= possibleTerrain.second;
                        if(runningSum>=possibiltyRoll){
                            newTerrain = possibleTerrain.first; //set the new terrain to the selected terrain
                            break;
                        }
                    }
                } else { newTerrain = Terrain::Sea;} //default for errors
            }
            int strength = terrainToStrength(newTerrain);
            int value = terrainToValue(newTerrain); //default value - same as above
            grid[y][x] = std::make_unique<Province>(provName, y, x, strength, value, newTerrain);
        }
    }
    return grid;
}