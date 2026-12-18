#include "TerrainGoods.h"
#include <unordered_map>

namespace TerrainGoods{
    const std::unordered_map<Terrain, std::vector<int>> terrainGoods = { //map of different terrains and a vector of the goods they can hold
        {Terrain::Coast, {1,2}}, // grain or fish
        {Terrain::Island, {2,3}}, // fish or livestock
        {Terrain::Grassland, {1,3}}, // grain or livestock
        {Terrain::Wetland, {2,12}}, // fish or peat
        {Terrain::Forest, {8,11}}, //wood or fiber
        {Terrain::Desert, {3,4}}, // livestock or spices
        {Terrain::Tundra, {2,9}}, //fish and furs
        {Terrain::Hills, {3,5,10,13}}, // livestock or iron or stone or wool
        {Terrain::Mountains, {5,6,7,10,14}}, // iron or gold or gems or stone or coal
    };

    const std::vector<int> getPotentialGoods(Terrain terrain){ //getter for the potential goods of a terrain
        auto search = terrainGoods.find(terrain);
        if (search == terrainGoods.end()){
            return{}; //terrain not found
        }
        return search->second; //return the vector of potential goods (vector of ints for each good's id)
    }
}