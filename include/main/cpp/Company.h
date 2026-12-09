//
// Created by Bland on 20/8/2025.
//

#ifndef COMPANY_H
#define COMPANY_H

#include <vector>
#include <string>
#include <memory>
#include <algorithm>
#include "Province.h"

class Company {
    private:
    std::string name;
    char nameChar;
    int money;
    int population;
    int workforce;
    int income;
    int ships;
    std::vector<Province*> ownedProvinces;
    std::vector<Province*> neighbourProvinces;

    bool canAffordColonisation(Province &p);

    bool provinceEligibilityCheck(Province &p);

    void applyColonisation(Province &p);

    void expandColonisableFrontier(Province &p, std::vector<std::vector<std::unique_ptr<Province>>>& provinces);

    public:
    Company(std::string nm, char nmc);

    void displayStatus();

    std::string getName();

    char getNameChar();

    int getShips();

    int getMoney();

    int getPop();

    std::vector<Province*> getOwnedProvinces();

    std::vector<Province*> getNeighbourProvinces();

    void attemptColonise(Province &p, std::vector<std::vector<std::unique_ptr<Province>>>& provinces);

    void updateIncome(int newIncome);

    void endTurnUpdate();
};

#endif //COMPANY_H