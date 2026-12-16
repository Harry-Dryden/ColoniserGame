#ifndef TERRAIN_H
#define TERRAIN_H

enum class Terrain{ //terrain to be used
    Sea,
    Coast,
    Island,
    Grassland,
    Forest,
    Wetland,
    Desert,
    Tundra,
    Hills,
    Mountains
};

inline std::string terrainToString(Terrain terrain){
        switch (terrain) {
        case Terrain::Sea:       return "Sea";
        case Terrain::Coast:     return "Coast";
        case Terrain::Island:    return "Island";
        case Terrain::Grassland: return "Grassland";
        case Terrain::Forest:    return "Forest";
        case Terrain::Wetland:   return "Wetland";
        case Terrain::Desert:    return "Desert";
        case Terrain::Tundra:    return "Tundra";
        case Terrain::Hills:     return "Hills";
        case Terrain::Mountains: return "Mountains";
        default:                 return "Unknown";
    }
}

inline char terrainToSymbol(Terrain terrain){
    char symbol;
    switch(terrain){
        case Terrain::Sea:          symbol = '~'; break;
        case Terrain::Coast:        symbol = '#'; break;
        case Terrain::Island:       symbol = 'o'; break;
        case Terrain::Grassland:    symbol = '"'; break;
        case Terrain::Forest:       symbol = 'T'; break;
        case Terrain::Wetland:      symbol = 'i'; break;           
        case Terrain::Desert:       symbol = '.'; break;
        case Terrain::Tundra:       symbol = '*'; break;   
        case Terrain::Hills:        symbol = '^'; break;
        case Terrain::Mountains:    symbol = 'M'; break;
    }
    return symbol;
}

inline int terrainToStrength(Terrain terrain){
    int strength=0;
    switch(terrain){
        case Terrain::Sea:          strength = 999; break;
        case Terrain::Coast:        strength = 40; break;
        case Terrain::Island:       strength = 60; break;
        case Terrain::Grassland:    strength = 60; break;
        case Terrain::Forest:       strength = 80; break;
        case Terrain::Wetland:      strength = 100; break;
        case Terrain::Desert:       strength = 120; break;
        case Terrain::Tundra:       strength = 120; break;
        case Terrain::Hills:        strength = 80; break;
        case Terrain::Mountains:    strength = 200; break;
    }
    return strength;
}

inline int terrainToValue(Terrain terrain){
    int value=0;
    switch(terrain){
        case Terrain::Sea:          value = 0; break;
        case Terrain::Coast:        value = 1; break;
        case Terrain::Island:       value = 1; break;
        case Terrain::Grassland:    value = 3; break;
        case Terrain::Forest:       value = 3; break;
        case Terrain::Wetland:      value = 3; break;
        case Terrain::Desert:       value = 4; break;
        case Terrain::Tundra:       value = 4; break;
        case Terrain::Hills:        value = 2; break;
        case Terrain::Mountains:    value = 4; break;
    }
    return value;
}

#endif