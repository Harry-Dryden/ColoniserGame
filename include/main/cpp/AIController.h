#ifndef AICONTROLLER_H
#define AICONTROLLER_H

#include "Company.h"
#include "Province.h"

class AIController{
    private:
    Company* company; //The company controlled

    Province* chooseProvinceToColonise(std::vector<std::vector<std::unique_ptr<Province>>>& provinces); //helper function to pick a province
    bool shouldColonise(Province* p); //helper function to decide if the province should be colonised

    public:
    AIController(Company* c); //constructor for the AI controller

    void takeTurn(std::vector<std::vector<std::unique_ptr<Province>>>& provinces); //called by game for the AI to take its turn
};

#endif