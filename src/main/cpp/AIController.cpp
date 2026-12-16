#include "AIController.h"
using namespace std;

AIController::AIController(Company* c){
    company = c;
}

void AIController::takeTurn(std::vector<std::vector<std::unique_ptr<Province>>>& provinces){
    Province* bestProvince = findAvailableColonisationProvinces(provinces);
    if (bestProvince == nullptr) {
        cout << company->getName() << " found NO valid provinces!\n";
        return;
    }
    if(this->shouldColonise(bestProvince)){
        company->attemptColonise(*bestProvince, provinces);
    } else {
        cout << company->getName() << " chose not to colonise " << bestProvince->getName() << "\n";
    }
    company->endTurnUpdate();
}

Province* AIController::findAvailableColonisationProvinces(std::vector<std::vector<std::unique_ptr<Province>>>& provinces){
    std::vector<Province*> validTargets;

    if (company->getShips() > 0) {
        // Gather all unowned coastal provinces
        for (int y = 0; y < provinces.size(); ++y) {
            for (int x = 0; x < provinces[y].size(); ++x) {
                Province* prov = provinces[y][x].get();
                if (prov->isCoastal() && prov->getOwner() == nullptr) {
                    validTargets.push_back(prov);
                }
            }
        }
    } 
    if (validTargets.empty()) {
        std::vector<Province*> neighbours = company->getNeighbourProvinces();
        if (!neighbours.empty()) {
            for(int i =0;i<neighbours.size();i++){
                Province* prov = neighbours[i];
                if (prov->getOwner() == nullptr) {
                    validTargets.push_back(prov);                
                }
            }
        }
    }
    if (validTargets.empty()) {
        return nullptr;
    }
    Province* bestAvailableProvince = chooseBestProvince(validTargets);
    return bestAvailableProvince;
}

Province* AIController::chooseBestProvince(std::vector<Province*> validTargets){
    Province* bestTarget = nullptr;
    int bestScore = 0;

    for (Province* prov : validTargets) {
        // Prefer high-value, low-resistance provinces (especially with rivers!)
        int score = (prov->getValue() * 3) - prov->getStrength();
        score += (company->getMoney()/2); //TO DO: MOVE THIS TO SHOULD COLONISE
        score += (company->getPop()/2);
        if (prov->containsRiver()) score += 10;
        
        score += rand() % 6; // Small random jitter so AIs still feel unpredictable

        if (score > bestScore) {
            bestScore = score;
            bestTarget = prov;
        }
    }
    return bestTarget;
}

bool AIController::shouldColonise(Province* p){
    return true;
}

void AIController::moveAgent(Province *, Agent *)
{
}
