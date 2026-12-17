#include "AIController.h"
using namespace std;

AIController::AIController(Company* c){
    aiCompany = c;
}

void AIController::takeTurn(std::vector<std::vector<std::unique_ptr<Province>>>& provinces){
    moveAgents(provinces);
    Province* bestProvince = findAvailableColonisationProvinces(aiCompany->getDiscoveredProvinces());
    if (bestProvince != nullptr) {
        if(this->shouldColonise(bestProvince)){
            aiCompany->attemptColonise(*bestProvince, provinces);
        } else {
            cout << aiCompany->getName() << " chose not to colonise " << bestProvince->getName() << "\n";
        }
    }
    aiCompany->endTurnUpdate();
}

Province* AIController::findAvailableColonisationProvinces(const std::unordered_set<Province*>& discoveredProvinces){
    std::vector<Province*> validTargets;
    
    //If we have ships, we can look for unowned coastal provinces that may be seperate
    if (aiCompany->getShips() > 0) {
        for (Province* prov : discoveredProvinces) {
            if (prov != nullptr && prov->isCoastal() && prov->getOwner() == nullptr) {
                validTargets.push_back(prov);
            }
        }
    }
    //Else, fall back on looking for neighbouring provinces
    if (validTargets.empty()) {
        const std::unordered_set<Province*>& neighbours = aiCompany->getNeighbourProvinces();
        for (Province* prov : neighbours) {
            if (prov != nullptr && prov->getOwner() == nullptr) {
                validTargets.push_back(prov);
            }
        }
    }
    //If we've found nothing, return null
    if (validTargets.empty()) {
        return nullptr;
    }
    //Now choose the best of the available provinces and return it
    Province* bestAvailableProvince = chooseBestProvince(validTargets);
    return bestAvailableProvince;
}

Province* AIController::chooseBestProvince(std::vector<Province*> validTargets){
    Province* bestTarget = nullptr;
    int bestScore = -99;

    for (Province* prov : validTargets) {
        // Prefer high-value, low-resistance provinces (especially with rivers!)
        int score = (prov->getValue() * 3) - prov->getStrength();
        score += (aiCompany->getMoney()/2); //TO DO: MOVE THIS TO SHOULD COLONISE
        score += (aiCompany->getPop()/2);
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

void AIController::moveAgents(std::vector<std::vector<std::unique_ptr<Province>>>& provinces)
{
    int maxY = static_cast<int>(provinces.size()) - 1;
    int maxX = static_cast<int>(provinces[0].size()) - 1;
    for(const auto& agent : aiCompany->getAgents()){
        if(agent->movesRemaining()<=0) continue; 

        Province* currentProv = agent->getAgentLocation();
        if (currentProv == nullptr) continue;

        int moves = agent->movesRemaining();
        Province* bestTarget = nullptr;

        //AI logic - where do I want to walk my agent? Goes here
        if (aiCompany->getOwnedProvinces().empty()) {
            int driftY = (rand() % 2) - 1; // -1 to +1 steps North/South
            int eastSteps = std::max(1, moves - std::abs(driftY)); // Remaining moves go East

            int targetX = std::clamp(currentProv->getXPos() + eastSteps, 0, maxX);
            int targetY = std::clamp(currentProv->getYPos() + driftY, 0, maxY);
            bestTarget = provinces[targetY][targetX].get();
        } 
        else {
            bestTarget = findExplorationTarget(agent.get(), provinces);
        }
        if (bestTarget != nullptr) {
            aiCompany->moveAgent(agent.get(), bestTarget, provinces);
        }
    }
}

Province *AIController::findExplorationTarget(Agent *agent, std::vector<std::vector<std::unique_ptr<Province>>> &provinces)
{
    int maxY = static_cast<int>(provinces.size()) - 1;
    int maxX = static_cast<int>(provinces[0].size()) - 1;
    int patrolRadius = 5;

    std::vector<Province*> frontierTargets;
    //look for unexplored places on our border
    for (Province* borderProv : aiCompany->getNeighbourProvinces()) {
        if (borderProv == nullptr) continue;

        for (int offsetY = -patrolRadius; offsetY <= patrolRadius; ++offsetY) {
            for (int offsetX = -patrolRadius; offsetX <= patrolRadius; ++offsetX) {
                int targetX = borderProv->getXPos() + offsetX;
                int targetY = borderProv->getYPos() + offsetY;

                if (targetX >= 0 && targetX <= maxX && targetY >= 0 && targetY <= maxY) {
                    Province* candidate = provinces[targetY][targetX].get();
                    if (!aiCompany->hasDiscovered(candidate) && candidate->getTerrain() != Terrain::Sea) {
                        frontierTargets.push_back(candidate);
                    }
                }
            }
        }
    }
    if (!frontierTargets.empty()) {
        return frontierTargets[rand() % frontierTargets.size()];
    }
    //Wandering fallback if everything around the settlement is explored
    Province* agentLocation = agent->getAgentLocation();
    int moves = agent->movesRemaining();
    int randomX = std::clamp(agentLocation->getXPos() + ((rand() % (moves * 2 + 1)) - moves), 0, maxX);
    int randomY = std::clamp(agentLocation->getYPos() + ((rand() % (moves * 2 + 1)) - moves), 0, maxY);
    return provinces[randomY][randomX].get();
}
