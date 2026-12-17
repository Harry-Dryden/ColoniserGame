#include "Game.h"
#include "Config.h"
#include <iostream>

using namespace std;

Game::Game(string playerName){ //Game constructor, taking in the player's company's name as a string
    char playerNameChar = playerName[0];
    turn=1;
    state = MENU;
    int companyCount = Config::COMPANIES; int mapHeight = Config::MAP_HEIGHT; int mapWidth = Config::MAP_WIDTH;
    int minimumCompanyGap = Config::MIN_COMPANY_GAP; int startingXPosGap = Config::MIN_X_GAP;
    provinces = std::move(MapGenerator::generate(mapWidth, mapHeight)); //generate the 2D vector of provinces
    //TO DO: MOVE ASK PLAYER NAME TO HERE
    std::vector<std::pair<int,int>> companyStartPositions = setCompanyStartPositions(mapHeight, minimumCompanyGap, startingXPosGap, companyCount);    

    std::vector<std::pair<std::string, char>> companyNames;
    companyNames.push_back({playerName, playerNameChar});
    companyNames.push_back({"Castillian Charter Co.", 'C'});
    companyNames.push_back({"Nouvelle France Trading Co.", 'F'});
    companyNames.push_back({"Portuguese Expedition Co.", 'P'});    

    for(int c =0; c<companyCount; c++){
        int xPos = companyStartPositions[c].first;
        int yPos = companyStartPositions[c].second;
        Province* companyStartProvince = provinces[yPos][xPos].get();
        companies.push_back(std::make_unique<Company>(companyNames[c].first, companyNames[c].second, companyStartProvince, provinces));
        if(c==0){//TO DO: Change this to if c==player when other players are added
            playerCompany = companies[c].get(); //set the player company as a special variable
        } else {
            aiControllers.push_back(std::make_unique<AIController>(companies.back().get()));
        }
    }
}

void Game::initGame(){
    mapCamera.zoom = 1.0f;
}

bool Game::run(){

    BeginDrawing();
    ClearBackground(RAYWHITE);
        //playerCompany->displayStatus();
    displayTurn();
    if(state == MENU){
        int choice = displayOptionMenu();
        switch(choice){
            case 1:
            //FOR LOOP FOR OTHER COMPANIES
                for (auto& company : companies){
                    company->displayStatus();
                }
                break;
            case 2:
                showOurProvinces();
                break;
            case 3:
                showColonisableProvinces();
                break;
            case 5:
                showMap();
                state = PROVINCE_MAP;
                break;
            case 6:
                handleColonisation();
                turnUpdate(); //colonising currently ends the turn - may change later
                break;
            case 7:
                turnUpdate();
                break;
            case 0:
                cout<< "Exiting game.";
                return false;
            case -1:
                break;
            default:
                cout<<"Invalid input.\n";
            }
    }
    else if (state==PROVINCE_MAP){
        int mapChoice = 0;
        mapChoice = showMap();
        if (mapChoice == 1){
            state = MENU;
        }

    }
    EndDrawing();
    return true;
}

std::vector<std::pair<int,int>> Game::setCompanyStartPositions(int mapHeight, int minGap, int xGap, int compCount){
    std::vector<std::pair<int,int>> compStartPos;
    while (compStartPos.size()<compCount)
    {
        int randomY = rand() % mapHeight;
        int randomX = rand() % xGap;
        bool tooClose = false;
        //CHECK that this randY isn't too close to another company
        for (int otherCompPos = 0; otherCompPos < compStartPos.size(); ++otherCompPos){
            if (std::abs(randomY - compStartPos[otherCompPos].second) < minGap) {
                tooClose = true;
                break;
            }
        }
        if(!tooClose){
            compStartPos.push_back({randomX, randomY});
        }
    }
    return compStartPos; 
}


void Game::displayTurn(){
    std::string name = playerCompany->getName().c_str();
    std::string money = std::to_string(playerCompany->getMoney());
    std::string pop = std::to_string(playerCompany->getPop());
    std::string turnStatus = "Country: " + name + " === Turn: " + std::to_string(turn) + " === Money: " + money + " === Population: " + pop;
    DrawText(turnStatus.c_str(), 40, 20, 20, BLACK);
}

int Game::displayOptionMenu(){ //displays the game menu
    struct MenuOption {
        int id;
        std::string label;
        KeyboardKey shortcut;
    };
    if (state = MENU){
        std::vector<MenuOption> options = {
            { 1, "1. Show company statuses", KEY_ONE },
            { 2, "2. Show our provinces", KEY_TWO },
            { 3, "3. Show colonisable provinces", KEY_THREE },
            { 5, "5. Show the province map", KEY_FIVE },
            { 6, "6. Attempt to colonise a new province", KEY_SIX },
            { 7, "7. End your turn", KEY_SEVEN },
            { 0, "0. Exit the game", KEY_ZERO }
        };

        DrawText("What would you like to do?", 40, 50 , 28, BLACK);
        int selectedChoice = -1; // -1 means no choice made on this frame

        for (int i = 0; i < options.size(); i++) {
            Rectangle btnRect = { 40.0f, 100.0f + (i * 52.0f), 500.0f, 42.0f };

            // Draw button background & border
            DrawRectangleRec(btnRect, LIGHTGRAY);
            DrawRectangleLinesEx(btnRect, 2, DARKGRAY);

            // Draw button text
            DrawText(options[i].label.c_str(), (int)(btnRect.x + 12), (int)(btnRect.y + 9), 24, BLACK);

            // Check if corresponding number key was pressed
            if (IsKeyPressed(options[i].shortcut)) {
                selectedChoice = options[i].id;
            }
        }

        return selectedChoice;
    }
    return -1;
}

void Game::showColonisableProvinces(){ //shows the provinces which are currently colonisable for the player
    if(playerCompany->getShips()>0){
        for (int provY = 0; provY < provinces.size(); ++provY){
            for (int provX = 0; provX < provinces[provY].size(); ++provX){
                if(provinces[provY][provX]->isCoastal()){
                    cout << provY << " / " << provX << ". ";
                    provinces[provY][provX]->displayInfo();
                }
            }
        }
    } else {
        std::unordered_set<Province*> neighbourProvs = playerCompany->getNeighbourProvinces();
        for (int prov = 0; prov < neighbourProvs.size(); ++prov){
        }
    }
}

void Game::showOurProvinces(){ //shows all of the player company's provinces
    cout << "Our provinces:\n";
    std::vector<Province*> ownedProvinces = playerCompany->getOwnedProvinces();
    for (int p=0; p<ownedProvinces.size(); p++){
        ownedProvinces[p]->displayInfo();
    }
}

int Game::showMap(){ //shows the game map using symbols for each terrain, and using a company's name where a company owns a province (should be a char instead of the whole string)
    float startX = 0.0f;   // Left margin of the map
    float startY = 80.0f;   // Top margin of the map
    float tileSize = Config::TILE_SIZE;
    
    float scrollSpeed = 400.0f * GetFrameTime();

    float wheel = GetMouseWheelMove();

    handleMapSelection(startX, startY);

    if (wheel != 0.0f) {
        // 1. Get the world point under the mouse BEFORE zooming
        Vector2 mouseWorldPos = GetScreenToWorld2D(GetMousePosition(), mapCamera);

        // 2. Set the camera offset to the mouse screen position and update target
        mapCamera.offset = GetMousePosition();
        mapCamera.target = mouseWorldPos;

        // 3. Apply zoom step and clamp so you can't zoom infinitely in or out
        float zoomIncrement = 0.15f;
        mapCamera.zoom += wheel * zoomIncrement;
        mapCamera.zoom = std::clamp(mapCamera.zoom, 0.35f, 3.0f);
    }    

    if (IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE)) {
        mapCamera.zoom = 1.0f;
        mapCamera.offset = Vector2{ 0.0f, 0.0f };
        mapCamera.target = Vector2{ 0.0f, 0.0f };
    }    

    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        Vector2 delta = GetMouseDelta();
        mapCamera.target.x -= delta.x / mapCamera.zoom;
        mapCamera.target.y -= delta.y / mapCamera.zoom;
    }

    debugMapReveal = IsKeyDown(KEY_R);

    BeginMode2D(mapCamera);

    for(int y=0; y<provinces.size(); ++y){
        for(int x=0; x<provinces[y].size(); ++x){
            Province* prov = provinces[y][x].get();

            Rectangle provTile = {
                startX + (x * tileSize),
                startY + (y * tileSize),
                tileSize,
                tileSize
            };

            //Unexplored province
            if (!debugMapReveal && !playerCompany->hasDiscovered(prov)) {
                DrawRectangleRec(provTile, Color{ 20, 24, 32, 255 });
                continue;
            }

            //Discovered province
            Color tileColour = getTerrainColour(prov->getTerrain());
            DrawRectangleRec(provTile, tileColour);
            
            if (prov->containsRiver()) {
                DrawRectangle(
                    static_cast<int>(provTile.x),
                    static_cast<int>(provTile.y + tileSize * 0.35f),
                    static_cast<int>(tileSize),
                    static_cast<int>(tileSize * 0.3f),
                    BLUE
                );
            }

            Company* owner = provinces[y][x]->getOwner();
            char displayChar = (owner != nullptr) 
                ? owner->getNameChar() 
                : terrainToSymbol(prov->getTerrain());

            char textStr[2] = { displayChar, '\0' };

            if (owner != nullptr) {
                DrawRectangleLinesEx(provTile, 1.0f, RED);
            }
            DrawText(textStr, provTile.x + 2, provTile.y + 2, (tileSize-2), BLACK);

            //Out of sight tile - dimmed
            if (!debugMapReveal && !playerCompany->canCurrentlySee(prov)) {
                DrawRectangleRec(provTile, Fade(BLACK, 0.45f));
            }
        }
        drawAgents(startX,startY);
        if (selectedProvince != nullptr) {
            Rectangle selectedRect = {
                startX + (selectedProvince->getXPos() * tileSize),
                startY + (selectedProvince->getYPos() * tileSize),
                tileSize,
                tileSize
            };
            DrawRectangleLinesEx(selectedRect, 2.0f, YELLOW);
        }
    }
    EndMode2D();

    DrawRectangle(0, 0, GetScreenWidth(), 70, RAYWHITE);
    DrawText("Here is the map my Lord! Press Enter to return to the menu!", 40, 40, 20, BLACK);

    if (IsKeyPressed(KEY_SPACE)){
        turnUpdate();
    }    

    if (IsKeyPressed(KEY_ENTER)){
        return 1;
    }
    return 0;
}

void Game::drawAgents(float startX, float startY)
{
    float tileSize = Config::TILE_SIZE;
    for(auto& company : companies){
        for(auto& agent : company->getAgents()){
            Province* agentLocation = agent->getAgentLocation();

            //Hide AI agents
            if (!debugMapReveal && company.get() != playerCompany && !playerCompany->canCurrentlySee(agentLocation)) {
                continue;
            }

            float centerX = startX + (agentLocation->getXPos() * tileSize) + (tileSize * 0.5f);
            float centerY = startY + (agentLocation->getYPos() * tileSize) + (tileSize * 0.5f);
            float radius = tileSize * 0.35f;

            //Highlight ring
            if (agent.get() == selectedAgent) {
                DrawCircle((int)centerX, (int)centerY, radius + 3.0f, YELLOW);
            }
            //Draw the agent
            Color agentColor = (company.get() == playerCompany) ? GOLD : PURPLE;
            DrawCircle((int)centerX, (int)centerY, radius, agentColor);
            DrawCircleLines((int)centerX, (int)centerY, radius, BLACK);

            //Draw agent type initial
            char agentChar = agent->getTypeStr()[0];
            char textStr[2] = { agentChar, '\0' };
            DrawText(textStr, (int)(centerX - 4), (int)(centerY - 6), 14, BLACK);
        }
    }
}

void Game::handleMapSelection(float startX, float startY)
{
    float tileSize = Config::TILE_SIZE;
    if(IsKeyPressed(KEY_BACKSPACE)){
        selectedAgent = nullptr;
        selectedProvince = nullptr;
        return;        
    }
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) && GetMouseY() > 70) {
        Vector2 worldMouse = GetScreenToWorld2D(GetMousePosition(), mapCamera);

        int gridX = static_cast<int>((worldMouse.x - startX) / tileSize);
        int gridY = static_cast<int>((worldMouse.y - startY) / tileSize);

        if (gridY < 0 || gridY >= provinces.size() || gridX < 0 || gridX >= provinces[gridY].size()) {
            selectedAgent = nullptr;
            selectedProvince = nullptr;
            return;
        }

        Province* clickedProv = provinces[gridY][gridX].get();

        //if the company hasnt discovered this province and we don't have an agent selected
        if (!debugMapReveal && !playerCompany->hasDiscovered(clickedProv) && selectedAgent==nullptr) {
            return;
        }

        Agent* clickedAgent = handleAgentSelection(clickedProv);

        if (clickedAgent != nullptr) {
            selectedAgent = clickedAgent;
            selectedProvince = clickedProv;
            return;
        }
        if(selectedAgent!=nullptr && clickedProv!=selectedAgent->getAgentLocation()){
            playerCompany->moveAgent(selectedAgent, clickedProv, provinces);
        }
        selectedAgent = nullptr;
        selectedProvince = clickedProv;
    }
}

Agent* Game::handleAgentSelection(Province* clickedProv)
{
    Agent* clickedAgent = nullptr;
    for (const auto& agent : playerCompany->getAgents()) {
        if (agent->getAgentLocation() == clickedProv) {
            clickedAgent = agent.get();
            break;
        }
    }
    return clickedAgent;        
}

Color Game::getTerrainColour(Terrain t) {
    switch (t) {
        case Terrain::Sea:          return DARKBLUE;
        case Terrain::Coast:        return { 144, 238, 144, 255 };
        case Terrain::Island:       return YELLOW;
        case Terrain::Grassland:    return GREEN;
        case Terrain::Desert:       return YELLOW;
        case Terrain::Hills:        return LIGHTGRAY;
        case Terrain::Tundra:       return WHITE;
        case Terrain::Wetland:      return BLUE;
        case Terrain::Forest:       return DARKGREEN;
        case Terrain::Mountains:    return DARKGRAY;
        default:                    return LIGHTGRAY;
    }
}


void Game::handleColonisation(){ //handles colonisation input
    cout << "Enter the y of the province to colonise: ";
    int y;
    cin >> y;
    if (y < 1 || y > provinces.size()){ //if province isnt in the list
        cout << "Invalid province selection.\n";
        return;
    }
    cout << "Enter the x of the province to colonise: ";
    int x;
    cin >> x;
    if (x < 1 || x > provinces[y].size()){ //if province isnt in the list
        cout << "Invalid province selection.\n";
        return;
    }
    Province& p = *provinces[y][x];
    playerCompany->attemptColonise(p, provinces);
}

void Game::turnUpdate(){ //ends the game turn, updates all the companies
    playerCompany->endTurnUpdate();
    for (auto& aiCompany : aiControllers){
        aiCompany->takeTurn(provinces);
    }
    turn++;
}