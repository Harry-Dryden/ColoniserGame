#include "Province.h"
#include "Config.h"
#include "Company.h"
#include <iostream>
#include "Goods.h"

using namespace std;

Province::Province(string nm, int y, int x, int stren, int val, float elevation, Terrain terr)
    : name(nm), yPos(y), xPos(x), colonised(false), coastal(false), river(false), strength(stren), economicVal(val), height(elevation), terrain(terr),
    owner(nullptr), isTown(false), tradeGood(&Goods::goods.at(0)), population(0), income(0), taxEfficiency(1), productionEfficiency(1){}

void Province::coloniseProvince(Company* coloniser, bool firstProv){
    population = 10;
    if(firstProv){population+=Config::STARTING_POPULATION;} //if this is the first province, add the starting population of a company
    if(tradeGood == &Goods::goods.at(0)){
        auto potentialGoods = TerrainGoods::getPotentialGoods(terrain);
        if (!potentialGoods.empty()) {
            int randomIndex = rand() % potentialGoods.size();
            int goodId = potentialGoods[randomIndex];
            tradeGood = &Goods::goods.at(goodId);
        } else {
            std::cerr << "No potential goods for terrain in province "
            << name << std::endl;
            tradeGood = &Goods::goods.at(0); // fallback "None"
        }
    }
    owner = coloniser;
    colonised = true;
    this->updateIncome();
}

void Province::displayInfo(){ //displays basic information about the province, which changes when it is colonised
    cout << "Province: " << name
         << " | Terrain: " << terrainToString(terrain);
    if (colonised == false){
        cout << " | Strength: " << strength
             << " | Potential Value: " << economicVal
             << endl;
    }
    else{
        cout << " | Trade Good: " << tradeGood->getName()
             << " | Population : " << population
             << " | Province Income: " << income
             << " | Owner: " << (owner ? owner->getName() : "None")
             << endl;
    }
}

std::string Province::getName(){ //getter for province name (returns std::string)
    return name;
}

int Province::getYPos(){
    return yPos;
}

int Province::getXPos(){
    return xPos;
}

Company* Province::getOwner(){ //getter for province owner (returns Company*)
    return owner;
}

bool Province::isColonised(){ //getter for wether province is colonised (returns bool - true if it is owned)
    return colonised;
}

bool Province::isCoastal(){ //getter for wether province is colonisable (returns bool - true if it is colonisable)
    return coastal;
}

void Province::setCoastal(bool isCoastal){
    coastal = isCoastal;
}

int Province::getStrength(){ //getter for province's strength (returns int)
    return strength;
}

int Province::getValue()
{
    return economicVal;
}

int Province::getIncome(){ //getter for province's income(returns int)
    return income;
}

int Province::getPopulation(){ //getter for province population (returns int)
    return population;
}

Terrain Province::getTerrain(){ //getter for province terrain (returns Terrain)
    return terrain;
}

void Province::setTerrain(Terrain newTerrain){ //setter for province terrain
    terrain = newTerrain;
    strength = terrainToStrength(newTerrain);
    economicVal = terrainToValue(newTerrain);
    if(terrain==Terrain::Coast || terrain==Terrain::Island){
        setCoastal(true);
    } else {
        setCoastal(false);
    }
}

float Province::getHeight(){
    return height;
}

bool Province::containsRiver()
{
    return river;
}

void Province::nowRiver(bool bRiver)
{
    river = bRiver;
}

void Province::updatePopulation(){ //if province is owned, this updates the population within it
    population+=(population*Config::POPULATION_GROWTH_FACTOR); //rate of 2% growth - obviously needs to be tested, and eventually each province wants a population cap
}

void Province::setPopulation(int pop){ //sets the new population of the province - probably only for use when province is colonised, rest should be dynamic
    population = pop;
}

void Province::addPopulation(int pop){ //adds to the existing population of the province
    population += pop;
}

void Province::setTradeGood(Good* newGood){
    tradeGood = newGood;
}

int Province::getFoodProduction()
{
    int foodConsumed = (population*Config::FOOD_CONSUMED_PER_POP);
    foodProduction= -foodConsumed;
    if(isTown){
        return foodProduction;
    } else {
        float rawProduction;
        float terrainFactor = 1.0f;
        float goodProducesFood = tradeGood->getFood();
        if(terrain == Terrain::Grassland){
            terrainFactor = 2.0f;
        }
        if (river) {
            terrainFactor += 2.0f; //river is powerful for food - perhaps change to fertility scale?
        }
        if (goodProducesFood == 0.0f && terrain != Terrain::Mountains) {
            rawProduction = 1.0f * terrainFactor;
        } else {
            rawProduction = goodProducesFood*terrainFactor;
        }
        float productionPerPopulation = rawProduction * (static_cast<float>(population) / 10.0f);
        foodProduction += static_cast<int>(productionPerPopulation);
    }
    return foodProduction;
}

Good *Province::getTradeGood()
{
    return tradeGood;
}

void Province::updateIncome(){ //updates the economic value of the province
    float pop = static_cast<float>(population);

    float rawTax = (pop / Config::TAX_FACTOR) * taxEfficiency;

    float baseProduction = (economicVal / 10.0f) + static_cast<float>(tradeGood->getValue());
    if (river) {
        baseProduction += 2.0f;
    }

    float rawProduction = baseProduction * (pop / Config::PRODUCTION_FACTOR) * productionEfficiency;

    taxIncome = static_cast<int>(rawTax);
    productionIncome = static_cast<int>(rawProduction);
    income = (taxIncome + productionIncome)- Config::PROVINCE_UPKEEP; //new colonies will make a slight loss
}