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
    //look for neighbouring provinces
    const auto& owned = aiCompany->getOwnedProvinces();
    if (!owned.empty()) {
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

Province* AIController::chooseBestProvince(const std::vector<Province*>& validTargets){
    Province* bestTarget = nullptr;
    int bestScore = -999999;

    for (Province* prov : validTargets) {
        // Prefer high-value, low-resistance provinces (especially with rivers!)
        int score = scoreProvince(prov);
        if (score > bestScore) {
            bestScore = score;
            bestTarget = prov;
        }
    }
    return bestTarget;
}

int AIController::scoreProvince(Province *prov)
{
    if (prov == nullptr) return -999999;
    
    const auto& owned = aiCompany->getOwnedProvinces();
    bool isFirstColony = owned.empty();

    //value and strength of provinces sit in a range between 0 and 100
    //the scores here can be modified out of that range but use that as a baseline
    //economic score
    int economicScore = prov->getValue();
    if (prov->containsRiver()){
        economicScore+=25; //rivers are better
    }
    if (isFirstColony && prov->isCoastal()){
        economicScore+=50; //preferable to have the first province be coastal (maybe for some people it isn't?)
    }

    //ease of colonisation
    int goldCost = prov->getStrength() + Config::BASE_INVESTMENT;
    int manpowerCost = prov->getStrength() / Config::MANPOWER_FACTOR;
    //if we can't afford the costs, penalise the score heavily
    if (aiCompany->getMoney() < goldCost || aiCompany->getWorkforce() < manpowerCost) {
        return -50000;
    }
    //the province gets a higher score if it costs less of our gold and workforce
    float goldRatio = 1.0f - (static_cast<float>(goldCost) / static_cast<float>(aiCompany->getMoney()));
    float workforceRatio = 1.0f - (static_cast<float>(manpowerCost) / static_cast<float>(aiCompany->getWorkforce()));
    int affordabilityScore = static_cast<int>(((goldRatio + workforceRatio) * 0.5f) * 100.0f);    
    
    //adjacency to our provinces
    int ownedNeighbors = 0;
    for (Province* myProv : owned) {
        int dist = std::abs(myProv->getXPos() - prov->getXPos()) 
                 + std::abs(myProv->getYPos() - prov->getYPos());
        if (dist == 1) {
            ownedNeighbors++;
        }
    }
    int cohesionScore = ownedNeighbors * 25; //goes up to 100 to match the other scores

    //strategic weights (can add different options here later)
    //a first colony has different priorities than later ones
    float economyWeight       = isFirstColony ? 0.6f : 1.5f;
    float affordabilityWeight = isFirstColony ? 1.4f : 0.8f;
    float cohesionWeight      = isFirstColony ? 0.0f : 1.2f;

    int totalScore = static_cast<int>(
        (economicScore * economyWeight) +
        (affordabilityScore * affordabilityWeight) +
        (cohesionScore * cohesionWeight)
    );

    //small random jitter
    totalScore += (rand() % 11);

    return totalScore;
}

bool AIController::shouldColonise(Province* prov){
    int goldCost = prov->getStrength() + Config::BASE_INVESTMENT;
    int manpowerCost = prov->getStrength() / Config::MANPOWER_FACTOR;
    //if we can't afford the costs, penalise the score heavily
    if (aiCompany->getMoney() < goldCost || aiCompany->getWorkforce() < manpowerCost) {
        return false;
    }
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
