#include "Game.h"
#include "Config.h"
#include <iostream>

using namespace std;

Game::Game(string playerName)
{ // Game constructor, taking in the player's company's name as a string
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
        showMap();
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

void Game::drawTopBar()
{
    int screenW = GetScreenWidth();
    DrawRectangle(0, 0, screenW, 70, RAYWHITE);
    DrawLine(0, 70, screenW, 70, DARKGRAY);
    //stats
    std::string statsText = TextFormat(
        "%s  |  Turn: %d  |  Gold: %d (+%d)  |  Workforce: %d  |  Pop: %d  |  Ships: %d  |  Food: %d (+%d)",
        playerCompany->getName().c_str(),
        turn,
        playerCompany->getMoney(),
        playerCompany->getIncome(),
        playerCompany->getWorkforce(),
        playerCompany->getPop(),
        playerCompany->getShips(),
        playerCompany->getFoodSurplus(),
        playerCompany->getFoodGain()
    );
    DrawText(statsText.c_str(), 20, 25, 18, BLACK);
    //end turn button
    Rectangle endTurnBtn = { static_cast<float>(screenW - 260), 18.0f, 120.0f, 35.0f };
    if (drawButton(endTurnBtn, "End Turn (Space)", true) || IsKeyPressed(KEY_SPACE)) {
        turnUpdate();
    }
    //return to menu button
    Rectangle menuBtn = { static_cast<float>(screenW - 130), 18.0f, 110.0f, 35.0f };
    if (drawButton(menuBtn, "Menu (Enter)", true) || IsKeyPressed(KEY_ENTER)) {
        state = MENU;
    }
}

void Game::drawSelectionPanel()
{
    if (selectedProvince == nullptr && selectedAgent == nullptr) return;
    int panelW = 280;
    int panelX = GetScreenWidth() - panelW - 15;
    int panelY = 85;
    int panelH = 380;

    // Panel background & border
    DrawRectangle(panelX, panelY, panelW, panelH, Fade(RAYWHITE, 0.95f));
    DrawRectangleLinesEx({ (float)panelX, (float)panelY, (float)panelW, (float)panelH }, 2.0f, DARKGRAY);

    int textX = panelX + 15;
    int cursorY = panelY + 15;
    
    //show selected agent
    if (selectedAgent != nullptr) {
        DrawText(selectedAgent->getTypeStr().c_str(), textX, cursorY, 20, DARKBLUE);
        cursorY += 26;

        std::string movesStr = TextFormat("Moves Left: %d", selectedAgent->movesRemaining());
        DrawText(movesStr.c_str(), textX, cursorY, 16, BLACK);
        cursorY += 22;

        const char* statusStr = selectedAgent->isOnShip() ? "Status: Embarked (Ship)" : "Status: On Land";
        DrawText(statusStr, textX, cursorY, 16, DARKGRAY);
        cursorY += 30;

        DrawLine(panelX + 10, cursorY, panelX + panelW - 10, cursorY, LIGHTGRAY);
        cursorY += 15;
    }
    //show selected province
    if (selectedProvince != nullptr) {
        DrawText(selectedProvince->getName().c_str(), textX, cursorY, 20, BLACK);
        cursorY += 26;

        std::string terrainStr = "Terrain: " + terrainToString(selectedProvince->getTerrain());
        if (selectedProvince->containsRiver()) terrainStr += " (River)";
        DrawText(terrainStr.c_str(), textX, cursorY, 16, DARKGRAY);
        cursorY += 22;

        Company* owner = selectedProvince->getOwner();
        if (owner != nullptr) {
            // Owned Province Details
            std::string ownerStr = "Owner: " + owner->getName();
            DrawText(ownerStr.c_str(), textX, cursorY, 16, (owner == playerCompany) ? DARKGREEN : MAROON);
            cursorY += 22;

            DrawText(TextFormat("Population: %d", selectedProvince->getPopulation()), textX, cursorY, 16, BLACK);
            cursorY += 22;

            DrawText(TextFormat("Income: +%d / turn", selectedProvince->getIncome()), textX, cursorY, 16, DARKGREEN);
            cursorY += 22;

            Good* provTradeGood = selectedProvince->getTradeGood();
            DrawText(TextFormat("Trade good: +%s", provTradeGood->getName().c_str()), textX, cursorY, 16, DARKGREEN);
            cursorY += 22;
            DrawText(TextFormat("Trade good value: +%d", provTradeGood->getValue()), textX, cursorY, 16, DARKGREEN);
            cursorY += 22;
            DrawText(TextFormat("Food produced: +%d", selectedProvince->getFoodProduction()), textX, cursorY, 16, DARKGREEN);
        } else {
            // Unowned Province Details + Colonise Button
            DrawText("Owner: Unclaimed", textX, cursorY, 16, GRAY);
            cursorY += 24;
            if(selectedProvince->getTerrain()!=Terrain::Sea){

                int goldCost = Config::BASE_INVESTMENT + selectedProvince->getStrength();
                int workforceCost = selectedProvince->getStrength() / Config::MANPOWER_FACTOR;

                DrawText(TextFormat("Value: %d  |  Strength: %d", selectedProvince->getValue(), selectedProvince->getStrength()), textX, cursorY, 16, BLACK);
                cursorY += 22;
                DrawText(TextFormat("Cost: %d Gold, %d Workforce", goldCost, workforceCost), textX, cursorY, 15, MAROON);
                cursorY += 35;

                // Check if player meets eligibility & resource requirements
                bool canColonise = playerCompany->provinceEligibilityCheck(*selectedProvince)
                                && playerCompany->getMoney() >= goldCost
                                && playerCompany->getWorkforce() >= workforceCost;

                Rectangle coloniseBtn = { static_cast<float>(textX), static_cast<float>(cursorY), static_cast<float>(panelW - 30), 38.0f };
                if (drawButton(coloniseBtn, "Colonise Province", canColonise)) {
                    playerCompany->attemptColonise(*selectedProvince, provinces);
                }
            }
        }
    }    
}

bool Game::drawButton(Rectangle bounds, const char *text, bool enabled)
{
    bool isHovered = enabled && CheckCollisionPointRec(GetMousePosition(), bounds);
    bool clicked = isHovered && IsMouseButtonPressed(MOUSE_BUTTON_LEFT);

    Color bgColor = !enabled ? DARKGRAY : (isHovered ? LIGHTGRAY : GRAY);
    DrawRectangleRec(bounds, bgColor);
    DrawRectangleLinesEx(bounds, 1.5f, BLACK);
    
    int fontSize = 16;
    int textWidth = MeasureText(text, fontSize);
    int textX = static_cast<int>(bounds.x + (bounds.width - textWidth) * 0.5f);
    int textY = static_cast<int>(bounds.y + (bounds.height - fontSize) * 0.5f);
    DrawText(text, textX, textY, fontSize, enabled ? BLACK : GRAY);

    return clicked;
}

void Game::showMap(){ //shows the game map using symbols for each terrain, and using a company's name where a company owns a province (should be a char instead of the whole string)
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

    drawTopBar();
    drawSelectionPanel();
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
        // Ignore map clicks if the cursor is over the open Selection Panel!
        if (selectedProvince != nullptr || selectedAgent != nullptr) {
            Rectangle panelRect = { static_cast<float>(GetScreenWidth() - 295), 85.0f, 280.0f, 380.0f };
            if (CheckCollisionPointRec(GetMousePosition(), panelRect)) {
                return;
            }
        }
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