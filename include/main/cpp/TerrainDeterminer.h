#ifndef TERRAINDETERMINER_H
#define TERRAINDETERMINER_H

/**
 * Created by Harry on 03/09/25
 * contains TerrainKey struct (made up of two Terrains - left and above),
 * the TerrainKeyHash struct, which hashes the Terrain left and Terrain above from TerrainKey using XOR (to be commutative),
 * and the unordered_map of TerrainKeys and their respective possible terrains and each's chance as in int (which acts as a % chance)
 */

#include "Terrain.h"
#include <unordered_map>
#include <vector>

struct TerrainKey{
    Terrain left;
    Terrain above;

    bool operator==(const TerrainKey& otherTerrainKey) const {
        return (left == otherTerrainKey.left && above == otherTerrainKey.above) || 
        (left == otherTerrainKey.above && above == otherTerrainKey.left);
    }
};

struct TerrainKeyHash{
    size_t operator()(const TerrainKey& key) const {
        std::size_t intLeft = std::hash<int>{} (static_cast<int>(key.left));
        std::size_t intAbove = std::hash<int>{} (static_cast<int>(key.above));
        return intLeft ^ intAbove;
    }
};

//IMPORTANT NOTE - MAPGENERATOR DEFINES THE DEFAULT AS SEA. IF RANDOM SEA TILES ARE APPEARING, AN UNPLANNED COMBINATION OF TERRAINS (without a terrain key in the hasmap) IS OCCURING, and the hashmap should be updated.
std::unordered_map<TerrainKey, std::vector<std::pair<Terrain, int>>, TerrainKeyHash> const terrainRulesMap = {
    {TerrainKey{Terrain::Island, Terrain::Island}, {{Terrain::Sea, 90}, {Terrain::Island, 10} } }, 
    {TerrainKey{Terrain::Island, Terrain::Sea}, {{Terrain::Sea, 90}, {Terrain::Island, 10} } }, 
    
    {TerrainKey{Terrain::Sea, Terrain::Sea}, {{Terrain::Sea, 85}, {Terrain::Grassland, 10}, {Terrain::Wetland, 5} } },
    {TerrainKey{Terrain::Sea, Terrain::Grassland}, {{Terrain::Grassland, 95}, {Terrain::Sea, 5} } },
    {TerrainKey{Terrain::Sea, Terrain::Tundra}, {{Terrain::Tundra, 95}, {Terrain::Sea, 5} } },
    {TerrainKey{Terrain::Sea, Terrain::Forest}, {{Terrain::Forest, 95}, {Terrain::Sea, 5} } },
    {TerrainKey{Terrain::Sea, Terrain::Hills}, {{Terrain::Grassland, 75}, {Terrain::Hills, 20}, {Terrain::Sea, 5} } },
    {TerrainKey{Terrain::Sea, Terrain::Wetland}, {{Terrain::Wetland, 85}, {Terrain::Sea, 15} } },
    {TerrainKey{Terrain::Sea, Terrain::Desert}, {{Terrain::Desert, 95}, {Terrain::Sea, 5} } },
    {TerrainKey{Terrain::Sea, Terrain::Mountains}, {{Terrain::Grassland, 85}, {Terrain::Hills, 10}, {Terrain::Mountains, 5} } },

    {TerrainKey{Terrain::Grassland, Terrain::Grassland}, {{Terrain::Grassland, 86}, {Terrain::Forest, 8}, {Terrain::Hills, 2}, {Terrain::Desert, 1}, {Terrain::Tundra, 1} } },
    {TerrainKey{Terrain::Grassland, Terrain::Wetland}, {{Terrain::Wetland, 44}, {Terrain::Grassland, 44}, {Terrain::Hills, 2}, {Terrain::Forest, 10} } },
    {TerrainKey{Terrain::Grassland, Terrain::Forest}, {{Terrain::Forest, 40}, {Terrain::Grassland, 40}, {Terrain::Hills, 10}, {Terrain::Wetland, 10} } },
    {TerrainKey{Terrain::Grassland, Terrain::Tundra}, {{Terrain::Grassland, 50}, {Terrain::Tundra, 30}, {Terrain::Hills, 20} } },
    {TerrainKey{Terrain::Grassland, Terrain::Hills}, {{Terrain::Grassland, 70}, {Terrain::Hills, 30} } },
    {TerrainKey{Terrain::Grassland, Terrain::Desert}, {{Terrain::Grassland, 50}, {Terrain::Desert, 50} } },
    {TerrainKey{Terrain::Grassland, Terrain::Mountains}, {{Terrain::Hills, 75}, {Terrain::Grassland, 15}, {Terrain::Mountains, 5} } },

    {TerrainKey{Terrain::Wetland, Terrain::Wetland}, {{Terrain::Wetland, 65}, {Terrain::Grassland, 35} } },
    {TerrainKey{Terrain::Wetland, Terrain::Mountains}, {{Terrain::Wetland, 60}, {Terrain::Hills, 40} } },
    {TerrainKey{Terrain::Wetland, Terrain::Desert}, {{Terrain::Grassland, 80}, {Terrain::Hills, 20} } },
    {TerrainKey{Terrain::Wetland, Terrain::Forest}, {{Terrain::Wetland, 40}, {Terrain::Grassland, 20}, {Terrain::Forest, 40} } },
    {TerrainKey{Terrain::Wetland, Terrain::Tundra}, {{Terrain::Wetland, 30}, {Terrain::Tundra, 70} } },
    
    {TerrainKey{Terrain::Forest, Terrain::Forest}, {{Terrain::Forest, 70}, {Terrain::Grassland, 30} } },    
    {TerrainKey{Terrain::Forest, Terrain::Mountains}, {{Terrain::Forest, 40}, {Terrain::Hills, 50}, {Terrain::Mountains, 10} } },
    {TerrainKey{Terrain::Forest, Terrain::Tundra}, {{Terrain::Forest, 50}, {Terrain::Hills, 5}, {Terrain::Tundra, 45} } },
    {TerrainKey{Terrain::Forest, Terrain::Desert}, {{Terrain::Forest, 20}, {Terrain::Desert, 60}, {Terrain::Grassland, 20} } },

    {TerrainKey{Terrain::Tundra, Terrain::Tundra}, {{Terrain::Tundra, 65}, {Terrain::Forest, 25}, {Terrain::Grassland, 15} } },    
    {TerrainKey{Terrain::Tundra, Terrain::Mountains}, {{Terrain::Tundra, 45}, {Terrain::Hills, 50}, {Terrain::Mountains, 5} } },
    {TerrainKey{Terrain::Tundra, Terrain::Desert}, {{Terrain::Grassland, 80}, {Terrain::Hills, 20} } },    

    {TerrainKey{Terrain::Hills, Terrain::Hills}, {{Terrain::Grassland, 30}, {Terrain::Forest, 25}, {Terrain::Hills, 30}, {Terrain::Mountains, 15} } },
    {TerrainKey{Terrain::Hills, Terrain::Forest}, {{Terrain::Forest, 70}, {Terrain::Hills, 25}, {Terrain::Mountains, 5}, {Terrain::Grassland, 10} } },
    {TerrainKey{Terrain::Hills, Terrain::Wetland}, {{Terrain::Wetland, 70}, {Terrain::Hills, 25}, {Terrain::Mountains, 5} } },
    {TerrainKey{Terrain::Hills, Terrain::Tundra}, {{Terrain::Tundra, 70}, {Terrain::Hills, 25}, {Terrain::Mountains, 5} } },
    {TerrainKey{Terrain::Hills, Terrain::Mountains}, {{Terrain::Hills, 50}, {Terrain::Mountains, 30}, {Terrain::Forest, 20} } },
    {TerrainKey{Terrain::Hills, Terrain::Desert}, {{Terrain::Hills, 25}, {Terrain::Desert, 75} } },

    {TerrainKey{Terrain::Mountains, Terrain::Mountains}, {{Terrain::Hills, 30}, {Terrain::Mountains, 65}, {Terrain::Forest, 5} } },
    {TerrainKey{Terrain::Mountains, Terrain::Desert}, {{Terrain::Hills, 50}, {Terrain::Desert, 15}, {Terrain::Mountains, 5} } },

    {TerrainKey{Terrain::Desert, Terrain::Desert}, {{Terrain::Desert, 80}, {Terrain::Grassland, 20} } },
};
#endif