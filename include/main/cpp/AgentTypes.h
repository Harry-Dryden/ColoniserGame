#ifndef AGENTTYPES_H
#define AGENTTYPES_H

#include <string>

enum class AgentTypes{
    Explorer,
};

inline std::string agentTypeToString(AgentTypes agent){
        switch (agent) {
        case AgentTypes::Explorer:  return "Explorer";
        default:                    return "Unknown";
    }
}

inline int agentTypeToIntMoves(AgentTypes agent){
        switch (agent) {
        case AgentTypes::Explorer:  return 5;
        default:                    return 0;
    }
}

#endif