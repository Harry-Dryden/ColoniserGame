#ifndef AGENT_H
#define AGENT_H

#include "AgentTypes.h"
#include "Province.h"
#include <vector>
#include <memory>

class Company;

/**
 * Agents are abstractions the player can move around
 * The first implented will be an explorer, which helps discover provinces
 */

class Agent{
    protected:
    Company* owner;
    AgentTypes type;
    int moveTiles;
    bool actionDone;

    Province* location;

    public:
    Agent(AgentTypes agentType, Company* company, Province* tile);

    void endAgentTurn();

    Company* getOwner();
    void setOwner(Company* company);

    AgentTypes getType();
    std::string getTypeStr();
    void setType(AgentTypes agentType);

    bool hasActionDone();
    void completedAction(bool action);

    int movesRemaining();
    void movedTiles(int tilesMoved);
    bool canAgentMove(int tiles);

    bool isOnShip();

    std::vector<Province*> moveAgent(Province* targetProv, const std::vector<std::vector<std::unique_ptr<Province>>>& provinces);
    Province* getAgentLocation();
};

#endif