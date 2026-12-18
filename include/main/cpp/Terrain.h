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

//Strength and value work on a 100 point scale for the ai to determine their usefulness alongside the empirical cohesian

inline int terrainToStrength(Terrain terrain){
    int strength=0;
    switch(terrain){
        case Terrain::Sea:          strength = 999; break; //sea doesn't follow the rule because the ai shouldn't try to colonise it
        case Terrain::Coast:        strength = 10; break;
        case Terrain::Island:       strength = 10; break;
        case Terrain::Grassland:    strength = 20; break;
        case Terrain::Forest:       strength = 40; break;
        case Terrain::Wetland:      strength = 40; break;
        case Terrain::Desert:       strength = 60; break;
        case Terrain::Tundra:       strength = 60; break;
        case Terrain::Hills:        strength = 60; break;
        case Terrain::Mountains:    strength = 100; break; //mountains are the most difficult to colonise and this is reflected here
    }
    return strength;
}

inline int terrainToValue(Terrain terrain){
    int value=0;
    switch(terrain){
        case Terrain::Sea:          value = 0; break;
        case Terrain::Coast:        value = 50; break; //coasts are good for ports but don't have the same broad usefulness
        case Terrain::Island:       value = 10; break;
        case Terrain::Grassland:    value = 100; break; //grassland has a relatively high value due to it being important for farms
        case Terrain::Forest:       value = 80; break; //forests also have a relatively high value due to wood
        case Terrain::Wetland:      value = 50; break; //wetlands are acceptable but grassland is better
        case Terrain::Desert:       value = 60; break; //deserts are decent if thats the place you are but shouldn't be prioritised
        case Terrain::Tundra:       value = 60; break; //tundra are similar to deserts
        case Terrain::Hills:        value = 70; break; //hills are important for stone and protection but don't offer good fertility
        case Terrain::Mountains:    value = 80; break; //mountains hold the most value but the ai should prioritise other things first
    }
    return value;
}

#endif