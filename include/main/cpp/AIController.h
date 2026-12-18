#ifndef AICONTROLLER_H
#define AICONTROLLER_H

#include "Company.h"
#include "Province.h"
#include <iostream>

class AIController{
    private:
    Company* aiCompany; //The company controlled

    Province* findAvailableColonisationProvinces(const std::unordered_set<Province*>& discoveredProvinces); //helper function to pick a province

    Province* chooseBestProvince(const std::vector<Province*>& validTargets);

    int scoreProvince(Province* prov);

    bool shouldColonise(Province* p); //helper function to decide if the province should be colonised

    void moveAgents(std::vector<std::vector<std::unique_ptr<Province>>>& provinces);

    Province* findExplorationTarget(Agent* agent, std::vector<std::vector<std::unique_ptr<Province>>>& provinces);

    public:
    AIController(Company* c); //constructor for the AI controller

    void takeTurn(std::vector<std::vector<std::unique_ptr<Province>>>& provinces); //called by game for the AI to take its turn
};

#endif