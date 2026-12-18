//
// Created by Bland on 20/8/2025.
//

#ifndef GAME_H
#define GAME_H

#include <vector>
#include <string>
#include <memory>
#include "raylib.h"
#include "Company.h"
#include "Province.h"
#include "Terrain.h"
#include "AIController.h"
#include "MapGenerator.h"

enum GameState {
    NAME_ENTRY,
    MENU,
    OUR_COUNTRY,
    PROVINCE_MAP,
    CURRENT_COUNTRIES,
};

class Game {
    private:
    std::vector<std::unique_ptr<Company>> companies;
    Company* playerCompany;
    std::vector<std::unique_ptr<AIController>> aiControllers;
    std::vector<std::vector<std::unique_ptr<Province>>> provinces;
    int turn;
    
    GameState state;
    Camera2D mapCamera = { 0 };
    Province* selectedProvince = nullptr;
    Agent* selectedAgent = nullptr;

    bool debugMapReveal = false; //debug option for checking on AI

    void drawTopBar();
    void drawSelectionPanel();
    bool drawButton(Rectangle bounds, const char* text, bool enabled = true);

    public:
    Game(std::string playerName);

    void initGame();

    bool run();

    std::vector<std::pair<int,int>> setCompanyStartPositions(int mapHeight, int minGap, int xGap, int compCount); //TO DO: these are all configs - remove params

    void displayTurn();

    int displayOptionMenu();

    void showColonisableProvinces();

    void showOurProvinces();

    void showMap();

    void drawAgents(float startX, float startY);

    void handleMapSelection(float startX, float startY);

    Agent* handleAgentSelection(Province* clickedProv);

    Color getTerrainColour(Terrain t);

    void handleColonisation();

    void turnUpdate();
};



#endif //GAME_H
