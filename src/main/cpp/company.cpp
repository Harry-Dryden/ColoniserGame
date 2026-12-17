#include "Company.h"
#include "Config.h"
#include <iostream>
#include <cstdlib>

using namespace std;

Company::Company(string nm, char nmc, Province* startProv, std::vector<std::vector<std::unique_ptr<Province>>>& provinces) //constructor for the company, gives starting money, workforce and population, takes in a string for the company's name
    : name(nm), nameChar(nmc), startingProvince(startProv),
    money(Config::STARTING_MONEY), workforce(Config::STARTING_WORKFORCE), income(0), population(Config::STARTING_POPULATION), ships(1) {
        revealAroundProvince(startingProvince, provinces, 3);
        companyAgents.push_back(std::make_unique<Agent>(AgentTypes::Explorer, this, startProv)); //decide starting location and move agent there after creation
    }

void Company::displayStatus() { //displays the current status of the company
    cout<<"Company: " << name
    << " | Money: " << money
    << " | Population: " << population
    << " | Workforce: " << workforce
    << " | Income: " << income << endl;
}

std::string Company::getName(){ //getter for the company name (returns a string)
    return name;
}

char Company::getNameChar(){ //getter for the company name char (returns a char)
    return nameChar;
}

int Company::getShips(){
    return ships;
}

int Company::getMoney()
{
    return money;
}

int Company::getPop()
{
    return population;
}

std::vector<Province*> Company::getOwnedProvinces(){ //getter for the company's owned provinces (returns a vector of Province pointers)
    return ownedProvinces;
}

std::unordered_set<Province*> Company::getNeighbourProvinces(){
    return neighbourProvinces;
}

std::unordered_set<Province*> Company::getDiscoveredProvinces()
{
    return discoveredProvinces;
}

void Company::revealAroundProvince(Province *centreProv, std::vector<std::vector<std::unique_ptr<Province>>>& provinces, int radius)
{
    if (centreProv == nullptr) return;

    int centreProvX = centreProv->getXPos();
    int centreProvY = centreProv->getYPos();

    for (int offsetY = -radius; offsetY <= radius; ++offsetY) {
        for (int offsetX = -radius; offsetX <= radius; ++offsetX) {
            if (std::abs(offsetX) + std::abs(offsetY) <= radius) {
                int targetY = centreProvY + offsetY;
                int targetX = centreProvX + offsetX;

                if (targetY >= 0 && targetY < provinces.size() && targetX >= 0 && targetX < provinces[targetY].size()) {
                    discoveredProvinces.insert(provinces[targetY][targetX].get());
                }
            }
        }
    }
}

bool Company::hasDiscovered(Province *prov)
{
    return discoveredProvinces.find(prov) != discoveredProvinces.end();
}

bool Company::canCurrentlySee(Province *prov)
{
    if (prov == nullptr) return false;
    int provX = prov->getXPos();
    int provY = prov->getYPos();

    for (const auto& agent : companyAgents) {
        Province* agentLocation = agent->getAgentLocation();
        if (agentLocation != nullptr && (std::abs(agentLocation->getXPos() - provX) + std::abs(agentLocation->getYPos() - provY) <= 2)) {
            return true;
        }
    }

    for (Province* owned : ownedProvinces) {
        if (std::abs(owned->getXPos() - provX) + std::abs(owned->getYPos() - provY) <= 1) {
            return true;
        }
    }

    return false;
}

void Company::addAgent(AgentTypes type, Province* location)
{
    companyAgents.push_back(std::make_unique<Agent>(type, this, location));
}

std::vector<std::unique_ptr<Agent>>& Company::getAgents()
{
    return companyAgents;
}

void Company::attemptColonise(Province &p, std::vector<std::vector<std::unique_ptr<Province>>>& provinces){ //attempts to colonise a specific province using company money and workforce
    cout << "Attempting to colonise " << p.getName() << "...\n";
    if(this->canAffordColonisation(p)==false){
        return;
    }
    this->applyColonisation(p);
    this->expandColonisableFrontier(p, provinces);
}

void Company::seeAgents()
{
    for(int a=0; a<companyAgents.size(); a++){
        Agent* agent = companyAgents[a].get();
    }
}

void Company::moveAgent(Agent* agent, Province* targetProvince, std::vector<std::vector<std::unique_ptr<Province>>>& provinces)
{
    std::vector<Province*> visitedProvinces = agent->moveAgent(targetProvince, provinces);
    for(int p=0; p<visitedProvinces.size(); p++){
        revealAroundProvince(visitedProvinces[p], provinces, 2);
    }
}

bool Company::canAffordColonisation(Province &p){
    if (p.isColonised()) {
        cout << "Province is already owned by " << (p.getOwner()->getName()) <<"!\n";
        return false;
    }
    if (!this->provinceEligibilityCheck(p)) {
        return false;
    }
    int investment = Config::BASE_INVESTMENT + p.getStrength();
    int manpowerCost = p.getStrength()/Config::MANPOWER_FACTOR;

    if (money<investment || workforce < manpowerCost){ //if we dont have the workforce or the money
        cout << "We simply do not have the money or workforce to colonise this province.\n";
        return false;
    }

    cout << "Successful colonisation!\n";
    money -= investment; //taking the invested money from our money
    workforce -=manpowerCost; //taking the manpower costfrom our workforce
    cout << manpowerCost << " of our workforce has been lost in the colonisation effort.\n";
    cout << investment << " of our gold has been invested in the colonisation effort.\n";
    return true;
}

bool Company::provinceEligibilityCheck(Province &p){
    auto searchDiscoveredProv = std::find(discoveredProvinces.begin(), discoveredProvinces.end(), &p);
    if (searchDiscoveredProv != discoveredProvinces.end()) {
        if (ships>0){
            if (p.isCoastal()){
                return true;
            } else {         
                cout << "Despite our best efforts, this province isn't colonisable by sea.\n";
            }
        }
        auto searchProv = std::find(neighbourProvinces.begin(), neighbourProvinces.end(), &p);
        if (searchProv != neighbourProvinces.end()) {
            return true; // p is in neighbourProvinces
        } else {
            cout << "This province is not adjacent to our territory.\n";
            return false;    
        }
    } else {
        cout << "We have not yet discovered this place. \n";
        return false;           
    }
}

void Company::applyColonisation(Province &p){
    bool firstProv = ownedProvinces.empty();
    if (firstProv) { //if this is our first province
        cout << population << " people on our boats have arrived at our new colony.\n";
        population=0;
        ships-=1;
    }
    p.coloniseProvince(this, firstProv); //set the province to be colonised by this company
    ownedProvinces.push_back(&p); //add province to our owned provinces
}

void Company::expandColonisableFrontier(Province &p, std::vector<std::vector<std::unique_ptr<Province>>>& provinces){
    for(int d = 0; d<Config::DIRECTIONS.size(); d++){ //for the directions
        std::pair<int,int> currDirection = Config::DIRECTIONS.at(d); //the current direction being looked at
        int targetY = currDirection.second + p.getYPos();
        int targetX = currDirection.first + p.getXPos();
        if(targetY>=0 && targetY<provinces.size() && targetX>=0 && targetX<provinces[targetY].size()){
            Province &neighbour = *provinces[targetY][targetX];
            if(!neighbour.isColonised()){
                if(neighbour.getTerrain()!=Terrain::Sea){
                    cout<< neighbour.getName() << " is colonisable!\n";
                    if (std::find(neighbourProvinces.begin(), neighbourProvinces.end(), &neighbour) == neighbourProvinces.end()){
                        neighbourProvinces.insert(&neighbour);
                    }
                } else {
                    cout<< "Even our best sailors cannot colonise the sea. \n";
                }
            } else {
                cout<< "It appears this province has already been colonised! Perhaps we should ready our armies... \n";
            }
        } else {
            cout<< "The edge of the map has been reached! Perhaps it is a flat earth... \n";
        }
    }
}


void Company::updateIncome(int newIncome){
}

void Company::endTurnUpdate(){ //ends the turn for the company, going through its provinces to update their income and population and then updating its workforce and money
    income =0;
    population =0;
    for(Province* province : ownedProvinces){
        province->updatePopulation();
        province->updateIncome();
        income += province->getIncome();
        population += province->getPopulation();
    }
    for(auto& agent : companyAgents){
        agent->endAgentTurn();
    }
    workforce += static_cast<int>(population * Config::WORKFORCE_GROWTH_FACTOR);
    money += income;
}