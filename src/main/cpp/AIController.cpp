#include "AIController.h"

AIController::AIController(Company* c){
    company = c;
}

void AIController::takeTurn(std::vector<std::vector<std::unique_ptr<Province>>>& provinces){
    Province* bestProvince = this->chooseProvinceToColonise(provinces);
    if(this->shouldColonise(bestProvince)){
        company->attemptColonise(*bestProvince, provinces);
    }
    company->endTurnUpdate();
}

Province* AIController::chooseProvinceToColonise(std::vector<std::vector<std::unique_ptr<Province>>>& provinces){
    if (company->getShips()>0){ //can choose a coastal province - for now, pursues this
        while(true){
            int randomY = rand() % provinces.size();
            int randomX = rand() % provinces[randomY].size();
            if(provinces[randomY][randomX]->isCoastal()){
                Province &randCoastalProv = *provinces[randomY][randomX];
                return &randCoastalProv;
            }
        }
    } else {
        auto neighbours = company->getNeighbourProvinces();
        if (neighbours.empty()) {
            return nullptr;  // or some fallback
        } else {
            int randomProv = rand() % neighbours.size();
            return neighbours[randomProv];
        }
    }
}

bool AIController::shouldColonise(Province* p){
    return true;
}