//
// Created by Bland on 20/8/2025.
//

#ifndef PROVINCE_H
#define PROVINCE_H

#include <string>
#include <vector>
#include "Terrain.h"
#include "TerrainGoods.h"
#include "Config.h"
class Company;
class Good;

//represents a province on the game map
class Province {
    private:
    std::string name;
    int yPos;
    int xPos;
    bool colonised; //is the province already taken?
    bool coastal; //is the province coastally colonisable?
    Terrain terrain; //terrain from the enum
    Company* owner; //the Company which controls the province
    std::vector<Good*> potentialGoods;
    Good* tradeGood; //the Goods of the province
    int strength; //dictates difficulty to take or colonise
    int population; //the population of the province
    int economicVal; //potential economic value (redevlop to be based on trade good and population)
    int taxIncome;
    int productionIncome;
    int income; //realised economic income, based on potential economic value, trade good and population

    int taxEfficiency;
    int productionEfficiency;

    public:
    Province(std::string nm, int y, int x, int stren, int val, Terrain terr); //province 

    void coloniseProvince(Company* coloniser, bool firstProv); //essentially a second constructor for when a province is colonised

    void displayInfo();

    std::string getName();

    int getYPos();

    int getXPos();

    Company* getOwner();

    bool isColonised();

    bool isCoastal();

    void setColonisable(bool canBeColonised);

    int getStrength();

    int getIncome();

    int getPopulation();

    Terrain getTerrain();

    void updatePopulation();

    void setPopulation(int pop);

    void addPopulation(int pop);

    void setTradeGood(Good* newGood);

    void updateIncome();
};

#endif