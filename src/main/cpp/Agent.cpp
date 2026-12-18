#include "Agent.h"

Agent::Agent(AgentTypes agentType, Company *company, Province *tile)
{
    type = agentType;
    owner = company;
    location = tile;
    moveTiles = agentTypeToIntMoves(type);
    actionDone = false;
}

void Agent::endAgentTurn()
{
    moveTiles = agentTypeToIntMoves(type);
    actionDone = false;    
}

Company *Agent::getOwner()
{
    return owner;
}

void Agent::setOwner(Company *company)
{
    owner = company;
}

AgentTypes Agent::getType()
{
    return type;
}

std::string Agent::getTypeStr()
{
    std::string typeStr = agentTypeToString(type);
    return typeStr;
}

void Agent::setType(AgentTypes agentType)
{
    type = agentType;
}

bool Agent::hasActionDone()
{
    return actionDone;
}

void Agent::completedAction(bool action)
{
    actionDone = action;
}

int Agent::movesRemaining()
{
    return moveTiles;
}

void Agent::movedTiles(int tilesMoved)
{
    moveTiles-=tilesMoved;
}

bool Agent::canAgentMove(int tiles)
{
    if(moveTiles>=tiles){
        return true;
    } else {
        return false;
    }
}

bool Agent::isOnShip()
{
    return (location->getTerrain()==Terrain::Sea);
}

std::vector<Province*> Agent::moveAgent(Province* targetProv, const std::vector<std::vector<std::unique_ptr<Province>>>& provinces)
{
    std::vector<Province*> visitedProvinces;
    int targetY = targetProv->getYPos();
    int targetX = targetProv->getXPos();
    int currentY = location->getYPos();
    int currentX = location->getXPos();
    while (moveTiles > 0 && (currentX != targetX || currentY != targetY)) {
        int diffX = targetX-currentX;
        int diffY = targetY-currentY;
        if(std::abs(diffX) >= std::abs(diffY)){
            if (currentX != targetX) {
                currentX += (currentX < targetX) ? 1 : -1;
            } else if (currentY != targetY) {
                currentY += (currentY < targetY) ? 1 : -1;
            }
        } else {
            if (currentY != targetY) {
                currentY += (currentY < targetY) ? 1 : -1;
            } else if (currentX != targetX) {
                currentX += (currentX < targetX) ? 1 : -1;      
            }      
        }
        moveTiles -= 1;

        Province* steppedProv = provinces[currentY][currentX].get();
        location = steppedProv;
        visitedProvinces.push_back(steppedProv);
    }
    return visitedProvinces;
}

Province *Agent::getAgentLocation()
{
    return location;
}
