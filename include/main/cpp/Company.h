//
// Created by Bland on 20/8/2025.
//

#ifndef COMPANY_H
#define COMPANY_H

#include <vector>
#include <string>
#include <memory>
#include "Province.h"

class Company {
    private:
    std::string name;
    int money;
    int population;
    int workforce;
    int income;
    int ships;
    std::vector<Province*> ownedProvinces;
    std::vector<Province*> neighbourProvinces;

    bool canAffordColonisation(Province &p);

    void applyColonisation(Province &p);

    void expandColonisableFrontier(int y, int x, std::vector<std::vector<std::unique_ptr<Province>>>& provinces);

    public:
    Company(std::string nm);

    void displayStatus();

    std::string getName();

    int getShips();

    std::vector<Province*> getOwnedProvinces();

    std::vector<Province*> getNeighbourProvinces();

    void attemptColonise(int y, int x, std::vector<std::vector<std::unique_ptr<Province>>>& provinces);

    void updateIncome(int newIncome);

    void endTurnUpdate();
};

#endif //COMPANY_H