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
        companies.push_back(std::make_unique<Company>(companyNames[c].first, companyNames[c].second, companyStartProvince));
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
            case 4:
                showAllProvinces();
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
    cout << "Colonisable provinces:\n";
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
        std::vector<Province*> neighbourProvs = playerCompany->getNeighbourProvinces();
        for (int prov = 0; prov < neighbourProvs.size(); ++prov){
            if(!neighbourProvs[prov]->isColonised()){
                cout << prov << ". ";
                neighbourProvs[prov]->displayInfo();
            }
        }
    }
}

void Game::showAllProvinces(){ //shows all provinces (REALLY LONG LIST - NOT OVERLY USEFUL)
    cout << "All provinces:\n";
    for (int provY = 0; provY < provinces.size(); ++provY){
        for (int provX = 0; provX < provinces[provY].size(); ++provX){
            cout << provY << " / " << provX << ". ";
            provinces[provY][provX]->displayInfo();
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
    float tileSize = 16.0f; // Width & height of each province square
    
    float scrollSpeed = 400.0f * GetFrameTime();

    if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
        Vector2 delta = GetMouseDelta();
        mapCamera.target.x -= delta.x / mapCamera.zoom;
        mapCamera.target.y -= delta.y / mapCamera.zoom;
    }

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
            Color tileColour = getTerrainColour(prov->getTerrain());
            DrawRectangleRec(provTile, tileColour);                        

            Company* owner = provinces[y][x]->getOwner();
            char displayChar = (owner != nullptr) 
                ? owner->getNameChar() 
                : terrainToSymbol(prov->getTerrain());

            char textStr[2] = { displayChar, '\0' };
            
            // Optional: Highlight owned tiles with a thicker colored border
            if (owner != nullptr) {
                DrawRectangleLinesEx(provTile, 1.0f, RED);
            }
            DrawText(textStr, provTile.x + 2, provTile.y + 2, 14, BLACK);
        }
    }
    EndMode2D();

    DrawRectangle(0, 0, GetScreenWidth(), 70, RAYWHITE);
    DrawText("Here is the map my Lord! Press Enter to return to the menu!", 40, 40, 20, BLACK);
    
    if (IsKeyPressed(KEY_ENTER)){
        return 1;
    }
    return 0;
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
    cout<< "Ending turn...\n";
    playerCompany->endTurnUpdate();
    for (auto& company : aiControllers){
        company->takeTurn(provinces);
    }
    turn++;
}