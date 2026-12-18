//
// Created by Bland on 20/8/2025.
//

#ifndef COMPANY_H
#define COMPANY_H

#include <vector>
#include <string>
#include <memory>
#include <algorithm>
#include <unordered_set>
#include "Agent.h"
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
    int foodSurplus;
    int foodGain;

    //company starting pos, used when spawning things in
    Province* startingProvince;

    std::vector<Province*> ownedProvinces;
    std::unordered_set<Province*> neighbourProvinces;
    std::unordered_set<Province*> discoveredProvinces;
    std::vector<std::unique_ptr<Agent>> companyAgents;

    bool canAffordColonisation(Province &p);

    void applyColonisation(Province &p);

    void expandColonisableFrontier(Province &p, std::vector<std::vector<std::unique_ptr<Province>>>& provinces);

    public:
    Company(std::string nm, char nmc, Province* startProv, std::vector<std::vector<std::unique_ptr<Province>>>& provinces);

    void displayStatus();

    std::string getName();

    char getNameChar();

    int getShips();

    int getMoney();

    int getIncome();

    int getPop();

    int getWorkforce();

    int getFoodSurplus();

    int getFoodGain();

    std::vector<Province*> getOwnedProvinces();

    std::unordered_set<Province*> getNeighbourProvinces();

    std::unordered_set<Province*> getDiscoveredProvinces();

    void revealAroundProvince(Province *centreProv, std::vector<std::vector<std::unique_ptr<Province>>>& provinces, int radius);

    bool hasDiscovered(Province* prov);

    bool canCurrentlySee(Province* prov);

    void addAgent(AgentTypes type, Province* location);

    std::vector<std::unique_ptr<Agent>>& getAgents();

    bool provinceEligibilityCheck(Province &p);

    void attemptColonise(Province &p, std::vector<std::vector<std::unique_ptr<Province>>>& provinces);

    void seeAgents();

    void moveAgent(Agent* agent, Province* targetProvince, std::vector<std::vector<std::unique_ptr<Province>>>& provinces);

    void updateIncome(int newIncome);

    void endTurnUpdate();
};

#endif //COMPANY_H